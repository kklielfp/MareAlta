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
#include "render.hpp"
#include "carros.hpp"
#include "city.hpp"
int pen=0,cell=0;
int screen=0,sel=0,mode=0,cam=0,quality=1,weather=0,radio=1,gear=1,score=0;
bool running=true,wet=false,boost=false,drift=false,won=false,full=false;
float clock1=0,elapsed=0,nitro=1,steer=0,slide=0,spin=0,wait1=0,msgtime=0,fps=0,cycle=0;
string message,path;
P win;
#include "state.hpp"
void save(){FILE*f=fopen(path.c_str(),"wb");if(f){fwrite(&data1,sizeof data1,1,f);fclose(f);}}
void note(string s){message=s;msgtime=2;}
void menu(int n){screen=n;sel=0;}
void reset(){clearDynamics();me={{23,3}};gear=1;steer=slide=0;}
void start(int m){
 tracks.clear();combo=1;chain=0;driftPoints=0;photo=false;hud=true;mode=m;screen=1;reset();score=0;msgtime=elapsed=spin=0;nitro=1;won=false;
 int stage=m==1?data1.stage%3:0;
 raceID=stage;float x=stage==0?900:stage==1?1440:1800,z=stage==0?240:480;
 route={{x,3},{x-3,z-3},{3,z-3},{3,3}};
 if(stage==1)route={{x,3},{x-3,237},{723,237},{723,477},{3,477},{3,3}};
 if(stage==2)route={{x,3},{1797,477},{1077,477},{1077,123},{543,123},{543,477},{3,477},{3,3}};
 for(int i=0;i<3;i++)bots[i]={{float(17-i*6),float(i%2?-4:6)}};
 for(int i=0;i<20;i++)traffic[i]={{float(115+i%4*430+(i/4)*21),float(i/4*120+(i%2?7:-7))},i%2?0.f:pi,10.f+i%6};
 wait1=m<2?3:0;}
void finish(bool ok){
 if(ok&&mode<2&&(bestTimes[raceID]==0||bestTimes[raceID]>elapsed)){bestTimes[raceID]=elapsed;settings(true);}
 won=ok;int prize=mode==3?score/20:ok?(mode==1?1800:800):200;
 data1.cash+=prize;if(ok&&mode==1)data1.stage++;
 data1.best=max(score,data1.best);save();message="+ R$ "+to_string(prize);menu(5);}
float angle(float a){return remainder(a,2*pi);}
#include "dynamics.hpp"
void update(float dt,const B*k){
 clock1+=dt;msgtime-=dt;
 if(screen!=1)return;
 if(photo){
 orbit+=dt*(k[7]-k[4])*1.3;
 rangePhoto=clamp(rangePhoto+dt*(k[22]-k[26])*3.f,3.6f,10.f);
 altitude=clamp(altitude+dt*(k[8]-k[20])*2.f,.43f,5.f);return;}
 if(wait1>0){wet=weather==2||(!weather&&fmod(cycle,145)>99);wait1-=dt;return;}
 elapsed+=dt;cycle+=dt;
 wet=weather==2||(!weather&&fmod(cycle,145)>99);
 drive(dt,k);Pt p=me.p;
 int ti=0;
 for(auto&t:traffic){
 t.s+=(11+ti%6-t.s)*dt*.67;ti++;
 t.p.x+=cos(t.a)*t.s*dt;
 if(t.p.x>X+5)t.p.x=-5;
 if(t.p.x<-5)t.p.x=X+5;
 contact(t);}
 if(mode==3&&elapsed>=90){finish(score>=3500);return;}
 if(mode>=2)return;
 if(dist(p,route[me.goal])<15){if(++me.goal==int(route.size())){finish(true);return;}note("PORTAL + NITRO");nitro=min(1.f,nitro+.22f);}
 int i=0;
 for(auto&bot:bots){
 Pt q=route[bot.goal];float d=dist(bot.p,q);
 float targetAngle=atan2(q.z-bot.p.z,q.x-bot.p.x);
 bot.a=angle(bot.a+clamp(angle(targetAngle-bot.a),-dt*2.2f,dt*2.2f));
 contact(bot);
 bot.s=min(bot.s+dt*7,min(21.f+i*1.45f+(mode?data1.stage%3*2:0)+difficulty*3.5f,7+d*.28f));
 bot.p.x+=cos(bot.a)*dt*bot.s;bot.p.z+=sin(bot.a)*dt*bot.s;
 if(d<7&&++bot.goal==int(route.size())){finish(false);return;}i++;}}
