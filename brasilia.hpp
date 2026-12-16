// Local coordinates: +X front. Axles are 2.40 m apart.
void brasilia(const Custom&cfg,int paint,int accent,bool stop,bool far){
 constexpr int chrome=0xc0c9cf,rubber=0x161820;
 auto disc=[](float x,float y,float z,float r,int color){
  col(color);for(int i=0;i<20;i++){
   auto point=[&](int j){v(x,y+r*cos(j*pi/10),z+r*sin(j*pi/10));};
   v(x,y,z);point(i);point(i+1);v(x,y,z);
  }
 };
 // End sections, rolled shoulders and stepped luggage hood.
 struct Section{float x,w,y;};
 Section body[]={{-2,.691,.81},{-1.93,.775,.85},{-1.58,.8,.862},{1.06,.8,.862},{1.76,.787,.791},{1.96,.74,.735},{2,.663,.706}};
 for(int i=0;i<6;i++)for(int s:{-1,1}){
  auto q=[&](Section a,int k){
   float u[]={0,.70f,.922f,.991f,1,.99f,.947f};
   float y[]={a.y+.02f,a.y+.011f,a.y,a.y-.048f,.523f,.357f,.184f};
   v(a.x,y[k],s*a.w*u[k]);};
  for(int k=0;k<6;k++){
   col(paint);q(body[i],k);q(body[i+1],k);q(body[i+1],k+1);q(body[i],k+1);}
 }
 for(int s:{-1,1}){
  box(1.993*s,.181,0,.014,s==1?.525:.63,1.384,paint);
  box(s*1.992,.289,0,.097,.103,1.549,chrome);
  mat(11);box(s*2.044,.321,0,.012,.031,1.545,rubber);
  for(int side:{-1,1}){
   box(s*1.845,.292,.761*side,.328,.09,.052,chrome);
   box(s*1.856,.32,.79*side,.31,.03,.012,rubber);}
  mat(4);
 }
 // Swept cabin with a thin metal gasket around each pane.
 auto pane=[&](int s,int face,float u,float t){
  float a=-1.868+.37*t,b=1.06-.61*t,w=.731-.075*t+.015*sin(t*pi);
  float x=face?(face<0?a:b)+face*.042*sin(pi*u):a+(b-a)*u;
  v(x,.865+.566*t,s*w*(face?2*u-1:1));};
 auto window=[&](int s,int face,float l,float r,float lo,float hi){
  mat(5);col(ink);
  for(int k=0;k<8;k++){
   float a=l+(r-l)*k/8,b=l+(r-l)*(k+1)/8;
   pane(s,face,a,lo);pane(s,face,b,lo);pane(s,face,b,hi);pane(s,face,a,hi);}
 };
 for(int s:{-1,1}){
  mat(4);col(paint);
  for(int f:{0,s}){
   int side=f?1:s;
   for(int j=0;j<8;j++){
    float a=j/8.f,b=a+.125;
    for(float t:{0.f,.935f}){
     pane(side,f,a,t);pane(side,f,b,t);pane(side,f,b,t+.065);pane(side,f,a,t+.065);}}
   auto post=[&](float a,float b){pane(side,f,a,0);pane(side,f,b,0);pane(side,f,b,1);pane(side,f,a,1);};
   post(0,.043);post(.957,1);
   if(!f){post(.43,.46);post(.836,.848);}
  }
  window(1,s,.043,.957,.065,.935);
  window(s,0,.043,.43,.065,.935);window(s,0,.46,.836,.065,.935);window(s,0,.848,.957,.065,.935);
  mat(11);
  box(0,.854,s*.74,2.55,.018,.023,chrome);
  box(-.456,.219,s*.799,.013,.62,.013,0x85641c);
  box(.784,.229,s*.8,.011,.604,.014,0x85641c);
  box(-.32,.751,s*.819,.163,.031,.029,chrome);
  box(.73,.904,s*.792,.048,.035,.202,chrome);
  box(.706,.942,s*.875,.072,.083,.162,chrome);
  mat(5);box(.667,.95,s*.876,.01,.066,.139,ink);
  mat(11);
  for(int k=0;k<11;k++)box(-1.587+.031*k,.717,s*.797,.012,.094,.014,0x554118);
  // Pairs of recessed headlights and fluted reflectors.
  box(2.003,.418,s*.539,.026,.268,.468,chrome);
  for(float z:{.438f,.643f}){
   disc(2.023,.552,z*s,.104,rubber);disc(2.026,.552,z*s,.094,chrome);
   disc(2.03,.552,z*s,.078,0x596879);mat(7);
   disc(2.034,.552,z*s,.063,0xffedc0);mat(11);
   disc(2.038,.576,z*s,.024,white);}
  box(2.05,.311,.608*s,.017,.062,.175,0xff8415);
  box(-2.018,.477,.536*s,.052,.171,.409,rubber);
  mat(7);box(-2.05,.498,.485*s,.023,.13,.26,stop?0xff4b21:0xbd0e12);
  box(-2.05,.498,.668*s,.023,.13,.097,0xfd820a);
  mat(11);box(-2.066,.552,.536*s,.006,.014,.39,0x611617);
  if(!far){
   // Wipers follow the rake of the windshield.
   col(rubber);
   auto wipe=[&](float t,float u){v(1.12-.61*t-.041*abs(u),.865+.566*t,u*.723);};
   float k=s*.424;
   wipe(.085,k-.32);wipe(.15,k+.31);wipe(.173,k+.31);wipe(.108,k-.32);
   wipe(.043,k-.18);wipe(.125,k+.03);wipe(.125,k+.068);wipe(.043,k-.14);
  }
  if(cfg.pattern==2)box(0,.42,s*.8,3.32,.076,.012,accent);
  if(cfg.wing)box(-1.82,.833,s*.48,.06,.184,.04,rubber);
 }
 box(-2.01,.705,0,.023,.023,1.315,chrome);
 if(!far){
  col(chrome);v(1.49,.812,-.613);v(1.5,.812,-.622);v(1.424,1.36,-.622);v(1.42,1.36,-.616);
  box(1.502,.819,-.62,.037,.025,.037,rubber);
  for(int s:{-1,1}){
   col(chrome);v(2.031,.569,0);v(2.031,.576,0);v(2.031,.59,.035*s);v(2.031,.58,.038*s);
   v(2.031,.49,0);v(2.031,.511,0);v(2.031,.569,.044*s);v(2.031,.568,.056*s);}
 }
 if(cfg.wing)box(-1.85,1,0,.192,.05,1.53,accent);
 box(-2.03,.465,0,.064,.162,.448,white);box(-2.065,.6,0,.015,.028,.448,0x214194);
 for(int i=-3;i<=3;i++)box(-2.067,.501,i*.053,.014,.072,.024,ink);
 box(-2.01,.161,.55,.19,.059,.082,0x414550);
 box(2.012,.529,0,.01,.013,.656,chrome);
 disc(2.023,.536,0,.072,chrome);disc(2.027,.536,0,.056,ink);
 for(int s:{-1,1})for(int j:{-1,1}){
  for(int i=0;i<22;i++){
   auto rim=[&](int a,float r,float w){v(j*1.2+r*cos(pi*a/22),.314+r*sin(pi*a/22),s*w);};
   mat(11);col(rubber);rim(i,0,.807);rim(i+1,0,.807);rim(i+1,.34,.81);rim(i,.34,.81);
   mat(4);col(paint);rim(i,.34,.81);rim(i+1,.34,.81);rim(i+1,.385,.798);rim(i,.385,.798);
  }
 }
 mat(4);col(paint);
 auto roof=[](float x,float z,float lift){v(-1.50+1.965*x,1.431+.054*(1-z*z)+.013*sin(pi*x)+lift,.663*z);};
 for(int i=0;i<8;i++)for(int j=0;j<8;j++){
  float x=i*.125,z=j*.25-1;
  int art=cfg.art[(7-i)*8+j];
  bool band=(cfg.pattern==1&&(j==2||j==5))||(cfg.pattern==3&&(j==3||j==4));
  col(art&&!far?rgb(art-1):band?accent:paint);
  roof(x,z,0);roof(x+.125,z,0);roof(x+.125,z+.25,0);roof(x,z+.25,0);}
}
