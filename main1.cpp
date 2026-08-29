//
// main1.cpp
//
#if defined(_WIN32)
#  pragma comment(linker, "/subsystem:\"windows\" /entry:\"mainCRTStartup\"")
#  ifndef _CRT_SECURE_NO_WARNINGS
#    define _CRT_SECURE_NO_WARNINGS
#  endif
#  ifndef _USE_MATH_DEFINES
#    define _USE_MATH_DEFINES
#  endif
#endif

#include <cstdio>
#include <cstdlib>

#include <GL/glew.h>
#if defined(__APPLE__)
#  define GL_SILENCE_DEPRECATION
#  include <GLUT/glut.h>
#else
#  include <GL/freeglut.h>
#endif

static int width, height;   // スクリーンの幅と高さ

#define FBOWIDTH  512       // フレームバッファオブジェクトの幅
#define FBOHEIGHT 512       // フレームバッファオブジェクトの高さ

static GLuint fb;           // フレームバッファオブジェクト
static GLuint cb;           // カラーバッファ用のテクスチャ
static GLuint rb;           // デプスバッファ用のレンダーバッファ

static GLuint sb;           // 鏡面反射光
static GLuint ab;           // 環境光の反射光

/*
** シェーダオブジェクト
*/
#include "glsl.h"
static GLuint pass1, pass2;
static GLint diffuse, specular, ambient;

/*
** シェーダプログラムの読み込み
*/
static GLuint loadShader(const char *vert, const char *frag)
{
  // シェーダオブジェクトの作成
  GLuint vertShader = glCreateShader(GL_VERTEX_SHADER);
  GLuint fragShader = glCreateShader(GL_FRAGMENT_SHADER);
  
  // シェーダのソースプログラムの読み込み
  if (readShaderSource(vertShader, vert)) exit(1);
  if (readShaderSource(fragShader, frag)) exit(1);
  
  // シェーダプログラムのコンパイル／リンク結果を得る変数
  GLint compiled, linked;

  // バーテックスシェーダのソースプログラムのコンパイル
  glCompileShader(vertShader);
  glGetShaderiv(vertShader, GL_COMPILE_STATUS, &compiled);
  printShaderInfoLog(vertShader);
  if (compiled == GL_FALSE) {
    fprintf(stderr, "Compile error in vertex shader.\n");
    exit(1);
  }
  
  // フラグメントシェーダのソースプログラムのコンパイル
  glCompileShader(fragShader);
  glGetShaderiv(fragShader, GL_COMPILE_STATUS, &compiled);
  printShaderInfoLog(fragShader);
  if (compiled == GL_FALSE) {
    fprintf(stderr, "Compile error in fragment shader.\n");
    exit(1);
  }
  
  // プログラムオブジェクトの作成
  GLuint gl2Program = glCreateProgram();
  
  // シェーダオブジェクトのシェーダプログラムへの登録
  glAttachShader(gl2Program, vertShader);
  glAttachShader(gl2Program, fragShader);
  
  // シェーダオブジェクトの削除
  glDeleteShader(vertShader);
  glDeleteShader(fragShader);
  
  // シェーダプログラムのリンク
  glLinkProgram(gl2Program);
  glGetProgramiv(gl2Program, GL_LINK_STATUS, &linked);
  printProgramInfoLog(gl2Program);
  if (linked == GL_FALSE) {
    fprintf(stderr, "Link error.\n");
    exit(1);
  }

  return gl2Program;
}

/*
** 初期化
*/
static void init(void)
{
#if defined(WIN32)
  // GLEW の初期化
  GLenum err = glewInit();
  if (err != GLEW_OK) {
    fprintf(stderr, "Error: %s\n", glewGetErrorString(err));
    exit(1);
  }
#endif

  // シェーダプログラムの作成
  pass1 = loadShader("pass1.vert", "pass1.frag");
  pass2 = loadShader("pass2.vert", "pass2.frag");

  // pass2 シェーダの uniform 変数の場所を得る
  diffuse = glGetUniformLocation(pass2, "diffuse");
  specular = glGetUniformLocation(pass2, "specular");
  ambient = glGetUniformLocation(pass2, "ambient");

  // カラーバッファ用のテクスチャを用意する
  glGenTextures(1, &cb);
  glBindTexture(GL_TEXTURE_2D, cb);
  glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, FBOWIDTH, FBOHEIGHT, 0, GL_RGBA, GL_UNSIGNED_BYTE, 0);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
  glBindTexture(GL_TEXTURE_2D, 0);

  // 鏡面反射光を格納するテクスチャを用意する
  glGenTextures(1, &sb);
  glBindTexture(GL_TEXTURE_2D, sb);
  glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, FBOWIDTH, FBOHEIGHT, 0, GL_RGBA, GL_UNSIGNED_BYTE, 0);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
  glBindTexture(GL_TEXTURE_2D, 0);

  // 環境光の反射光を格納するテクスチャを用意する
  glGenTextures(1, &ab);
  glBindTexture(GL_TEXTURE_2D, ab);
  glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, FBOWIDTH, FBOHEIGHT, 0, GL_RGBA, GL_UNSIGNED_BYTE, 0);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
  glBindTexture(GL_TEXTURE_2D, 0);

  // デプスバッファ用のレンダーバッファを用意する
  glGenRenderbuffersEXT(1, &rb);
  glBindRenderbufferEXT(GL_RENDERBUFFER_EXT, rb);
  glRenderbufferStorageEXT(GL_RENDERBUFFER_EXT, GL_DEPTH_COMPONENT, FBOWIDTH, FBOHEIGHT);
  glBindRenderbufferEXT(GL_RENDERBUFFER_EXT, 0);

  // フレームバッファオブジェクトを作成する
  glGenFramebuffersEXT(1, &fb);
  glBindFramebufferEXT(GL_FRAMEBUFFER_EXT, fb);
  
  // フレームバッファオブジェクトにカラーバッファとしてテクスチャを結合する
  glFramebufferTexture2DEXT(GL_FRAMEBUFFER_EXT, GL_COLOR_ATTACHMENT0_EXT, GL_TEXTURE_2D, cb, 0);
  
  // フレームバッファオブジェクトに拡散反射光の格納先のテクスチャを結合する
  glFramebufferTexture2DEXT(GL_FRAMEBUFFER_EXT, GL_COLOR_ATTACHMENT1_EXT, GL_TEXTURE_2D, sb, 0);
  
  // フレームバッファオブジェクトに環境光の反射光の格納先のテクスチャを結合する
  glFramebufferTexture2DEXT(GL_FRAMEBUFFER_EXT, GL_COLOR_ATTACHMENT2_EXT, GL_TEXTURE_2D, ab, 0);
  
  // フレームバッファオブジェクトにデプスバッファとしてレンダーバッファを結合する
  glFramebufferRenderbufferEXT(GL_FRAMEBUFFER_EXT, GL_DEPTH_ATTACHMENT_EXT, GL_RENDERBUFFER_EXT, rb);
  
  // フレームバッファオブジェクトの結合を解除する
  glBindFramebufferEXT(GL_FRAMEBUFFER_EXT, 0);

  // 背景色
  glClearColor(0.0f, 0.0f, 0.0f, 1.0f);

  // 光源
  glEnable(GL_LIGHT0);
}

