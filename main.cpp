#include "api.h"
constexpr float pi=3.14159265f;
constexpr int ink=0x091221,white=0xf2f7ff,mint=0x39ffda,pink=0xff4166,gold=0xffcc42;
float light=1;
void col(int c,float a=1,float k=1){glColor4f(((c>>16)&255)*k/255,((c>>8)&255)*k/255,(c&255)*k/255,a);}
void v(float x,float y,float z=0){glVertex3f(x,y,z);}
void rect(float x,float y,float w,float h,int c,float a=1,float skew=0){
 col(c,a);glBegin(7);v(x+skew,y);v(x+w+skew,y);v(x+w,y+h);v(x,y+h);glEnd();}
B widths[256];
void font(){FILE*f=fopen("fonte.bin","rb");if(!f){puts("Abra o jogo dentro da pasta MareAlta");exit(1);}
 static B pixels[512*768];fread(widths,1,256,f);fread(pixels,1,sizeof pixels,f);fclose(f);
 for(int i:{10240,10241})glTexParameteri(3553,i,9729);
 glTexImage2D(3553,0,6406,512,768,0,6406,5121,pixels);}
void txt(float x,float y,string s,float h=20,int c=white,float tilt=0){
 glEnable(3553);col(c);glBegin(7);
 for(size_t i=0;i<s.size();++i){int b=B(s[i]);if(b>=192&&i+1<s.size())b=(b&3)*64+(s[++i]&63);
 float u=(b%16)/16.f,t=(b/16)/16.f,r=.0625f;
 glTexCoord2f(u,t);v(x+tilt,y-h*.34);glTexCoord2f(u+r,t);v(x+tilt+h*1.032,y-h*.34);
 glTexCoord2f(u+r,t+r);v(x+h*1.032,y+h*1.21);glTexCoord2f(u,t+r);v(x,y+h*1.21);
 x+=widths[b]*h/31;}
 glEnd();glDisable(3553);}
void place(float x,float y,float z,float a=0){glPushMatrix();glTranslatef(x,y,z);glRotatef(-a*180/pi,0,1,0);}
void pop(){glPopMatrix();}
void slab(float x,float z,float w,float d,float y,int c,float k=1){
 col(c,1,k);v(x-w/2,y,z-d/2);v(x+w/2,y,z-d/2);v(x+w/2,y,z+d/2);v(x-w/2,y,z+d/2);}
void box(float x,float y,float z,float w,float h,float d,int c,float k=1){
 float a=x-w/2,b=x+w/2,l=z-d/2,r=z+d/2,t=y+h;
 slab(x,z,w,d,t,c,k);
 for(float q:{l,r}){col(c,1,k*.83);v(a,y,q);v(b,y,q);v(b,t,q);v(a,t,q);}
 for(float q:{a,b}){col(c,1,k*.69);v(q,y,l);v(q,y,r);v(q,t,r);v(q,t,l);}}
