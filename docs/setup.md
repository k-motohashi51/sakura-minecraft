# セットアップ

## GR-SAKURA 版

macOS に e² studio と GCC for Renesas RX をインストールし、RX ツールチェーンを e² studio に登録します。SDK は `platform/sakura/arduino/` に含まれます。

ルートで `make` を実行します。e² studio の実行ファイルを別の場所に置いた場合は `E2STUDIO=/path/to/e2studio make` で指定します。ビルドごとに一時ワークスペースを作り、この checkout の `platform/sakura/` をインポートします。

成果物は `platform/sakura/ReleaseBin/` に生成され、`build/sketch.bin`、`build/sketch.elf`、`build/sketch.map` にも配置されます。station では `./sakura build sakura-minecraft` または Web IDE の Build で同じビルドを実行できます。

## PC 版

CMake 3.20 以上、SDL3、C++ コンパイラを用意します。macOS では Xcode Command Line Tools をインストールし、Homebrew の `brew install cmake sdl3` で依存物を用意できます。

```sh
cmake -S . -B build/pc
cmake --build build/pc
./build/pc/sakura_pc
```
