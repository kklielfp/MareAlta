struct Button{int code,x,y,w,h;const char* label;int color;};
const Button driveKeys[]={
 {4,25,519,153,165,"<",white},{7,192,519,153,165,">",white},
 {44,25,395,153,106,"DRIFT",gold},{225,192,395,153,106,"NITRO",mint},
 {22,929,518,145,166,"FREIO",pink},{26,1088,396,167,288,"GÁS",mint},
 {6,361,23,110,67,"CÂM",white},{21,482,23,99,67,"FM",white},
 {27,713,23,107,67,"RESET",white},{41,831,23,118,67,"PAUSA",gold},
 {20,811,402,113,90,"M -",white},{8,940,402,122,90,"M +",white}};
const Button rigKeys[]={{19,361,325,115,58,"SOM",mint},{15,489,325,115,58,"RGB",pink}};
const Button torcidaKey={23,25,328,167,56,"TORCIDA",gold};
const Button photoKeys[]={
 {17,26,22,165,64,"HORÁRIO",gold},{25,208,22,144,64,"CLIMA",mint},
 {4,26,548,107,116,"<",white},{7,145,548,107,116,">",white},
 {26,1000,548,107,116,"+",mint},{22,1122,548,107,116,"-",mint},
 {20,26,424,107,106,"BAIXAR",white},{8,145,424,107,106,"SUBIR",white},
 {23,1000,424,107,106,"ALVO +",white},{10,1122,424,107,106,"ALVO -",white},
 {41,1080,20,164,64,"VOLTAR",mint}};
B buttons[512]={};
struct Finger{int key=0;bool movable=false;};
Finger fingers[32];
bool photoUI=true;
int docAction=0;
void clearTouch(){for(auto& p:fingers)p={};memset(buttons,0,sizeof buttons);}
bool inside(Button b,int x,int y){return x>=b.x-5&&x<b.x+b.w+5&&y>=b.y-5&&y<b.y+b.h+5;}
void button(Button b){
 bool on=buttons[b.code];int color=on?ink:b.color;
 rect(b.x,b.y,b.w,b.h,on?b.color:ink,on?.9:.73,5);
 rect(b.x,b.y+b.h-4,b.w,4,b.color,.87);
 float size=b.w>145&&strlen(b.label)==1?53:b.h>=150?29:b.w<110?17:b.h>=90?24:19;
 float len=0;for(const B* t=(const B*)b.label;*t;t++){int code=*t;if(code>=192){code=(code&3)*64+(t[1]&63);t++;}len+=widths[code]*size/31;}
 txt(b.x+(b.w-len)/2,b.y+b.h/2-size*.39,b.label,size,color,2);}
Button backBtn={41,1073,26,165,65,"VOLTAR",white};
Button importBtn={0,681,26,170,65,"IMPORTAR",gold},exportBtn={0,864,26,175,65,"EXPORTAR",mint};
void overlay(){
 if(atlas){button({41,1073,623,165,65,"VOLTAR",white});return;}
 if(screen==1){
 if(photo){if(photoUI){for(auto b:photoKeys)button(b);txt(358,655,"TOQUE NO CENTRO PARA OCULTAR",18,white);}return;}
 for(auto b:driveKeys)if(data1.manual||(b.code!=20&&b.code!=8))button(b);
 if(C==7&&cfgNow.wing)for(auto b:rigKeys)button(b);
 if(stadium)button(torcidaKey);else if(mode==2)button({43,26,328,166,56,"MAPA",mint});
 else if(mode<2&&!data1.manual)button({9,26,328,210,56,portalBrake?"ASSIST. SIM":"ASSIST. NÃO",white});
 if(full){button({44,1088,396,167,112,"DRIFT",gold});txt(1117,612,"AUTO",19,buttons[26]?ink:mint);}
 return;}
 if(screen!=0&&screen!=7)button(backBtn);
 if(screen==3){button(importBtn);button(exportBtn);}
 if(screen==4)button({59,33,432,334,57,"MODO FOTO",mint});
 if(screen==0)button({0,986,24,243,53,"ANDROID   /   0.4.0",mint});
 if(screen==2||screen==3){
 button({4,526,589,90,102,"<",white});button({7,1160,589,90,102,">",white});}}