#include "som.hpp"
const char* radios[]={"DESLIGADO","NEON FM","GIRO 154","BRISA LO-FI"};
const char* qualities[]={"800 × 450","960 × 540","1280 × 720"};
const char* climates[]={"DINÂMICO","SECO","CHUVA"};
const char* cameras[]={"EXTERNA","COCKPIT","CAPÔ"};
void resize(){SDL_SetWindowFullscreen(win,0);int w=quality==0?800:quality==1?960:1280;SDL_SetWindowSize(win,w,w*9/16);if(full)SDL_SetWindowFullscreen(win,4097);}
void key(int b){
 bool enter=b==40||b==88,esc=b==41;
 if(screen==1&&b==59){photo=!photo;orbit=me.a-.83;return;}
 if(photo){if(esc)photo=false;return;}
 if(screen==1&&b==11){hud=!hud;return;}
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
 if(data1.manual&&(b==8||b==20)){gear=clamp(gear+(b==8)-(b==20),1,6);shiftTime=.125;}
 if(b==27){
 Pt p=me.p;int g=me.goal;
 reset();me.goal=g;
 if(abs(remainder(p.z,120.f))<10){me.p={clamp(p.x,4.f,1796.f),round(p.z/120)*120+3};me.a=mode<2&&route[g].x<p.x?pi:0;}
 else{me.p={round(p.x/180)*180+3,clamp(p.z,4.f,476.f)};me.a=mode<2&&route[g].z<p.z?-pi/2:pi/2;}}
 return;}
 if(esc){if(screen==0){running=false;return;}menu(screen==4?1:0);return;}
 int count=screen==0?7:screen==2?10:screen==3?8:screen==4?3:2;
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
 case 2:data1.manual^=1;save();break;case 3:change(weather,3);break;case 4:change(radio,4);station=radio;break;case 5:change(sunMode,4);break;case 6:change(difficulty,3);break;case 7:menu(0);}settings(true);return;}
 if(screen>=4&&enter){if(screen==4&&!sel)menu(1);else if(sel==(screen==4?1:0))start(mode);else menu(0);}}
void ortho(){glDisable(2929);glDisable(2912);glMatrixMode(5889);glLoadIdentity();glOrtho(0,1280,720,0,-1,1);glMatrixMode(5888);glLoadIdentity();}
void disk(float x,float y,float r,int c,float a=1){
 col(c,a);glBegin(6);v(x,y);for(int i=0;i<=48;i++)v(x+r*cos(i*pi/24),y+r*sin(i*pi/24));glEnd();}
