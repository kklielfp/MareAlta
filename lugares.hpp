constexpr int blocks=34,X=180*blocks,Z=480;
struct Site{const char* name;float x,z;};
constexpr Site sights[]={
 {"Ponte dos Ingleses",243,0},{"Dragão do Mar",453,120},
 {"Aterro de Iracema",612,0},{"Feirinha",841,0},
 {"Jardim Japonês",1152,0},{"Estátua de Iracema",1377,0},
 {"Mercado dos Peixes",1701,0},{"Farol do Mucuripe",2079,0},
 {"Parque do Cocó",3060,240},{"Praia do Futuro",4959,0},
 {"Pista de drift",5670,180},{"Mirante do Sol",6057,0}};
constexpr int totalSites=sizeof(sights)/sizeof(Site);
bool park(float x){return x>=2160&&x<=3960;}
float bend(float x){
 if(!park(x))return 0;
 return 29*sin((x-2160)*pi/180)*sin((x-2160)*pi/180)*cos((x-2160)*pi/180);}
bool plaza(float x,float z){return x>5580&&x<5760&&z>=120&&z<=240;}
bool valid(Pt q){
 if(q.x< -9.8||q.x>X+9.8||q.z< -9.8||q.z>Z+9.8)return false;
 if(plaza(q.x,q.z))return true;
 if(abs(remainder(q.x,180.f))<9.8)return true;
 if(abs(q.z-240)<50)return abs(q.z-240-bend(q.x))<9.8;
 return abs(remainder(q.z,120.f))<9.8;}
bool goodPole(int x,int row){
 int b=x%180;
 return b>=17&&b<=163&&!(row==2&&park(x))&&!(x>5580&&x<5760&&(row==1||row==2));}
const char* area(Pt p){
 if(park(p.x)&&p.z>=120)return "COCÓ";
 if(p.x>5550&&p.x<5780&&p.z>90&&p.z<260)return "PISTA DE DRIFT";
 if(p.x<675)return "IRACEMA";
 if(p.x<1280)return "MEIRELES";
 if(p.x<2340)return "MUCURIPE";
 if(p.x<3960)return "VICENTE PINZÓN";
 return "PRAIA DO FUTURO";}
// Geometry below is drawn inside a GL_QUADS list.
void cone(float x,float y,float z,float radius,float upper,float height,int color,int n=16){
 for(int k=0;k<n;k++){
 float a=k*2*pi/n,b=(k+1)*2*pi/n;
 col(color);v(x+radius*cos(a),y,z+radius*sin(a));v(x+radius*cos(b),y,z+radius*sin(b));
 v(x+upper*cos(b),y+height,z+upper*sin(b));v(x+upper*cos(a),y+height,z+upper*sin(a));}}
struct Vec{float x,y,z;};
void rod(Vec a,Vec b,float r,float u,int color){
 float dx=b.x-a.x,dy=b.y-a.y,dz=b.z-a.z,l=hypot(dx,hypot(dy,dz));
 if(l<.001)return;
 dx/=l;dy/=l;dz/=l;
 float s=hypot(dx,dy);
 Vec e=s>.001?Vec{-dy/s,dx/s,0}:Vec{1,0,0},f={dy*e.z-dz*e.y,dz*e.x-dx*e.z,dx*e.y-dy*e.x};
 auto end=[&](Vec p,float t,float w){v(p.x+w*(e.x*cos(t)+f.x*sin(t)),p.y+w*(e.y*cos(t)+f.y*sin(t)),p.z+w*(e.z*cos(t)+f.z*sin(t)));};
 col(color);for(int i=0;i<10;i++){float t=i*pi/5;end(a,t,r);end(a,t+pi/5,r);end(b,t+pi/5,u);end(b,t,u);}}