void tap(int id,int action,int x,int y){
 if(id<0||id>=32)return;
 auto& finger=fingers[id];
 if(action==3){clearTouch();return;}
 if(action==1){finger={};return;}
 bool down=action==0;
 if(down)finger={};
 if(!down&&!finger.movable)return;
 if(atlas){
 if(x>1065&&y>612)key(41);
 else if(down&&y>=311&&y<608){selectedSite=(x>=631?9:0)+clamp((y-311)/33,0,8);key(40);}
 return;}
 if(screen==1){
 if(photo){
 if(!photoUI){photoUI=true;return;}
 for(auto b:photoKeys)if(inside(b,x,y)){if(b.code==41||b.code==17||b.code==25){if(down)key(b.code);}else finger={b.code,true};return;}
 if(down)photoUI=false;
 finger.key=0;return;}
 if(full&&x>=1083&&x<=1260&&y>=391&&y<511){finger={44,true};return;}
 if(down&&C==7&&cfgNow.wing)for(auto b:rigKeys)if(inside(b,x,y)){key(b.code);return;}
 if(down&&stadium&&inside(torcidaKey,x,y)){key(23);return;}
 if(down&&!stadium&&x<344&&y>=180&&y<388){key(mode==2?43:9);return;}
 for(auto b:driveKeys)if(inside(b,x,y)&&(data1.manual||(b.code!=8&&b.code!=20))){
 if(b.code==4||b.code==7||b.code==26||b.code==22||b.code==44||b.code==225)finger={b.code,true};
 else if(down){if(b.code==41||b.code==27)clearTouch();key(b.code);}
 return;}
 finger.key=0;return;}
 if(!down)return;
 if(screen==7){if(y>=530&&y<=610&&x>=67&&x<982){sel=(x-67)/305;key(40);}return;}
 if(screen!=0&&inside(backBtn,x,y)){key(41);return;}
 if(screen==6){
 if(x>=45&&x<429&&y>=135&&y<519){cell=(y-135)/48*8+(x-45)/48;key(cfgNow.art[cell]==pen+1?27:44);}
 else if(y>520&&y<591)pen=clamp((x-45)/48,0,7);
 else if(y>630)key(41);
 return;}
 if(screen==3&&inside(importBtn,x,y)){docAction=1;return;}
 if(screen==3&&inside(exportBtn,x,y)){docAction=2;return;}
 if(screen==4&&x<420&&y>=426&&y<500){menu(1);key(59);photoUI=true;return;}
 if((screen==2||screen==3)&&y>=573&&x>=490){
 if(x<641||x>1110)key(x<641?4:7);return;}
 if(x>425)return;
 int top=screen==0?248:screen==2?194:screen==3?198:277;
 int step=screen==0?39:screen==2?44:50;
 int n=screen==0?10:screen==2?10:screen==3?9:screen==4?3:2;
 if(y>=top-11&&y<top-11+step*n){sel=(y-top+11)/step;key(40);}}
static_assert(sizeof(Save)==772);
bool loadSave(const void *ptr,int size){
 if(size!=584&&size!=676&&size!=772)return false;
 Save s;memcpy(&s,ptr,size);
 if(unsigned(s.car)>=(size==584?6u:size==676?7u:8u)||unsigned(s.stage)>100000||unsigned(s.cash)>1000000000||unsigned(s.manual)>1||s.visits>allSites||unsigned(s.qualified)>1||!isfinite(s.royal)||s.royal<0||s.royal>86400||unsigned(s.unlocked)>1)return false;
 auto valid=[](const Custom&t){
 if(unsigned(t.pattern)>3||unsigned(t.paint)>7||unsigned(t.accent)>7||unsigned(t.motor)>3||unsigned(t.tires)>3||unsigned(t.rims)>1||unsigned(t.wing)>1)return false;
 for(B i:t.art)if(i>8)return false;
 return true;};
 for(auto&t:s.cfg)if(!valid(t))return false;
 if(!valid(s.brasilia)||!valid(s.hilux))return false;
 s.unlocked=s.visits==allSites;if(s.car==7&&!s.unlocked)return false;
 data1=s;bestTimes[3]=s.royal;return true;
}
void restore(string root){
 path=root+"/mare-v5";settingsFile=path+".ajustes";
 for(auto name:{path,root+"/mare-v3"}){
  FILE*f=fopen(name.c_str(),"rb");if(!f)continue;
  B raw[773];int n=fread(raw,1,sizeof raw,f);fclose(f);
  if(loadSave(raw,n)){
   settingsFile=name+".ajustes";settings(false);settingsFile=path+".ajustes";
   if(name!=path){save();settings(true);}
  }break;
 }
 station=radio;
 static bool initialized=false;
 if(!initialized){
  grave::init();stands::baseDir=root+"/";stands::load();
  localSky.init(U(chrono::steady_clock::now().time_since_epoch().count()));
  arena::matchSeed=localSky.seed^0xf0cace01u;rng06.seed(localSky.seed);
  initialized=true;}
}
void setupGame(){
 arena::ready=false;memset(arena::built,0,sizeof arena::built);oldW=oldH=0;memset(loaded,0,sizeof loaded);
 mobileGL::setup();glEnable(3042);glBlendFunc(770,771);font();initRender();city();clearTouch();}
void frame(int w,int h,float dt){
 memset(buttons,0,sizeof buttons);
 for(auto f:fingers)if(f.key)buttons[f.key]=1;
 if(screen==1&&!photo&&!atlas&&full&&!buttons[22]&&!buttons[44])buttons[26]=1;
 if(buttons[22])buttons[26]=0;
 while(dt>0){float step=min(.01f,dt);update(step,buttons);dt-=step;}
 if(screen!=1||atlas)clearTouch();
 mixState();draw(w,h);overlay();mobileGL::flush();}

