// New coastline. All static meshes share the city's existing streaming radius.
void foz(){
 for(float z:{-11.f,11.f}){
  box(90,.04,z,158,.62,.39,0xd6d9d3);
  mat(7);box(90,.62,z,158,.06,.46,0x29e3db);mat(0);
  for(int x=12;x<169;x+=4)box(x,.6,z,.088,.59,.082,0x5a7790);
  box(90,1.2,z,158,.083,.095,white);
  for(float x:{51.f,129.f}){
   Vec tip={x,35,z*.59f};
   rod({x,0,z},tip,1.16,.55,0xfff2db);
   mat(7);rod({x-.98f,0,z}, {x-.52f,35,tip.z},.12,.065,0x3bcacc);
   for(int s:{-1,1})for(int j=1;j<=8;j++){
    float d=j/8.f;
    rod({x,18+16*d,z*(.79f-.19f*d)},{x+s*37*d,.58f,z},.067,.063,j%3?0xf6d4a5:0xff9946);}
   mat(0);box(x,28,z*.335,1.22,.9,7.6,white);
   mat(7);box(x,35,tip.z,.4,.6,.41,0xff2624);mat(0);
  }
 }
 mat(6);slab(90,60,157.9,97,.014,white);slab(90,-27,180,32,.014,white);mat(0);
}
void shore(int i,int j){
 if(i==39&&j==0){foz();return;}
 if(i<38&&j==0){
  // Jangadas with curved lateen sails, battens and painted hulls.
  for(int k=0;k<5;k++){
   float x=18+35*k,z=-49-13*((i+k)%4);
   int c=rgb((i+3*k)%5);
   box(x,.07,z,9,.44,2.21,c);box(x,.48,z,9.3,.127,2.33,white);
   rod({x+2,.4f,z},{x-1,13,z},.097,.067,0x994d21);
   for(int b=0;b<9;b++){
    auto sail=[&](float t,int s){v(x-1+t*(s?3:-6),12.88-11.63*t,z+sin(t*pi)*.79);};
    col(b==2||b==6||b==7?c:0xfff4df);
    sail(b/9.f,0);sail(b/9.f,1);sail((b+1)/9.f,1);sail((b+1)/9.f,0);}
  }
  if(i==35){
   box(90,.22,-58,7,1.04,78,0xb07647);
   for(int z=-22;z>-96;z-=4)for(int s:{-1,1})box(90+s*3.4,.2,z,.22,2,.22,white);
   for(int s:{-1,1})box(90+s*3.4,2,-58,.16,.14,75,white);}
 }
 if(i<38)return;
 mat(9);
 bool curve=i>=40&&i<45&&(j==1||j==2);
 if(curve){
  col(0xf3ce8b);
  for(int x=11;x<169;x+=2){
   float z=j==1?11:109,edge=j==1?109:11;
   v(x,.028,z);v(x+2,.028,z);v(x+2,.028,edge+bend(i*180+x+2));v(x,.028,edge+bend(i*180+x));}
 }else slab(90,60,158,98,.028,0xf3ce8b);
 for(int a=0;a<4;a++)for(int b=0;b<3;b++){
  if(curve&&b==(j==1?2:0))continue;
  float x=31+39*a,z=27+32*b;
  float h=2+((i*7+j*5+a*3+b*9)%13);
  if(i>=45&&a==2&&b==1)continue;
  for(int k=0;k<16;k++){
   auto pt=[&](int n,float t){
    float f=n*pi/8,r=(1-t)*(1+.089*sin(f*3+i));
    v(x+min(32.f,min(x-12,168-x))*r*cos(f)-7*t,.035+h*t*(2-t),z+min(24.f,min(z-12,108-z))*r*sin(f)+2*t);};
   for(int l=0;l<4;l++){
    col(0xffda98,1,.81+.19*cos(k*pi/8));
    pt(k,l*.25);pt(k+1,l*.25);pt(k+1,(l+1)*.25);pt(k,(l+1)*.25);}
  }
 }
 mat(0);
 for(int x=18;x<166;x+=17){
  if(curve&&j==2){grove(x,41,x);continue;}
  if((x+i)%4==0)palm(x,14);
  else grove(x,15,x);}
 if(i==42&&j==1){
  for(float x:{82.f,98.f}){
   box(x,0,15,.81,9,.81,0xad6d41);
   box(x,9,15,2,1.05,2,0xe9873f);}
  box(90,7.6,15,21,1,2,0x905028);
  box(90,8.6,15,20,.31,2.35,0xffde71);}
}
void turbines(Pt p,float range){
 if(p.x<8200-range)return;
 for(int i=45;i<48;i++)for(int j=0;j<4;j++){
  float x=i*180+109,z=120*j+60;
  if(dist(p,{x,z})>range+45)continue;
  glBegin(7);cone(x,0,z,1.76,.945,49,white);
  box(x,48,z,5,2.55,2.22,0xedecda);
  mat(7);box(x,50.57,z,.3,.39,.31,0xff3119);mat(0);
  rod({x-3,49,z},{x+1,49,z},1.39,1.28,0xd6d9e3);
  for(int k=0;k<3;k++){
   float a=k*2*pi/3+clock1*.84f+i+j;
   auto blade=[&](float d,float w){v(x-3.1,49+d*cos(a)-w*sin(a),z+d*sin(a)+w*cos(a));};
   col(white);blade(0,-.44);blade(0,.43);blade(8,1.48);blade(8,-1);
   blade(8,-1);blade(8,1.48);blade(23,.74);blade(23,-.14);
   col(0xf54828);blade(23,-.14);blade(23,.74);blade(27,.44);blade(27,.06);}
  glEnd();}
}
