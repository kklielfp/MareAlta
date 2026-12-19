// Test the real phase machine at subsecond steps, without modifying a save.
void validateClimate(){
 const float lo[]={180,20,60,20,120,60,60,20}, hi[]={360,40,120,45,240,120,180,40};
 Climate w;w.init(731);
 int count[8]={},flashes=0,echoes=0;
 for(int i=0;i<864000;i++){
  const auto prev=w;float now=i*.1f;
  w.step(.1f,sunLevel(now,0));
  assert(w.duration>=lo[w.stage]&&w.duration<=hi[w.stage]);
  assert(w.rain>=0&&w.rain<=1&&w.water>=0&&w.water<=1&&w.cloud>=0&&w.cloud<=1);
  assert(abs(prev.cloud-w.cloud)<.006&&abs(prev.rain-w.rain)<.011&&abs(prev.water-w.water)<.004);
  if(w.stage!=prev.stage){
   count[w.stage]++;
   assert(prev.t+.101f>=prev.duration);
  }
  if(w.stage==Climate::Drying&&w.t>17&&w.t<24)assert(w.rain==0&&w.water>.6f);
  if(w.flash>prev.flash)flashes++;
  if(w.thunder>prev.thunder)echoes++;
 }
 for(int n:count)assert(n>0);
 assert(flashes>0&&flashes-echoes>=0&&flashes-echoes<=1);
 for(int t=0;t<=600;t++)assert(abs(sunLevel(t,0)-sunLevel(t+600,0))<.0001);
 assert(abs(sunLevel(570,0)-.035)<.0001&&sunLevel(30,0)==1&&sunLevel(270,0)==1&&sunLevel(330,0)<.036);
 printf("24h simuladas: %d chuvas, %d temporais, %d passagens nubladas sem chuva. Raios/trovoes %d/%d. Ciclo de 600s OK\n",count[4],count[5],count[7],flashes,echoes);
}
void validate04(){
 using namespace arena;
 static_assert(__builtin_offsetof(Save,hilux)==584+sizeof(Custom));
 B k[512]={};
 validateClimate();
 Save restored;FILE*f=fopen(path.c_str(),"rb");
 assert(f&&fread(&restored,sizeof(Save),1,f)==1&&restored.qualified);fclose(f);
 settingsFile=path+".ajustes";
 data1=Save{};weather=1;portalBrake=false;sunMode=1;
 menu(0);sel=5;key(40);assert(!stadium&&screen==0);
 data1=restored;C=0;key(40);assert(screen==7);shot("entrada.ppm");
 key(40);assert(stadium&&bots.size()==5&&screen==1&&mode==0);
 printf("Castelao %.1fm\n",arena::length);
 assert(me.goal==0&&arena::pos[0]>0&&arena::pos[4]<0);
 shot("grid.ppm");wait1=0;shot("largada.ppm");
 auto road=[&](float s){
  auto n=sample(s);player=s;me={n.p,n.a,32.f,int(s*checkpoints/arena::length)};gear=4;engine=.75;
 };
 road(130);elapsed=match=times[0]+.5f;tick(.01f);clock1=match;
 assert(goals[0]+goals[1]==1&&celebration>5);
 int16_t wave[4096];mixState();audio(nullptr,(B*)wave,sizeof wave);assert(roar>0&&matchNoise);
 shot("arena.ppm");
 weather=2;sunMode=3;shot("arenachuva.ppm");
 road(323);shot("curva.ppm");road(525);shot("reta.ppm");
 photo=true;orbit=pi/2;rangePhoto=12;altitude=4;aim=5;shot("torcida.ppm");photo=false;
 assert(glGetError()==0);
 key(41);assert(screen==4);sel=1;key(40);assert(stadium&&mode==0&&wait1==3);
 key(41);sel=2;key(40);assert(screen==0);sel=5;key(40);key(7);key(40);assert(stadium&&mode==2);
 key(43);assert(!atlas);key(27);assert(stadium&&me.s==0);quality=0;shot("livre.ppm");quality=1;
 weather=0;sunMode=0;
 localSky.init(42);cycle=0;
 for(int i=0;i<15500;i++)update(.01,k);
 float held=localSky.t;
 key(41);update(.01,k);key(41);key(59);update(.01,k);key(59);
 start(2);assert(!stadium&&localSky.t==held);
 key(43);update(.01,k);key(43);assert(localSky.t==held);
 start(6);update(.01,k);assert(localSky.t>held);
 puts("Clima preservado entre mapas e congelado em pausa, foto e guia OK");
 for(int j=-512;j<512;j++){
  auto n=sample(j*12.63f);auto projection=nearest(n.p);
  assert(abs(remainder(projection.s-n.s,arena::length))<.05f&&abs(projection.offset)<.05f);
 }
 weather=1;sunMode=1;
 start(5);wait1=0;
 for(int i=0;i<18000&&screen==1;i++)update(.01,k);
 assert(screen==5&&!won&&me.goal==0&&bestTimes[4]==0);
 printf("Rivais com IA normal, seco: %.1f s. Derrota sem recorde OK\n",elapsed);
 for(int i=0;i<2;i++){
  int cash=data1.cash; start(5);wait1=0;portalBrake=i;
  for(int j=0;j<21000&&screen==1;j++){
   Node n=sample(player+max(14.f,me.s*.68f));
   float diff=angle(atan2(n.p.z-me.p.z,n.p.x-me.p.x)-me.a);
   float cmd=diff-steer*.182f;
   float k1=max(abs(curvature(player+16,35)),abs(curvature(player+51,35)));
   k[22]=!i&&me.s*me.s*k1>16.8f;k[26]=!k[22];
   k[4]=cmd<-.022;k[7]=cmd>.022;
   update(.01,k);
   assert(isfinite(player)&&abs(nearest(me.p).offset)<edge+.1f);
  }
  printf("Circuito assist %d: %d portais em %.1f s vitoria %d, player %.2f bot %.2f\n",i,me.goal,elapsed,won,player,pos[4]);
  fflush(stdout);assert(won&&me.goal==checkpoints*laps&&data1.cash==cash+3200);
 }
 float best=bestTimes[4];bestTimes[4]=0;settings(false);assert(best>0&&abs(bestTimes[4]-best)<.001f);
 remove(settingsFile.c_str());settingsFile.clear();
 assert(glGetError()==0);puts("Recorde do Castelao e premio OK");
 // Wet tarmac and contact with the rail at maximum speed. Reset must
 // preserve race progress, even after crossing the start in reverse.
 weather=2;portalBrake=false;C=5;cfgNow.wing=1;
 start(5);wait1=0;road(arena::length*.86f);
 int savedGate=me.goal;key(27);assert(me.goal==savedGate&&me.s==0);
 start(6);B gas[512]={};gas[22]=1;
 for(int i=0;i<160;i++)update(.01f,gas);
 assert(player<0&&me.goal==0);key(27);assert(me.s==0);
 gas[22]=0;gas[26]=1;
 for(int i=0;i<18000;i++){
   gas[4]=i%1500<110;gas[7]=i%2000>1800;gas[44]=i%1000>940;
   if(i%2100==0)key(27);
   update(.01f,gas);
   assert(isfinite(me.s)&&isfinite(player)&&abs(nearest(me.p).offset)<edge+.12f);
 }
 printf("18000 passos no circuito molhado, re, barreiras e reposicionamento OK\n");
}
