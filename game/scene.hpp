#include "detalhes.hpp"
#include "castelao.hpp"
void world(Pt p,float range,float a,bool show,bool reflected){
 if((stadium||screen==7)&&!show){
  arena::drawTrack(p,a,reflected);
 }else{
 for(int i=0;i<=blocks;i++)for(int j=0;j<=4;j++){
 float dx=i*180+90-p.x,dz=j*120+60-p.z;
 if(abs(dx)>range+90||abs(dz)>range+90)continue;
 if(dx*cos(a)+dz*sin(a)<-147&&!(j==0&&p.z<40))continue;
 glCallList(1+i*5+j);}
 turbines(p,range);signs(p,range);
 if(!reflected)people(p); }
 if(show||reflected||screen==7)return;
 if(!stadium)semaforos(p,range);
 int j=0;
 auto render=[&](Driver t,int n,bool opponent){
 float d=dist(p,t.p);if(d>min(range,218.f))return;
 place(t.p.x,0,t.p.z,t.a);if(t.pickup)car(7,{4,0,0,1},elapsed*t.s*150,false,d>42);else if(t.large)bus();else car(n%5,{n%8,4,0,0,0,0,0},elapsed*t.s*177,false,d>42);
 if(opponent&&d<95){glBegin(7);mat(7);col(gold);v(0,2.3,-.22);v(0,2.3,.22);v(0,2,0);v(0,2,0);mat(0);glEnd();}
 pop();};
 for(auto t:traffic)render(t,j++,false);
 if(mode<2){
 for(auto t:bots)render(t,j++,true);
 if(stadium)return;
 Pt q=route[min(me.goal,int(route.size()-1))];
 place(q.x,0,q.z);glBegin(7);mat(7);
 for(int i:{-1,1})for(int k:{-1,1}){
 box(i*8,0,k*8,.27,6,.27,mint);box(i*8,1,k*8,.33,2,.33,ink);}
 for(int i:{-1,1}){box(0,6,i*8,16,.33,.2,mint);box(i*8,6,0,.2,.33,16,mint);}
 mat(0);glEnd();pop();}}
void roadFx(){
 glDepthMask(0);glBegin(7);mat(11);
 for(size_t n=1;n<tracks.size();n++){
 auto&t=tracks[n];auto&l=tracks[n-1];float dt=elapsed-t.t;
 if(dt>9||dt<0||t.t-l.t>.095||dist(l.p,t.p)>2.25||dist(t.p,me.p)>105)continue;
 for(int s:{-1,1}){
 col(0x080809,.47*(1-dt/9));
 auto point=[&](Track q,float w){v(q.p.x-w*sin(q.a),.051,q.p.z+w*cos(q.a));};
 float w=s*.76;
 point(l,w-.112);point(l,w+.112);point(t,w+.112);point(t,w-.112);}}
 mat(0);glEnd();glDepthMask(1);}
