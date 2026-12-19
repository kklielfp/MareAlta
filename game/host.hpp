#include <EGL/egl.h>
#include <cassert>
int main(){
 setenv("EGL_PLATFORM","surfaceless",1);
 auto d=eglGetDisplay(EGL_DEFAULT_DISPLAY);assert(eglInitialize(d,nullptr,nullptr));
 EGLint a[]={EGL_SURFACE_TYPE,EGL_PBUFFER_BIT,EGL_RENDERABLE_TYPE,64,EGL_DEPTH_SIZE,24,EGL_RED_SIZE,8,EGL_GREEN_SIZE,8,EGL_BLUE_SIZE,8,EGL_NONE};
 EGLConfig c;int n;assert(eglChooseConfig(d,a,&c,1,&n)&&n);
 EGLint p[]={EGL_WIDTH,960,EGL_HEIGHT,540,EGL_NONE},k[]={EGL_CONTEXT_CLIENT_VERSION,3,EGL_NONE};
 auto s=eglCreatePbufferSurface(d,c,p);auto ctx=eglCreateContext(d,c,0,k);assert(eglMakeCurrent(d,s,s,ctx));
 char dir[]="/tmp/mareXXXXXX";assert(mkdtemp(dir));restore(dir);stands::baseDir="";stands::load();assert(stands::available);setupGame();
 auto shot=[](const char* name){frame(960,540,.033);static B pic[960*540*4];glReadPixels(0,0,960,540,GL_RGBA,GL_UNSIGNED_BYTE,pic);FILE*f=fopen(name,"wb");fwrite(pic,1,sizeof pic,f);fclose(f);assert(glGetError()==GL_NO_ERROR);};
 shot("/tmp/menu.raw");tap(0,0,120,350);tap(0,1,120,350);tap(1,0,1160,567);tap(2,0,230,572);shot("/tmp/drive.raw");assert(buttons[26]&&buttons[7]);clearTouch();tap(0,0,870,41);shot("/tmp/pause.raw");assert(screen==4);assert(loadSave(&data1,sizeof data1));
 Save sample=data1;sample.qualified=1;sample.royal=145;sample.cash=6600;sample.visits=4095;
 assert(loadSave(&sample,584));save();data1={};restore(dir);
 assert(data1.cash==6600&&data1.qualified&&bestTimes[3]==145&&data1.visits==4095);
 sample.car=-1;assert(!loadSave(&sample,584)&&!loadSave(&sample,583));
 auto click=[](int x,int y){tap(0,0,x,y);tap(0,1,x,y);};
 click(120,380);assert(!screen);click(120,569);assert(screen==3);click(110,254);assert(full);click(1130,45);
 click(115,521);assert(screen==2);click(112,550);assert(screen==6);
 click(52,144);assert(cfgNow.art[0]);click(52,144);assert(!cfgNow.art[0]);click(1120,50);click(1120,50);
 click(100,484);assert(atlas);click(680,358);assert(screen==1&&!atlas);
 weather=2;sunMode=3;wait1=0;shot("/tmp/wet.raw");assert(buttons[26]);tap(0,0,956,604);shot("/tmp/brake.raw");assert(buttons[22]&&!buttons[26]);clearTouch();
 menu(0);click(110,408);assert(royal&&route.size()==5&&screen==1);shot("/tmp/rei.raw");
 assert(!portalBrake);click(120,350);assert(portalBrake);click(120,350);assert(!portalBrake);
 menu(0);click(100,447);assert(screen==7);shot("/tmp/cast.raw");
 click(412,561);assert(stadium&&mode==2);shot("/tmp/arena.raw");
 menu(0);click(117,329);assert(!stadium);
 for(int i=0;i<18;i++){click(88,346);assert(atlas);click(110+575*(i/9),323+33*(i%9));assert(!atlas&&destination==i);me.p={sights[i].x,sights[i].z};update(.01,buttons);}
 assert(data1.unlocked);menu(2);C=6;click(110,199);assert(C==7);
 click(1120,48);click(100,330);sunMode=3;weather=2;shot("/tmp/rig.raw");
 click(403,351);assert(!soundWall);click(403,351);click(531,351);assert(soundWall&&rgbMode==1);
 save();C=0;restore(dir);assert(C==7&&data1.unlocked);
 puts("OK");
}

