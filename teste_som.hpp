void validateSound(){
 using namespace stands;
 auto stationBefore=station.load();station=0;
 data1.qualified=1;start(6);cam=0;weather=1;
 auto n=arena::sample(45);me.a=n.a;me.p=arena::side(n,-8);
 me.s=36;mixState();
 assert(sources[0].left>sources[0].right&&sources[1].left<sources[1].right);
 float left=sources[0].left;
 me.p=arena::side(n,8);mixState();assert(sources[0].left<left);
 me.a=n.a+pi;mixState();
 assert(sources[0].left<sources[0].right&&sources[1].left>sources[1].right);
 me.a=n.a+.55;mixState();assert(sources[0].rate<1&&sources[1].rate>1);
 cam=1;mixState();assert(closed==1);cam=0;
 if(available){key(23);mixState();assert(!recorded);key(23);}
 int16_t block[882];double diff=0;int peak=0;
 for(int j=0;j<6900;j++){
  arena::match=j*.01;
  if(j==500){arena::lastGoal=1;arena::nextGoal=1;arena::celebration=6;}
  if(j==6200){arena::goals[1]=1;}
  if(j>=6200)arena::match=250+(j-6200)*.01;
  arena::celebration=max(0.f,arena::celebration-.01f);
  mixState();audio(nullptr,(B*)block,sizeof block);
  for(int i=0;i<882;i+=2){
   diff+=abs(block[i]-block[i+1]);peak=max(peak,max(abs(block[i]),abs(block[i+1])));
  }
  if(available&&j==400)assert(mixer.v[0].at>0&&mixer.v[1].at==0);
  if(j==3050||j==6150)assert(mixer.frames==30*44100);
  if(j==3150)assert(mixer.turn==1&&(!available||mixer.v[1].at>0));
  if(j==2950||j==6050)assert(mixer.frames>29*44100&&mixer.frames<30*44100);
  if(j==510)assert(scoring==1);
 }
 assert(endMatch&&scoring==1&&diff>100000&&peak<32767);
 start(2);mixState();assert(!matchNoise);
 for(int i=0;i<40;i++)audio(nullptr,(B*)block,sizeof block);
 for(int i=0;i<882;i+=2)assert(block[i]==block[i+1]);
 station=stationBefore;
 printf("Estereo %s, inversao, distancia, Doppler, cockpit, gol, apito e retorno a Orla OK. Pico %d/32767\n",available?"8 bits":"sintetico",peak);
}
