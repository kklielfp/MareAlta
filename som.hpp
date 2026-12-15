// Procedural mix. Audio thread only sees scalar atomics, never the simulation.
atomic<int> rpm{0},station{1},wind{0},skid{0},collision{0},turbo{0},drops{0};
void mixState(){
 bool live=screen==1&&!photo;
 rpm=live?int((900+engine*5750)*specs[C].cylinders/120):0;
 wind=live?int(abs(me.s)*1.2):0;skid=live?int(abs(slide)*160):0;
 collision=live?int(hitSound*100):0;turbo=live?int(air*100):0;drops=live&&wet;}
void audio(P,B*buf,int bytes){
 static double time=0,phase=0,hz=0,low=0,high=0,whistle=0,bass=0,lead=0;
 static U random=14;
 auto*out=(int16_t*)buf;int r=station.load(),motor=rpm.load();
 double speed=wind*.01,slip=skid*.01,bump=collision*.01,jet=turbo*.01,rain=drops;
 for(int i=0;i<bytes/2;i++){
 time+=1./44100;hz+=(motor-hz)*.0019;
 random=1664525*random+1013904223;
 double n=double(random)/2147483648.-1;low+=.041*(n-low);high+=.29*(n-high);
 phase+=hz*6.2831853/44100.;whistle+=(724+jet*670+slip*209+low*220)*6.2831853/44100;
 double a=motor?(.088*sin(phase)+.04*sin(2*phase+.52)+.026*sin(3.02*phase)+.014*sin(4*phase+n*.1))*(.59+.53*speed):0;
 a+=low*(speed*.24+jet*.21+bump*.77)+high*(speed*.041+rain*.057+.089*slip)+.039*jet*sin(whistle)+.093*slip*sin(whistle+2*low)+.29*bump*sin(308*time);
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
