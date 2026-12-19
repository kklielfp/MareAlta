#include "lugares.hpp"
#include "bairro.hpp"
// Bent trunks, split fronds and their shadows are built once per block.
void palm(float x,float z){
 float h=5.5+(rand()%45)*.1,lean=(rand()%30-15)*.093;
 mat(10);
 for(int i=0;i<6;i++){
 float a=i*pi/3,b=a+pi/3;col(i%2?0x816349:0x604737);
 v(x+.21*cos(a),0,z+.21*sin(a));v(x+.21*cos(b),0,z+.21*sin(b));
 v(x+lean+.117*cos(b),h,z+.117*sin(b));v(x+lean+.117*cos(a),h,z+.117*sin(a));}
 x+=lean;
 for(int i=0;i<13;i++){
 float a=i*2.4,l=2.4+(rand()%22)*.093,d=(i%5)*.7-1.94;
 auto point=[&](float t,float b,float down){v(x+l*t*cos(a)+b*sin(a),h+4.8*t*(1-t)+d*t-down,z+l*t*sin(a)-b*cos(a));};
 col(i%2?0x41773f:0x739343);
 for(int j=0;j<5;j++){
 float t=j*.2;point(t,0,0);point(t+.2,0,0);point(t+.2,.09,.035);point(t,.09,.035);
 for(int s:{-1,1}){
 float w=(1-t)*.52+.09;
 point(t,0,0);point(t+.17,0,0);point(t+.28,w*s,.32);point(t+.14,w*s,.31);}}
 }
 mat(0);}
void shadePalm(float x,float z){
 mat(18);col(0x101729,.29);
 v(x-.2,.046,z);v(x+.2,.046,z);v(x-9,.046,z+6.7);v(x-9.45,.046,z+6.7);
 for(int i=0;i<12;i++){
 float a=i*2.4,l=3+sin(i*1.2);
 auto q=[&](float t,float b){v(x-9+t*l*cos(a)+b*sin(a),.046,z+6.7+t*l*sin(a)-b*cos(a));};
 q(0,0);q(.53,-.41);q(1,0);q(.54,.4);}
 mat(0);}
