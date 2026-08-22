# GR-SAKURA Minecraft パフォーマンス記録

> このファイルは `performance_data.json` から自動生成されます。測定結果を追加するときは JSON を編集して `python3 generate_performance_docs.py` を実行してください。

- 対象: **GR-SAKURA (RX63N) + ILI9341 320x240**
- フレームバッファ: **160x120 Color8 (RGB332), LCDへ2倍表示**
- 最新 LCD 転送: **57 ms**
- 最新採用 Renderer: **RD0 2 / RD1 4 / RD2 6 ms**
- 最新採用 RD1 回転時: **3-6 ms**

## サマリー

- LCD: **351 -> 57 ms**（83.8%削減、約6.16倍）
- Renderer RD1: **21 -> 4 ms**（81.0%削減）
- Renderer RD2: **41 -> 6 ms**（85.4%削減）
- RD1回転時: **12-27 -> 3-6 ms**
- 現在の概算 R+L: RD0 **59 ms (16.9 fps)** / RD1 **61 ms (16.4 fps)** / RD2 **63 ms (15.9 fps)**

## LCD転送

| 段階 | L [ms] | 状態 |
| --- | --- | --- |
| SPI 6MHz / 8bit | 351 | 過去 |
| SPI 12MHz / 8bit | 245 | 過去 |
| SPI 24MHz / 8bit | 175 | 過去 |
| RSPI 24MHz / 32bit | 102 | 過去 |
| RSPI 24MHz / 32bit TX pipeline | 58 | 採用 |
| RSPI 24MHz / 32bit interlaced logical rows | 31 | 採用 |
| RSPI 24MHz / 32bit interlaced + DMAC ping-pong | 30 | 採用 |
| RSPI 24MHz / 32bit DMAC async interlaced | 29 | 採用 |
| RSPI 24MHz / 32bit DMAC async full | 57 | 採用 |

```text
351 ms  ████████████████████████████  SPI 6MHz / 8bit
245 ms  ████████████████████  SPI 12MHz / 8bit
175 ms  ██████████████  SPI 24MHz / 8bit
102 ms  ████████  RSPI 24MHz / 32bit
 58 ms  █████  RSPI 24MHz / 32bit TX pipeline
 31 ms  ██  RSPI 24MHz / 32bit interlaced logical rows
 30 ms  ██  RSPI 24MHz / 32bit interlaced + DMAC ping-pong
 29 ms  ██  RSPI 24MHz / 32bit DMAC async interlaced
 57 ms  █████  RSPI 24MHz / 32bit DMAC async full
```

24MHz・320x240・RGB565 の全画面ビット転送時間は約 **51.2 ms**。現在は全画面の **100%** を転送するため、理論転送時間は約 **51.2 ms**。実測 57 ms はその約 **89.8%** の線速度相当です。

## 3D Renderer

