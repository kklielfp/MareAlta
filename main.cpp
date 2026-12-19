#include "api.h"
#include <chrono>
#include <random>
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
struct Driver {Pt p;float a=0,s=0;int goal=0;bool large=false,pickup=false;};
Driver me;vector<Driver> bots(3),traffic(20);
vector<Pt> route;
int palette[]={0xf63639,0x129cff,0xffac13,0x28ddb0,0xeaeefa,0x333947,0xb363fa,0xff478c};
const char* names[]={"CAJU 1.0","BRISA GT","SERTÃO RS","ATLÂNTICO 6","FÊNIX V10","UNO 1.0","BRASÍLIA 1600","HILUX 4X4"};
struct Custom {int paint,accent,pattern,wing,motor,tires,rims;B art[64]={};};
struct Save{int cash=1800,stage=0,car=0,manual=0,best=0;Custom cfg[6]={{2,5},{1,4},{0,5},{4,0},{6,3},{4,5,0,1}};unsigned visits=0;int qualified=0;float royal=0;Custom brasilia{2,5},hilux{4,0,0,1};int unlocked=0;} data1;
#define C data1.car
#define cfgNow (C==7?data1.hilux:C==6 ? data1.brasilia : data1.cfg[C])
int rgb(int p){return palette[p%8];}
#include "render.hpp"
extern float clock1;
#include "carros.hpp"
extern int quality;extern float clock1;
#include "city.hpp"
int pen=0,cell=0;
int screen=0,sel=0,mode=0,cam=0,quality=1,weather=0,radio=1,gear=1,score=0;
bool stadium=false,running=true,boost=false,drift=false,won=false,full=false;
float clock1=0,elapsed=0,nitro=1,steer=0,slide=0,spin=0,wait1=0,msgtime=0,fps=0;
double cycle=0;
string message,path;
P win;
#include "state.hpp"
#include "clima.hpp"
constexpr U allSites=(1u<<totalSites)-1;
bool discovered(){return (data1.visits&allSites)==allSites;}
void save(){
 string tmp=path+".novo";FILE*f=fopen(tmp.c_str(),"wb");
 if(!f)return;
 bool ok=fwrite(&data1,sizeof data1,1,f)==1;
 if(fclose(f)==0&&ok)rename(tmp.c_str(),path.c_str());}