struct Pt{float x,z;};
float dist(Pt a,Pt b){return hypot(a.x-b.x,a.z-b.z);}
struct Driver {Pt p;float a=0,s=0;int goal=0;};
Driver me,bots[3],traffic[20];
vector<Pt> route;
int palette[]={0xf63639,0x129cff,0xffac13,0x28ddb0,0xeaeefa,0x333947,0xb363fa,0xff478c};
const char* names[]={"CAJU 1.0","BRISA GT","SERTÃO RS","ATLÂNTICO 6","FÊNIX V10"};
struct Custom {int paint,accent,pattern,wing,motor,tires,rims;B art[64]={};};
struct Save{int cash=1800,stage=0,car=0,manual=0,best=0;Custom cfg[5]={{2,5},{1,4},{0,5},{4,0},{6,3}};} data1;
#define C data1.car
#define cfgNow data1.cfg[C]
int rgb(int p){return palette[p%8];}
void car(int type,Custom cfg,float spin=0){
 int c=rgb(cfg.paint),stripe=rgb(cfg.accent);
 float ht[]={1.46,1.38,1.51,1.24,1.11},len[]={1.82,1.96,2.18,2.16,2.27};
 float h=ht[type],L=len[type],w=.87+.025*type,back=type<2?-L+.12f:-1.42f,roof=type<2?-1.28f:-.79f;
 glBegin(7);
 slab(0,0,2*L+.15,w*2+.18,.037,0x18202b);
 box(0,.18,0,L*2,.42,w*2, c);box(0,.15,0,L*2+.04,.12,w*2+.02,0x20212d);
 // Sloped bonnet, waistline and glasshouse
 float b=.74+(h-1.2)*.5;
 auto body=[&](float x1,float x2,float y,float z,float x3,float x4,float t,float r,int color){
 for(int s:{-1,1}){col(color,1,.78);v(x1,y,s*z);v(x2,y,s*z);v(x4,t,s*r);v(x3,t,s*r);}
 for(int s:{-1,1}){float x=s<0?x1:x2,q=s<0?x3:x4;col(color,1,.66);v(x,y,-z);v(x,y,z);col(color);v(q,t,r);v(q,t,-r);}
 slab((x3+x4)/2,0,x4-x3,2*r,t,color);};
 body(-L,L,.6,w,-L+.1,L-.46,b,w-.06,c);
 body(back,1.05,b,w-.07,roof,.28,h-.05,w-.21,0x28405b);
 box((roof+.28)/2,h-.05,0,.36-roof,.055,2*w-.39,c);
 for(int i=0;i<64;i++)if(cfg.art[i]){
 float dx=(.36-roof)/8,dz=(2*w-.39)/8;
 slab(.32-(i/8+.5)*dx,(i%8-3.5)*dz,dx,dz,h+.014,rgb(cfg.art[i]-1));}
 for(int s:{-1,1}){
 box(-L-.02,.44,s*w*.66,.06,.155,.49,pink,1.45);
 box(L+.01,.45,s*w*.67,.04,.14,.49,white,1.5);
 box(.55,b,s*w,.2,.13,.29,c);
 box(-.42,b,s*(w-.125),.085,h-b-.05,.13,ink);
 if(cfg.pattern==2)box(0,.34,s*w,L*1.87,.16,.03,stripe);
 if(cfg.pattern==1||cfg.pattern==3){
 float z=s*(cfg.pattern==1?.16:.39);
 slab((roof+.28)/2,z,.36-roof,.18,h+.009,stripe);
 slab((1.05+L-.46)/2,z,L-.46-1.05,.18,b+.006,stripe);
 slab((back-L+.1)/2,z,back+L-.1,.18,b+.006,stripe);
 box(-L-.015,.26,z,.02,.32,.17,stripe);}
 box(-L-.04,.16,s*.59,.1,.08,.13,0x808792);
 if(cfg.wing)box(-L+.17,b,s*.57,.09,.26,.07,ink);}
 if(cfg.wing)box(-L+.16,b+.22,0,.31,.086,2*w+.18,stripe);
 box(-L-.044,.31,0,.025,.15,.43,white);box(-L-.061,.36,0,.01,.05,.31,ink);
 box(L+.025,.27,0,.04,.18,.92,ink);
 glEnd();
 for(int s:{-1,1})for(int j:{-1,1}){
 place(j*L*.66,.334,s*(w-.06));glRotatef(-spin,0,0,1);glBegin(7);
 for(int i=0;i<16;i++){
 float a=i*pi/8,d=a+pi/8;
 auto vert=[&](float t,float r,float z){v(cos(t)*r,sin(t)*r,z*s);};
 col(0x10121a);vert(a,.33,-.15);vert(d,.33,-.15);vert(d,.33,.14);vert(a,.33,.14);
 vert(a,.33,.14);vert(d,.33,.14);vert(d,.19,.14);vert(a,.19,.14);
 col(i%2?0x303647:cfg.rims?stripe:0xc0cfdb);vert(a,.2,.14);vert(d,.2,.14);vert(d,0,.14);vert(a,0,.14);}
 glEnd();pop();}}
constexpr int X=1800,Z=480;
void palm(float x,float z){
 float h=6+rand()%4;
 box(x,0,z,.32,h,.32,0x91563d);
 for(int i=0;i<10;i++){
 float a=i*pi/5,l=2.7+(rand()%20)*.1;
 auto leaf=[&](float r,float y,float b){v(x+cos(a)*r+sin(a)*b,h+y,z+sin(a)*r-cos(a)*b);};
 col(i%2?0x228457:0x56ad4b);leaf(0,0,0);leaf(l*.55,1,.57);leaf(l,i%3-1,0);leaf(l*.55,1,-.57);}}
void city(){
 srand(81);
 for(int i=0;i<=10;i++)for(int j=0;j<=4;j++){
 glNewList(1+i*5+j,4864);place(i*180,0,j*120);glBegin(7);
 if(i<10){
 slab(90,0,180,23,0,0x464858);
 for(int q=0;q<180;q+=9)for(int s:{-1,1})slab(q+4,s*5,4,.13,.016,white);
 for(int s:{-1,1}){slab(90,s*.16,180,.09,.02,gold);slab(90,s*10,156,.22,.016,white);}
 }
 if(j<4){
 slab(0,60,23,120,0,0x464858);
 for(int q=15;q<108;q+=9)slab(0,q,.2,4,.018,gold);
 for(int q=-8;q<=8;q+=2)slab(q,12,1,2,.022,white);
 }
 if(i<10&&j<4){
 box(90,0,60,158,.21,98,0xc5bbaa);
 for(int x=30;x<180;x+=40)for(int z:{35,85}){
 int h=12+rand()%(j?46:80),c=rand()%3?0xf2e5d3:0x80b5c3;
 box(x,.21,z,30,h,34,c);
 box(x,h,z,14,3,16,0xa9b2b9);
 for(int k=4;k<h-2;k+=4){
 box(x,k,z,30.25,2.6,34.2,rand()%8?0x47708b:0xe2b375);
 box(x,k-.3,z,31,.35,35,c);}
 for(int s=-12;s<=12;s+=6)box(x+s,1,z,.6,h,34.5,c);
 box(x,.3,z,32,3.3,35,0x24384c);
 box(x,3,z,33,.47,36,rgb(rand()%8));}
 for(int x=17;x<170;x+=32)palm(x,15);
 }
 if(!j){
 slab(90,-27,181,32,-.03,0xf1cf8f);
 slab(90,-17,181,12,.005,0xe6dacf);
 slab(90,-286,181,490,-.07,0x159caf);
 slab(90,-43,181,3,-.045,0x75eadf);
 for(int r=0;r<55;r++)slab(rand()%180,-44-rand()%120,1+rand()%9,.38,-.04,0x96e0df);
 for(int x=0;x<180;x+=18){
 palm(x,-15);box(x,-.02,-11,.18,6,.18,0x263447);box(x,6,-10,.2,.14,2.3,white);
 box(x,5.88,-9,.39,.15,.84,0xffe999);
 box(x,-.03,-31,.12,2,.12,ink);box(x,2,-31,3,.3,3,rgb(rand()%4));}
 if(i==1||i==8){
 box(63,0,-87,7,1.1,130,0xa68367);
 for(int r=24;r<150;r+=8)box(63,1,-r,7.3,.26,.25,white);}
 if(i==6){
 // Monumento em forma de arco na orla
 for(int k=0;k<40;k++){
 float a=k*pi/40,b=(k+1)*pi/40;
 col(0xfaf1dc);for(float y:{-22.f,-21.f}){
 v(55+9*cos(a),12*sin(a),y);v(55+9*cos(b),12*sin(b),y);
 v(55+7*cos(b),10*sin(b),y);v(55+7*cos(a),10*sin(a),y);}}
 box(55,0,-21,23,.53,6,0xd5c5b1);}
 if(i==4)for(int x=0;x<150;x+=6){box(x,0,-21,5,2.5,4,0xc79064);box(x,2.5,-21,6,.5,5,x%4?mint:gold);}
 if(i%2==0){box(80,0,-79,11,1.2,3,0xa96342);box(80,1,-79,.2,12,.2,white);
 col(white);v(80,13,-79);v(85,2,-79);v(80,2,-79);v(80,13,-79);}
 }
 glEnd();pop();glEndList();}}
