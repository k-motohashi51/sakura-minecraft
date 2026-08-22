# sakura-minecraft

GR-SAKURA (RX63N) で動作させることを目的に開発している、
小規模な Minecraft 風 voxel renderer / game です。

ゲーム本体のコードを PC 版と GR-SAKURA 版で共有し、
PC では SDL3 を使って開発・動作確認、
GR-SAKURA では 320x240 SPI LCD へ描画します。

## Features

現在実装されている主な機能:

- voxel world の3D描画
- software rasterizer
- depth buffer
- Grass / Dirt / Stone ブロック
- ブロックの破壊・設置
- raycast によるブロック選択
- Survival / Creative モード
- プレイヤー衝突判定
- 重力・ジャンプ
- Creative での上下移動
- 簡易 hotbar
- render distance 切り替え
- debug HUD
- benchmark mode
- PC / GR-SAKURA 共通ゲームコード
- SDL3 gamepad 入力
- PC → USB CDC → GR-SAKURA の controller bridge

## Rendering

GR-SAKURA 版では内部描画を次の構成にしています。

- framebuffer: 160x120
- pixel format: RGB332 / 8 bit
- LCD: 320x240
- LCD 出力時に 2x 拡大
- depth buffer: 16 bit
- LCD 転送: RSPI

限られた RAM と CPU 性能の中で動作させるため、
描画負荷とメモリ使用量を抑える構成にしています。

## Repository structure

```text
.
├── include/
│   └── PC / GR-SAKURA 共通ヘッダ
│
├── src/
│   └── game / world / renderer / rasterizer などの共通実装
│
├── platform/
│   ├── pc/
│   │   ├── SDL3版
│   │   ├── gamepad test
│   │   └── controller bridge
│   │
│   └── sakura/
│       ├── e² studio project
│       ├── LCD / framebuffer
│       ├── GR-SAKURA input
│       └── 共通 src を利用する platform wrapper
│
├── docs/
│   └── performance/
│       └── GR-SAKURA 性能測定記録
│
├── tools/
│   ├── build_sakura.sh
│   └── memory usage logging など
│
├── benchmark.csv
└── memory_usage.csv
```

## Build - PC

### Requirements

- CMake 3.20+
- C++ compiler
- SDL3

### Configure

```bash
cmake -S . -B build
```

### Build

```bash
cmake --build build
```

生成される主なターゲット:

```text
sakura_pc
gamepad_test
controller_bridge
```

### Run PC version

```bash
./build/sakura_pc
```

## Build - GR-SAKURA

GR-SAKURA 版の e² studio project は次にあります。

```text
platform/sakura/
```

エントリポイントは:

```text
platform/sakura/gr_sketch.cpp
```

共有コードは:

```text
include/
src/
```

に置かれています。

GR-SAKURA 側では共有 `include/` ディレクトリを
e² studio の include path から直接参照します。

共有ゲームコードは GR-SAKURA の toolchain に合わせて
C++11 互換を維持しています。

PC 側の CMake build でも `sakura_core` を C++11 として
コンパイルすることで、GR-SAKURA で使用できない
新しい C++ 機能が共有コードへ入ることを早めに検出します。

### Build from terminal (macOS)

e² studio の headless build を使用して、ターミナルから
GR-SAKURA 用バイナリを生成できます。

必要な環境:

* e² studio
* GCC for Renesas RX
* e² studio workspace に `sakura_sketch` project が import 済みであること

`build_sakura.sh` はデフォルトで以下の環境を前提としています。

```text
e² studio: /Applications/e2studio.app
workspace: ~/e2_studio/workspace
```

e² studio GUI と同じ workspace を使用するため、
ビルド前に e² studio GUI を終了してください。

リポジトリルートから実行します。

```bash
./tools/build_sakura.sh
```

e² studio の `ReleaseBin` configuration に対して Clean Build が実行され、
以下のバイナリが生成されます。

```text
platform/sakura/ReleaseBin/sakura_sketch.bin
```

`ReleaseBin/` は Git 管理対象外です。

