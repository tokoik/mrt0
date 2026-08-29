//
// glsl.h
//
#ifndef GLSL_H
#define GLSL_H

#include <GL/glew.h>

/*
** シェーダーソースファイルの読み込み
*/
extern int readShaderSource(GLuint shader, const char *name);
extern void printShaderInfoLog(GLuint shader);
extern void printProgramInfoLog(GLuint program);

#endif
