// Clock shared between audio and the moving speaker cones.
atomic<int> beatMillis{0},powerLevel{0};
bool soundWall=true;
int rgbMode=0;
float pulse06(){return expf(-beatMillis.load()*.012f);}
int led06(float offset){
 float a=(rgbMode?float(rgbMode)*2:offset+beatMillis.load()*.0004f)+clock1*(rgbMode?0:2.4f);
 auto ch=[&](float x){return int(35+220*powf(.5f+.5f*cosf(a+x),2));};
 return (ch(0)<<16)|(ch(4.189)<<8)|ch(2.094);
}
void pickups(Custom t,int c,int trim,bool player,bool far){
 const int black=0x11151d,silver=0xb3c2cc;
 bool rig=t.wing,lit=rig&&(!player||soundWall);
 float drop=rig?.087f:0;
 glEnd();glPushMatrix();glTranslatef(0,-drop,0);glBegin(7);
 mat(4);
 // Tapered double cab, broad shoulders, recessed bed.
 struct Loop {float x0,x1,w,y;};
 auto band=[](Loop a,Loop b1,int paint,int glass){
  for(int s:{-1,1}){
   mat(glass?5:4);col(paint);
   v(a.x0,a.y,s*a.w);v(a.x1,a.y,s*a.w);v(b1.x1,b1.y,s*b1.w);v(b1.x0,b1.y,s*b1.w);
   float x=s<0?a.x0:a.x1,y=s<0?b1.x0:b1.x1;
   v(x,a.y,-a.w);v(x,a.y,a.w);v(y,b1.y,b1.w);v(y,b1.y,-b1.w);
  }
 };
 Loop base{-2.55,2.55,.947,.52},belt{-2.51,2.46,.942,.98},hood{-2.45,2.29,.857,1.065};
 band({-2.49,2.49,.896,.29},base,c,0);band(base,belt,c,0);band(belt,hood,c,0);
 slab(.743,0,3.10,1.714,1.066,c);
 mat(11);slab(-1.638,0,1.65,1.66,1.064,black);
 mat(4);for(int s:{-1,1})box(-1.66,1.05,s*.87,1.68,.09,.115,c);
 box(-2.46,1.04,0,.095,.093,1.74,c);
 Loop bot{-.87,1.43,.866,1.065},top{-.759,.789,.739,1.706};
 band(bot,top,black,1);band(top,{-.704,.726,.69,1.77},c,0);
 slab(.011,0,1.43,1.39,1.77,c);
 for(int s:{-1,1}){
  for(int j=0;j<3;j++){
   float a[]={-.868,.121,1.35},b[]={-.759,.083,.735};
   mat(j==1?11:4);col(j==1?black:c);
   for(float u:{0.f,.087f}){v(a[j]+u,1.061,s*.874);v(b[j]+u,1.709,s*.747);}
  }
  mat(11);box(.133,.232,s*.957,2.19,.072,.174,black);
  box(.13,.28,s*1.035,2.09,.02,.025,silver);
  box(1.062,1.137,s*.97,.215,.118,.30,c);
  box(.947,1.15,s*1.013,.014,.084,.189,black);
  for(float x:{-.794f,.161f}){
   box(x,.38,s*.95,.012,.59,.012,black);
   box(x+.167,.895,s*.952,.164,.04,.026,silver);}
  if(t.pattern==2)box(0,.81,s*.95,4.81,.062,.017,trim);
  for(int j:{-1,1})for(int k=0;k<16;k++){
   auto arch=[&](int n,float r,float w){v(j*1.566+r*cos(n*pi/16),.39+drop+r*sin(n*pi/16),s*w);};
   col(black);arch(k,.414,1.034);arch(k+1,.414,1.034);arch(k+1,.46,1.034);arch(k,.46,1.034);
   col(c);arch(k,.46,1.034);arch(k+1,.46,1.034);arch(k+1,.51,.94);arch(k,.51,.94);
  }
  mat(11);box(-2.54,.638,s*.801,.083,.391,.23,black);
  mat(7);box(-2.59,.648,s*.801,.024,.36,.187,player&&braking?0xff5542:0xbf071d);
  box(-2.605,.851,s*.801,.019,.066,.168,0xffbd62);
  box(2.511,.806,s*.69,.074,.122,.437,white);
  box(2.56,.431,s*.72,.055,.082,.16,white);
  mat(11);box(s*2.537,.315,0,.14,.113,1.89,silver);
  box(s*2.617,.33,0,.024,.112,.367,white);
 }
 box(-2.537,.881,0,.042,.081,.311,black);
 box(2.544,.49,0,.084,.45,.967,black);
 for(int j=0;j<5;j++)box(2.59,.542+.084*j,0,.027,.021,.95,silver);
 box(2.614,.67,0,.032,.119,.152,silver);
 // Tailgate stamping, bumper guards, side repeaters, window trim.
 mat(11);
 box(-2.546,.63,0,.026,.196,.441,0x242838);
 box(-2.568,.642,0,.022,.16,.414,0xe0e4eb);
 box(-2.584,.771,0,.012,.031,.407,0x2459a4);
 for(int j=-3;j<=3;j++)box(-2.583,.674,.048*j,.014,.067,.021,ink);
 for(int s:{-1,1}){
  box(-1.66,1.127,s*.875,1.663,.031,.132,black);
  box(-2.554,.526,s*.467,.017,.019,.441,silver);
  box(-2.586,.39,s*.765,.09,.064,.235,black);
  box(.212,1.07,s*.877,2.11,.026,.023,silver);
  box(.214,.932,s*.948,2.18,.018,.014,silver);
  box(1.067,1.151,s*1.12,.155,.019,.011,0xffb12a);
  box(2.546,.743,s*.684,.058,.037,.412,black);
  box(2.535,.81,s*.887,.054,.099,.049,0xffa02a);
  box(2.562,.393,s*.726,.063,.032,.215,black);
  box(2.552,.981,s*.632,.016,.012,.484,silver);
  mat(4);col(c);
  v(1.404,1.066,s*.579);v(2.29,1.066,s*.626);v(2.197,1.108,s*.49);v(1.408,1.115,s*.48);
  v(1.408,1.115,0);v(2.197,1.108,0);v(2.197,1.108,s*.49);v(1.408,1.115,s*.48);
  mat(11);
 }
 col(c);mat(4);
 v(2.197,1.108,-.49);v(2.197,1.108,.49);v(2.29,1.066,.626);v(2.29,1.066,-.626);
 if(rig){
  // Four subwoofers, twin columns of horns and a perimeter light strip.
  int red=0xc41932;
  mat(4);box(-1.37,1.07,0,.61,1.265,1.684,red);
  mat(11);box(-1.69,1.127,0,.052,1.157,1.59,0x222532);
  for(int s:{-1,1}){
   box(-1.718,1.111,s*.653,.087,1.2,.291,white);
   for(int j=0;j<2;j++)box(-1.722,1.118+1.162*j,0,.036,.037,1.65,silver);
   if(!far)for(int j=0;j<4;j++)box(-1.33,1.206+.29*j,s*.849,.46,.071,.032,white);
  }
  float beat=lit?pulse06():0,glow=lit?clamp((.8f-light)*2,0.f,1.f):0;
  for(int s:{-1,1})for(int j=0;j<6;j++){
   bool sub=j<2;float z=s*(sub?.25:.655),y=sub?1.415+j*.546:1.282+(j-2)*.287;
   float r=sub?.238:.112;int n=far?8:sub?24:14;
   for(int k=0;k<n;k++){
    auto ring=[&](float u,float x,float w,int m,int color){
     mat(m);col(color,1,m==7?.66+.34*beat:1);
     auto p=[&](int l,float scale,float depth){v(-depth,y+r*scale*cos(l*2*pi/n),z+r*scale*sin(l*2*pi/n));};
     p(k,u,1.795);p(k+1,u,1.795);p(k+1,w,x);p(k,w,x);};
    ring(1,1.795,.857,glow>.05?7:11,glow>.05?led06(j*.58+s):silver);
    ring(.856,1.767,0,11,k<n/2?0x0c1019:0x272b34);
    if(!far){
     mat(11);col(sub?0x434857:0x929aaa);
     float a=k*2*pi/n,b=(k+1)*2*pi/n;
     v(-1.804-beat*.046,y,z);v(-1.798,y+.34*r*cos(a),z+.34*r*sin(a));v(-1.798,y+.34*r*cos(b),z+.34*r*sin(b));v(-1.804-beat*.046,y,z);
    }
   }
  }
  if(glow>.05){mat(7);for(int s:{-1,1}){box(-1.779,1.11,s*.818,.022,1.21,.023,led06(s));box(-1.362,1.09,s*.864,.648,.029,.023,led06(s));}}
 }
 glEnd();pop();glBegin(7);
}
