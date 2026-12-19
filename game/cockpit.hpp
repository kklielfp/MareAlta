void band(float x,float y,float r,float thickness,float from,float to,int c,float alpha=1){
 glBegin(7);col(c,alpha);
 for(int i=0;i<56;i++){
 float a=from+(to-from)*i/56,b=from+(to-from)*(i+1)/56;
 for(float t:{a,b})v(x+r*cos(t),y+r*sin(t));
 for(float t:{b,a})v(x+(r-thickness)*cos(t),y+(r-thickness)*sin(t));}
 glEnd();}
void interior(){
 float sh=.6+.4*light;
 glBegin(7);for(int s:{-1,1}){
 col((C==6&&cfgNow.paint==2?0xffd505:rgb(cfgNow.paint)),1,sh*.86);v(640,568);v(640+s*449,574);col((C==6&&cfgNow.paint==2?0xffd505:rgb(cfgNow.paint)),1,sh*.49);v(640+s*695,720);v(640,720);
 col(white,.24);v(640+s*390,575);v(640+s*411,575);v(640+s*573,720);v(640+s*525,720);}
 glEnd();
 if(cam!=1)return;
 rect(0,0,1280,37,0x080c10);
 rect(-12,0,94,607,0x10141b,1,232);rect(1205,0,95,607,0x10141b,1,-232);
 rect(0,520,1280,200,0x323941);rect(0,549,1280,171,0x141a22);
 rect(0,558,1280,3,0x677482);disk(640,660,172,0x303641);disk(640,660,166,0x0d131c);
 for(int s:{-1,1}){
 float x=640+s*66;
 disk(x,583,54,0x535d69);disk(x,583,51,0x090c12);
 for(int i=0;i<=20;i++){
 float a=2.4+i*.232;band(x,583,45,i%5?4:9,a,a+.036,i>=17?pink:white);}
 float a=2.4+4.64*clamp(s<0?engine:abs(me.s)/80,0.f,1.f);
 glPushMatrix();glTranslatef(x,583,0);glRotatef(a*180/pi,0,0,1);rect(0,-1.6,39,3.2,pink);pop();disk(x,583,6,0x41485b);}
 glPushMatrix();glTranslatef(640,653,0);glRotatef(steer*101,0,0,1);
 band(0,0,151,22,0,2*pi,0x080b10);band(0,0,151,3,0,2*pi,0x454853);
 rect(-6,-149,12,20,gold);rect(-136,-10,272,26,0x242833);rect(-19,0,38,139,0x232831);
 disk(0,0,48,0x101721);txt(-23,-7,"MA",23,white,4);pop();}