void monument(){
 // Original stylized bronze archer at the Mucuripe promenade
 int bronze=0x49766a,patina=0x385449;
 for(int k=0;k<4;k++)cone(0,k*.27,0,4-k*.5,3.6-k*.5,.29,0xdfd0b4,30);
 cone(0,1,0,2.16,1.56,1.6,0x705646);cone(0,2.6,0,1.56,0,.05,0xbda37e);
 rod({-1.3,2.64,0},{-.63,4.3,0},.2,.32,bronze);rod({-.63,4.3,0},{0,5.6,0},.32,.54,bronze);
 rod({1.24,2.64,.18},{1.43,4.48,.14},.21,.33,bronze);rod({1.43,4.48,.14},{0,5.6,0},.33,.58,bronze);
 cone(0,4.99,0,1.06,.51,1.05,patina);cone(0,5.61,0,.73,.48,.83,bronze);
 cone(0,6.44,0,.48,.79,1.25,bronze);cone(0,7.69,0,.79,.236,.44,bronze);
 cone(0,8.1,0,.235,.29,.47,bronze);cone(.08,8.34,0,.29,.48,.46,bronze);
 cone(.08,8.8,0,.48,.36,.48,bronze);cone(.08,9.28,0,.36,0,.15,bronze);
 rod({.3,8.76,0},{.66,8.68,0},.16,.02,bronze);
 for(int k=-3;k<=3;k++)rod({-.07,9.08,k*.088f},{-1.56f+.08f*k,6.53f+.17f*k,.12f*k},.25,.05,patina);
 rod({.29,7.71,0},{1.52,8.02,.12},.29,.21,bronze);
 rod({1.52,8.02,.12},{2.62,8.31,.12},.21,.148,bronze);
 rod({-.54,7.82,.09},{-1.96,8.4,.2},.28,.18,bronze);
 rod({-1.96,8.4,.2},{-.37,8.48,.42},.18,.124,bronze);
 auto arc=[](float y){return Vec{2.68f-.22f*y*y,8.38f+y,.2f};};
 for(int k=-10;k<10;k++)rod(arc(k*.245f),arc((k+1)*.245f),.086,.09,0xb48745);
 for(int sign:{-1,1})rod(arc(sign*2.45f),{-.37,8.48,.42},.031,.031,0xedcb82);
 rod({-.43,8.48,.42},{3.5,8.54,.2},.045,.045,0xeac275);
 rod({3.5,8.54,.2},{3.92,8.54,.2},.15,0,0xeac275);}
void grove(float x,float z,int i){
 int c=i%2?0x376e48:0x477e41;
 float h=3.3+(i%5)*.66;
 cone(x,0,z,.27,.154,h,0x815c45,7);mat(10);
 cone(x,h*.51,z,1.2,3.2,h*.51,c,8);cone(x,h*1.02,z,3.2,0,2.4,c,8);mat(0);}
void market(int count,int start,float z,int color){
 for(int k=0;k<count;k++){
 float x=start+k*12;
 for(int s:{-1,1})for(int j:{-1,1})box(x+4*s,0,z+2*j,.2,3.1,.2,0x704531);
 box(x,0,z+2,8,1.08,1.22,0xefd2a0);
 for(int s:{-1,1}){col(k%2?color:0xe2a048);v(x-5,3,z+4*s);v(x+5,3,z+4*s);v(x+5,4.55,z);v(x-5,4.55,z);}
 mat(7);box(x,2.92,z+2,6,.1,.12,0xffd688);mat(0);
 for(int n=-3;n<=3;n++)box(x+n,1.08,z+2,.84,.3,.69,n%2?0xbccac8:0x598caf);}}
void special(int i,int j){
 if(i==2&&j==1){
 box(91,0,34,61,10,28,0xf8e6c4);
 for(int k=0;k<8;k++)cone(93,10+k*1.25,34,13*cos(k*pi/16),13*cos((k+1)*pi/16),1.25,0x779aa1,28);
 box(91,5.6,17,132,1.6,3,0xc34125);
 for(int x=26;x<160;x+=11)box(x,0,17,.49,7.18,.49,0xc34125);}
 if(j)return;
 if(i==1){for(int n=0;n<3;n++){float z=-50-37*n;box(63,4.1,z,9,.33,11,0x9f5439);
 for(int s:{-1,1})for(int k:{-1,1})box(63+s*3,1,z+k*5,.23,3.1,.23,white);}}
 if(i==3){for(int x=28;x<150;x+=24){box(x,0,-26,.13,3.4,.13,white);box(x+8,0,-26,.13,3.4,.13,white);box(x+4,1.9,-26,8,1.3,.05,0xdfdcbd);}}
 if(i==6){
 for(int n:{-1,1})box(72+n*3,0,-21,.52,6.9,.52,0xdb3520);
 box(72,5.35,-21,9,.36,.52,0xcf3121);box(72,6.75,-21,11,.56,.81,0xb22a12);
 box(72,7.28,-21,11.8,.25,.91,ink);
 for(int k=0;k<9;k++)grove(30+11*k,-31,k);}
 if(i==7){glEnd();place(117,0,-20,pi);glBegin(7);monument();glEnd();pop();glBegin(7);}
 if(i==9)market(10,25,-24,0x288997);
 if(i==11){
 for(int k=0;k<7;k++)cone(99,k*4,-29,4-k*.24,4-(k+1)*.24,4,k%2?0xba352b:0xffe2bf);
 cone(99,28,-29,3.2,3.2,1,ink);mat(7);cone(99,29,-29,2.05,2.05,3,0xffef91);mat(0);
 cone(99,32,-29,3.4,0,2.2,0x9d3227);}
 if(i>=22&&i%2==1)market(7,52,-25,0x188778);
 if(i==33){cone(117,0,-24,8,7,1.4,0xce9e68);cone(117,1.4,-24,7,0,.12,0xd9ba83);
 for(int k=0;k<32;k++){float a=k*pi/16,b=a+pi/16;
 rod({117+5*cos(a),6.42f+5*sin(a),-24},{117+5*cos(b),6.42f+5*sin(b),-24},.36,.36,0xf0aa20);}}
}