#include "cockpit.hpp"
#include "scene.hpp"
string num(int i){return to_string(i);}
const char* modes[]={"CORRIDA RÁPIDA","CARREIRA","ROLÊ LIVRE","DRIFT  /  90 S"};
#include "painel.hpp"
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
 if(screen==3)rows={qualities[quality],full?"TELA CHEIA":"JANELA",data1.manual?"MANUAL":"AUTOMÁTICO",climates[weather],radios[radio],string("LUZ    ")+hours[sunMode],string("IA    ")+levels[difficulty],"VOLTAR"};
 if(screen==4)rows={"CONTINUAR","REINICIAR","MENU"};
 if(screen==5){rows={"JOGAR DE NOVO","MENU"};txt(42,164,message,28,gold);txt(42,209,mode==3?num(score)+" PTS":num(elapsed)+" SEGUNDOS",22);}
 for(int i=0;i<(int)rows.size();i++){
 int y=(main1?269:garage?194:screen==3?198:277)+i*(garage?44:50);
 if(i==sel)rect(34,y-10,334,41,mint,1,9);
 txt(53,y,rows[i],21,i==sel?ink:white,3);}
 txt(38,659,screen==3?"A D  AJUSTAR    /    ESC":"W S  /  ENTER  /  ESC",17,mint);
 glBegin(7);col(ink,0);v(498,560);v(1280,560);col(ink,.9);v(1280,720);v(498,720);glEnd();
 txt(664,610,string(names[C])+"    /    ETAPA "+num(data1.stage%3+1)+" DE 3",23,gold,4);
 if(garage){txt(664,577,num(specs[C].kw*(1+cfgNow.motor*.129)*1.36)+" CV    /    "+num(specs[C].mass)+" KG    /    "+num(specs[C].cylinders)+" CILINDROS",17,mint);}
 txt(664,650,garage?"A D   PERSONALIZAR      ENTER   INSTALAR":"WASD   GUIAR     SHIFT   NITRO     ESPAÇO   DRIFT",18);
 }else{
 panel();}
 if(photo||(!hud&&screen==1))return;
 if(msgtime>0&&screen!=5&&message.find("R$ ")!=0){rect(440,185,415,45,ink,.88,9);txt(466,196,message,21,mint);}}
