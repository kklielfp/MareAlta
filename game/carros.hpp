// Length, half width, roof height, belt line, rear and front glass slopes.
struct Shape{float L,w,h,b,rear,top,wind,nose,wheel;};
const Shape shapes[]={
 {1.905,.867,1.464,.92,-1.78,-1.41,.23,1.09,.312},
 {2.023,.901,1.388,.876,-1.91,-1.23,.19,1.12,.329},
 {2.228,.911,1.45,.927,-1.79,-.91,.258,1.18,.335},
 {2.245,.968,1.272,.786,-2.043,-.835,.235,1.18,.354},
 {2.301,1.023,1.152,.698,-1.891,-.89,.152,1.27,.353},
 {1.837,.822,1.49,.894,-1.79,-1.57,.29,.99,.299}};
bool braking=false;
float lean=0,pitchBody=0,wheelAngle=0;
void wheel(float r,int sign,int paint,int type,bool far){
 int steps=far?10:32;
 glBegin(7);mat(11);
 for(int i=0;i<steps;i++){
 float a=i*2*pi/steps,b=(i+1)*2*pi/steps;
 auto pt=[&](float k,float t,float z){v(cos(t)*k*r,sin(t)*k*r,z*sign);};
 auto ring=[&](float R,float z,float S,float q,int color){
 col(color);pt(R,a,z);pt(R,b,z);pt(S,b,q);pt(S,a,q);};
 ring(.99,-.146,.99,.094,0x11131a);ring(1,.093,.89,.126,0x202129);
 ring(.89,.126,.697,.127,0x13151c);ring(.70,.128,.647,.13,paint);
 ring(.65,.115,0,.115,0x242734);
 if(!far){ring(.565,.118,.274,.118,0x656673);ring(.207,.138,0,.138,paint);
 if(i%(type>2?4:8)<(type>2?1:2)){col(paint);pt(.68,a,.131);pt(.68,b,.131);pt(.119,b+.23,.14);pt(.119,a+.23,.14);}}
 }
 mat(0);glEnd();}
