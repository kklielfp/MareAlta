string tempo(float sec){
 char buf[48];int t=int(sec*100);
 snprintf(buf,sizeof buf,"%02d:%02d.%02d",t/6000,t/100%60,t%100);return buf;}
void fade(float y,float h,float a,float b){
 glBegin(7);col(0x020711,a);v(0,y);v(1280,y);col(0x020711,b);v(1280,y+h);v(0,y+h);glEnd();}
#include "arquibancada.hpp"
void panel(){
 if(!hud||photo)return;
 int pos=1;
 if(stadium&&mode<2){for(auto s:arena::pos)if(s>arena::player)pos++;}
 else if(mode<2){
 for(auto t:bots)if(t.goal>me.goal||(t.goal==me.goal&&dist(t.p,route[me.goal])<dist(me.p,route[me.goal])))pos++;}
 fade(0,164,.77,0);fade(536,184,0,.69);
 rect(33,33,5,74,mint,1,0);
 txt(52,34,stadium?(mode==2?"ROLÊ LIVRE":"CLÁSSICO-REI"):royal?"REI DA ORLA":modes[mode],17,mint,2);
 txt(49,58,mode<2?num(pos)+"º":num(score),42,white,5);
 if(mode<2){txt(118,73,(stadium||royal)?"/ 6":"/ 4",22,0xbbcbd3,2);txt(201,66,"PORTAL",13,0xbcced6);txt(201,84,stadium?num(1+me.goal%arena::checkpoints)+" / 8":num(me.goal+1)+"  /  "+num(route.size()),19,white);}
 else txt(52,108,mode==3?"META  3.500 PTS":"PONTOS DE DRIFT",14);
 txt(1011,36,mode==3?"RESTANTE":"TEMPO",13,mint);
 txt(1009,55,tempo(mode==3?max(90.f-elapsed,0.f):elapsed),31,white,3);
 string status=(fps>0?num(fps)+" FPS  /  ":string(""))+skyNow().label()+"  /  "+radios[radio];
 txt(1010,96,status,status.size()>30?11.5f:13.f,0xe0ebf6);
 if(mode<2&&bestTimes[raceID]>0)txt(1010,118,"RECORDE    "+tempo(bestTimes[raceID]),14,gold);
 if(telemetry){
  auto w=skyNow();
  rect(958,201,299,40,ink,.85);
  txt(973,212,"CHUVA "+num(w.rain*100)+"%   /   PISTA "+num(w.water*100)+"%",15,mint);
 }
 if(stadium)matchHUD();
 else{
 if(mode==2){
 txt(48,139,"TAB   MAPA   /   "+num(__builtin_popcount(data1.visits))+" DE 18",15,mint);
 }else if(royal)txt(48,133,"META   < 03:30.00",18,gold);
 // Race map
 rect(34,537,304,143,ink,.79);
 txt(50,549,area(me.p),16,white,2);
 txt(303,550,"N",14,mint);rect(49,577,270,6,0x278fbb);
 for(int i=0;i<=4;i++)rect(49,586+i*19,271,2,0x61758a);
 for(int i=0;i<=blocks;i++)rect(49+i*270.f/blocks,586,2,77,0x61758a);
 auto mx=[](Pt p){return 50+p.x*270.f/X;};auto my=[](Pt p){return 587+p.z*(76.f/480);};
 if(mode==2)for(int i=0;i<totalSites;i++){
 Pt h={sights[i].x,sights[i].z};disk(mx(h),my(h),3.2,data1.visits&(1u<<i)?mint:gold);}
 if(mode<2){
 Pt q=route[me.goal],prev=grid;
 for(int i=0;i<(int)route.size();i++){
 auto node=route[i];
 if(i>=me.goal){
 float x=mx(prev),y=my(prev),dx=mx(node)-x,dy=my(node)-y;
 glPushMatrix();glTranslatef(x,y,0);glRotatef(atan2(dy,dx)*180/pi,0,0,1);
 rect(0,-1.6,hypot(dx,dy),3.2,mint,i==me.goal?1:.42);pop();}
 prev=node;}
 disk(mx(q),my(q),6,mint);for(auto t:bots)disk(mx(t.p),my(t.p),3.4,gold);
 Pt via=q;
 if(abs(q.z-me.p.z)>14&&abs(q.x-me.p.x)>14){
 if(abs(remainder(me.p.z,120.f))<10)via.z=me.p.z;else via.x=me.p.x;}
 float a=angle(atan2(via.z-me.p.z,via.x-me.p.x)-me.a);
 disk(640,55,30,ink,.75);
 glPushMatrix();glTranslatef(640,55,0);glRotatef(a*180/pi,0,0,1);col(mint);glBegin(4);v(0,-20);v(15,15);v(0,7);v(0,-20);v(-15,15);v(0,7);glEnd();pop();
 string meters=num(dist(me.p,q))+" m";txt(641-meters.size()*6,94,meters,18);
 if(dist(me.p,q)<122&&me.goal+1<int(route.size())){
 Pt next=route[me.goal+1];float cross=cos(me.a)*(next.z-q.z)-sin(me.a)*(next.x-q.x);
 rect(525,135,230,38,ink,.84,10);txt(554,143,cross>0?"DIREITA    [ D ]":"ESQUERDA  [ A ]",19,gold);}}
 glPushMatrix();glTranslatef(mx(me.p),my(me.p),0);glRotatef(me.a*180/pi,0,0,1);
 disk(0,0,7,ink);glBegin(4);col(white);v(9,0);v(-5,-6);v(-5,6);glEnd();pop();
 }
 // Tachometer and nitrous reserve
 float x=1126,y=590;
 disk(x,y,100,ink,.72);float from=2.62f,to=6.81f;
 band(x,y,106,9,from,to,0x37465a);
 band(x,y,106,9,from,from+(to-from)*min(1.f,engine),engine>.87?pink:white);
 band(x,y,114,4,6.14,to,pink);
 for(int i=0;i<=32;i++){float t=from+(to-from)*i/32;
 band(x,y,92,i%4?3:9,t,t+.018,white,.83);}
 string speed=num(abs(me.s)*3.6);
 txt(x-speed.size()*19-4,y-38,speed,55,white,6);
 txt(x-23,y+18,"KM/H",16,0xc6d9e8);
 rect(x-21,y-74,42,26,mint,1,5);
 txt(x-13,y-70,me.s<0?"R":(data1.manual?"M":"A")+num(gear),17,ink,1);
 for(int i=0;i<18;i++)rect(x-82+i*9,y+53,7,11,i<nitro*18?(boost?gold:mint):0x394655,1,3);
 txt(x-21,y+73,"N2O",14,mint);
 if(wait1>0)txt(602,225,num(ceil(wait1)),109,gold,15);
 if(chain>0){rect(493,610,294,46,ink,.85,12);txt(515,620,num(score)+"  PTS    × "+num(int(combo*10)/10)+","+num(int(combo*10)%10),23,gold,3);}
 if(elapsed<6&&cam==0&&chain<=0)txt(399,678,"SHIFT  NITRO    /    ESPAÇO  DRIFT    /    C  CÂMERA",16);
}
void drawAtlas(){
 rect(0,0,1280,720,0x060e1b,.96);txt(63,44,"GUIA DA ORLA",44,white,6);
 txt(67,106,"FORTALEZA    /    8,64 KM                                      R$ 250 POR DESCOBERTA",18,mint);
 txt(980,63,num(__builtin_popcount(data1.visits))+" / 18 VISITADOS",20,gold);
 rect(64,161,1150,38,0x15556d);
 txt(490,172,"OCEANO ATLÂNTICO",15,0x95e6f3);
 for(int i=0;i<=blocks;i++)rect(64+i*1149.f/blocks,211,2,95,0x344b64);
 for(int i=0;i<5;i++)rect(64,211+i*23.4,1150,2,0x49617c);
 for(int i=0;i<totalSites;i++){
 auto t=sights[i];float x=65+t.x*1149/X,y=212+t.z*.195;
 if(i==17){rect(x-1,y,2,55,gold);y+=55;}
 if(i==16)y+=9;
 if(i==selectedSite)disk(x,y,15,white);
 disk(x,y,12,selectedSite==i?mint:data1.visits&(1u<<i)?0x239d95:0xfabd5a);
 txt(x-(i<9?4:9),y-5,num(i+1),13,ink);
 float u=67+i/9*575,h=320+i%9*33;
 if(i==selectedSite)rect(u-5,h-9,538,33,mint,1,6);
 int c=i==selectedSite?ink:white;
 txt(u+11,h,num(i+1),17,c);txt(u+62,h,t.name,20,c);
 txt(u+404,h+3,data1.visits&(1u<<i)?"VISITADO":"EXPLORAR",14,i==selectedSite?ink:data1.visits&(1u<<i)?mint:gold);}
 txt(65,634,"W S   SELECIONAR       ENTER   VIAJAR       ESC   VOLTAR",19,mint);
 txt(65,672,"Explore os 18 pontos no Rolê Livre para liberar a Hilux 4x4.",16,white);}