int pen=0,cell=0;
int screen=0,sel=0,mode=0,cam=0,quality=1,weather=0,radio=1,gear=1,score=0;
bool running=true,wet=false,boost=false,drift=false,won=false,full=false;
float clock1=0,elapsed=0,nitro=1,steer=0,slide=0,spin=0,wait1=0,msgtime=0,fps=0,cycle=0;
string message,path;
P win;
void save(){FILE*f=fopen(path.c_str(),"wb");if(f){fwrite(&data1,sizeof data1,1,f);fclose(f);}}
void note(string s){message=s;msgtime=2;}
void menu(int n){screen=n;sel=0;}
void reset(){me={{23,3}};gear=1;steer=slide=0;}
void start(int m){
 mode=m;screen=1;reset();score=0;msgtime=elapsed=spin=0;nitro=1;won=false;
 int stage=m==1?data1.stage%3:0;
 float x=stage==0?900:stage==1?1440:1800,z=stage==0?240:480;
 route={{x,3},{x-3,z-3},{3,z-3},{3,3}};
 if(stage==1)route={{x,3},{x-3,237},{723,237},{723,477},{3,477},{3,3}};
 if(stage==2)route={{x,3},{1797,477},{1077,477},{1077,123},{543,123},{543,477},{3,477},{3,3}};
 for(int i=0;i<3;i++)bots[i]={{float(17-i*6),float(i%2?-4:6)}};
 for(int i=0;i<20;i++)traffic[i]={{float(115+i%4*430+(i/4)*21),float(i/4*120+(i%2?7:-7))},i%2?0.f:pi,10.f+i%6};
 wait1=m<2?3:0;}
void finish(bool ok){
 won=ok;int prize=mode==3?score/20:ok?(mode==1?1800:800):200;
 data1.cash+=prize;if(ok&&mode==1)data1.stage++;
 data1.best=max(score,data1.best);save();message="+ R$ "+to_string(prize);menu(5);}
