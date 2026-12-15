// Small subset of the SDL2, OpenGL and EGL C ABIs used by this game.
#include <cmath>
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <vector>
#include <string>
#include <atomic>
#include <cassert>
#include <cstdint>
using namespace std;
using U=unsigned;
using B=unsigned char;
using P=void*;
struct Audio {int freq;unsigned short format;B channels,silence;unsigned short samples,padding;U size;void(*cb)(P,B*,int);P user;};
extern "C" {
int SDL_Init(U);void SDL_Quit();const char* SDL_GetError();P SDL_CreateWindow(const char*,int,int,int,int,U);
P SDL_GL_CreateContext(P);void SDL_GL_SwapWindow(P);int SDL_GL_SetSwapInterval(int);int SDL_PollEvent(P);
const B* SDL_GetKeyboardState(int*);U SDL_GetTicks();void SDL_Delay(U);void SDL_SetWindowSize(P,int,int);
void SDL_GL_GetDrawableSize(P,int*,int*);int SDL_SetWindowFullscreen(P,U);
U SDL_OpenAudioDevice(const char*,int,Audio*,Audio*,int);void SDL_PauseAudioDevice(U,int);
void glBegin(U);void glEnd();void glColor4f(float,float,float,float);void glVertex3f(float,float,float);
void glTexCoord2f(float,float);void glEnable(U);void glDisable(U);void glBlendFunc(U,U);void glClear(U);
void glLoadIdentity();void glMatrixMode(U);void glOrtho(double,double,double,double,double,double);
void glFrustum(double,double,double,double,double,double);void glRotatef(float,float,float,float);
void glTranslatef(float,float,float);void glScalef(float,float,float);void glPushMatrix();void glPopMatrix();
void glViewport(int,int,int,int);void glClearColor(float,float,float,float);void glNewList(U,U);void glEndList();void glCallList(U);
void glTexParameteri(U,U,int);void glTexImage2D(U,int,int,int,int,int,U,U,const void*);void glFogf(U,float);void glFogfv(U,const float*);
void glReadPixels(int,int,int,int,U,U,P);
P eglGetDisplay(P);U eglInitialize(P,int*,int*);U eglBindAPI(U);U eglChooseConfig(P,int*,P*,int,int*);
P eglCreatePbufferSurface(P,P,int*);P eglCreateContext(P,P,P,int*);U eglMakeCurrent(P,P,P,P);
}
extern "C" {
U glCreateProgram();U glCreateShader(U);void glShaderSource(U,int,const char**,const int*);void glCompileShader(U);
void glGetShaderiv(U,U,int*);void glGetShaderInfoLog(U,int,int*,char*);void glAttachShader(U,U);void glLinkProgram(U);
void glGetProgramiv(U,U,int*);void glGetProgramInfoLog(U,int,int*,char*);void glUseProgram(U);
int glGetUniformLocation(U,const char*);void glUniform4f(int,float,float,float,float);void glBindTexture(U,U);
void glGenerateMipmap(U);void glDepthMask(B);void glLineWidth(float);void glMultMatrixf(const float*);void glDepthFunc(U);
void glCopyTexImage2D(U,int,U,int,int,int,int,int);
void glActiveTexture(U);void glUniform1i(int,int);void glTexEnvi(U,U,int);U glGetError();
}
extern "C" void glCopyTexSubImage2D(U,int,int,int,int,int,int,int);