| 段階 | RD0 | RD1 | RD2 | RD1回転 | 状態 | メモ |
| --- | --- | --- | --- | --- | --- | --- |
| Cube回転キャッシュ前 | - | 21 | 41 | 12-27 ms | 過去 | 立方体頂点の回転をブロック/面側で多く計算していた段階 |
| Cube回転キャッシュ | - | 19 | 37 | 9-24 ms | 採用 | 8頂点のカメラ回転を1フレーム1回に集約 |
| Face culling整理後 | 5 | 17 | 33 | 9-24 ms | 採用 | world-space face facing + 冗長なscreen-space backface判定を削除 |
| 投影頂点キャッシュ | 5 | 18 | 34 | 9-24 ms | 不採用 | project()再利用を試したが約1ms悪化 |
| Block frustum culling | 4 | 14 | 24 | 8-18 ms | 採用 | 画面外ブロックをface/project前に除外 |
| Chunk frustum culling | 4 | 14 | 23 | 6-18 ms | 採用 | 画面外チャンクを512ブロック走査前に除外 |
| Chunk配列直接アクセス | 4 | 13 | 21 | 6-17 ms | 採用 | getChunkBlock/getChunkVisibleFacesの範囲チェックを描画ループから除去 |
| visibleFaces先読み | 4 | 13 | 21 | 6-17 ms | 不採用 | 実測差なし |
| blockIndex++ | 4 | 13 | 21 | 6-17 ms | 差なし | 添字乗算を線形カウンタ化。性能差なし。コード簡素化目的なら残してよい |
| 面色の事前計算 | 4 | 13 | 21 | 6-17 ms | 不採用 | 実測差なし。テーブル初期化が増えるため戻す判断 |
| Visible block X mask | 4 | 13 | 21 | 6-17 ms | 不採用 | visibleFaces != 0 のxをrow mask化したが実測差なし。RAM増加もあるため戻す |
| Rasterizer fast floor/ceil | 4 | 12 | 19 | 5-15 ms | 採用 | std::floor/std::ceilを整数変換ベースへ置換 |
| Scanline edge trim無効化 | 3 | 9 | 15 | 4-11 ms | 採用 | scanline範囲決定後のpassesTriangleEdgesによる左右端再検査をSakuraで省略 |
| Depth平面直接補間 | 3 | 8 | 14 | 4-11 ms | 採用 | barycentric edge weight経由をやめ、depth勾配を直接計算 |
| Scanline Y範囲・edge切替最適化 | 3 | 8 | 13 | 3-9 ms | 採用 | 有効scanlineだけ走査し、upper/lower short edgeの毎行分岐を削減 |
| Rasterizer bounding box省略 | 2 | 7 | 12 | 3-9 ms | 採用 | trim無効時はtriangle bounding boxを作らず、scanlineを直接画面範囲へclamp |
| Quad rasterizer | 2 | 6 | 10 | 3-7 ms | 採用 | 1 block faceを2 triangleではなく1 quadとしてscanline rasterize |
| Quad pixel depth固定小数点化 | 2 | 6 | 10 | 3-7 ms | 不採用 | pixel loopのdepth補間をQ20.12化したが実測差なし |
| Top-face X run merge | 2 | 5 | 8 | 1-5 ms | 不採用 | FACE_POS_YをX方向runで結合。高速化したが、±X方向の前後移動時にmerged quadがnear planeをまたぐと帯状に描画欠けした |
| Top-face X run merge + near fallback | 2 | 5 | 8 | 3-8 ms | 採用 | merged quadがnear planeをまたぐ場合だけ1ブロック単位quadへfallback。描画欠けを解消 |
| Top-face run X/Z方向切替 | 2 | 5 | 8 | 3-7 ms | 採用 | 視線が±Z寄りならX方向、±X寄りならZ方向へ上面runを結合。静止性能を維持しつつ回転時max 8->7ms |
| Merged top-face block early skip | 2 | 4 | 7 | 3-7 ms | 採用 | FACE_POS_Yをrun描画後にvisibleFacesから除去し、上面しか持たないblockを座標変換・frustum判定前にskip |
| Y face early culling | 2 | 4 | 6 | 3-6 ms | 採用 | block座標変換前にカメラ位置から±Y面を除外し、visibleFacesが0になったblockを早期skip |
| 6-direction early face camera culling | 2 | 4 | 6 | 3-6 ms | 不採用 | ±X/±Y/±Zのcamera facing判定をblock座標変換前へ移動し、後段のisFaceFacingCameraも省略したが実測差なし。コード量増加のためY面early cullのみへ戻す |

### RD1 / RD2 の推移（簡易可視化）