void scene(){
 bool show=screen==0||screen==2||screen==3||screen==6;
 bool preview=screen==7;
 bool track=preview||(!show&&stadium);
 Pt p=preview?Pt{-271,3}:show?Pt{119,2.3}:me.p;
 float intro=show||photo||preview?0:clamp((wait1-.44f)/2.56f,0.f,1.f);
 intro=intro*intro*(3-2*intro);
 float a=preview?.12f+.15f*sin(clock1*.13f):photo?orbit:show?-.84f+.185f*sin(clock1*.33):me.a-(cam?0:follow)-intro*1.95;
 float far1=quality==0?235:quality==1?335:475;
 float arm=photo?rangePhoto:show?5.98:cam==0?6.48+.012*abs(me.s)+air*.27:cam==1?0:-1.06;
 if(intro>0)arm=6.48-intro*1.31;
 if(C==7&&!photo&&!preview&&(show||!cam))arm+=1.37;
 float cx=p.x-arm*cos(a),cz=p.z-arm*sin(a);
 if(!track&&!show&&!photo&&cam==0)while(arm>3.66&&!plaza(cx,cz)&&!((park(cx)||duneRoad(cx))&&cz>120&&cz<360)&&abs(remainder(cx,180.f))>12&&abs(remainder(cz,120.f))>12){arm-=.3;cx=p.x-arm*cos(a);cz=p.z-arm*sin(a);}
 float cy=photo?altitude:show?1.46:cam==0?2.63:cam==1?1.19:1.07;
 float pitch=(show?5.7:cam?2.9:10.3)*pi/180;
 if(preview){cy=13;pitch=.035;}
 if(intro>0){cy=2.63-1.46*intro;pitch=(10.3-5.46*intro)*pi/180;}
 if(C==7&&!photo&&!preview){cy+=show?.53:cam?.24:1.04;if(!show&&!cam)pitch+=.075;}
 if(photo)pitch=atan2(altitude-aim,rangePhoto);
 if(!show&&!photo){cy+=.026f*pulse06()*powerLevel.load()*.001f*sin(clock1*94);cy+=shake*.084*sin(clock1*59);pitch+=.006*shake*cos(clock1*35);}
 light=preview?.14f:show&&screen!=3?.94f:sunLevel(cycle,sunMode);
 Climate airState=(show&&screen!=3)||preview?Climate{}:skyNow();
 float rain=airState.rain;
 mirrorActive=airState.water>.002f&&quality>0;
 float f=photo?.039:show?.041f:cam?.058f:.051f+min(abs(me.s)*.000106f,.008f)+air*.004f;
 float off=show?-.70*f:0;
 glMatrixMode(5889);glLoadIdentity();glFrustum(-f*16/9+off,f*16/9+off,-f,f,.1,far1*2.5);
 glMatrixMode(5888);glLoadIdentity();glEnable(2929);glClearColor(.27,.36,.46,1);glClear(16640);
 if(track){arena::compileTrack();far1=quality==0?415:quality==1?585:760;}
 else streamCity(p.x,far1);
 glUseProgram(program);glBindTexture(3553,1);
 uniform4("meteo",airState.cloud,airState.water,airState.flash,track?min(arena::celebration,1.f):0.f);
 uniform4("view",cos(a),sin(a),sin(pitch),cos(pitch));
 uniform4("eye",cx,cy,cz,far1);uniform4("env",light,rain,clock1,quality);
 uniform4("head",p.x,p.z,cos(me.a),sin(me.a));
 Pt source=p;float strength=0;
 if(!show&&!preview&&light<.79){
  auto lamp=[&](const Driver &d){
   source={d.p.x-1.8f*cos(d.a),d.p.z-1.8f*sin(d.a)};
   strength=(1-light)*(.57+.86*pulse06());
  };
  if(C==7&&cfgNow.wing&&soundWall)lamp(me);
  else if(!track)for(auto&t:traffic)if(t.pickup&&dist(p,t.p)<150)lamp(t);
 }
 int led=led06(0);
 uniform4("rig",source.x,source.z,0,strength);
 uniform4("rigColor",(led>>16)/255.f,((led>>8)&255)/255.f,(led&255)/255.f,1);
 uniform4("frame",widthPx,heightPx,0,0);
 auto sky=[](){
 glPushMatrix();glLoadIdentity();glDepthMask(0);glBegin(7);mat(1);col(white);v(-220,-160,-80);v(220,-160,-80);v(220,160,-80);v(-220,160,-80);glEnd();glDepthMask(1);pop();};
 glRotatef(pitch*180/pi,1,0,0);glRotatef(90+a*180/pi,0,1,0);
 glTranslatef(-cx,-cy,-cz);
 if(mirrorActive){
 sky();glPushMatrix();glScalef(1,-1,1);world(p,far1,a,show,true);pop();
 glActiveTexture(33985);mobileGL::flush();
 if(oldW!=widthPx||oldH!=heightPx){
 glTexImage2D(3553,0,GL_RGBA,widthPx,heightPx,0,GL_RGBA,5121,nullptr);oldW=widthPx;oldH=heightPx;}
 mobileGL::flush();glCopyTexSubImage2D(3553,0,0,0,0,0,widthPx,heightPx);glActiveTexture(33984);
 uniform4("frame",widthPx,heightPx,1,0);glClear(256);}
 sky();
 if(!track){glBegin(7);mat(2);slab(X/2,240,X+23,503,.002,white);
 mat(6);slab(p.x,-565,3200,1044,-.044,white);mat(8);
 slab(p.x,445,3200,967,-.094,0xa39980);glEnd();}
 world(p,far1,a,show,false);
 if(!track&&p.z<100&&light>.22){glDepthMask(0);for(int i=0;i<blocks;i++)if(i!=39&&abs(p.x-i*180-90)<far1+94){place(i*180,0,0);glCallList(300);pop();}glDepthMask(1);}
 if(preview){glUseProgram(0);glBindTexture(3553,0);ortho();return;}
 if(!show)roadFx();
 if(show||photo||cam==0||intro>0){place(p.x,0,p.z,show?(screen==6?clock1*.44:0):me.a);car(C,cfgNow,spin,!show);
 if(!show&&boost){glBegin(7);mat(7);for(int i:{-1,1}){
 float l=shapes[C].L;box(-l-.29,.188,i*.61,.55+.21*sin(clock1*57),.055,.077,0x54ccff);}
 glEnd();}pop();}
 if(!show)particles(a,p);
 glUseProgram(0);glBindTexture(3553,0);ortho();
 if(!show){
 if(rain>.001f)for(int i=0;i<rain*245;i++){
   float y=fmod(i*83+clock1*(735+i%9*47),720.f);
   rect(fmod(i*331+1280.f-y*.21f,1280.f),y,1,9+rain*12,white,(.2+.18*rain)*min(1.f,rain*245-i),3);
 }
 if(cam&&!photo&&!intro)interior();}
}