float angle(float a){return remainder(a,2*pi);}
void update(float dt,const B*k){
 clock1+=dt;msgtime-=dt;
 if(screen!=1)return;
 if(wait1>0){wait1-=dt;return;}
 elapsed+=dt;cycle+=dt;
 wet=weather==2||(!weather&&fmod(cycle,145)>99);
 float &s=me.s;
 float turn=int(k[7])-int(k[4]);
 steer+=(turn-steer)*min(1.f,dt*7);
 drift=k[44]&&s>8&&abs(steer)>.24;
 boost=(k[225]||k[229])&&nitro>0&&s>3;
 nitro=clamp(nitro+dt*(boost?-.31f:drift?.12f:.032f),0.f,1.f);
 float top=47+C*5+cfgNow.motor*3;
 if(!data1.manual)gear=clamp(1+int(max(s,0.f)*6/top),1,6);
 float cap=data1.manual?top*gear/6:top;
 float power=(8+C*.8+cfgNow.motor*1.2)*(data1.manual?min(1.f,(max(0.f,s)*6/top+1.1f)/gear):1);
 if(k[26])s+=dt*(s<0?15:power*(1-.6*max(0.f,s)/top));
 if(k[22])s-=dt*(s>0?18:5);
 if(boost)s+=dt*14;
 if(!k[26]&&!k[22])s-=clamp(s,-dt*2.7f,dt*2.7f);
 if(s>cap+(boost?12:0))s-=dt*15;
 s=max(-10.f,s);
 if(k[44])s-=clamp(s,-dt*5,dt*5);
 float grip=(wet?.83f:1)+cfgNow.tires*.055;
 if(mode<2&&!data1.manual&&!boost&&me.goal+1<int(route.size())){
 float d=dist(me.p,route[me.goal]);
 if(s>sqrt(17*17+36*max(0.f,d-17)))s-=dt*26;}
 float yaw=steer*clamp(s*.16f,-1.f,1.f)*(drift?2.35f:grip*1.75f/(1+abs(s)*.015f));
 me.a=angle(me.a+yaw*dt);
 slide+=((drift?steer*.62f:0)-slide)*min(1.f,dt*(drift?5:7)*grip);
 spin+=dt*s*174;
 Pt old=me.p;
 auto&p=me.p;
 p.x+=dt*s*cos(me.a-slide);p.z+=dt*s*sin(me.a-slide);
 auto valid=[](Pt q){return q.x>=-9&&q.x<=X+9&&q.z>=-9&&q.z<=Z+9&&(abs(remainder(q.x,180.f))<10||abs(remainder(q.z,120.f))<10);};
 bool hit=!valid(p);
 if(hit){
 if(valid({old.x,p.z})&&abs(sin(me.a))>.6){p.x=old.x;me.a=copysign(pi/2,me.a);}
 else if(valid({p.x,old.z})&&abs(cos(me.a))>.6){p.z=old.z;me.a=cos(me.a)>0?0:pi;}
 else{p=old;s*=-.24;}
 s*=.82;slide=0;}
 if(drift&&!hit)score+=int(abs(slide)*s*dt*24+.5);
 for(auto&t:traffic){
 t.p.x+=cos(t.a)*t.s*dt;
 if(t.p.x>X+5)t.p.x=-5;
 if(t.p.x<-5)t.p.x=X+5;
 if(dist(p,t.p)<2.45){p=old;s=-.18*s;t.p.x+=cos(t.a)*4;}}
 if(mode==3&&elapsed>=90){finish(score>=3500);return;}
 if(mode>=2)return;
 if(dist(p,route[me.goal])<15){if(++me.goal==int(route.size())){finish(true);return;}note("PORTAL + NITRO");nitro=min(1.f,nitro+.22f);}
 int i=0;
 for(auto&bot:bots){
 Pt q=route[bot.goal];float d=dist(bot.p,q);
 bot.a=atan2(q.z-bot.p.z,q.x-bot.p.x);
 bot.s=min(bot.s+dt*7,min(27.f+i*2+(mode?data1.stage%3*3:0),10+d*.35f));
 bot.p.x+=cos(bot.a)*dt*bot.s;bot.p.z+=sin(bot.a)*dt*bot.s;
 if(d<4&&++bot.goal==int(route.size())){finish(false);return;}i++;}}
atomic<int> rpm{0},station{1};
void audio(P,B*buf,int bytes){
 static double time=0,phase=0;
 auto*out=(int16_t*)buf;int r=station.load(),motor=rpm.load();
 for(int i=0;i<bytes/2;i++){
 time+=1./44100;phase+=motor/44100.;
 double a=motor?(.09*sin(phase*6.283)+.035*sin(phase*12.566)+.04*(phase-floor(phase))):0;
 if(r){
 double beat=time*(r==1?115:r==2?154:88)/60,frac=beat-floor(beat);
 int seq[][8]={{0,7,12,15,10,7,3,7},{0,12,7,3,0,10,7,12},{0,3,10,7,14,10,3,7}};
 int root=seq[r-1][int(beat/4)%4];
 double f=55*exp2(root/12.),lead=f*4*exp2(seq[r-1][int(beat*2)%8]/12.);
 a+=.095*sin(frac*(420-180*frac))*exp(-frac*13)+.072*sin(6.283*f*time)*(1-frac)
 +.045*sin(6.283*lead*time)*pow(1-fmod(beat*2,1.),2)+.018*sin(17900*time+sin(time*33043)*22)*exp(-fmod(beat*2,1.)*14);}
 out[i]=a*30000;}}
