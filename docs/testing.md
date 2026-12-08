# テストと実機確認

ルートで `make test` を実行します。PC 版のゲーム、ゲームパッド確認ツール、コントローラーブリッジをビルドし、CTest でチャンクの境界・面フラグと、USB のゲームパッドパケット・再起動コマンドの識別を確認します。

## GR-SAKURA での確認

1. GR-SAKURA を Mac に USB 接続し、コントローラーブリッジを使っている場合は終了します。
2. station の Web IDE で `sakura-minecraft` を選び、Board に Runtime と表示された状態で Build & Flash を押します。この版は USB の `REBOOT_FIRMWARE` 行を受け取ると書き込みモードに移ります。初回など、基板上のファームウェアが未対応の場合は赤い RESET を押し、Refresh で Bootloader を確認してから実行します。
3. 起動後、LCD にワールドが描画されること、基板の `PIN_SW` でジャンプできることを確認します。
4. ゲームパッドを使う場合は `./build/pc/controller_bridge /dev/cu.usbmodem…` を起動し、左右スティックで移動と視点変更を確認します。Menu で液晶に `SETTINGS` が表示され、B でゲーム画面に戻ります。

ビルド時の静的 RAM は `memory_usage.csv`、実行中のメモリとフレーム時間はゲームの HUD で確認できます。