// Keep the v3 prefix byte-for-byte. Never overwrite an older save on import.
static_assert(__builtin_offsetof(Save,brasilia)==584);
bool loadProgress(){
 for(int version:{5,4,3,1}){
  string file=path.substr(0,path.size()-1)+to_string(version);
  FILE*f=fopen(file.c_str(),"rb");if(!f)continue;
  Save s;
  size_t size=version==5?sizeof(Save):version==4?__builtin_offsetof(Save,hilux):version==1?5*sizeof(int)+5*sizeof(Custom):584;
  bool ok=fread(&s,1,size,f)==size;
  fclose(f);
  auto validCfg=[](const Custom&t){
   return unsigned(t.pattern)<4&&unsigned(t.paint)<8&&unsigned(t.accent)<8&&unsigned(t.motor)<4&&unsigned(t.tires)<4;
  };
  for(auto&t:s.cfg)ok=ok&&validCfg(t);
  if(!ok||!validCfg(s.brasilia)||!validCfg(s.hilux)||unsigned(s.car)>=(version==5?8u:version==4?7u:version==1?5u:6u)||unsigned(s.stage)>=100000||unsigned(s.cash)>=1000000000)return false;
  data1=s;if(discovered())data1.unlocked=1;if(C==7&&!data1.unlocked)C=0;bestTimes[3]=s.royal;
  if(version!=5){settingsFile=file+".ajustes";settings(false);settingsFile=path+".ajustes";settings(true);save();}
  return true;
 }
 return false;
}
void note(string s){message=s;msgtime=2;}
void menu(int n){screen=n;sel=0;}
bool royal=false,atlas=false,telemetry=false;
int rssMB=0;
int destination=0,selectedSite=0;
Pt grid;
void reset(){clearDynamics();me={{23,3}};gear=1;steer=slide=0;}
void finish(bool);
void contact(Driver&);
float angle(float);
#include "circuito.hpp"
static mt19937 rng06;
void rollCar(Driver &t){
 t.pickup=false;
 if(t.large||uniform_int_distribution<int>(1,100)(rng06)!=1)return;
 for(const auto &other:traffic)if(other.pickup)return;
 t.pickup=true;t.s=42;
}
void start(int m){
 if(m>=5&&!data1.qualified){note("VENÇA O REI DA ORLA");return;}
 stadium=m>=5;
 bool arenaRace=m==5;
 if(stadium)m=arenaRace?0:2;
 atlas=false;
 royal=m==4;
 if(royal&&legendary()){royal=false;note("RETIRE A ESCADA NA GARAGEM");return;}
 if(royal)m=0;
 tracks.clear();combo=1;chain=0;driftPoints=0;photo=false;hud=true;mode=m;screen=1;reset();score=0;msgtime=elapsed=spin=0;nitro=1;won=false;
 if(stadium){raceID=4;arena::spawn();wait1=arenaRace?3:0;return;}
 int stage=m==1?data1.stage%3:0;
 raceID=stage;float x=stage==0?900:stage==1?1440:1800,z=stage==0?240:480;
 route={{x,3},{x-3,z-3},{3,z-3},{3,3}};
 if(stage==1)route={{x,3},{x-3,237},{723,237},{723,477},{3,477},{3,3}};
 if(stage==2)route={{x,3},{1797,477},{1077,477},{1077,123},{543,123},{543,477},{3,477},{3,3}};
 if(royal){
 raceID=3;route={{5403,-3},{5403,117},{4143,117},{4143,3},{241,3}};
 me.p={6080,-3};me.a=pi;}
 grid=me.p;
 bots.resize(royal?5:3);
 for(int i=0;i<(int)bots.size();i++)bots[i]={{float(17-i*6),float(i%2?-4:6)}};
 if(royal)for(int i=0;i<5;i++)bots[i]={{float(6086+5*i),float(i%2?4:-5)},pi};
 traffic.resize(98);
 for(int i=0;i<20;i++)traffic[i]={{float(115+i%4*430+(i/4)*21),float(i/4*120+(i%2?7:-7))},i%2?0.f:pi,10.f+i%6};
 for(int i=20;i<98;i++){
 int row=(i-20)%5;
 float x=1940+float(((i-20)/5)*411+row*37);
 traffic[i]={{x,float(row*120+(i%2?7:-7))},i%2?0.f:pi,10.f+i%6};}
 for(int k:{21,37,53,64})traffic[k].large=true;
 for(auto&t:traffic)rollCar(t);
 wait1=m<2?3:0;}
void finish(bool ok){
 if(ok&&mode<2&&(bestTimes[raceID]==0||bestTimes[raceID]>elapsed)){bestTimes[raceID]=elapsed;settings(true);}
 won=ok;int prize=stadium&&ok?3200:mode==3?score/20:ok?(mode==1?1800:800):200;
 if(royal){data1.royal=bestTimes[3];if(ok&&elapsed<210){if(!data1.qualified)prize+=4000;data1.qualified=1;}}
 data1.cash+=prize;if(ok&&mode==1)data1.stage++;
 data1.best=max(score,data1.best);save();message="+ R$ "+to_string(prize);menu(5);}