```text
Cube回転キャッシュ前
  RD1 21 ms  ████████████
  RD2 41 ms  ████████████████████████
Cube回転キャッシュ
  RD1 19 ms  ███████████
  RD2 37 ms  ██████████████████████
Face culling整理後
  RD1 17 ms  ██████████
  RD2 33 ms  ███████████████████
投影頂点キャッシュ
  RD1 18 ms  ███████████
  RD2 34 ms  ████████████████████
Block frustum culling
  RD1 14 ms  ████████
  RD2 24 ms  ██████████████
Chunk frustum culling
  RD1 14 ms  ████████
  RD2 23 ms  █████████████
Chunk配列直接アクセス
  RD1 13 ms  ████████
  RD2 21 ms  ████████████
visibleFaces先読み
  RD1 13 ms  ████████
  RD2 21 ms  ████████████
blockIndex++
  RD1 13 ms  ████████
  RD2 21 ms  ████████████
面色の事前計算
  RD1 13 ms  ████████
  RD2 21 ms  ████████████
Visible block X mask
  RD1 13 ms  ████████
  RD2 21 ms  ████████████
Rasterizer fast floor/ceil
  RD1 12 ms  ███████
  RD2 19 ms  ███████████
Scanline edge trim無効化
  RD1  9 ms  █████
  RD2 15 ms  █████████
Depth平面直接補間
  RD1  8 ms  █████
  RD2 14 ms  ████████
Scanline Y範囲・edge切替最適化
  RD1  8 ms  █████
  RD2 13 ms  ████████
Rasterizer bounding box省略
  RD1  7 ms  ████
  RD2 12 ms  ███████
Quad rasterizer
  RD1  6 ms  ████
  RD2 10 ms  ██████
Quad pixel depth固定小数点化
  RD1  6 ms  ████
  RD2 10 ms  ██████
Top-face X run merge
  RD1  5 ms  ███
  RD2  8 ms  █████
Top-face X run merge + near fallback
  RD1  5 ms  ███
  RD2  8 ms  █████
Top-face run X/Z方向切替
  RD1  5 ms  ███
  RD2  8 ms  █████
Merged top-face block early skip
  RD1  4 ms  ██
  RD2  7 ms  ████
Y face early culling
  RD1  4 ms  ██
  RD2  6 ms  ████
6-direction early face camera culling
  RD1  4 ms  ██
  RD2  6 ms  ████
```

## 試した最適化一覧

| 最適化 | 結果 | 判断 |
| --- | --- | --- |
| LCD 12MHz化 | 351ms -> 245ms | 採用 |
| LCD 24MHz化 | 245ms -> 175ms | 採用 |
| RSPI 32bit転送 | 175ms -> 102ms | 採用 |
| RSPI TX-only pipeline | 102ms -> 58ms | 採用 |
| Depth scaleを三角形単位へ移動 | 約1ms改善 | 採用 |
| Rasterizer pixel statsをSakuraで無効化 | 細かな固定コスト削減 | 採用 |
| Cube頂点回転キャッシュ | RD1 21->19, RD2 41->37; 回転 12-27->9-24 | 採用 |
| World-space face culling + backface整理 | RD2が33msまで改善 | 採用 |
| Block frustum culling | RD1 17->14, RD2 33->24; 回転 9-24->8-18 | 採用 |
| Chunk frustum culling | RD2 24->23; 回転min 8->6 | 採用 |
| Chunk配列直接アクセス | RD1 14->13, RD2 23->21; 回転max 18->17 | 採用 |
| 投影頂点キャッシュ | RD1 17->18, RD2 33->34 | 不採用 |
| Renderer stats全面無効化 | 実測差なし | 採用 |
| visibleFaces先読み | 実測差なし | 不採用 |
| blockIndex++ | 実測差なし | 差なし |
| 面色の事前計算 | 実測差なし | 不採用 |
| Visible block X mask | 実測差なし | 不採用 |
| Rasterizer fast floor/ceil | RD0 4->4, RD1 13->12, RD2 21->19 | 採用 |
| Scanline edge trim無効化 | RD0 4->3, RD1 12->9, RD2 19->15; 回転 5-15->4-11 | 採用 |
| Quad rasterizer | RD1 7->6, RD2 12->10; 回転 3-9->3-7 | 採用 |
| Top-face X run merge | RD1 6->5, RD2 10->8; 回転 3-7->1-5。ただし±X移動で描画欠け | 要修正 |
| Merged top-face near-plane fallback | RD0 2, RD1 5, RD2 8; 回転 3-8。描画欠け解消 | 採用 |
| Top-face run X/Z方向切替 | RD0 2, RD1 5, RD2 8を維持; 回転max 8->7 | 採用 |
| Merged top-face block early skip | RD1 5->4, RD2 8->7; 回転 3-7維持 | 採用 |
| 6-direction early face camera culling | RD0 2, RD1 4, RD2 6; 回転 3-6で変化なし | 不採用 |
| LCD RGB332→RGB565 packed LUT | 58ms -> 58ms（実測差なし） | 不採用 |
| LCD 論理走査線の偶奇交互更新 | L 58ms -> 31ms; FPS RD0 29 / RD1 28 / RD2 26 | 採用 |
| LCD interlaced regionまとめ | 1-row 31ms / 2-row 30ms / 4-row 30ms | 2-row以上の効果小 |
| LCD RSPI DMAC同期転送 | L 31ms -> 33ms; 表示正常・DMAC転送成立 | 非同期化の基盤として採用 |
| LCD DMAC ping-pong line buffer | L 33ms -> 30ms; RD0 2 / RD1 4 / RD2 6-7; RD1回転 3-6 | 採用 |
| LCD DMAC非同期転送 + Render overlap | WAIT RD0 26ms / RD1 24ms / RD2 21ms; R RD0 2 / RD1 5 / RD2 8ms; FPS RD0 33 / RD1 33 / RD2 33; RD1回転 3-7ms | 採用 |
| LCD DMAC非同期転送 + double framebuffer overlap | LCD 29ms固定; RD0 R2/W26/F29, RD1 R5/W24/F29, RD2 R8/W21/F29; FPS 33。Render時間をほぼLCD転送へ隠蔽 | 採用 |
| LCD Full DMAC非同期転送 + Render overlap | LCD 57ms; RD0 R2/W54/F57, RD1 R5/W51/F57, RD2 R7/W48/F57; FPS 17-18 | 採用 |

