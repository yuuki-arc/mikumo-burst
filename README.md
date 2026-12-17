# みくもバースト！

タップ連打系バトルゲーム「みくもバースト！」のソースコードです。
2015年に cocos2d-x v3.6 で作ったスマホアプリを、[Axmol Engine](https://github.com/axmolengine/axmol)（cocos2d-x の後継エンジン）へ移植し、ブラウザで遊べるようにする作業を進めています。

## フォルダ構成

| パス | 内容 |
| --- | --- |
| `Source/` | ゲームのソースコード（C++） |
| `Content/` | 画像・音声・フォントなどの素材 |
| `cmake/`, `CMakeLists.txt` | ビルド設定（Axmol のプロジェクトテンプレートがベース） |
| `proj.linux/`, `proj.wasm/` | 各プラットフォームのエントリポイント |

## ビルド方法

### 必要なもの

- Axmol Engine v2.11.8
- CMake 3.22 以上、Ninja
- PowerShell 7（Axmol のビルドスクリプトが使います）

Axmol を取得して `setup.ps1` を実行すると、環境変数 `AX_ROOT` の設定とシェーダーコンパイラ（axslcc）のダウンロードが行われます。

```sh
git clone --branch v2.11.8 --depth 1 https://github.com/axmolengine/axmol.git
cd axmol && pwsh ./setup.ps1
```

### Linux（動作確認用）

```sh
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release \
  -DAX_ENABLE_EXT_SPINE=OFF -DAX_ENABLE_EXT_DRAGONBONES=OFF -DAX_ENABLE_EXT_COCOSTUDIO=OFF \
  -DAX_ENABLE_EXT_FAIRYGUI=OFF -DAX_ENABLE_EXT_IMGUI=OFF -DAX_ENABLE_EXT_INSPECTOR=OFF \
  -DAX_ENABLE_EXT_SDFGEN=OFF -DAX_ENABLE_EXT_LUA=OFF -DAX_ENABLE_EXT_PARTICLE3D=OFF \
  -DAX_ENABLE_EXT_PHYSICS_NODE=OFF -DAX_ENABLE_EXT_ASSETMANAGER=OFF -DAX_ENABLE_3D=OFF \
  -DAX_ENABLE_3D_PHYSICS=OFF -DAX_ENABLE_NAVMESH=OFF -DAX_ENABLE_MEDIA=OFF \
  -DAX_ENABLE_WEBSOCKET=OFF -DAX_ENABLE_HTTP=OFF -DAX_ENABLE_CONSOLE=OFF
cmake --build build --target MikumoBurst
./build/bin/MikumoBurst/MikumoBurst
```

ゲームで使わない Axmol の機能（3D、Spine、Lua など）は無効にして、ビルド時間とサイズを抑えています。

### ブラウザ（WebAssembly）

準備中です。

## cocos2d-x 版からの主な変更

- 画面レイアウトを作っていた CocosBuilder（`.ccbi`）は Axmol で読めないため、同じ配置をコード（`Source/ui/CcbLayout`）で再現しています。
- 広告（appC cloud）、ランキング（GAMERS）、Google Analytics、ストアレビューなどスマホ専用の機能は外しました。
- 素材は高解像度版（旧 `resources-iphonehd`）だけを使います。
- 音声は SimpleAudioEngine から `ax::AudioEngine` に置き換えました。