float angle(float a){return remainder(a,2*pi);}
#include "dynamics.hpp"
#include "transito.hpp"
void update(float dt,const B*k){
 clock1+=dt;msgtime-=dt;
 if(screen!=1||atlas)return;
 if(photo){
 aim=clamp(aim+dt*(k[23]-k[10])*1.8f,-1.f,6.f);
 orbit+=dt*(k[7]-k[4])*1.3;
 rangePhoto=clamp(rangePhoto+dt*(k[22]-k[26])*3.f,3.6f,14.f);
 altitude=clamp(altitude+dt*(k[8]-k[20])*2.f,.43f,5.f);return;}
 if(wait1>0){wait1-=dt;return;}
 elapsed+=dt;cycle=fmod(cycle+dt,600.f);
 if(weather==0)localSky.step(dt,sunLevel(cycle,sunMode));
 if(stadium)arena::tick(dt);
 drive(dt,k);
 if(stadium){arena::race(dt);return;}
 Pt p=me.p;
 if(mode==2)for(int k=0;k<totalSites;k++){
 auto loc=sights[k];
 if(!(data1.visits&(1u<<k))&&dist(p,{loc.x,loc.z})<32){
 data1.visits|=1u<<k;data1.cash+=250;
 if(discovered()&&!data1.unlocked){data1.unlocked=1;note("HILUX 4X4 DESBLOQUEADA!");msgtime=5;}
 else note(string(loc.name)+"  + R$ 250");
 save();}}
 
 int ti=0;
 for(auto&t:traffic){
 float target=flowSpeed(t,t.pickup?42:11+ti%6);ti++;
 t.s+=target<t.s?max(-9.f*dt,target-t.s):(target-t.s)*dt*.67;
 t.p.x+=cos(t.a)*t.s*dt;
 if(t.p.x>X+5){t.p.x=-5;rollCar(t);t.s=t.pickup?42:12;}
 if(t.p.x<-5){t.p.x=X+5;rollCar(t);t.s=t.pickup?42:12;}
 if((ti>8&&ti<=12)||(ti>20&&(ti-21)%5==2)){
 t.p.z=240+(cos(t.a)>0?7:-7)+bend(t.p.x);}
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
 bot.s=min(bot.s+dt*7,min((royal?32.f:21.f)+i*1.45f+(mode?data1.stage%3*2:0)+difficulty*3.5f,7+d*.28f));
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
 if(atlas){
 if(b==41||b==43){atlas=false;return;}
 selectedSite=(selectedSite+totalSites+(b==22||b==81||b==7)-(b==26||b==82||b==4))%totalSites;
 if(enter){auto dest=sights[selectedSite];if(screen==0)start(2);
 destination=selectedSite;reset();me.p={dest.x-42,dest.z+3+bend(dest.x-42)*(dest.z==240)};tracks.clear();
 atlas=false;note(dest.name);}
 return;}
 if(!stadium&&screen==1&&mode==2&&!photo&&b==43){selectedSite=destination;atlas=true;return;}
 if(screen==1&&b==59){photo=!photo;orbit=me.a-.83;aim=.73;return;}
 if(photo){if(esc)photo=false;else if(b==17)sunMode=(sunMode+1)%4;else if(b==25)weather=(weather+1)%3;return;}
 if(screen==1&&b==60){telemetry=!telemetry;return;}
 if(screen==1&&b==11){hud=!hud;return;}
 if(b==23&&stadium&&screen==1){
  if(!stands::available){note("BATUCADA SINTÉTICA");return;}
  stands::enabled=!stands::enabled;
  note(stands::enabled?"TORCIDAS  /  8 BITS":"TORCIDAS  /  SINTÉTICO");return;}
 if(screen==1&&C==7&&cfgNow.wing){
 if(b==19){soundWall=!soundWall;note(soundWall?"PAREDÃO LIGADO":"PAREDÃO DESLIGADO");return;}
 if(b==15){rgbMode=(rgbMode+1)%4;note(rgbMode?"RGB  /  COR "+to_string(rgbMode):"RGB  /  CICLO");return;}}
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
 if(b==9&&mode<2){
 if(data1.manual){note("CÂMBIO MANUAL: SEM ASSISTÊNCIA");return;}
 portalBrake=!portalBrake;settings(true);
 note(portalBrake?"FREIO NOS PORTAIS LIGADO":"FREIO NOS PORTAIS DESLIGADO");return;}
 if(b==16){data1.manual^=1;save();note(data1.manual?"MANUAL":"AUTOMÁTICO");}
 if(data1.manual&&(b==8||b==20)){gear=clamp(gear+(b==8)-(b==20),1,6);shiftTime=.125;}
 if(b==27){
 if(stadium){arena::recover();return;}
 Pt p=me.p;int g=me.goal;
 reset();me.goal=g;
 if((park(p.x)||duneRoad(p.x))&&abs(p.z-240)<45){me.p={p.x,240+bend(p.x)};}else if(abs(remainder(p.z,120.f))<10){me.p={clamp(p.x,4.f,float(X-4)),round(p.z/120)*120+3};me.a=mode<2&&route[g].x<p.x?pi:0;}
 else{me.p={round(p.x/180)*180+3,clamp(p.z,4.f,476.f)};me.a=mode<2&&route[g].z<p.z?-pi/2:pi/2;}}
 return;}
 if(esc){if(screen==0){running=false;return;}menu(screen==4?1:0);return;}
 int count=screen==7?3:screen==0?10:screen==2?10:screen==3?9:screen==4?3:2;
 sel=(sel+count+(b==22||b==81)-(b==26||b==82))%count;
 int d=(b==7||b==79)-(b==4||b==80);
 if(screen==7&&d){sel=(sel+3+d)%3;return;}
 if(!enter&&!d)return;
 if(!d)d=1;
 auto change=[&](int&n,int m){n=(n+d+m)%m;};
 if(!screen&&enter){
 if(sel<5)start(sel);
 else if(sel==5){if(data1.qualified)menu(7);else note("VENÇA O REI DA ORLA");}
 else if(sel==6){atlas=true;selectedSite=0;}
 else if(sel==9)running=false;
 else menu(sel-5);
 return;}
 if(screen==7&&enter){if(sel<2)start(5+sel);else menu(0);return;}
 if(screen==2){
 Custom&t=cfgNow;
 switch(sel){
 case 0:if(!data1.unlocked&&((C==6&&d>0)||(C==0&&d<0)))note("HILUX  /  VISITE OS 18 PONTOS");change(C,data1.unlocked?8:7);break;case 1:change(t.paint,8);break;case 2:change(t.pattern,4);break;
 case 3:change(t.accent,8);break;case 4:t.rims^=1;break;case 5:t.wing^=1;break;
 case 6:case 7:if(enter){int&n=sel==6?t.motor:t.tires;if(n<3&&data1.cash>=600){data1.cash-=600;n++;note("INSTALADO");}else note(n==3?"NÍVEL MÁXIMO":"SALDO INSUFICIENTE");}break;
 case 8:menu(6);break;case 9:menu(0);break;}save();return;}
 if(screen==3){
 switch(sel){case 0:change(quality,3);resize();break;case 1:full=!full;resize();break;
 case 2:data1.manual^=1;save();break;case 3:change(weather,3);break;case 4:change(radio,4);station=radio;break;case 5:change(sunMode,4);break;case 6:change(difficulty,3);break;case 7:portalBrake=!portalBrake;break;case 8:menu(0);}settings(true);return;}
 if(screen>=4&&enter){if(screen==4&&!sel)menu(1);else if(sel==(screen==4?1:0))start(stadium?(mode==2?6:5):royal?4:mode);else menu(0);}}