void draw(int w,int h){widthPx=w;heightPx=h;glViewport(0,0,w,h);scene();ui();}
void shot(string file){
 if(getenv("SEM_CAPTURAS"))return;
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
 settingsFile=path+".ajustes";settings(false);station=radio;
 if(SDL_Init(32)){puts(SDL_GetError());return 1;}
 win=SDL_CreateWindow("Maré Alta / Fortaleza",0x2fff0000,0x2fff0000,960,540,2|4);
 if(!win||!SDL_GL_CreateContext(win)){puts(SDL_GetError());return 1;}
 resize();SDL_GL_SetSwapInterval(1);
 SDL_Init(16);Audio spec={44100,32784,1,0,1024,0,0,audio,nullptr};U dev=SDL_OpenAudioDevice(nullptr,0,&spec,nullptr,0);if(dev)SDL_PauseAudioDevice(dev,0);}
 glEnable(3042);glBlendFunc(770,771);font();initRender();city();
 if(test){
 shot("menu.ppm");start(0);shot("rua.ppm");B k[512]={};k[26]=1;k[225]=1;
 for(int i=0;i<600;i++)update(.01,k);
 assert(me.p.x>60&&nitro<1);shot("orla.ppm");key(6);shot("cockpit.ppm");key(6);shot("capo.ppm");key(6);
 menu(2);key(7);sel=2;key(7);sel=6;key(40);shot("garagem.ppm");sel=8;key(40);key(44);assert(cfgNow.art[0]==1);shot("arte.ppm");key(41);
 Save s;FILE*f=fopen(path.c_str(),"rb");assert(f&&fread(&s,sizeof s,1,f)&&s.car==1&&s.cfg[1].motor==1&&s.cfg[1].pattern==1);fclose(f);
 for(int i=0;i<3;i++){start(1);wait1=0;for(auto q:route){me.p=q;update(.01,k);}assert(won&&data1.stage==i+1);}
for(float&record:bestTimes)record=0;
 for(int vehicle=0;vehicle<5;vehicle++){C=vehicle;cfgNow.motor=0;
 for(int i=0;i<3;i++){
 start(1);cycle=0;
 for(int j=0;j<20000&&screen==1;j++){
 Pt q=route[me.goal];
 float diff=angle(atan2(q.z-me.p.z,q.x-me.p.x)-me.a);
 float cmd=diff-steer*.195;
 k[26]=abs(diff)<1.7;k[22]=abs(diff)>1.7&&me.s>8;
 k[4]=cmd<-.028;k[7]=cmd>.028;k[225]=0;
 update(.01,k);}
 printf("Carro %d Etapa %d: %d portais em %.1fs, vitoria %d, x %.1f z %.1f\n",C,i+1,me.goal,elapsed,won,me.p.x,me.p.z);
 assert(won);}
}
 C=1;
 start(3);me.s=25;k[26]=k[44]=k[7]=1;k[4]=0;
 for(int j=0;j<40;j++)update(.01,k);
 assert(score>0);key(16);key(8);assert(data1.manual&&gear>=2);
 elapsed=91;update(.01,k);assert(screen==5);
 start(2);cycle=110;update(.01,k);shot("chuva.ppm");
 C=4;cfgNow.wing=1;cfgNow.paint=0;cfgNow.accent=5;clearDynamics();photo=true;orbit=-.74;rangePhoto=5.1;altitude=1.36;me.p={68,2.5};sunMode=3;shot("noturna.ppm");
 wet=false;sunMode=1;orbit=2.58;shot("frente.ppm");photo=false;cam=0;
 data1.manual=0;start(0);me.p={76,4};wait1=0;me.s=31.5;engine=.79;gear=3;elapsed=4.91;shot("prova.ppm");
 int16_t mix[4096];mixState();audio(nullptr,(B*)mix,sizeof mix);assert(glGetError()==0);
 // Braking, camera and randomized steering checks.
 start(2);me.s=29;weather=1;B brakes[512]={};brakes[22]=1;
 for(int i=0;i<500&&me.s>0;i++)update(.01,brakes);
 float dry=me.p.x-23;start(2);me.s=29;weather=2;
 for(int i=0;i<500&&me.s>0;i++)update(.01,brakes);
 float soaked=me.p.x-23;assert(soaked>dry&&dry>20);
 printf("Frenagem 104 km/h, seco %.1fm, chuva %.1fm\n",dry,soaked);
 int oldCam=cam;key(59);assert(photo);
 float before=elapsed;update(.01,brakes);assert(elapsed==before);key(59);assert(!photo);key(6);assert(cam!=oldCam);
 start(2);srand(11);
 for(int i=0;i<45000;i++){
 if(i%37==0){
 k[26]=rand()%5!=0;k[22]=rand()%7==0;k[7]=rand()%3==0;k[4]=rand()%3==0;
 k[225]=rand()%3==0;k[44]=rand()%7==0;}
 if(i%3500==0){key(27);C=rand()%5;}
 update(.01,k);assert(isfinite(me.s)&&isfinite(me.a)&&abs(me.s)<105&&me.p.x>=-10&&me.p.x<=1810&&me.p.z>=-10&&me.p.z<=490);}
 printf("45000 passos de estresse: OK\n");
 remove(path.c_str());puts("OK");return 0;}
 U last=SDL_GetTicks(),tick=last;int frames=0;
 while(running){
 alignas(8) B e[64];
 while(SDL_PollEvent(e)){U type;__builtin_memcpy(&type,e,4);if(type==256)running=false;
 if(type==512&&e[12]==13&&screen==1&&!photo)menu(4);
 if(type==768&&!e[13]){int code;__builtin_memcpy(&code,e+16,4);key(code);}}
 U now=SDL_GetTicks();float dt=min(.12f,(now-last)*.001f);last=now;
 if(now-tick>=500){fps=frames*1000.f/(now-tick);tick=now;frames=0;}
 const B*k=SDL_GetKeyboardState(nullptr);
 while(dt>0){float step=min(.01f,dt);update(step,k);dt-=step;}
 mixState();
 int w,h;SDL_GL_GetDrawableSize(win,&w,&h);draw(w,h);SDL_GL_SwapWindow(win);frames++;
 U spent=SDL_GetTicks()-now;if(spent<8)SDL_Delay(8-spent);}
 settings(true);SDL_Quit();return 0;}