#include "sabiaguaba.hpp"
bool loaded[blocks+1][5]={};
void block(int i,int j){
 if(loaded[i][j])return;
 loaded[i][j]=true;
 srand(81+i*71+j*443);
 glNewList(1+i*5+j,4864);place(i*180,0,j*120);glBegin(7);
 if(i==2&&!j){
  box(90,0,-31,32,1.14,12,ink);
  for(int s:{-1,1}){
   box(90+s*14,0,-27,.72,10,.72,ink);
   box(90+s*11,1,-27,3,6,2,0x222631);}
  box(90,10,-31,31,.48,11,ink);
  mat(7);for(int k=-9;k<=9;k++)box(90+k,1.16,-34,.74,3.4+2.1*cos(k*1.4),.16,k<0?mint:pink);
  box(90,9.91,-25.44,30,.19,.3,white);mat(0);
 }
 if(i==0||i==blocks){
 int x=i==0?-11:11;
 box(x,.57,0,.21,.4,22,0x8f999e);
 for(int z=-10;z<=10;z+=2){
 box(x,.05,z,.15,.59,.18,0x68717a);
 mat(7);box(x,.58,z,.26,.32,.74,0xdd4c19);mat(0);}}
 if(j==4){
 box(0,.56,11,22,.34,.24,0x929ba3);
 for(int x=-10;x<=10;x+=2)box(x,.05,11,.18,.84,.18,0x585961);}
 if(i<34){special(i,j);boulevard(i,j);}else if(i<blocks&&j<4)shore(i,j);
 if(i==10&&j==1){
  // Cargo yard along the avenue.
  mat(8);box(90,0,60,158,.19,98,0x80878a);mat(0);
  for(int x=20;x<=155;x+=14)for(int l=0;l<2+(x/14)%3;l++){
   int colors[]={0xc85539,0x326a83,0x168986,0xe5b254};
   box(x,.2+2.62*l,29,13,2.6,3,colors[(x/14+l)%4]);
   for(int n=-6;n<=6;n++)box(x+n,.24+2.62*l,27.46,.085,2.53,.1,0x405467);
  }
  for(int x:{41,117}){
   for(int s:{-1,1}){
    box(x+s*15,0,22,1.6,26,1.6,0xf08432);
    box(x+s*15,0,48,1.6,26,1.6,0xf08432);
    box(x+s*15,25,34,2,2,37,0xe36624);}
   box(x,26,21,46,1.7,2,0xff9437);box(x,24,21,4,2,4,0x345673);
   for(int k:{-1,1})box(x+k,14,20,.08,10,.08,ink);
   box(x,11,20,11,3,3,0x2c798f);
   mat(7);box(x,28,21,.44,.5,.44,0xff3322);mat(0);}
 }else if(i>=12&&i<22&&(j==1||j==2)){
 for(int x=12;x<168;x+=4){
 float a=240-j*120+bend(i*180+x),b=240-j*120+bend(i*180+x+4);
 mat(10);col((x/4)%2?0x598f49:0x548848);
 float edge=j==1?11:109,dir=j==1?-11:11;
 v(x,.135,edge);v(x+4,.135,edge);v(x+4,.135,b+dir);v(x,.135,a+dir);
 mat(0);}
 for(int k=0;k<63;k++)grove(17+rand()%146,(j==1?17:35)+rand()%69,k);
 if(i==17&&j==1){box(22,.46,96,9,1.2,.42,0x556032);box(22,0,96,.25,1,.25,0x54402e);}
 }else if(i==31&&j==1){
 for(int x=12;x<172;x+=16)for(int z:{14,106})slab(x,z,1.1,1.1,.022,white);
 }else if(i<38&&j<4){
 mat(8);box(90,0,60,158,.19,98,0xdbc8b0);mat(0);
 for(int x=32;x<180;x+=39)for(int z:{36,84}){
 if(i==2&&j==1&&z==36)continue;
 if((i==7||i==25)&&j==1&&z==36&&(x==71||x==110))continue;
 int h=11+rand()%(j?44:76);
 int colors[]={0xd3e7ec,0xffecd5,0xa3adaf,0xe2c2a2,0xf8f6ef};
 int c=colors[rand()%5],style=rand()%4,w=23+rand()%9;
 if(i==5&&!j&&x<80)h=8;
 if(i>=12)h=4+rand()%(i>=22?10:24);
 if(i>21&&x%3==0){grove(x,z,x);continue;}
 // Project the west and south faces onto the street, fading at dusk.
 mat(18);col(0x101b35,.41);
 auto cast=[&](float u,float v1,float u2,float v2){
  float dx=-1.32f*h,dz=.61f*h;
  v(u,.018,v1);v(u2,.018,v2);v(u2+dx,.018,v2+dz);v(u+dx,.018,v1+dz);};
 cast(x-w*.5,z-16,x-w*.5,z+16);cast(x-w*.5,z+16,x+w*.5,z+16);
 mat(3,style%2);box(x,3.7,z,w,h,32,c);mat(0);
 box(x,h+3.65,z,w+1,.57,33,c);
 box(x,h+4,z,14,3,16,0x959fa9);
 for(int s:{-1,1}){
 box(x+s*(w*.5-.8),3.3,z,1.6,h+.6,32.4,c);
 if(style==2)box(x+s*5,3.4,z,1.2,h+1,33,0xe0d7c2);}
 if(style%2)for(float k=3.72;k<h+3;k+=3.32){
 box(x,k,z,w+.48,.27,34,c);box(x,k+1.18,z,w+.48,.075,34,0x72868c);}
 box(x,0,z,w,3.69,32,0x283b4b);
 for(int b=-10;b<=10;b+=5)box(x+b,0,z,.47,3.6,33,c);
 box(x,3.1,z,w+1,.44,35,style?0x43546a:0xcd6338);
 mat(7);box(x,2.97,z,w,.066,34.7,0xffbf73);mat(0);
 }
 for(int x=17;x<170;x+=32)palm(x,15);
 for(int x=20;x<168;x+=8){
 mat(10);box(x,.24,13.5,6,.58,1.34,0x45723e);mat(0);}
 }
 if(!j&&i<blocks&&i!=39){
 mat(9);slab(90,-29,180,28,-.018,0xffd491);
 mat(8);box(90,0,-17,180,.146,12,0xe9deca);
 slab(90,-13.1,180,2.65,.16,0xb95345);
 for(int x=0;x<180;x+=4){slab(x+1,-13.1,2,.1,.17,white);slab(x,-18,.065,9,.155,0x8c8071);}
 mat(0);
 for(int x=0;x<180;x+=18){
 if(!(i==7&&abs(x-117)<18)&&!(i==6&&abs(x-72)<12)&&!(i==33&&abs(x-117)<18))palm(x,-16);
 if(i==3||i==6||i==7||i==9||i==11||i==33||(i>=22&&i%2==1))continue;
 box(x,0,-27,.11,2.1,.11,0x714523);
 for(int n=0;n<10;n++){
 float a=n*pi/5,b=a+pi/5;
 col(n%2?0xfff3dc:rgb((x+i)%4));v(x,2.52,-27);v(x+1.63*cos(a),1.91,-27+1.63*sin(a));
 v(x+1.63*cos(b),1.91,-27+1.63*sin(b));v(x,2.52,-27);}
 box(x+1,.15,-28,.78,.23,2,white);}
 if(i==1||i==8){
 box(63,0,-85,6,1.12,130,0x875b41);
 for(int r=24;r<150;r+=7){box(63,1,-r,6.4,.16,.21,white);box(60,1,-r,.14,1,.14,ink);box(66,1,-r,.14,1,.14,ink);}
 for(int a:{60,66})box(a,2,-85,.12,.12,130,0x66523c);}
 if(i==4||i==5)for(int x=4;x<177;x+=7){
 box(x,.13,-21,5,2.35,3.3,0xc09a72);box(x,2.45,-21,6.7,.37,4.1,x%2?0x1d988c:0xd89537);
 mat(7);box(x,2.38,-19,5.8,.11,.2,0xffb04f);mat(0);}
 if(i==6){
 // Sculptural arc along the promenade
 for(int k=0;k<42;k++){
 float a=k*pi/42,b=(k+1)*pi/42;
 col(0xfaf1dc);for(float y:{-22.f,-21.f}){
 v(55+9*cos(a),12*sin(a),y);v(55+9*cos(b),12*sin(b),y);
 v(55+7*cos(b),10*sin(b),y);v(55+7*cos(a),10*sin(a),y);}}
 box(55,0,-21,23,.53,6,0xd5c5b1);}
 for(int t=0;t<2;t++){
 int x=35+rand()%100,z=-60-rand()%120;
 box(x,0,z,8,.55,2,0xb86932);box(x,.5,z,.12,10,.12,white);
 col(t?0xffefc7:0xe4a368);v(x,11,z);v(x+4,1,z);v(x,1,z);v(x,11,z);}
 }
 if(i<blocks)for(int x=0;x<180;x+=24){
 int xx=x+(i%2)*12;if(xx>=180||xx>=170)continue;
 for(int s:{-1,1}){
 if(!goodPole(i*180+xx,j))continue;
 box(xx,0,11.35*s,.15,7.3,.15,0x425060);
 box(xx,7.23,10*s,.127,.127,2.84,0x475768);
 mat(7);box(xx,7.13,8.9*s,.3,.123,1.04,0xffe0ac);mat(0);}}
 glEnd();pop();glEndList();}
void city(){
 glNewList(300,4864);glBegin(7);
 for(int x=0;x<180;x+=18)shadePalm(x,-16);
 glEnd();glEndList();}
extern "C" void glDeleteLists(U,int);
void streamCity(float x,float range){
 for(int i=0;i<=blocks;i++){
 float gap=abs(x-i*180-90);
 if(gap<range+120){for(int j=0;j<=4;j++)block(i,j);}
 else if(gap>range+355&&loaded[i][0]){glDeleteLists(1+i*5,5);for(auto&b:loaded[i])b=false;}}}
