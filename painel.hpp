string tempo(float sec){
 char buf[48];int t=int(sec*100);
 snprintf(buf,sizeof buf,"%02d:%02d.%02d",t/6000,t/100%60,t%100);return buf;}
void fade(float y,float h,float a,float b){
 glBegin(7);col(0x020711,a);v(0,y);v(1280,y);col(0x020711,b);v(1280,y+h);v(0,y+h);glEnd();}
void panel(){
 if(!hud||photo)return;
 int pos=1;
 if(mode<2){
 for(auto t:bots)if(t.goal>me.goal||(t.goal==me.goal&&dist(t.p,route[me.goal])<dist(me.p,route[me.goal])))pos++;}
 fade(0,164,.77,0);fade(536,184,0,.69);
 rect(33,33,5,74,mint,1,0);
 txt(52,34,modes[mode],17,mint,2);
 txt(49,58,mode<2?num(pos)+"º":num(score),42,white,5);
 if(mode<2){txt(118,73,"/ 4",22,0xbbcbd3,2);txt(201,66,"PORTAL",13,0xbcced6);txt(201,84,num(me.goal+1)+"  /  "+num(route.size()),19,white);}
 else txt(52,108,mode==3?"META  3.500 PTS":"PONTOS DE DRIFT",14);
 txt(1011,36,mode==3?"RESTANTE":"TEMPO",13,mint);
 txt(1009,55,tempo(mode==3?max(90.f-elapsed,0.f):elapsed),31,white,3);
 txt(1010,96,(fps>0?num(fps)+" FPS   /   ":string(""))+(wet?"CHUVA":"SECO")+"   /   "+radios[radio],13,0xe0ebf6);
 if(mode<2&&bestTimes[raceID]>0)txt(1010,118,"RECORDE    "+tempo(bestTimes[raceID]),14,gold);
 // Race map
 rect(34,537,304,143,ink,.79);
 txt(50,549,me.p.z>32?"FORTALEZA":me.p.x<420?"IRACEMA":me.p.x<1080?"MEIRELES":"MUCURIPE",16,white,2);
 txt(303,550,"N",14,mint);rect(49,577,270,6,0x278fbb);
 for(int i=0;i<=4;i++)rect(49,586+i*19,271,2,0x61758a);
 for(int i=0;i<=10;i++)rect(49+i*27,586,2,77,0x61758a);
 auto mx=[](Pt p){return 50+p.x*.15f;};auto my=[](Pt p){return 587+p.z*(76.f/480);};
 if(mode<2){
 Pt q=route[me.goal],prev={23,3};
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
