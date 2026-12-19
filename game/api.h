#pragma once
#include <GLES3/gl3.h>
#include <cmath>
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <vector>
#include <string>
#include <atomic>
#include <cassert>
#include <cstdint>
#include <cstring>
#include <array>
#include <chrono>
#include <stdexcept>
#include <cstddef>
using namespace std;
using U=unsigned;
using B=unsigned char;
using P=void*;
namespace mobileGL{
struct Matrix{
 float m[16]={1,0,0,0,0,1,0,0,0,0,1,0,0,0,0,1};
 Matrix operator*(const Matrix& other)const{
 Matrix r;for(int i=0;i<16;i++){
 int row=i%4,b=i-row;r.m[i]=0;
 for(int j=0;j<4;j++)r.m[i]+=m[row+4*j]*other.m[b+j];}return r;}
};
Matrix projection,model,prior;
Matrix* current=&model;
vector<Matrix> stack;
struct Vertex{float x,y,z,u,v,nx,ny,nz;unsigned char c[4];};
struct Mesh{U id=0,count=0;};
Mesh lists[700];
vector<Vertex> vertices;
U active=0,building=0,uiProgram=0,stream=0,tex[3],primitive=7;
bool textured=false;
int count=0;
Vertex attr={0,0,0,0,0,0,0,1,{255,255,255,255}},first,previous;
void bind(U id){
 glBindBuffer(GL_ARRAY_BUFFER,id);
 for(int i=0;i<4;i++)glEnableVertexAttribArray(i);
 glVertexAttribPointer(0,3,GL_FLOAT,0,sizeof(Vertex),0);
 glVertexAttribPointer(1,2,GL_FLOAT,0,sizeof(Vertex),(P)12);
 glVertexAttribPointer(2,3,GL_FLOAT,0,sizeof(Vertex),(P)20);
 glVertexAttribPointer(3,4,GL_UNSIGNED_BYTE,1,sizeof(Vertex),(P)32);}
void uniforms(const Matrix& m){
 U p=active?active:uiProgram;
 glUniformMatrix4fv(glGetUniformLocation(p,"mv"),1,0,m.m);
 glUniformMatrix4fv(glGetUniformLocation(p,"proj"),1,0,projection.m);}
void flush(){
 if(building||vertices.empty())return;
 bind(stream);
 glBufferData(GL_ARRAY_BUFFER,vertices.size()*sizeof(Vertex),vertices.data(),GL_STREAM_DRAW);
 uniforms(Matrix{});glDrawArrays(GL_TRIANGLES,0,vertices.size());vertices.clear();}
void beginList(U id,U){
 flush();building=id;prior=model;model=Matrix{};}
void endList(){
 auto& mesh=lists[building];if(!mesh.id)glGenBuffers(1,&mesh.id);glBindBuffer(GL_ARRAY_BUFFER,mesh.id);
 glBufferData(GL_ARRAY_BUFFER,vertices.size()*sizeof(Vertex),vertices.data(),GL_STATIC_DRAW);
 mesh.count=vertices.size();vertices.clear();building=0;model=prior;}
void callList(U id){flush();auto& mesh=lists[id];if(!mesh.count)return;bind(mesh.id);uniforms(model);glDrawArrays(GL_TRIANGLES,0,mesh.count);}
void deleteList(U id,int n){for(int k=0;k<n;k++){auto&m=lists[id+k];glDeleteBuffers(1,&m.id);m={};}}
void begin(U mode){primitive=mode;count=0;}
void vertex(float x,float y,float z){
 auto m=model.m;Vertex v=attr;
 v.x=m[0]*x+m[4]*y+m[8]*z+m[12];v.y=m[1]*x+m[5]*y+m[9]*z+m[13];v.z=m[2]*x+m[6]*y+m[10]*z+m[14];
 if(!active&&!building&&!textured)v.u=-1;
 if(primitive==6){
 if(!count)first=v;
 if(count>=2){vertices.push_back(first);vertices.push_back(previous);vertices.push_back(v);}
 previous=v;
 }else{
 if(primitive==7&&count%4==0)first=v;
 if(primitive==7&&count%4==3){vertices.push_back(first);vertices.push_back(previous);}
 vertices.push_back(v);previous=v;}
 ++count;}
void end(){if(!building&&vertices.size()>65535)flush();}
void color(float r,float g,float b,float a){int i=0;for(float k:{r,g,b,a})attr.c[i++]=clamp(k,0.f,1.f)*255+.5f;}
void uv(float u,float v){attr.u=u;attr.v=v;}
void normal(float x,float y,float z){attr.nx=x;attr.ny=y;attr.nz=z;}
void enable(U flag){if(flag==3553)textured=true;else if(flag!=2912){flush();glEnable(flag);}}
void disable(U flag){if(flag==3553)textured=false;else if(flag!=2912){flush();glDisable(flag);}}
void mode(U v){current=v==5889?&projection:&model;}
void identity(){*current=Matrix{};}
void push(){stack.push_back(*current);}
void pop(){*current=stack.back();stack.pop_back();}
void multiply(Matrix t){*current=*current*t;}
void translate(float x,float y,float z){Matrix t;t.m[12]=x;t.m[13]=y;t.m[14]=z;multiply(t);}
void scale(float x,float y,float z){Matrix t;t.m[0]=x;t.m[5]=y;t.m[10]=z;multiply(t);}
void rotate(float degrees,float x,float y,float z){
 Matrix t;int i=x?1:y?2:0,j=(i+1)%3;
 float a=degrees*.01745329252f;t.m[5*i]=t.m[5*j]=cos(a);t.m[4*i+j]=sin(a);t.m[4*j+i]=-sin(a);multiply(t);}
void frustum(float l,float r,float b,float t,float n,float f){
 Matrix a;a.m[0]=2*n/(r-l);a.m[5]=2*n/(t-b);a.m[8]=(r+l)/(r-l);a.m[9]=(t+b)/(t-b);
 a.m[10]=-(f+n)/(f-n);a.m[11]=-1;a.m[14]=-2*f*n/(f-n);a.m[15]=0;multiply(a);}
void ortho2(float l,float r,float b,float t,float n,float f){
 Matrix a;a.m[0]=2/(r-l);a.m[5]=2/(t-b);a.m[10]=-2/(f-n);a.m[12]=-(r+l)/(r-l);a.m[13]=-(t+b)/(t-b);a.m[14]=-(f+n)/(f-n);multiply(a);}
void use(U prog){flush();active=prog;glUseProgram(active?active:uiProgram);}
void texture(U target,U name){flush();glBindTexture(target,tex[name]);}
void mask(B on){flush();glDepthMask(on);}
void set4(int l,float a,float b,float c,float d){flush();glUniform4f(l,a,b,c,d);}
void setup(){
 active=building=0;stack.clear();vertices.clear();textured=false;for(auto&m:lists)m={};
 glGenTextures(3,tex);glBindTexture(GL_TEXTURE_2D,tex[0]);glGenBuffers(1,&stream);
 uiProgram=glCreateProgram();
 const char* vs=R"(#version 300 es
 layout(location=0) in vec3 pos;
 layout(location=1) in vec2 uv;
 layout(location=3) in vec4 color;
 uniform mat4 proj;
 out vec4 tint;out vec2 tc;
 void main(){gl_Position=proj*vec4(pos,1.);tc=uv;tint=color;})";
 const char* fs=R"(#version 300 es
 precision highp float;
 uniform sampler2D atlas;
 in vec4 tint;in vec2 tc;
 out vec4 result;
 void main(){result=tint;if(tc.x>=0.)result.a*=texture(atlas,tc).r;})";
 for(auto type:{GL_VERTEX_SHADER,GL_FRAGMENT_SHADER}){
 U s=glCreateShader(type);glShaderSource(s,1,type==GL_VERTEX_SHADER?&vs:&fs,nullptr);glCompileShader(s);glAttachShader(uiProgram,s);glDeleteShader(s);}
 glLinkProgram(uiProgram);int ok=0;glGetProgramiv(uiProgram,GL_LINK_STATUS,&ok);if(!ok)throw runtime_error("Erro no painel GLES");
 use(0);}
}
#define glBegin mobileGL::begin
#define glEnd mobileGL::end
#define glVertex3f mobileGL::vertex
#define glColor4f mobileGL::color
#define glTexCoord2f mobileGL::uv
#define glNormal3f mobileGL::normal
#define glNewList mobileGL::beginList
#define glEndList mobileGL::endList
#define glCallList mobileGL::callList
#define glDeleteLists mobileGL::deleteList
#define glEnable mobileGL::enable
#define glDisable mobileGL::disable
#define glLoadIdentity mobileGL::identity
#define glMatrixMode mobileGL::mode
#define glPushMatrix mobileGL::push
#define glPopMatrix mobileGL::pop
#define glTranslatef mobileGL::translate
#define glRotatef mobileGL::rotate
#define glScalef mobileGL::scale
#define glOrtho mobileGL::ortho2
#define glFrustum mobileGL::frustum
#define glUseProgram mobileGL::use
#define glBindTexture mobileGL::texture
#define glDepthMask mobileGL::mask
#define glUniform4f mobileGL::set4