void ortho(){glDisable(2929);glDisable(2912);glMatrixMode(5889);glLoadIdentity();glOrtho(0,1280,720,0,-1,1);glMatrixMode(5888);glLoadIdentity();}
void disk(float x,float y,float r,int c,float a=1){
 col(c,a);glBegin(6);v(x,y);for(int i=0;i<=48;i++)v(x+r*cos(i*pi/24),y+r*sin(i*pi/24));glEnd();}
#include "cockpit.hpp"
#include "scene.hpp"
string num(int i){return to_string(i);}
const char* modes[]={"CORRIDA RÁPIDA","CARREIRA","ROLÊ LIVRE","DRIFT  /  90 S"};
#include "painel.hpp"
void ui(){
 if(atlas){drawAtlas();return;}
 if(screen==7){stadiumMenu();return;}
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
 if(main1)rows={modes[0],modes[1],modes[2],modes[3],"REI DA ORLA",data1.qualified?"CASTELÃO":"CASTELÃO   /   BLOQUEADO","MAPA DA ORLA","GARAGEM","AJUSTES","SAIR"};
 if(garage){
 Custom t=cfgNow;string pats[]={"LISA","DUPLA","LATERAL","LARGA"};
 rows={names[C],"COR BASE    "+num(t.paint+1),"PINTURA    "+pats[t.pattern],"CONTRASTE    "+num(t.accent+1),t.rims?"RODAS COLORIDAS":"RODAS PRATA",C==7?(t.wing?"PAREDÃO    SIM":"PAREDÃO    NÃO"):C==5?(t.wing?"ESCADA    SIM":"ESCADA    NÃO"):(t.wing?"AEROFÓLIO    SIM":"AEROFÓLIO    NÃO"),"MOTOR    "+num(t.motor)+"/3","PNEUS    "+num(t.tires)+"/3","DESENHAR TETO","VOLTAR"};
 txt(44,145,"R$ "+num(data1.cash)+"    /    PEÇA R$ 600",18,gold);}
 if(screen==3)rows={qualities[quality],full?"TELA CHEIA":"JANELA",data1.manual?"MANUAL":"AUTOMÁTICO",climates[weather],radios[radio],string("LUZ    ")+hours[sunMode],string("IA    ")+levels[difficulty],portalBrake?"FREIO PORTAL   SIM":"FREIO PORTAL   NÃO","VOLTAR"};
 if(screen==4)rows={"CONTINUAR","REINICIAR","MENU"};
 if(screen==5){rows={"JOGAR DE NOVO","MENU"};txt(42,164,message,28,gold);txt(42,209,mode==3?num(score)+" PTS":num(elapsed)+" SEGUNDOS",22);}
 for(int i=0;i<(int)rows.size();i++){
 int y=(main1?248:garage?194:screen==3?198:277)+i*(main1?39:garage?44:50);
 if(i==sel)rect(34,y-10,334,main1?38:41,mint,1,9);
 txt(53,y,rows[i],21,i==sel?ink:white,3);}
 txt(38,659,screen==3?"A D  AJUSTAR    /    ESC":"W S  /  ENTER  /  ESC",17,mint);
 glBegin(7);col(ink,0);v(498,560);v(1280,560);col(ink,.9);v(1280,720);v(498,720);glEnd();
 txt(664,610,string(legendary()?"UNO COM ESCADA":names[C])+"    /    ETAPA "+num(data1.stage%3+1)+" DE 3",23,gold,4);
 if(garage){txt(664,577,num(activeMotor().kw*(1+cfgNow.motor*.129)*1.36)+" CV    /    "+num(activeMotor().mass)+" KG    /    "+num(specs[C].cylinders)+" CILINDROS",17,mint);}
 if(main1){rect(1080,31,132,41,ink,.90,10);txt(1112,43,"v0.6.1",18,mint,2);}
 if(main1&&sel==5){
  rect(480,455,800,117,ink,.93,18);
  txt(522,475,"CASTELÃO   /   CLÁSSICO-REI",25,mint,3);
  txt(522,514,data1.qualified?"Circuito de duas voltas e rolê livre":"Vença o Rei da Orla em menos de 03:30.00",19);
  txt(522,545,data1.qualified?"ENTER   /   ESCOLHER MODO":"DESBLOQUEIO NA BEIRA-MAR",16,gold);
 }
 if(main1&&sel==4){rect(480,455,800,117,ink,.92,18);
 txt(522,475,"REI DA ORLA    /    PRAIA DO FUTURO > IRACEMA",23,mint,3);
 txt(522,511,"Vença em menos de 03:30.00, sem a escada.",19);
 txt(522,542,data1.qualified?"CLASSIFICADO PARA O CASTELÃO":"BÔNUS ÚNICO    R$ 4.000",17,gold);}
 if(screen==5&&stadium)txt(528,148,"CLÁSSICO-REI    /    "+tempo(elapsed),24,mint);
 if(screen==5&&royal)txt(532,146,won&&elapsed<210?"CLASSIFICADO PARA O CASTELÃO":"META    1º LUGAR EM MENOS DE 03:30.00",23,gold);
 if(garage&&C==7)txt(666,535,cfgNow.wing?"P   SOM    /    L   RGB":"CAÇAMBA LIVRE",20,mint);
 if(garage&&C==5)txt(666,535,legendary()?"ESCADA EQUIPADA    /    420 KM/H":"SEM ESCADA    /    155 KM/H",21,white,3);
 txt(664,650,garage?"A D   PERSONALIZAR      ENTER   INSTALAR":"WASD   GUIAR     SHIFT   NITRO     ESPAÇO   DRIFT",18);
 }else{
 panel();
 if(hud&&!photo&&telemetry){rect(969,151,285,46,ink,.9);txt(979,165,"RSS "+num(rssMB)+" MiB   /   "+num(widthPx)+"x"+num(heightPx),15,mint);}}
 if(photo||(!hud&&screen==1))return;
 if(msgtime>0&&screen!=5&&message.find("R$ ")!=0){rect(440,185,500,45,ink,.88,9);txt(466,196,message,21,mint);}}
