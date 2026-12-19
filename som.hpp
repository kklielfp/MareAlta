#include "torcidas.hpp"
atomic<int> rpm{0},station{1},wind{0},skid{0},collision{0},turbo{0},drops{0};
atomic<int> matchNoise{0},roar{0},rumble{0};
atomic<int> wallPitch{1000},wallPan{0};
void locateRig(bool live){
 float gain=0,rate=1,pan=0;
 if(live&&C==7&&cfgNow.wing&&soundWall)gain=.86;
 if(live&&!stadium)for(auto &t:traffic)if(t.pickup){
  float d=max(.1f,dist(me.p,t.p));
  float level=max(0.f,1-d/300)/(1+d*.031f);
  if(level<=gain)continue;
  float x=(t.p.x-me.p.x)/d,z=(t.p.z-me.p.z)/d;
  auto radial=[&](Driver &u){return u.s*(cos(u.a)*x+sin(u.a)*z);};
  rate=clamp((343.f+radial(me))/(343.f+radial(t)),.69f,1.43f);
  pan=(z*cos(me.a)-x*sin(me.a))*.78;
  gain=level;
 }
 wallPitch=int(rate*1000);wallPan=int(pan*1000);powerLevel=int(gain*1000);
}
void mixState(){
 bool live=screen==1&&!photo;
 locateRig(live);
 rpm=live?int((900+engine*5750)*specs[C].cylinders/120):0;
 wind=live?int(abs(me.s)*1.2):0;skid=live?int(abs(slide)*160):0;
 collision=live?int(hitSound*100):0;turbo=live?int(air*100):0;auto sky=skyNow();drops=live?int(sky.rain*1000):0;
 rumble=live?int(sky.thunder*100):0;
 stands::position(live);
 
 matchNoise=(live&&stadium)||screen==7;
 roar=live&&stadium?int(min(1.f,arena::celebration*.35f)*100):0;}
void audio(P,B*buf,int bytes){
 static double time=0,phase=0,hz=0,low=0,high=0,whistle=0,bass=0,lead=0;
 static U random=14;
 auto*out=(int16_t*)buf;int r=station.load(),motor=rpm.load();
 double speed=wind*.01,slip=skid*.01,bump=collision*.01,jet=turbo*.01,rain=drops*.001;
 static double crowd=0,roll=0,mid=0;
 const double fans=matchNoise.load(),cheer=roar*.01,storm=rumble*.01;
 const double level=powerLevel*.001,pitch06=wallPitch*.001,side06=wallPan*.001;
 stands::mixer.prepare();
 for(int i=0;i<bytes/4;i++){
 time+=1./44100;hz+=(motor-hz)*.0019;
 random=1664525*random+1013904223;
 double n=double(random)/2147483648.-1;low+=.041*(n-low);high+=.29*(n-high);
 phase+=hz*6.2831853/44100.;whistle+=(724+jet*670+slip*209+low*220)*6.2831853/44100;
 double a=motor?(.088*sin(phase)+.04*sin(2*phase+.52)+.026*sin(3.02*phase)+.014*sin(4*phase+n*.1))*(.59+.53*speed):0;
 a+=low*(speed*.24+jet*.21+bump*.77)+high*(speed*.041+rain*.057+.089*slip)+.039*jet*sin(whistle)+.093*slip*sin(whistle+2*low)+.29*bump*sin(308*time);
 roll+=.009*(n-roll);mid+=.128*(n-mid);
 a+=storm*(roll*1.37+.04*sin(time*292+2*low));
 crowd+=.001*(fans-crowd);
 stands::Stereo space{};
 if(crowd>.0001){
  space=stands::mixer.next(mid-low,cheer);
  a+=crowd*((mid-low)*.15+low*.10);
 }
 static double wallTime=0,volume=0,rate=1,balance=0;
 volume+=.001*(level-volume);rate+=.001*(pitch06-rate);balance+=.001*(side06-balance);
 double wall=0;
 if(volume>.0001){
  wallTime+=rate/44100;
  if(wallTime>=.45)wallTime-=.45;
  double u=wallTime,hat=fmod(u+.1125,.225);
  double phase06=6.283185*(57*u+1.75*(1-exp(-42*u)));
  wall=volume*((.41*sin(phase06)+.17*sin(2*phase06))*exp(-8*u)
       +.135*(n-high)*exp(-48*hat)+.1*mid*exp(-28*u));
 }
 if(i==0&&volume>.0001)beatMillis=int(wallTime*1000);
 if(r){
 double dry=a;
 double beat=time*(r==1?115:r==2?154:88)/60,frac=beat-floor(beat);
 int seq[][8]={{0,7,12,15,10,7,3,7},{0,12,7,3,0,10,7,12},{0,3,10,7,14,10,3,7}};
 int root=seq[r-1][int(beat/4)%4];
 double f=55*exp2(root/12.),l=f*4*exp2(seq[r-1][int(beat*2)%8]/12.);
 bass+=6.2831853*f/44100;lead+=6.2831853*l/44100;
 a+=.098*sin(frac*(420-180*frac))*exp(-frac*13)+.073*sin(bass)*(1-frac)
 +.052*sin(lead+.27*sin(lead*2))*pow(1-fmod(beat*2,1.),2)+.03*(n-high)*exp(-fmod(beat*2,1.)*16);
 if(int(beat)%2)a+=high*.115*exp(-frac*15);
 a=dry+(a-dry)*(1-.85*volume); }
 auto master=[](double x){
  double v=abs(x);
  if(v>.76)v=.76+(v-.76)/(1+5*(v-.76));
  return int16_t(copysign(v,x)*30300);
 };
 out[2*i]=master(a+crowd*space.l+wall*(1-balance));out[2*i+1]=master(a+crowd*space.r+wall*(1+balance));
 }}