const char* radios[]={"DESLIGADO","NEON FM","GIRO 154","BRISA LO-FI"};
const char* qualities[]={"800 × 450","960 × 540","1280 × 720"};
const char* climates[]={"DINÂMICO","SECO","CHUVA"};
const char* cameras[]={"EXTERNA","COCKPIT","CAPÔ"};
void resize(){SDL_SetWindowFullscreen(win,0);int w=quality==0?800:quality==1?960:1280;SDL_SetWindowSize(win,w,w*9/16);if(full)SDL_SetWindowFullscreen(win,4097);}
void key(int b){
 bool enter=b==40||b==88,esc=b==41;
 if(b==21){station=radio=(radio+1)%4;note(radios[radio]);return;}
 if(b==68){full=!full;resize();return;}
 if(screen==6){
 if(esc){menu(2);sel=8;return;}
 if(b==4||b==7)cell=cell/8*8+(cell%8+(b==4?7:1))%8;
 if(b==26||b==22)cell=(cell+(b==26?56:8))%64;
 pen=(pen+8+(b==8)-(b==20))%8;
 if(enter||b==44||b==27){cfgNow.art[cell]=b==27?0:pen+1;save();}return;}
 if(screen==1){
 if(esc)menu(4);
 if(b==6){cam=(cam+1)%3;note(cameras[cam]);}
 if(b==16){data1.manual^=1;save();note(data1.manual?"MANUAL":"AUTOMÁTICO");}
 if(data1.manual)gear=clamp(gear+(b==8)-(b==20),1,6);
 if(b==27){
 Pt p=me.p;int g=me.goal;
 reset();me.goal=g;
 if(abs(remainder(p.z,120.f))<10){me.p={clamp(p.x,4.f,1796.f),round(p.z/120)*120+3};me.a=mode<2&&route[g].x<p.x?pi:0;}
 else{me.p={round(p.x/180)*180+3,clamp(p.z,4.f,476.f)};me.a=mode<2&&route[g].z<p.z?-pi/2:pi/2;}}
 return;}
 if(esc){if(screen==0){running=false;return;}menu(screen==4?1:0);return;}
 int count=screen==0?7:screen==2?10:screen==3?6:screen==4?3:2;
 sel=(sel+count+(b==22||b==81)-(b==26||b==82))%count;
 int d=(b==7||b==79)-(b==4||b==80);
 if(!enter&&!d)return;
 if(!d)d=1;
 auto change=[&](int&n,int m){n=(n+d+m)%m;};
 if(!screen&&enter){
 if(sel<4)start(sel);else if(sel==6)running=false;else menu(sel-2);return;}
 if(screen==2){
 Custom&t=cfgNow;
 switch(sel){
 case 0:change(C,5);break;case 1:change(t.paint,8);break;case 2:change(t.pattern,4);break;
 case 3:change(t.accent,8);break;case 4:t.rims^=1;break;case 5:t.wing^=1;break;
 case 6:case 7:if(enter){int&n=sel==6?t.motor:t.tires;if(n<3&&data1.cash>=600){data1.cash-=600;n++;note("INSTALADO");}else note(n==3?"NÍVEL MÁXIMO":"SALDO INSUFICIENTE");}break;
 case 8:menu(6);break;case 9:menu(0);break;}save();return;}
 if(screen==3){
 switch(sel){case 0:change(quality,3);resize();break;case 1:full=!full;resize();break;
 case 2:data1.manual^=1;save();break;case 3:change(weather,3);break;case 4:change(radio,4);station=radio;break;case 5:menu(0);}return;}
 if(screen>=4&&enter){if(screen==4&&!sel)menu(1);else if(sel==(screen==4?1:0))start(mode);else menu(0);}}
void ortho(){glDisable(2929);glDisable(2912);glMatrixMode(5889);glLoadIdentity();glOrtho(0,1280,720,0,-1,1);glMatrixMode(5888);glLoadIdentity();}
void disk(float x,float y,float r,int c,float a=1){
 col(c,a);glBegin(6);v(x,y);for(int i=0;i<=48;i++)v(x+r*cos(i*pi/24),y+r*sin(i*pi/24));glEnd();}
