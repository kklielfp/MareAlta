void boulevard(int i,int j){
 if(i==31&&j==1){
 mat(11);
 for(int s:{-1,1}){
 for(int k=0;k<80;k++){
 float a=k*pi/40,b=(k+1)*pi/40;
 auto pt=[&](float angle,float radius){v(90+s*33+radius*cos(angle),.024,60+radius*sin(angle));};
 for(float radius:{19.f,33.f,45.f}){
 if(radius<44&&cos(a)*s<-.53)continue;
 col(k%2?0xffbd35:0xe9e2d3,.92);pt(a,radius);pt(b,radius);pt(b,radius+.52);pt(a,radius+.52);}}
 }
 mat(0);}
 if(j==3&&(i==22||i==23)){
 box(90,7,0,180,1.2,29,0x848687);
 for(int x=0;x<180;x+=15)for(int s:{-1,1}){
 box(x,0,s*11.9,1.18,7,.89,0x847969);mat(7);
 box(x,6.79,s*5.3,3.6,.15,.27,0xffe4b2);mat(0);}}
 if(j==0){
 for(int x=30;x<170;x+=46){
 box(x,.51,-18,2,.16,.49,0x9e623d);
 box(x,.68,-18.19,2,.39,.095,0xb46732);
 for(int s:{-1,1})box(x+s*.81,.14,-18,.1,.38,.42,ink);}
 if(i%3==2){
 box(58,.13,-19,5,2.3,3,0x157c83);box(58,2.43,-19,6,.36,4,0xf2b536);
 box(58,1.1,-17.46,4,1,.1,ink);box(58,.95,-17.3,4,.1,.45,white);}
 }
 if(j==1&&(i==7||i==25)){
 for(int s:{-1,1}){
 box(90+12*s,.12,29,1.2,6,1.2,white);
 box(90+7*s,.12,26,2,1.9,1,0x1a9590);}
 box(90,6,28,41,1,21,0xde4038);
 mat(7);box(90,5.84,28,40,.13,20,0xffeeb1);mat(0);}
}
void people(Pt p){
 if(quality==0||p.z>114)return;
 glBegin(7);
 for(int k=max(0,int(p.x/22)-6);k<min(X/22,int(p.x/22)+7);k++){
 float t=clock1*(k%2?1:-1)+k*4,x=k*22+10+8*sin(t*.16),z=-14.92+.18*sin(k);
 if(x>=7020&&x<7200)continue;
 float sway=.32*sin(t*6)*cos(t*.16);
 int shirt=rgb(k%8);
 for(int j:{-1,1}){
 rod({x,.88f,z+j*.092f},{x+j*sway,.17f,z+j*.1f},.086,.062,0x293849);
 rod({x,1.48f,z+j*.175f},{x-j*sway*.71f,.98f,z+j*.176f},.064,.045,0xac7049);}
 cone(x,.86,z,.144,.19,.68,shirt,7);
 cone(x,1.53,z,.09,.122,.207,0xb47c53,7);cone(x,1.737,z,.129,.026,.094,0x342223,7);}
 mat(0);glEnd();}
void bus(){
 glBegin(7);mat(11);
 box(0,.36,0,8.4,2.69,2.32,0xe2ebea);
 box(0,1.42,0,8.46,1.23,2.36,0x142d41);
 box(0,.36,0,8.46,.59,2.37,0x008f94);
 for(int s:{-1,1}){
 for(int k=-3;k<=3;k++)box(k*1.09,1.42,s*1.19,.061,1.25,.03,0x657783);
 mat(7);box(4.23,.7,s*.82,.1,.15,.41,white);box(-4.23,.73,s*.89,.12,.25,.28,0xe12822);mat(11);}
 box(.3,3.05,0,2.9,.22,1.59,0x95a8aa);mat(0);glEnd();
 for(int s:{-1,1})for(int n:{-1,1}){place(n*2.74,.42,s*1.087);wheel(.42,s,0x8a8783,1,true);pop();}}