/*
** レンダーターゲットのリスト
*/
static const GLenum bufs[] = {
  GL_COLOR_ATTACHMENT0_EXT, //   カラーバッファ（拡散反射光）
  GL_COLOR_ATTACHMENT1_EXT, //   鏡面反射光
  GL_COLOR_ATTACHMENT2_EXT, //   環境光の反射光
};

/*
** 画面表示
*/
static void display(void)
{
  // 透視変換行列の設定
  glMatrixMode(GL_PROJECTION);
  glLoadIdentity();
  gluPerspective(30.0, (GLdouble)width / (GLdouble)height, 1.0, 10.0);

  // モデルビュー変換行列の設定
  glMatrixMode(GL_MODELVIEW);
  glLoadIdentity();
  gluLookAt(3.0, 4.0, 5.0, 0.0, 0.0, 0.0, 0.0, 1.0, 0.0);
  
  // ビューポートの設定
  glViewport(0, 0, FBOWIDTH, FBOHEIGHT);

  // 隠面消去を有効にする
  glEnable(GL_DEPTH_TEST);

  // フレームバッファオブジェクトを結合する
  glBindFramebufferEXT(GL_FRAMEBUFFER_EXT, fb);

  // レンダーターゲットを指定する
  glDrawBuffers(sizeof bufs / sizeof bufs[0], bufs);
  
  // pass1 シェーダを有効にする
  glUseProgram(pass1);
  
  // カラーバッファとデプスバッファをクリア
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
  
  // シーンの描画
  glutSolidTeapot(1.0);
  glFlush();

  // レンダーターゲットを元に戻す
  glDrawBuffer(GL_FRONT);
  
  // フレームバッファオブジェクトの結合を解除する
  glBindFramebufferEXT(GL_FRAMEBUFFER_EXT, 0);

  // ビューポートはウィンドウのサイズに合わせる
  glViewport(0, 0, width, height);

  // 隠面消去処理は行わない
  glDisable(GL_DEPTH_TEST);

  // テクスチャマッピングを有効にする
  glActiveTexture(GL_TEXTURE0);
  glBindTexture(GL_TEXTURE_2D, cb);
  glActiveTexture(GL_TEXTURE1);
  glBindTexture(GL_TEXTURE_2D, sb);
  glActiveTexture(GL_TEXTURE2);
  glBindTexture(GL_TEXTURE_2D, ab);

  // pass2 シェーダを有効にする
  glUseProgram(pass2);
  
  // uniform 変数に値 (テクスチャユニット番号) を設定する
  glUniform1i(diffuse, 0);
  glUniform1i(specular, 1);
  glUniform1i(ambient, 2);

  // 正方形を描く
  glBegin(GL_TRIANGLE_FAN);
  glVertex2d(-1.0, -1.0);
  glVertex2d( 1.0, -1.0);
  glVertex2d( 1.0,  1.0);
  glVertex2d(-1.0,  1.0);
  glEnd();

  // シェーダを無効にする
  glUseProgram(0);
  
  glFlush();
}

/*
** ウィンドウサイズの変更
*/
static void resize(int w, int h)
{
  // ウィンドウのサイズを保存する
  width = w;
  height = h;
}

/*
** キーボード操作
*/
static void keyboard(unsigned char key, int x, int y)
{
  switch (key) {
  case 'q':
  case 'Q':
  case '\033':
    // ESC か q か Q をタイプしたら終了
    exit(0);
  default:
    break;
  }
}

/*
** メインプログラム
*/
int main(int argc, char *argv[])
{
  glutInit(&argc, argv);
  glutInitDisplayMode(GLUT_RGBA | GLUT_DEPTH);
  glutCreateWindow("FBO Sample");
  glutDisplayFunc(display);
  glutReshapeFunc(resize);
  glutKeyboardFunc(keyboard);
  init();
  glutMainLoop();
  return 0;
}