void scene(){
 bool show=screen==0||screen==2||screen==3||screen==6;
 Pt p=show?Pt{92,3}:me.p;
 float a=show?-.77f+.23f*sin(clock1*.46):me.a-slide*.38f;
 float far1=quality==0?235:quality==1?325:470;
 float arm=show?6.6:cam==0?6.9+boost:cam==1?.02:-.95;
 float cx=p.x-arm*cos(a),cz=p.z-arm*sin(a);
 // Keep the chase camera clear of buildings at corners.
 if(!show&&cam==0)while(arm>1.5&&abs(remainder(cx,180.f))>12&&abs(remainder(cz,120.f))>12){arm-=.3;cx=p.x-arm*cos(a);cz=p.z-arm*sin(a);}
 light=show?1:.5+.5*cos(cycle*.021);
 bool rain=wet&&!show;
 float sky[]={.09f+.89f*light,.13f+.61f*light,.27f+.34f*light,1};
 if(rain){sky[0]*=.7;sky[1]*=.81;}
 glClearColor(sky[0],sky[1],sky[2],1);glClear(16640);ortho();
 glBegin(7);col(rain?0x253957:0x086cc9,1,.23+.77*light);v(0,0);v(1280,0);
 glColor4f(sky[0],sky[1],sky[2],1);v(1280,315);v(0,315);glEnd();
 if(!rain&&light>.45)for(int i=0;i<13;i++){
 float x=640+780*angle(i*.52-a),y=88+(i*79)%120;
 for(int j=0;j<6;j++)disk(x+j*22,y+sin(j*3+i)*8,13+(j*7)%16,white,.15);}
 if(!rain){float sx=640+780*angle(-.35-a);disk(sx,191,82,gold,.19);disk(sx,191,56,0xffefaf);}
 glMatrixMode(5889);glLoadIdentity();float f=show?.045:boost?.069:.061;
 float off=show?-.66*f:0;glFrustum(-f*16/9+off,f*16/9+off,-f,f,.1,far1);
 glMatrixMode(5888);glLoadIdentity();glEnable(2929);glEnable(2912);
 glFogf(2917,9729);glFogfv(2918,sky);glFogf(2915,far1*.23);glFogf(2916,far1*.97);
 glRotatef(show?10:cam?3:11,1,0,0);glRotatef(90+a*180/pi,0,1,0);
 glTranslatef(-cx,show?-2.12f:cam==0?-2.96f:cam==1?-1.19f:-1.13f,-cz);
 glBegin(7);slab(p.x,p.z,1800,1800,-.18,0x7e987a);slab(p.x,-545,3600,1000,-.13,0x159caf);glEnd();
 for(int i=0;i<=10;i++)for(int j=0;j<=4;j++){
 if(abs(p.x-i*180-90)<far1+95&&abs(p.z-j*120-60)<far1+90)glCallList(1+i*5+j);}
 if(!show){
 glBegin(7);
 for(int i=-3;i<4;i++)for(int j=-2;j<=2;j++){
 float x=round(p.x/18)*18+i*18,z=round(p.z/120)*120+j*120;
 if(z<0||z>480||x<0||x>1800)continue;
 if(rain){slab(x,z-4,11,1.8,.026,0x5a647a);slab(x+3,z+6,6,.6,.025,0x778095);}
 if(light<.45&&z==0)slab(x,z-8,1.4,3,.028,0xc89e51);}
 glEnd();
 int j=0;
 auto render=[&](Driver t,int n){if(dist(p,t.p)>far1)return;place(t.p.x,0,t.p.z,t.a);car(n%5,{n%8,4,0,0,0,0,0},clock1*800);pop();};
 for(auto t:traffic)render(t,j++);
 if(mode<2){
 for(auto t:bots)render(t,j++);
 Pt q=route[min(me.goal,int(route.size()-1))];
 place(q.x,0,q.z);glBegin(7);
 for(int i:{-1,1})for(int k:{-1,1})box(i*8,0,k*8,.33,9,.33,mint,1.6);
 for(int i:{-1,1}){box(0,8,i*8,16,.85,.32,mint);box(i*8,8,0,.32,.85,16,mint);}
 glEnd();pop();}}
 if(show||cam==0){place(p.x,0,p.z,show?(screen==6?clock1*.44:0):me.a);car(C,cfgNow,spin);
 if(!show&&boost){glBegin(7);for(int i:{-1,1})box(-2.45,.17,i*.59,1.1,.09,.14,mint);glEnd();}pop();}
 ortho();
 if(!show){
 rect(0,0,1280,720,0x031139,(1-light)*.61+(rain?.11:0));
 if(rain)for(int i=0;i<190;i++)rect((i*331)%1280,fmod(i*83+clock1*920,720),1,17,white,.44,4);
 if(cam){
 rect(175,571,925,160,rgb(cfgNow.paint),1,70);rect(1070,571,82,160,rgb(cfgNow.paint),1,-52);
 if(cfgNow.pattern)rect(624,571,44,155,rgb(cfgNow.accent));
 if(cam==1){
 rect(0,0,1280,53,ink);rect(0,0,87,620,ink,1,142);rect(1195,0,87,620,ink,1,-142);
 rect(0,531,1280,210,ink);disk(640,631,85,0x263244);disk(640,631,71,ink);
 place(640,631,0,steer);rect(-80,-7,160,14,0x364257);disk(0,0,27,0x384150);txt(-16,-7,"MA",16,mint);pop();}}
 }}
