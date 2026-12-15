// Procedural mix. Audio thread only sees scalar atomics, never the simulation.
atomic<int> rpm{0},station{1},wind{0},skid{0},collision{0},turbo{0},drops{0};
atomic<int> matchNoise{0},roar{0},rumble{0};
void mixState(){
 bool live=screen==1&&!photo;
 rpm=live?int((900+engine*5750)*specs[C].cylinders/120):0;
 wind=live?int(abs(me.s)*1.2):0;skid=live?int(abs(slide)*160):0;
 collision=live?int(hitSound*100):0;turbo=live?int(air*100):0;auto sky=skyNow();drops=live?int(sky.rain*1000):0;
 rumble=live?int(sky.thunder*100):0;
 matchNoise=(live&&stadium)||screen==7;
 roar=live&&stadium?int(min(1.f,arena::celebration*.35f)*100):0;}
void audio(P,B*buf,int bytes){
 static double time=0,phase=0,hz=0,low=0,high=0,whistle=0,bass=0,lead=0;
 static U random=14;
 auto*out=(int16_t*)buf;int r=station.load(),motor=rpm.load();
 double speed=wind*.01,slip=skid*.01,bump=collision*.01,jet=turbo*.01,rain=drops*.001;
 static double crowd=0,roll=0,mid=0;
 const double fans=matchNoise.load(),cheer=roar*.01,storm=rumble*.01;
 for(int i=0;i<bytes/2;i++){
 time+=1./44100;hz+=(motor-hz)*.0019;
 random=1664525*random+1013904223;
 double n=double(random)/2147483648.-1;low+=.041*(n-low);high+=.29*(n-high);
 phase+=hz*6.2831853/44100.;whistle+=(724+jet*670+slip*209+low*220)*6.2831853/44100;
 double a=motor?(.088*sin(phase)+.04*sin(2*phase+.52)+.026*sin(3.02*phase)+.014*sin(4*phase+n*.1))*(.59+.53*speed):0;
 a+=low*(speed*.24+jet*.21+bump*.77)+high*(speed*.041+rain*.057+.089*slip)+.039*jet*sin(whistle)+.093*slip*sin(whistle+2*low)+.29*bump*sin(308*time);
 roll+=.009*(n-roll);mid+=.128*(n-mid);
 a+=storm*(roll*1.37+.04*sin(time*292+2*low));
 crowd+=.001*(fans-crowd);
 if(crowd>.001){
  double beat=time*2.12,frac=beat-floor(beat),bar=fmod(beat,8.);
  double drum=.132*sin(frac*188+2.1*(1-exp(-18*frac)))*exp(-frac*8);
  double clap=(n-mid)*exp(-18*fmod(beat+.5,1.))*.067;
  const int melody[]={155,155,174,196,196,174,155,0};
  double freq=melody[int(bar)],wave=.0;
  if(freq){
   double p=6.2831853*freq*time;
   wave=(sin(p)+sin(p*1.013)+sin(p*.982)+.4*sin(p*2))*.016*sin(frac*pi);
  }
  a+=crowd*(drum+clap+wave+(mid-low)*(.26+.1*sin(3.3*time)+.49*cheer)+low*.26);
  if(cheer>0)a+=crowd*cheer*.036*sin(10740*time+4*sin(time*46))*max(0.,sin(10*time));
 }
 if(r){
 double beat=time*(r==1?115:r==2?154:88)/60,frac=beat-floor(beat);
 int seq[][8]={{0,7,12,15,10,7,3,7},{0,12,7,3,0,10,7,12},{0,3,10,7,14,10,3,7}};
 int root=seq[r-1][int(beat/4)%4];
 double f=55*exp2(root/12.),l=f*4*exp2(seq[r-1][int(beat*2)%8]/12.);
 bass+=6.2831853*f/44100;lead+=6.2831853*l/44100;
 a+=.098*sin(frac*(420-180*frac))*exp(-frac*13)+.073*sin(bass)*(1-frac)
 +.052*sin(lead+.27*sin(lead*2))*pow(1-fmod(beat*2,1.),2)+.03*(n-high)*exp(-fmod(beat*2,1.)*16);
 if(int(beat)%2)a+=high*.115*exp(-frac*15);}
 out[i]=clamp(a,-1.,1.)*30300;}}