void draw(int w,int h){widthPx=w;heightPx=h;glViewport(0,0,w,h);scene();ui();}
void shot(string file){
 if(getenv("SEM_CAPTURAS"))return;
 draw(1280,720);static B pixels[720][1280*3];glReadPixels(0,0,1280,720,6407,5121,pixels);
 FILE*f=fopen(file.c_str(),"wb");assert(f);fprintf(f,"P6\n1280 720\n255\n");for(int i=719;i>=0;i--)fwrite(pixels[i],1,3840,f);fclose(f);}
#include "validacao.hpp"
#include "test04.hpp"
#include "teste_som.hpp"
#include "test05.hpp"
#include "test06.hpp"
int main(int argc,char**argv){
 bool test=argc>1&&string(argv[1])=="--teste";
 path=string(getenv("HOME")?getenv("HOME"):".")+"/.mare-alta-v5";
 U dev=0;grave::init();stands::load();
 if(test){
 path="teste-v3.tmp";setenv("EGL_PLATFORM","surfaceless",1);
 P display=eglGetDisplay(nullptr),config;int n,attr[]={12339,1,12352,8,12325,24,12344},size[]={12375,1280,12374,720,12344};
 assert(eglInitialize(display,nullptr,nullptr)&&eglBindAPI(12450)&&eglChooseConfig(display,attr,&config,1,&n)&&n);
 P surface=eglCreatePbufferSurface(display,config,size);
 assert(eglMakeCurrent(display,surface,surface,eglCreateContext(display,config,nullptr,nullptr)));
 }else{
 loadProgress();
 settingsFile=path+".ajustes";settings(false);station=radio;
 if(SDL_Init(32)){puts(SDL_GetError());return 1;}
 win=SDL_CreateWindow("Maré Alta / Fortaleza",0x2fff0000,0x2fff0000,960,540,2|4);
 if(!win||!SDL_GL_CreateContext(win)){puts(SDL_GetError());return 1;}
 resize();SDL_GL_SetSwapInterval(1);
 SDL_Init(16);Audio spec={44100,32784,2,0,1024,0,0,audio,nullptr};dev=SDL_OpenAudioDevice(nullptr,0,&spec,nullptr,0);if(dev)SDL_PauseAudioDevice(dev,0);}
 localSky.init(test?42u:U(chrono::steady_clock::now().time_since_epoch().count()));
 rng06.seed(localSky.seed);arena::matchSeed=localSky.seed^0xf0cace01u;
 glEnable(3042);glBlendFunc(770,771);font();initRender();city();
 if(test){
 assert(!portalBrake);
 settingsFile=path+".ajustes";
 FILE*legacyPrefs=fopen(settingsFile.c_str(),"w");assert(legacyPrefs);
 fprintf(legacyPrefs,"1 0 0 1 1 0 0 0 0\n");fclose(legacyPrefs);
 settings(false);assert(!portalBrake);
 B gas[512]={};gas[26]=1;
 for(int event:{0,1,4}){
 auto approach=[&](bool near){
 start(event);wait1=0;gear=6;me.s=40;
 Pt q=route.front();me.p={q.x-(near?30.f:300.f)*cos(me.a),q.z};
 drive(.01,gas);return me.s;};
 float farSpeed=approach(false),nearSpeed=approach(true);
 assert(!braking&&nearSpeed==farSpeed&&!data1.manual);
 key(9);assert(portalBrake);portalBrake=false;settings(false);assert(portalBrake);
 float assisted=approach(true);assert(braking&&assisted<nearSpeed);
 key(9);portalBrake=true;settings(false);assert(!portalBrake);
 printf("Evento %d, aproximacao sem freio igual a reta, toggle e persistencia OK\n",event);}
 menu(3);sel=7;shot("ajustes.ppm");key(40);assert(portalBrake);
 key(40);assert(!portalBrake);
 remove(settingsFile.c_str());settingsFile.clear();menu(0);msgtime=0;
 // Original test driver relies on assisted braking.
 weather=1;portalBrake=true;puts("Demais corridas automatizadas com assistencia ligada");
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
 start(2);weather=2;cycle=110;update(.01,k);shot("chuva.ppm");
 C=4;cfgNow.wing=1;cfgNow.paint=0;cfgNow.accent=5;clearDynamics();photo=true;orbit=-.74;rangePhoto=5.1;altitude=1.36;me.p={68,2.5};sunMode=3;shot("noturna.ppm");
 weather=1;sunMode=1;orbit=2.58;shot("frente.ppm");photo=false;cam=0;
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
 update(.01,k);assert(isfinite(me.s)&&isfinite(me.a)&&abs(me.s)<105&&me.p.x>=-10&&me.p.x<=X+10&&me.p.z>=-10&&me.p.z<=490);}
 printf("45000 passos de estresse: OK\n");
 validateExpansion();validate04();validateSound();validate05();validate06();remove(path.c_str());puts("OK");return 0;}
 U last=SDL_GetTicks(),tick=last;int frames=0;
 while(running){
 alignas(8) B e[64];
 while(SDL_PollEvent(e)){U type;__builtin_memcpy(&type,e,4);if(type==256)running=false;
 if(type==512&&e[12]==13&&screen==1&&!photo&&!atlas)menu(4);
 if(type==768&&!e[13]){int code;__builtin_memcpy(&code,e+16,4);key(code);}}
 U now=SDL_GetTicks();float dt=min(.12f,(now-last)*.001f);last=now;
 if(now-tick>=500){
 if(telemetry){FILE*stats=fopen("/proc/self/status","r");if(stats){char line[160];int kb;
 while(fgets(line,sizeof line,stats))if(sscanf(line,"VmRSS: %d",&kb)==1)rssMB=kb/1024;
 fclose(stats);}}
 fps=frames*1000.f/(now-tick);tick=now;frames=0;}
 const B*k=SDL_GetKeyboardState(nullptr);
 while(dt>0){float step=min(.01f,dt);update(step,k);dt-=step;}
 mixState();
 if(!dev)beatMillis=int(fmod(clock1,.45)*1000);
 int w,h;SDL_GL_GetDrawableSize(win,&w,&h);draw(w,h);SDL_GL_SwapWindow(win);frames++;
 U spent=SDL_GetTicks()-now;if(spent<8)SDL_Delay(8-spent);}
 settings(true);SDL_Quit();return 0;}