string num(int i){return to_string(i);}
const char* modes[]={"CORRIDA RÁPIDA","CARREIRA","ROLÊ LIVRE","DRIFT  /  90 S"};
void ui(){
 if(screen==6){
 rect(0,0,475,720,ink,.96);txt(42,41,"PINTURA  /  TETO",34,mint);
 txt(46,104,"FRENTE DO CARRO",16);
 for(int i=0;i<64;i++){
 int x=45+48*(i%8),y=135+48*(i/8);
 if(cell==i)rect(x-3,y-3,51,51,white);
 int b=cfgNow.art[i];rect(x,y,45,45,b?rgb(b-1):0x293751);
 if(cell==i)disk(x+22,y+22,9,rgb(pen));}
 for(int i=0;i<8;i++)rect(45+i*48,536,43,i==pen?33:20,rgb(i));
 txt(43,590,"WASD   CURSOR      Q E   COR",18);txt(43,623,"ESPAÇO   PINTAR      X   APAGAR",18);
 txt(43,665,"ESC   SALVAR E VOLTAR",18,mint);return;}
 if(screen!=1){
 bool main1=!screen,garage=screen==2;
 rect(0,0,1280,720,ink,screen>=4?.61:.06);
 rect(-170,0,563,720,ink,.95,128);rect(392,0,4,720,mint,1,128);
 for(int i=0;i<3;i++)rect(43+i*18,41,12,24,i==2?pink:mint,1,10);
 txt(113,46,"FORTALEZA    /    CE",18);
 txt(33,88,main1?"MARÉ":garage?"GARAGEM":screen==3?"AJUSTES":screen==4?"PAUSA":won?"VITÓRIA":"FIM",main1?77:49,white,12);
 if(main1)txt(29,151,"ALTA",83,mint,17);
 vector<string> rows;
 if(main1)rows={modes[0],modes[1],modes[2],modes[3],"GARAGEM","AJUSTES","SAIR"};
 if(garage){
 Custom t=cfgNow;string pats[]={"LISA","DUPLA","LATERAL","LARGA"};
 rows={names[C],"COR BASE    "+num(t.paint+1),"PINTURA    "+pats[t.pattern],"CONTRASTE    "+num(t.accent+1),t.rims?"RODAS COLORIDAS":"RODAS PRATA",t.wing?"AEROFÓLIO    SIM":"AEROFÓLIO    NÃO","MOTOR    "+num(t.motor)+"/3","PNEUS    "+num(t.tires)+"/3","DESENHAR TETO","VOLTAR"};
 txt(44,145,"R$ "+num(data1.cash)+"    /    PEÇA R$ 600",18,gold);}
 if(screen==3)rows={qualities[quality],full?"TELA CHEIA":"JANELA",data1.manual?"MANUAL":"AUTOMÁTICO",climates[weather],radios[radio],"VOLTAR"};
 if(screen==4)rows={"CONTINUAR","REINICIAR","MENU"};
 if(screen==5){rows={"JOGAR DE NOVO","MENU"};txt(42,164,message,28,gold);txt(42,209,mode==3?num(score)+" PTS":num(elapsed)+" SEGUNDOS",22);}
 for(int i=0;i<(int)rows.size();i++){
 int y=(main1?269:garage?194:277)+i*(garage?44:50);
 if(i==sel)rect(34,y-10,334,41,mint,1,9);
 txt(53,y,rows[i],21,i==sel?ink:white,3);}
 txt(38,659,"W S  /  ENTER  /  ESC",17,mint);
 rect(618,592,690,99,ink,.91,25);
 txt(664,610,string(names[C])+"    /    ETAPA "+num(data1.stage%3+1)+" DE 3",23,gold,4);
 txt(664,650,garage?"A D   PERSONALIZAR      ENTER   INSTALAR":"WASD   GUIAR     SHIFT   NITRO     ESPAÇO   DRIFT",18);
 }else{
 rect(24,23,395,73,ink,.88,-14);
 txt(38,35,string(modes[mode])+"   /   "+num(mode==3?max(0,90-int(elapsed)):int(elapsed))+" S",23,mint);
 if(me.p.z<18)rect(24,104,244,32,ink,.72,-8);
 if(me.p.z<18)txt(43,112,me.p.x<420?"IRACEMA":me.p.x<1080?"MEIRELES  /  FEIRINHA":"MUCURIPE",17,white,3);
 txt(38,69,mode<2?"PORTAL  "+num(me.goal+1)+" / "+num(route.size()):"DRIFT  "+num(score)+" PTS    /    "+(mode==3?"3500":"LIVRE"),16);
 rect(977,24,293,58,ink,.85,-13);txt(994,36,radios[radio],17,gold);txt(994,60,(fps>0?num(fps):string("--"))+" FPS   /   "+(wet?"CHUVA":"SECO"),14);
 rect(22,559,301,132,ink,.9);
 for(int i=0;i<=4;i++)rect(39,589+i*18,267,3,0x65738d);
 for(int i=0;i<=10;i++)rect(39+i*26.5,589,3,75,0x65738d);
 rect(39,570,266,10,0x1183bd);
 auto map=[](Pt p,int c,int r){disk(40+p.x*.147,590+p.z*.15,r,c);};
 if(mode<2){
 Pt q=route[me.goal];map(q,mint,7);
 if(dist(me.p,q)<115&&me.goal+1<int(route.size())){
 Pt next=route[me.goal+1];float cross=cos(me.a)*(next.z-q.z)-sin(me.a)*(next.x-q.x);
 rect(502,177,270,46,ink,.88,9);txt(521,187,cross>0?"DIREITA    [ D ]":"ESQUERDA    [ A ]",23,gold);}
 for(auto t:bots)map(t.p,gold,3);
 Pt via=q;
 if(abs(q.z-me.p.z)>14&&abs(q.x-me.p.x)>14){
 if(abs(remainder(me.p.z,120.f))<10)via.z=me.p.z;
 else via.x=me.p.x;}
 float a=angle(atan2(via.z-me.p.z,via.x-me.p.x)-me.a);
 rect(549,24,186,81,ink,.78,-10);txt(600,78,num(dist(me.p,q))+" M",17);
 glPushMatrix();glTranslatef(640,49,0);glRotatef(a*180/pi,0,0,1);col(mint);glBegin(4);v(0,-20);v(15,15);v(0,7);v(0,-20);v(-15,15);v(0,7);glEnd();pop();}
 map(me.p,pink,6);
 rect(963,559,305,132,ink,.92,24);txt(1004,566,num(abs(me.s)*3.6),65,white,8);
 txt(1156,581,"KM/H",19);txt(1156,610,(me.s<0?"R":(data1.manual?"M":"A")+num(gear)),23,gold);
 rect(995,657,239,12,0x35435e);rect(995,657,239*nitro,12,boost?gold:mint);
 txt(360,685,"C  CÂMERA    R  RÁDIO    M  CÂMBIO    X  REPOSICIONAR",16);
 if(wait1>0)txt(590,230,num(ceil(wait1)),104,gold,12);
 if(drift)txt(537,440,"+"+num(score)+"  DRIFT",28,gold,6);}
 if(msgtime>0&&screen!=5&&message.find("R$ ")!=0){rect(440,140,415,45,ink,.88,9);txt(466,151,message,21,mint);}}
void draw(int w,int h){glViewport(0,0,w,h);scene();ui();}
void shot(string file){
 draw(1280,720);static B pixels[720][1280*3];glReadPixels(0,0,1280,720,6407,5121,pixels);
 FILE*f=fopen(file.c_str(),"wb");fprintf(f,"P6\n1280 720\n255\n");for(int i=719;i>=0;i--)fwrite(pixels[i],1,3840,f);fclose(f);}
