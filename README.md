# mrt0

## 1. 概要

マルチプルレンダーターゲット (Multiple Render Targets, MRT) を用いた遅延レンダリング (Deferred Rendering) のサンプルプログラムです。

1 パス目でシーンのレンダリング結果（拡散反射光、鏡面反射光、環境光の反射光）を FBO を介して 3 つのテクスチャへ同時に出力し、2 パス目でマルチテクスチャを用いてこれらを合成して画面に表示します。

本プロジェクトには、記事の前半で解説している単一レンダーターゲット版（`mrt0_single`）と、MRT による複数レンダーターゲット完成版（`mrt0`）の 2 つのターゲットが含まれています。

本プログラムは、以下のブログ記事の解説のために提供されています。

- [MRT による複数ターゲットへのレンダリング](https://tokoik.github.io/blog/2010/12/08/glsl.html)


## 動作環境

- CMake 3.22 以上
- C++17 に対応した C++ コンパイラ (MSVC, GCC, Clang など)
- OpenGL 2.1 以上 (GL_EXT_framebuffer_object および MRT をサポートする GPU)
- 依存ライブラリ: GLEW, FreeGLUT (CMake の FetchContent により自動取得されます)

## ビルド手順

### Windows (Visual Studio)

```powershell
cmake -B build
cmake --build build --config Release
```

### Linux / macOS

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

## 起動方法

### Windows

```powershell
# MRT 完成版
.\build\Release\mrt0.exe

# 単一レンダーターゲット版
.\build\Release\mrt0_single.exe
```

### Linux / macOS

```bash
# MRT 完成版
./build/mrt0

# 単一レンダーターゲット版
./build/mrt0_single
```

## 操作方法

- **q / Q / Esc**: プログラムの終了

## プログラムの解説

1. **第 1 パス (オフスクリーンレンダリング)**:
   - `glDrawBuffers()` で複数のカラーアタッチメント（`GL_COLOR_ATTACHMENT0_EXT` 〜 `2`）を指定し、フラグメントシェーダの `gl_FragData[0]` (拡散反射光), `gl_FragData[1]` (鏡面反射光), `gl_FragData[2]` (環境光) に出力します。
2. **第 2 パス (合成レンダリング)**:
   - 画面全体を覆う矩形ポリゴンを描画し、第 1 パスで書き込んだ 3 つのテクスチャをマルチテクスチャ（テクスチャユニット 0, 1, 2）としてサンプリングし、フラグメントシェーダで加算合成して出力します。
