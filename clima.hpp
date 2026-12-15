// The game clock advances in driving time. Cloud cover, drops and surface
// water are independent. A menu, a map or a photo freezes all three.
float smooth01(float t){
 t=clamp(t,0.f,1.f);return t*t*(3-2*t);
}
float sunLevel(float time,int fixed){
 if(fixed)return fixed==1?1.f:fixed==2?.45f:.035f;
 float t=fmod(time,600.f);
 // Start halfway into sunrise, then 240 s day, 60 s dusk and 240 s night.
 t=fmod(t+30.f,600.f);
 return .035f+.965f*(smooth01(t/60)-smooth01((t-300)/60));
}
struct Climate {
 enum Stage{Clear,Gather,Cloudy,Drizzle,Rain,Storm,Drying,Disperse};
 Stage stage=Clear;
 U seed=1;
 float t=0,duration=240,rain=0,cloud=0,water=0,flash=0,thunder=0;
 float oldRain=0,oldCloud=0,oldWater=0,lightning=0,echo=0;
 bool first=true;
 float roll(){seed=1664525u*seed+1013904223u;return (seed>>8)/16777216.f;}
 void begin(Stage next,float seconds){
  t=0;duration=seconds;stage=next;
  oldRain=rain;oldCloud=cloud;oldWater=water;
  if(next==Storm)lightning=5+roll()*8;
 }
 void init(U s){*this=Climate{};seed=s;begin(Clear,180+180*roll());}
 void advance(float sun){
  switch(stage){
   case Clear:begin(Gather,20+20*roll());break;
   case Gather:begin(Cloudy,60+60*roll());break;
   case Cloudy:
    if(!first&&roll()<.24f)begin(Disperse,20+20*roll());
    else begin(Drizzle,20+25*roll());
    break;
   case Drizzle:first=false;begin(Rain,120+120*roll());break;
   case Rain:
    if(roll()<.22f){begin(Storm,60+60*roll());break;}
    [[fallthrough]];
   case Storm:begin(Drying,60+60*roll()+60*(1-sun));break;
   default:begin(Clear,180+180*roll());
  }
 }
 void step(float dt,float sun){
  t+=dt;
  float u=t/duration;
  flash=max(0.f,flash-dt*1.7f);thunder=max(0.f,thunder-dt*.38f);
  if(echo>0 && (echo-=dt)<=0)thunder=1;
  switch(stage){
   case Clear:cloud=rain=water=0;break;
   case Gather:cloud=.72f*smooth01(u);break;
   case Cloudy:cloud=.72f+.08f*smooth01(u);break;
   case Disperse:cloud=oldCloud*(1-smooth01(u));break;
   case Drizzle:rain=.25f*smooth01(u);water=.14f*smooth01(u);cloud=.8f+.08f*smooth01(u);break;
   case Rain:
    rain=.25f+(.45f+.08f*sin(t*.095f))*smooth01(t/25);
    cloud=.88f+.06f*smooth01(t/20);
    water=.14f+.72f*smooth01(t/57);break;
   case Storm:
    rain=oldRain+(.97f+.03f*sin(t*.24f)-oldRain)*smooth01(t/16);
    cloud=.94f+.06f*smooth01(t/14);water=.86f+.14f*smooth01(t/18);
    if((lightning-=dt)<=0){flash=1;echo=1.4f+roll()*2;lightning=16+roll()*24;}
    break;
   case Drying:
    rain=oldRain*(1-smooth01(t/16));cloud=oldCloud*(1-smooth01(u));
    water=oldWater*(1-smooth01((t-12)/(duration-12)));break;
  }
  if(t>=duration)advance(sun);
 }
 const char* label()const{
  if(rain>.83f)return "TEMPORAL";
  if(rain>.31f)return "CHUVA";
  if(rain>.01f)return "GAROA";
  if(water>.02f)return "SECANDO";
  return cloud>.38f?"NUBLADO":"SECO";
 }
};
Climate localSky;
Climate skyNow(){
 if(weather==0)return localSky;
 Climate fixed;
 if(weather==2){fixed.rain=.78;fixed.cloud=.94;fixed.water=1;}
 return fixed;
}
bool mirrorActive=false;