int main(int argc,char**argv){
 bool test=argc>1&&string(argv[1])=="--teste";
 path=string(getenv("HOME")?getenv("HOME"):".")+"/.mare-alta-v1";
 if(test){
 path="teste.tmp";setenv("EGL_PLATFORM","surfaceless",1);
 P display=eglGetDisplay(nullptr),config;int n,attr[]={12339,1,12352,8,12325,24,12344},size[]={12375,1280,12374,720,12344};
 assert(eglInitialize(display,nullptr,nullptr)&&eglBindAPI(12450)&&eglChooseConfig(display,attr,&config,1,&n)&&n);
 P surface=eglCreatePbufferSurface(display,config,size);
 assert(eglMakeCurrent(display,surface,surface,eglCreateContext(display,config,nullptr,nullptr)));
 }else{
 FILE*f=fopen(path.c_str(),"rb");if(f){Save s;bool ok=fread(&s,sizeof s,1,f)&&s.car>=0&&s.car<5&&s.stage>=0&&s.stage<100000&&s.cash>=0&&s.cash<1000000000;
 if(ok)for(auto t:s.cfg)ok=ok&&unsigned(t.pattern)<4&&unsigned(t.paint)<8&&unsigned(t.accent)<8&&unsigned(t.motor)<4&&unsigned(t.tires)<4;
 if(ok)data1=s;
 fclose(f);}
 if(SDL_Init(32)){puts(SDL_GetError());return 1;}
 win=SDL_CreateWindow("Maré Alta / Fortaleza",0x2fff0000,0x2fff0000,960,540,2|4);
 if(!win||!SDL_GL_CreateContext(win)){puts(SDL_GetError());return 1;}
 SDL_GL_SetSwapInterval(1);
 SDL_Init(16);Audio spec={44100,32784,1,0,1024,0,0,audio,nullptr};U dev=SDL_OpenAudioDevice(nullptr,0,&spec,nullptr,0);if(dev)SDL_PauseAudioDevice(dev,0);}
 glEnable(3042);glBlendFunc(770,771);font();city();
 if(test){
 shot("menu.ppm");start(0);shot("rua.ppm");B k[512]={};k[26]=1;k[225]=1;
 for(int i=0;i<600;i++)update(.01,k);
 assert(me.p.x>60&&nitro<1);shot("orla.ppm");key(6);shot("cockpit.ppm");key(6);shot("capo.ppm");key(6);
 menu(2);key(7);sel=2;key(7);sel=6;key(40);shot("garagem.ppm");sel=8;key(40);key(44);assert(cfgNow.art[0]==1);shot("arte.ppm");key(41);
 Save s;FILE*f=fopen(path.c_str(),"rb");assert(f&&fread(&s,sizeof s,1,f)&&s.car==1&&s.cfg[1].motor==1&&s.cfg[1].pattern==1);fclose(f);
 for(int i=0;i<3;i++){start(1);wait1=0;for(auto q:route){me.p=q;update(.01,k);}assert(won&&data1.stage==i+1);}
 for(int i=0;i<3;i++){
 start(1);cycle=0;
 for(int j=0;j<20000&&screen==1;j++){
 Pt q=route[me.goal];
 float diff=angle(atan2(q.z-me.p.z,q.x-me.p.x)-me.a);
 float cmd=diff-steer*.195;
 k[26]=abs(diff)<1.7;k[22]=abs(diff)>1.7&&me.s>8;
 k[4]=cmd<-.028;k[7]=cmd>.028;k[225]=0;
 update(.01,k);}
 printf("Etapa %d: %d portais em %.1fs, vitoria %d, x %.1f z %.1f\n",i+1,me.goal,elapsed,won,me.p.x,me.p.z);
 assert(won);}
 start(3);me.s=25;k[26]=k[44]=k[7]=1;k[4]=0;
 for(int j=0;j<40;j++)update(.01,k);
 assert(score>0);key(16);key(8);assert(data1.manual&&gear>=2);
 elapsed=91;update(.01,k);assert(screen==5);
 start(2);cycle=110;update(.01,k);shot("chuva.ppm");remove(path.c_str());puts("OK");return 0;}
 U last=SDL_GetTicks(),tick=last;int frames=0;
 while(running){
 alignas(8) B e[64];
 while(SDL_PollEvent(e)){U type;__builtin_memcpy(&type,e,4);if(type==256)running=false;
 if(type==768&&!e[13]){int code;__builtin_memcpy(&code,e+16,4);key(code);}}
 U now=SDL_GetTicks();float dt=min(.12f,(now-last)*.001f);last=now;
 if(now-tick>=500){fps=frames*1000.f/(now-tick);tick=now;frames=0;}
 const B*k=SDL_GetKeyboardState(nullptr);
 while(dt>0){float step=min(.01f,dt);update(step,k);dt-=step;}
 rpm=screen==1?55+int(abs(me.s)*25/gear):0;
 int w,h;SDL_GL_GetDrawableSize(win,&w,&h);draw(w,h);SDL_GL_SwapWindow(win);frames++;
 U spent=SDL_GetTicks()-now;if(spent<8)SDL_Delay(8-spent);}
 SDL_Quit();}