## 補助計測

| 項目 | 値 | 判断 | メモ |
| --- | --- | --- | --- |
| Z-buffer clear | 130-132 us | 最適化対象外 | RD1のRに対して1%未満 |
| 静的RAM | 約75,160-75,232 bytes (約57.4%) | 継続監視 | World + framebuffer + 16bit depth bufferを含む基準 |
| Rasterizer OFF診断 | RD0 0ms / RD1 0ms / RD2 1ms | Rasterizerを次の主対象とする | 通常4/13/21msに対し、drawTriangleDepthを省略するとほぼ0ms |
| Pixel loop OFF診断 | RD0 1ms / RD1 5ms / RD2 9ms | 継続 | まだボトルネックの主成分はscanline/setup側なのでそこを責める |
| scanline loop自体を丸ごと飛ばし、triangle setupだけ実行する診断 | RD0 1ms / RD1 4ms / RD2 8ms | 継続 | 残り時間の中心は triangle setup と判明したのでそこからさらに分離する |
| edge slope setup vs depth plane setup | RD0 1ms / RD1 3ms / RD2 7ms | 済 | Depth plane setupはRD1/RD2で約1ms→残っているsetupコストの大部分は別の場所でdepth plane setupは主因ではない |
| Rasterizer slope setup OFF診断 | RD0 1 / RD1 3 / RD2 7 ms | edge slope除算は主因ではない | Depth setup OFF + Scanline OFFの値から変化なし |
| Call only診断 | RD0 1 / RD1 2 / RD2 5 | renderer側処理を含むため純粋なcall overheadではない | 次は1つのblock faceを「2 triangle」ではなく「1 quad」として直接ラスタライズする |
| renderer/rasterizer cleanup後確認 | RD0 2 / RD1 4 / RD2 6, RD1回転 3~6 | 問題なし | 性能差なし |

## 測定値を追加する方法

1. `performance_data.json` の `lcd` または `renderer` 配列へ1行追加する。
2. `python3 generate_performance_docs.py` を実行する。
3. 更新された `performance_log.md` と `performance_dashboard.html` を確認する。
4. JSON・Markdown・HTMLをまとめてコミットする。

Rendererの追加例:

```json
{
  "stage": "Visible block list",
  "rd0": 4,
  "rd1": 11,
  "rd2": 17,
  "rotate_min": 5,
  "rotate_max": 14,
  "status": "採用",
  "note": "visibleFaces != 0 のブロックだけ走査"
}
```

## 注記

- R は gameRender 系の実測時間、L は LCD 転送の実測時間。
- R+L から算出した FPS は概算で、厳密な FRAME 計測値ではない。
- 値が変わらなかった最適化も記録し、後から再検討できるように残す。
- DMAC非同期化後はRとLCDが並列実行されるため、性能評価はR+LCDではなくFRAME実測を使用する。WAITはRender終了後に残ったLCD待ち時間。
