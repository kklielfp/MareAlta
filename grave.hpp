// 150 BPM. Render one bar pair outside SDL's mixer and resample for Doppler.
namespace grave {
constexpr int step=4410, length=step*32;
float pcm[length];
unsigned short elapsedMs[length];
void init(){
 unsigned seed=102;
 double lp=0;
 int last=0;
 const int hit[32]={
  3,0,0,0, 2,0,0,3, 0,0,2,0, 3,0,0,0,
  3,0,0,2, 0,0,3,0, 2,0,0,0, 3,0,2,0};
 for(int i=0;i<length;i++){
  int k=i/step;
  if(i%step==0&&hit[k])last=k;
  double t=(i-last*step)/44100.,u=(i%step)/44100.;
  elapsedMs[i]=int(t*1000);
  double fade=min(1.,(step-i%step)/300.);
  double env=min(1.,t*800)*exp(-3.8*t)*(hit[last]==3?1:.77);
  if(hit[(k+1)%32])env*=fade;
  // Sub and saturated upper partials carry the rhythm on small speakers.
  double root=last==28?46.25:last==24?55.:61.74;
  double p=6.283185307*(root*t+1.44*(1-exp(-63*t)));
  double bass=tanh(2.28*sin(p)+.48*sin(2*p)+.28*sin(3*p))+.22*sin(3*p)+.13*sin(5*p);
  seed=1664525*seed+1013904223;
  double noise=double(seed)/2147483648.-1;
  lp+=.34*(noise-lp);
  double snap=(k%8==4?.29*lp+.09*sin(6.283185*184*u):0)*exp(-29*u);
  double hat=(k%2?.10:.035)*(noise-lp)*exp(-66*u);
  // Short call and response between the bass hits.
  int note=k%16;
  double tone=note==2||note==6||note==9||note==13? .088*sin(6.283185*(note==9?369.99:308.7)*u+.52*sin(3879*u))*exp(-13*u):0;
  pcm[i]=.485*env*bass+(snap+hat+tone)*fade*min(1.,u*1000);
 }
}
}