ビルド後には static RAM 使用量も計測され、
`memory_usage.csv` に記録されます。


## Controller bridge

GR-SAKURA では、PC に接続した SDL3 gamepad の状態を
USB CDC 経由で受信できます。

概略:

```text
Gamepad
   │
   ▼
PC / SDL3
   │
   │ controller_bridge
   ▼
USB CDC
   │
   ▼
GR-SAKURA
```

PC 側で controller bridge を起動します。

```bash
./build/controller_bridge /dev/cu.usbmodem...
```

通信速度:

```text
115200 baud
```

GR-SAKURA 側では通信が途切れた場合に
入力を解除する timeout を持っています。

## Controls

現在の gamepad 操作:

| Input | Action |
| --- | --- |
| Left Stick | 移動 |
| Right Stick | 視点移動 |
| A | Jump / Creative で上昇 |
| B | Creative で下降 |
| Y | 設置ブロック切り替え |
| View / Back | Survival / Creative 切り替え |
| LT | ブロック設置 |
| RT | ブロック破壊 |
| LB | Render distance を下げる |
| RB | Render distance を上げる |
| Menu / Start | Settings を開く / 閉じる |

Settings 画面:

| Input | Action |
| --- | --- |
| Left Stick Up / Down | 項目選択 |
| Left Stick Left / Right | 値変更 |
| A | 値変更 |
| B / Menu / Start | Settings を閉じる |

設定項目:

```text
LCD   : FULL / INTERLACE
HUD   : ALL / DEBUG / PERF / MEM / OFF
RD    : Render Distance
BENCH : Benchmark mode
```

現在選択できるブロック:

```text
Grass -> Dirt -> Stone -> Grass
```

GR-SAKURA 基板上の `PIN_SW` も Jump として使用できます。

## Performance

GR-SAKURA + 320x240 LCD での現在の代表的な実測値:

| Item | Result |
| --- | ---: |
| LCD Full | 約57 ms |
| LCD Interlaced | 約29 ms |
| Full FPS | 17-18 |
| Interlaced FPS | 約33 |
| Renderer RD0 | 約2 ms |
| Renderer RD1 | 約4 ms |
| Renderer RD2 | 約7 ms |
| Renderer RD1 rotation | 約3-6 ms |
| Static RAM | 約94.8 KiB |
| RAM usage | 約74.1% |
| Dynamic span | 約29.2 KiB |
| Heap extent | 約1.2 KiB |
| Current headroom | 約27.7 KiB |
| Stack high-water | 約1.0 KiB |

LCD Full / InterlacedともDMAC非同期転送です。
LCD 転送が現在の主な frame time を占めています。

詳細な最適化履歴は次にあります。

```text
docs/performance/
```

特に:

```text
docs/performance/performance_log.md
docs/performance/performance_dashboard.html
docs/performance/performance_data.json
```

`performance_log.md` と `performance_dashboard.html` は
`performance_data.json` から生成されます。

更新:

```bash
cd docs/performance
python3 generate_performance_docs.py
```

性能改善だけでなく、
悪化した試行や差がなかった試行も記録しています。

## Memory logging

GR-SAKURA build 後の static RAM 使用量は
`memory_usage.csv` に記録しています。

計測スクリプト:

```text
tools/log_sakura_memory.py
```

記録している主な値:

```text
- static_ram: data + bss
- static_span: _end - _data
- dynamic_span: _istack - _end
```

実機の Memory HUD ではさらに次を表示できます。

```text
- current stack
- stack high-water mark
- heap extent
- current heap/stack headroom
- framebuffer
- LCD DMA buffer
```

として記録します。

## Development notes

`include/` と `src/` は PC / GR-SAKURA の共有領域です。

共有コードでは C++11 互換を維持します。

PC 固有コードでは SDL3 などを利用するため、
必要に応じてより新しい C++ 機能を使用できます。

GR-SAKURA 固有処理は基本的に:

```text
platform/sakura/
```

へ分離します。

性能を変更する実装では、
実機測定結果を `docs/performance/` に残します。
