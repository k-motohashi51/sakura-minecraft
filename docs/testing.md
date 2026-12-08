# テストと実機確認

ルートで `make test` を実行します。PC 版のゲーム、ゲームパッド確認ツール、コントローラーブリッジをビルドし、CTest でチャンクの境界と面フラグを確認します。

## GR-SAKURA での確認

1. GR-SAKURA を Mac に USB 接続し、赤い RESET を押してドライブが表示されるのを待ちます。
2. station の Web IDE で `sakura-minecraft` を選び、Board の Refresh で Bootloader を確認して Build & Flash を押します。
3. 起動後、LCD にワールドが描画されること、基板の `PIN_SW` でジャンプできることを確認します。
4. ゲームパッドを使う場合は `./build/pc/controller_bridge /dev/cu.usbmodem…` を起動し、左右スティックで移動と視点変更を確認します。

ビルド時の静的 RAM は `memory_usage.csv`、実行中のメモリとフレーム時間はゲームの HUD で確認できます。
