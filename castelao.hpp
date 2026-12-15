namespace arena {
constexpr int red=0xf52e43,blue=0x0c56cd,coal=0x101521,silver=0xe0e8f4;
constexpr int zones=40;
bool ready=false;
int teamColor(int side,int n){return side<0?(n%2?white:coal):(n%3==0?white:n%3==1?blue:red);}
void quad(Vec a,Vec b,Vec c,Vec d){
 for(auto p:{a,b,c,d})v(p.x,p.y,p.z);
}
Vec ring(float a,float offset,float y){return {(128+offset)*cos(a),y,(102+offset)*sin(a)};}
void bowl(){
 // Oval terraces, perforated skin, roof ribs and paired raking columns.
 glNewList(401,4864);glBegin(7);
 constexpr int N=112;
 for(int i=0;i<N;i++){
  float a=2*pi*i/N,b=2*pi*(i+1)/N;
  auto panel=[&](float l,float h,float y,float t,int color,int m){
   mat(m);col(color);quad(ring(a,l,y),ring(b,l,y),ring(b,h,t),ring(a,h,t));};
  panel(-24,-12,0,18,0x222839,0);
  panel(-9,-8,3,13,0x132135,11);
  panel(-8,-8,6,7,0xe7bd71,7);
  panel(-8,-6,8.3,9,0x919aa6,11);
  panel(-6,-4,10,14,0x263644,11);
  panel(-5,0,12,14,silver,0);
  panel(0,0,14,16,0x152137,11);
  int tint=sin(a)<0?(i%2?0xbacadd:0xcdd8e3):(i%4<2?0x48a0ff:0xf64150);
  panel(0,0,16,16.65,tint,7);
  float wave=2.5f*cos(2*a);
  auto skin=[&](float r,float s,float y,float h,int color,int m){
   mat(m);col(color);float w=2.5f*cos(2*b);
   quad(ring(a,r,y+wave),ring(b,r,y+w),ring(b,s,h+w),ring(a,s,h+wave));};
  panel(-1,-1,16,26,0x212b39,11);
  skin(0,3,20,27,i%2?0x748b9f:0x9caebb,17);
  skin(3,6,27,38,i%2?0xc8d5db:0xabbccc,17);
  skin(6,6,38,39,0x16283b,11);
  skin(6,7,39,39.66,0xccf1ff,7);
  skin(7,-36,39.66,43,0xc9d6dd,11);
  skin(5,4,39,43,0xf0f6f5,11);
  skin(4,4,42.7,43.35,white,7);
  mat(11);
  rod(ring(a,-1,17),ring(a,6.5,39+wave),.13,.13,silver);
  if(i%2==0){
   rod(ring(a,3,0),ring(a-.049,8,41+wave),1.03,.42,0xdfe7e7);
   rod(ring(a,3,0),ring(a+.049,8,41+wave),1.03,.42,0xe8eeea);
   rod(ring(a,-6,0),ring(a,-6,14),.87,.66,0x86909b);
   mat(7);rod(ring(a,3.9,1),ring(a,6.6,29+wave),.13,.07,tint);
  }
  if(i%7==0){
   mat(11);rod(ring(a,7,40+wave),ring(a,5,49+wave),.22,.12,silver);
   mat(7);
   for(int j=-2;j<=2;j++)for(int k=0;k<2;k++){
    auto l=ring(a+j*.013f,5,47+wave+k*1.55f);
    box(l.x,l.y,l.z,1.3,1.22,1.3,0xe2f8ff);}
  }
 }
 mat(0);
 for(int i=0;i<104;i++){
  float a=2*pi*i/104.f;
  float x=675*cos(a)-110,z=460*sin(a);
  mat(3);box(x,0,z,18+i%7,16+(i*37)%54,24,0x87929a);
 }
 mat(0);glEnd();glEndList();
}
void surface(){
 glNewList(402,4864);glBegin(7);
 mat(9);slab(-100,0,1800,1300,-.09,0x43694b);
 for(size_t i=1;i<pathNodes.size();i++){
  auto a=pathNodes[i-1],b=pathNodes[i];
  auto point=[](Node n,float offset,float h){
   Pt q=side(n,offset);v(q.x,h,q.z);};
  auto asphalt=[&](Node n,float w){
   mat(2,40+w);glNormal3f(n.s,0,0);point(n,w,0);};
  asphalt(a,-12);asphalt(b,-12);asphalt(b,12);asphalt(a,12);
  glNormal3f(0,0,1);
  for(int d:{-1,1}){
   auto strip=[&](float u,float v1,float h,float h1,int c,int m){
    mat(m);col(c);point(a,d*u,h);point(b,d*u,h);point(b,d*v1,h1);point(a,d*v1,h1);};
   strip(12,33,.04,.04,0x848894,8);
   strip(10.9,12,.01,.022,i%2?white:red,11);
   strip(12,12,0,.89,0x263142,11);
   strip(12,12.54,.89,.89,silver,11);
   strip(11.985,11.985,.68,.84,teamColor(d,i/2),7);
   strip(11.99,11.99,.16,.57,teamColor(d,i/3),11);
   strip(15,17,0,.44,0x546379,11);
   strip(17,19,.44,.86,0x546379,11);
  }
 }
 mat(0);glEnd();glEndList();
}
// Crowd meshes share a display list per sector. Only nearby sectors are drawn.
void fan(float x,float y,float z,int d,int index,U seed){
 int shirt=teamColor(d,(seed>>9)%15);
 const int skins[]={0x92543b,0xca865b,0xf5bc8d,0x60392a,0xa3684f};
 int skin=skins[(seed>>16)%5];float size=.84f+.021f*(seed%13);
 auto plane=[&](float l,float r,float b,float t,float depth,int c){
  col(c);v(x+l,y+b*size,z+depth);v(x+r,y+b*size,z+depth);
  v(x+r,y+t*size,z+depth);v(x+l,y+t*size,z+depth);};
 mat(16,0);
 plane(-.174,-.033,0,.82,0,0x1a283b);plane(.033,.174,0,.82,0,0x26364b);
 mat(16,.65);
 plane(-.222,.222,.73,1.42,0,shirt);
 plane(-.22,.22,1.13,1.21,-d*.02,teamColor(d,2+index));
 plane(-.135,.135,1.42,1.7,0,skin);
 plane(-.147,.147,1.65,1.76,-d*.023,seed%4?0x2b2021:shirt);
 col(shirt);v(x,y+.72*size,z-.16);v(x,y+.72*size,z+.16);v(x,y+1.43*size,z+.16);v(x,y+1.43*size,z-.16);
 col(skin);v(x,y+1.42*size,z-.13);v(x,y+1.42*size,z+.13);v(x,y+1.69*size,z+.13);v(x,y+1.69*size,z-.13);
 mat(16,1);
 for(int s:{-1,1}){
  float t=(seed%5==1?.88f:1.86f)*size;
  col(skin);v(x+s*.16,y+1.37*size,z);v(x+s*.26,y+1.34*size,z);v(x+s*.44,y+t,z-d*.15);v(x+s*.35,y+t,z-d*.15);
 }
 if(seed%5==0){plane(-.48,.48,1.76,1.99,-d*.164,shirt);plane(-.48,.48,1.83,1.9,-d*.174,teamColor(d,index+1));}
}
void flag(float x,float z,int side,int k){
 float h=4.8+(k%4)*.67f,w=3.6+(k%3)*.85f;
 mat(11);box(x,.05,z,.065,h,.065,silver);
 for(int j=0;j<8;j++)for(int row=0;row<5;row++){
  int c=side<0?(row%2?white:coal):(row==2?white:row<2?red:blue);
  auto q=[&](int u,int v1){
   float t=u/8.f;
   mat(15,t);col(c);
   v(x+w*t,h-v1*w*.112-.4*t,z+t*(.47*sin(t*6+k)+side*1.13));};
  q(j,row);q(j+1,row);q(j+1,row+1);q(j,row+1);
 }
 mat(0);
}
void section(int id){
 glNewList(500+id,4864);
 for(int i=0;i<5;i++){
  int j=id*5+i;float s=length*(j+.5f)/200;
  auto n=sample(s);place(n.p.x,0,n.p.z,n.a);
  glBegin(7);
  for(int d:{-1,1}){
   U seed=j*1417+74+d;
   for(int k=0;k<3;k++){
    for(int t=0;t<10;t++){
     seed=1664525*seed+1013904223;
     if((seed>>24)<(j%9==0?164:29))continue;
     float x=(t-4.5f)*length/2000+((seed>>12)%7)*.035f;
     fan(x,k*.42f+.04f,d*(13.65f+k*1.89f+.11f*(seed%7)),d,t,seed);
    }
   }
   if((j+d)%2==0)flag(-1,d*14.8f,d,j);
   mat(0);
   if(j%4==1){
    box(0,0,d*13,.18,10,.18,0x3a495b);
    box(0,9.95,d*11,.11,.11,4,0x627389);mat(7);
    box(0,9.78,d*9.5,.55,.19,1.55,0xffedc2);
    mat(11);box(0,4.45,d*13.88,.13,3,1.65,teamColor(d,j));
    mat(7);box(0,4.75,d*13.88,.145,.24,1.68,teamColor(d,j+1));
   }
   if(j%6==2){
    mat(11);box(0,0,d*21,6,1.07,2.3,coal);
    for(int a:{-1,1})box(a*2.87,1,d*21,.12,2.2,.12,white);
    for(int k=0;k<6;k++){
     mat(11);box(k-2.5,3,d*21,1,.27,4.4,teamColor(d,k));
    }
    mat(7);box(0,2.88,d*19.1,5.85,.09,.09,0xffcd72);
   }
   if(j%3==0){mat(0);grove(0,d*27,j+37);}
  }
  if(j%9==3){
   mat(11);box(0,8.45,0,.045,.04,26,coal);
   for(int k=0;k<24;k++){
    float z=k-12.f;col(teamColor(k<12?-1:1,k));mat(15,.2);
    v(0,8.46,z);v(0,8.46,z+.93);v(.12,7.65,z+.51);v(.12,7.65,z+.48);}
  }
  mat(0);glEnd();
  if(j%14==4){place(0,.1,-23);bus();pop();}
  pop();
 }
 glEndList();
}
void compileTrack(){
 if(ready)return;
 prepare();bowl();surface();ready=true;
}
bool built[zones]={};
void lettering(float x,float y,float z,float rot,float scale,const string &s,int color){
 place(x,y,z,rot);glScalef(scale,-scale,scale);
 float len=0;
 for(size_t i=0;i<s.size();i++){
  int b=B(s[i]);if(b>=192)b=(b&3)*64+(B(s[++i])&63);
  len+=widths[b];}
 txt(-len*.5f,0,s,31,color);pop();
}
void drawTrack(Pt p,float a,bool reflected){
 bool preview=screen==7;
 glCallList(401);
 if(!reflected)glCallList(402);
 float near=nearest(p).s;
 for(int i=0;i<zones;i++){
  float s=(i+.5f)*length/zones;
  if(abs(remainder(near-s,length))>(reflected?97:quality==0?96:quality==1?156:207))continue;
  auto q=sample(s);
  if((q.p.x-p.x)*cos(a)+(q.p.z-p.z)*sin(a)<-54)continue;
  if(!built[i]){section(i);built[i]=true;}
  glCallList(500+i);
 }
 // Main entrance, illuminated marquee and double-sided timing gantry.
 mat(11);glBegin(7);
 box(-141,13,-3,1.75,11.6,89,0x11253a);
 mat(7);
 box(-142,13,-3,.16,.28,89,mint);box(-142,24.4,-3,.16,.28,89,white);
 for(int d:{-1,1}){
  mat(11);box(-143,0,d*38-3,3,13,4,0x8e9aa8);
  mat(7);box(-144.56,0,d*38-3,.16,13,.46,d>0?red:white);
 }
 mat(11);box(-149,0,-3,13,1.25,67,0x52667b);
 for(int i=0;i<9;i++)box(-157-i*.56,0,-3,.61,1.25-i*.13,67,silver);
 mat(0);glEnd();
 float sg=sample(0).a;
 if(!preview&&dist(p,grid)<252){
  place(grid.x,0,grid.z,sg);
  glBegin(7);mat(11);
  for(int d:{-1,1}){
   box(0,0,d*12.22,.85,8,.83,ink);mat(7);
   box(-.444,0,d*12.22,.07,7,.25,mint);mat(11);}
  box(0,6.4,0,.87,2.13,25,ink);mat(7);
  box(0,6.34,0,.9,.09,25,mint);
  if(!reflected)for(int i=0;i<32;i++)for(int j=0;j<2;j++)slab(j*.7, (i-15.5)*.7,.7,.7,.022,(i+j)%2?coal:white);
  mat(0);glEnd();pop();
 }
 if(!preview&&mode<2&&!reflected){
  auto n=sample(length*(me.goal+1)/checkpoints);
  if(dist(n.p,p)<250&&(me.goal+1)%checkpoints){
   place(n.p.x,0,n.p.z,n.a);glBegin(7);mat(7);
   for(int d:{-1,1}){
    box(0,0,d*11.83,.3,6.1,.35,mint);
    box(0,6,d*9.65,.33,.22,4.7,mint);}
   mat(0);glEnd();pop();}
 }
 uniform4("frame",widthPx,heightPx,0,1);glBindTexture(3553,0);
 lettering(-142.13,22.6,-3,pi/2,.196,"ARENA CASTELÃO",white);
 lettering(-142.14,16,-3,pi/2,.061,"F O R T A L E Z A      /      C E A R Á",mint);
 if(!preview&&dist(p,grid)<252){
  place(grid.x,0,grid.z,sg);
  lettering(-.47,8.15,0,pi/2,.048,"CLÁSSICO-REI    /    FORTALEZA",white);
  lettering(.47,8.15,0,-pi/2,.048,"MARÉ ALTA    /    CASTELÃO",mint);pop();}
 uniform4("frame",widthPx,heightPx,mirrorActive&&!reflected,0);glBindTexture(3553,1);mat(0);
 if(reflected||quality==0||preview)return;
 // Paper streamers fly from the stands and fall across the track.
 glBegin(7);mat(7);
 // Anchor each group to a sector so it does not jump as the car moves.
 for(int group=-1;group<=8;group++)for(int j=0;j<(celebration>0?40:10);j++){
  int sector=(int(near*200/length)+200+group)%200,i=sector*43+j;
  auto n=sample((sector+.01f*((j*29)%100))*length/200);
  float age=fmod(clock1*.39f+i*.618f,1.f);
  float w=(i%2?1:-1)*(14-age*14+2*sin(i+age*5));
  Pt q=side(n,w);float y=.16+9.4*(1-age);
  float u=.048*cos(i+age*28);
  col(teamColor(w<0?-1:1,i/2));v(q.x-u,y,q.z-.04);v(q.x+u,y,q.z+.04);v(q.x+u+.035,y+.125,q.z+.04);v(q.x-u+.035,y+.125,q.z-.04);
 }
 mat(0);glEnd();
}
}
