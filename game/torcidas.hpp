// PCM samples are loaded before the SDL thread starts and remain immutable.
namespace stands {
string baseDir;
struct Clip {
 vector<B> pcm;
 bool read(const char* name){
  FILE* f=fopen((baseDir+name).c_str(),"rb");if(!f)return false;
  B h[44];bool ok=fread(h,1,44,f)==44;
  auto u32=[&](int i){return U(h[i])|(U(h[i+1])<<8)|(U(h[i+2])<<16)|(U(h[i+3])<<24);};
  if(ok)ok=!__builtin_memcmp(h,"RIFF",4)&&!__builtin_memcmp(h+8,"WAVEfmt ",8)
    &&u32(16)==16&&u32(20)==65537&&u32(24)==11025&&u32(32)==524289
    &&!__builtin_memcmp(h+36,"data",4)&&u32(40)>=11025&&u32(40)<=11025*90;
  if(ok){pcm.resize(u32(40));ok=fread(pcm.data(),1,pcm.size(),f)==pcm.size();}
  fclose(f);if(!ok)pcm.clear();return ok;
 }
 float next(float& at,float speed,bool loop=true)const{
  if(pcm.empty())return 0;
  if(at>=pcm.size()){if(!loop)return 0;at-=pcm.size();}
  int i=int(at);float part=at-i;
  float x=pcm[i],y=i+1<int(pcm.size())?pcm[i+1]:128;
  at+=speed*.25f;
  return (x+part*(y-x)-128.f)/128.f;
 }
};
Clip chants[2],boos,goal;
bool available=false,enabled=true;
void load(){
 available=chants[0].read("torcidas/cearamor.wav")&&chants[1].read("torcidas/tuf.wav")
   &&boos.read("torcidas/vaias.wav")&&goal.read("torcidas/gol.wav");
}
struct Source{
 atomic<float> left{0},right{0},rate{1},gain{0};
} sources[2];
atomic<float> closed{0},recorded{0},whistles{0};
// Each stand gets a single excerpt. Leave room for the drums between calls.
constexpr int chantSeconds=30,chantFrames=44100*chantSeconds;
constexpr float interval=chantSeconds+1.f;
atomic<int> chantTurn{-1};
atomic<int> scoring{-1},eventID{0},endMatch{0};
void position(bool live){
 bool preview=screen==7,active=live&&stadium;
 chantTurn=active&&arena::match<250?int(arena::match/interval):-1;
 closed=active&&cam==1?1.f:0.f;recorded=available&&enabled?1.f:0.f;
 if(!active&&!preview){scoring=-1;endMatch=0;whistles=0;return;}
 auto road=active?arena::nearest(me.p):arena::Projection{};
 float angleToRoad=active?road.a-me.a+(cam?0.f:follow):0;
 float lateral=active?me.s*sin(me.a-slide-road.a):0;
 float now=active?arena::match:0;
 bool final=now>=250.f;
 int winner=arena::goals[0]==arena::goals[1]?-1:int(arena::goals[1]>arena::goals[0]);
 int side=final?winner:arena::celebration>0?arena::lastGoal:-1;
 static int previous=-1;
 int id=active?(final?6:arena::nextGoal):0;
 if(id!=previous){previous=id;if(id&&side>=0){scoring=side;eventID++;}}
 scoring=active?side:-1;endMatch=final;
 float late=smooth01((now-200)/45.f);
 whistles=active&&!final&&side<0?.14f+.55f*pow(max(0.f,sin(.19f*now-1.7f)),6.f):0;
 for(int i=0;i<2;i++){
  float d=i?1.f:-1.f;
  float distance=15.f-d*road.offset;
  float pan=d*.81f*cos(angleToRoad);
  float volume=clamp(22.f/(7.f+distance),.58f,1.52f);
  auto& s=sources[i];
  s.left=volume*sqrt(.5f-.5f*pan);s.right=volume*sqrt(.5f+.5f*pan);
  s.rate=1+clamp(d*lateral/343.f,-.057f,.057f);
  float focus=.63f+.34f*d*sin(now*.31f-1.4f);
  if(active&&available&&enabled)focus=int(now/interval)%2==i?.94f:.52f;
  if(side>=0&&!preview)focus=side==i?1.1f:.20f;
  s.gain=preview?.43f:focus*(1+.19f*late);
 }
}
// Everything below belongs to the audio thread. No allocation, file I/O
// or access to the car or track inside the sample loop.
struct Voice{
 float l=0,r=0,level=0,rate=1,at=0,beat=0,tone=0;
 float tl=0,tr=0,tg=0,tp=1;
 void target(Source& s){tl=s.left;tr=s.right;tg=s.gain;tp=s.rate;}
 float play(int i,float noise,float real,float envelope){
  l+=(tl-l)*.0011f;r+=(tr-r)*.0011f;
  level+=(tg-level)*.00034f;rate+=(tp-rate)*.0007f;
  beat+=rate*2.15f/44100.f;if(beat>=8)beat-=8;
  float f=beat-floor(beat);
  int b=int(beat);
  float kick=(i?(b%4==2||b==7):(b%2==0))?1.f:.31f;
  float drum=kick*sin(f*(i?167:139)+3*(1-exp(-20*f)))*exp(-8*f);
  float snare=noise*exp(-19*fmodf(beat*2+(i?.5f:0.f),1.f));
  const int tune[2][8]={{147,147,175,196,175,147,131,0},{196,220,196,175,147,175,196,0}};
  tone+=rate*tune[i][b]*2*pi/44100.f;if(tone>=2*pi)tone-=2*pi;
  float sing=tune[i][b]?sin(pi*f)*(sin(tone)+.4f*sin(2*tone)):0;
  float backing=.116f*drum+.077f*snare+.048f*sing;
  float chant=envelope>0?chants[i].next(at,rate,false):0;
  return level*(backing*(1-.4f*real-.28f*real*envelope)+.54f*real*chant*envelope);

 }
};
struct Stereo{float l=0,r=0;};
struct Mixer {
 Voice v[2];float ambient=0,goalAt=0,real=0,filter=0,boo=0,finalTime=0;
 float tgtReal=0,tgtFilter=0,tgtBoo=0;
 int turn=-1,frames=0;
 int last=0,team=-1,head=0;bool final=false;
 Stereo delay[8192]={},low{};
 void prepare(){
  for(int i=0;i<2;i++)v[i].target(sources[i]);
  tgtReal=recorded;tgtFilter=closed;tgtBoo=whistles;
  int cue=chantTurn;
  if(cue!=turn){
   turn=cue;frames=0;
   v[0].at=v[1].at=0;
  }
  int cur=eventID;team=scoring;
  if(cur!=last){goalAt=0;last=cur;}
  final=endMatch;if(!final)finalTime=0;
 }
 Stereo next(float noise,float cheer){
  real+=(tgtReal-real)*.0005f;filter+=(tgtFilter-filter)*.001f;boo+=(tgtBoo-boo)*.0005f;
  float crowd=real*boos.next(ambient,1)*boo*.18f;
  float burst=team<0?0:real*goal.next(goalAt,1,false)*.65f;
  Stereo wet{};
  float seconds=frames/44100.f;
  float envelope=smooth01(seconds/.05f)*smooth01((chantSeconds-seconds)/.4f);
  if(turn>=0&&frames<chantFrames)frames++;
  for(int i=0;i<2;i++){
   float a=v[i].play(i,noise,real,turn>=0&&turn%2==i?envelope:0.f)+crowd;
   if(team==i)a+=burst+noise*(.32f*cheer+(final?.19f:0.f));
   wet.l+=v[i].l*a;wet.r+=v[i].r*a;
  }
  if(final){
   float t=finalTime;finalTime+=1.f/44100;
   float whistle=t<1.55f&&(t<.22f||(t>.39f&&t<.60f)||t>.82f)?.052f*sin(21600*t+1.6f*sin(108*t)):0.f;
   wet.l+=whistle;wet.r+=whistle;
  }
  // Early reflections from the opposite stand, then a diffuse return.
  Stereo a=delay[(head+8192-1723)&8191],b=delay[(head+8192-3011)&8191];
  wet.l+=.21f*a.r+.13f*b.l;wet.r+=.19f*b.l+.14f*a.r;
  delay[head]=wet;head=(head+1)&8191;
  low.l+=.155f*(wet.l-low.l);low.r+=.155f*(wet.r-low.r);
  return {wet.l*(1-filter)+.57f*filter*low.l,wet.r*(1-filter)+.57f*filter*low.r};
 }
};
Mixer mixer;
}