void car(int type,Custom cfg,float spin=0,bool player=false,bool far=false){
 int c=rgb(cfg.paint),stripe=rgb(cfg.accent);
 auto g=shapes[type];float L=g.L,w=g.w,h=g.h,b=g.b;
 bool sport=type==3||type==4;bool ladder=type==5&&cfg.wing;if(type==5)cfg.wing=0;
 float axle=L*.656;
 // Soft contact shadow with a denser centre.
 if(!far){glDepthMask(0);glBegin(7);mat(11);
 for(int i=0;i<5;i++){
 float u=.05*i;col(0x080a12,.225);
 v(-L-u,.06,-w-u);v(L+u,.06,-w-u);v(L+u,.06,w+u);v(-L-u,.06,w+u);}
 mat(0);glEnd();glDepthMask(1);}
 glPushMatrix();if(player){glRotatef(lean,1,0,0);glRotatef(pitchBody,0,0,1);}
 glBegin(7);mat(4);
 struct Belt {float x,y,width;};
 Belt shape[]={{-L+.087f,.15,w*.9f},{-L,.267,w*.969f},{-L,.47,w*.997f},{-L+.028f,b-.12f,w},{-L+.095f,b-.04f,w*.96f},{-L+.21f,b,w*.89f}};
 float front[]={L-.07f,L,L,L-.038f,L-.255f,L-.69f};
 float fy[]={.14,.224,.399,b*.72f,b*.87f,b};
 // Curved bumpers and shoulders, modelled as swept perimeter rings.
 auto corner=[&](int i,int j,int s,int end){
 float a=j*pi/10;auto m=shape[i];float R=.32;
 float x=end<0?m.x:front[i];
 v(x-end*R*(1-cos(a)),end<0?m.y:fy[i],s*(m.width-R+R*sin(a)));};
 for(int i=0;i<5;i++){
 mat(i==0?11:4);col(i==0?0x171922:c);
 for(int end:{-1,1}){
 corner(i,0,-1,end);corner(i,0,1,end);corner(i+1,0,1,end);corner(i+1,0,-1,end);
 for(int s:{-1,1})for(int j=0;j<5;j++){
 corner(i,j,s,end);corner(i,j+1,s,end);corner(i+1,j+1,s,end);corner(i+1,j,s,end);}}
 for(int s:{-1,1}){corner(i,5,s,-1);corner(i,5,s,1);corner(i+1,5,s,1);corner(i+1,5,s,-1);}}
 // Rounded wing panels clear the tyre at full steering lock.
 if(!far)for(int s:{-1,1})for(int j:{-1,1}){
 float x=j*axle;
 for(int i=0;i<18;i++){
 float a=pi*i/18,d=pi*(i+1)/18;
 auto fender=[&](float t,float r,float z){
 v(x+(g.wheel+r)*cos(t),g.wheel+.012+(g.wheel+r)*sin(t),s*(w+z));};
 mat(4);col(c);fender(a,.036,.079);fender(d,.036,.079);fender(d,.094,.001);fender(a,.094,.001);
 fender(a,.094,.001);fender(d,.094,.001);fender(d,.019,-.225);fender(a,.019,-.225);
 mat(11);col(0x11121a);fender(a,.036,.079);fender(d,.036,.079);fender(d,.018,.079);fender(a,.018,.079);}}
 mat(4);slab((front[5]+shape[5].x)/2,0,front[5]-shape[5].x,w*1.79,b,c);
 // Bonnet centre
 col(c);for(int i=3;i<5;i++){
 v(front[i],fy[i],-.64);v(front[i],fy[i],.64);v(front[i+1],fy[i+1],.64);v(front[i+1],fy[i+1],-.64);}
 float R=w*.713;
 auto glass=[&](float t,float z,int side){
 float x=side<0?g.rear+(g.top-g.rear)*t:g.nose+(g.wind-g.nose)*t;
 v(x+side*(.071*sin(pi*t)-.06*z*z),b+(h-b-.062)*t,z*((1-t)*w*.885+t*R));};
 for(int side:{-1,1})for(int i=0;i<4;i++)for(int j=0;j<10;j++){
 float t=i*.25,z=j*.2-1;bool edge=j==0||j==9;
 mat(edge?4:5);col(edge?c:ink);glass(t,z,side);glass(t+.25,z,side);glass(t+.25,z+.2,side);glass(t,z+.2,side);}
 for(int s:{-1,1}){
 mat(5);col(ink);glass(0,s,-1);glass(1,s,-1);glass(1,s,1);glass(0,s,1);
 mat(11);col(0x101520);
 for(float a:{-.52f,-.426f}){v(a,b,s*w*.889);v(a-.036,h-.056,s*(R+.005));}
 mat(4);box(.635,b+.01,s*(w-.024),.186,.068,.254,c);
 box(.65,b+.04,s*(w+.068),.17,.095,.194,c);
 mat(5);box(.556,b+.05,s*(w+.07),.022,.073,.143,ink);
 mat(11);box(-.38,b-.125,s*(w+.001),.16,.026,.012,0x242636);
 box(0,.149,s*w,.94*L,.093,.052,0x171923);
 if(cfg.pattern==2)box(0,.346,s*(w-.004),L*1.54,.115,.016,stripe);
 if(sport){col(0x181a22);v(-1,.27,s*(w+.01));v(-.8,.54,s*(w+.01));v(-.32,.59,s*(w+.01));v(-.62,.27,s*(w+.01));}
 // Side lens extensions
 mat(7);box(-L+.29,b-.217,s*(w-.009),.246,.066,.023,0xe91217);
 }
 mat(4);
 float mid=(g.top+g.wind)/2,roof=g.wind-g.top+.04;
 box(mid,h-.072,0,roof,.064,2*R,c);
 for(int j=0;j<8;j++){
 float z=j*.25-1;col(c);
 auto q=[&](float x,float u){v(x,h+.034*(1-u*u),u*R);};
 q(g.top,z);q(g.wind,z);q(g.wind,z+.25);q(g.top,z+.25);}
 if(!far){
 for(int i=0;i<64;i++)if(cfg.art[i]){
 float dx=roof/8,dz=R/4;
 slab(g.wind-(i/8+.5)*dx,(i%8-3.5)*dz,dx,dz,h+.042,rgb(cfg.art[i]-1));}}
 if(cfg.pattern==1||cfg.pattern==3)for(int s:{-1,1}){
 float z=s*(cfg.pattern==1?.16:.39);
 slab(mid,z,roof,.18,h+.037,stripe);slab((g.nose+front[5])/2,z,front[5]-g.nose,.18,b+.007,stripe);
 for(int i=3;i<5;i++){col(stripe);v(front[i]+.009,fy[i],z-.09);v(front[i]+.009,fy[i],z+.09);v(front[i+1]+.009,fy[i+1],z+.09);v(front[i+1]+.009,fy[i+1],z-.09);}}
 mat(11);
 box(-L-.002,b-.243,0,.074,.168,1.47,0x160f18);
 box(-L-.011,.16,0,.05,.116,1.53,0x14141b);
 box(L,.216,0,.024,.164,1.31,0x090e17);
 if(sport){mat(7);box(-L-.047,b-.168,0,.021,.028,1.44,0xe91324);}
 for(int s:{-1,1}){
 mat(7);bool stop=player&&braking;
 box(-L-.047,b-.193,s*.512,.023,stop?.087:.047,.421,stop?0xff5a40:0xed0a19);
 box(-L-.048,b-.226,s*.695,.022,.089,.042,0xdf0a11);
 box(-L-.049,b-.236,s*.568,.023,.019,.226,0xef2024);
 box(L+.003,.4,s*.533,.047,.054,.35,0xe5f5ff);
 mat(11);box(-L-.016,.158,s*.61,.12,.09,.16,0x98989a);
 box(-L-.08,.17,s*.61,.015,.068,.132,0x14141a);
 if(cfg.wing)box(-L+.202,b-.024,s*.53,.078,.25,.071,ink);}
 if(cfg.wing){mat(4);box(-L+.157,b+.197,0,.278,.075,2*w,stripe);}
 else if(type<2){mat(4);box(g.top-.076,h-.077,0,.219,.062,2*R,c);}
 mat(11);box(-L-.037,.293,0,.03,.144,.44,0xdee5ea);
 box(-L-.057,.417,0,.011,.024,.44,0x255ba6);
 if(!far){
 for(int i=0;i<7;i++){box(-L-.055,.321,i*.051-.155,.012,.066,.029,ink);
 box(-L-.064,.34,i*.051-.155,.01,.019,.014,white);}
 box(-L-.058,b-.19,0,.014,.055,.089,0xb2c3ca);}
 if(player&&braking){mat(7);box(g.top-.19,h-.094,0,.032,.036,.41,0xff2010);}
 if(type==5){
 mat(11);
 for(int s:{-1,1}){
 box(-L-.036,.49,s*.638,.081,.34,.134,0x8f1422);
 mat(7);box(-L-.08,.708,s*.64,.02,.08,.137,0xff9e17);mat(11);
 box(0,.467,s*(w+.006),2.89,.034,.013,0x12253d);
 if(ladder){
 box(-.16,.60,s*(w+.009),1.19,.213,.021,0x067a99);
 for(int j=0;j<4;j++)box(-.62+.094*j,.536,s*(w+.024),.051,.038*(j+1),.016,white);
 box(.075,.61,s*(w+.024),.51,.056,.016,white);}
 }
 if(ladder){
 for(int s:{-1,1}){
 box(s*.64,h+.015,0,.101,.102,1.55,ink);
 box(s*.64,h-.055,s*.52,.094,.152,.1,ink);}
 glEnd();glPushMatrix();glTranslatef(0,h+.116,.11);
 glRotatef(player?.27*sin(spin*.03):0,0,0,1);glBegin(7);
 for(int tier=0;tier<2;tier++){
 float y=tier*.128;
 for(int s:{-1,1}){
 box(.13*tier,y,s*.347,4.58,.119,.058,0xe7edf1);
 box(.13*tier,y+.041,s*.379,4.58,.03,.006,0x7d8997);
 for(int j:{-1,1})box(.13*tier+j*2.255,y-.007,s*.347,.104,.138,.076,0xf45c15);}
 for(int k=-7;k<=7;k++)box(k*.287+.13*tier,y+.023,0,.057,.052,.68,0xbbcbd1);}
 for(int s:{-1,1}){box(s*.64,.25,0,.076,.018,.81,0xff6400);
 for(int j:{-1,1})box(s*.64,-.035,j*.397,.076,.31,.025,0xff6400);}
 glEnd();pop();glBegin(7);}}
 mat(0);glEnd();pop();
 for(int s:{-1,1})for(int j:{-1,1}){
 place(j*axle,g.wheel+.012,s*(w-.084),player&&j==1?wheelAngle:0);
 glRotatef(-spin,0,0,1);wheel(g.wheel,s,cfg.rims?stripe:0xd9dadc,type,far);pop();}}
