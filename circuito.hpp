// Closed spline measured by arc length. Road, AI, collision, race order,
// respawn and the minimap use the same coordinate along the track.
namespace arena {
struct Node{Pt p;float a,s;};
struct Projection{float s,offset,a;};
constexpr int checkpoints=8,laps=2;
constexpr float edge=11.1f;
const Pt control[]={
 {-446,0},{-311,0},{-240,-19},{-179,-112},{-87,-155},
 {55,-163},{174,-197},{273,-156},{297,-51},{243,42},
 {171,134},{61,160},{-73,157},{-165,123},{-280,175},
 {-408,212},{-523,177},{-561,102},{-532,29}};
vector<Node> pathNodes;
float length=0;
float player=0;
float pos[5],line[5];
int goals[2]={},lastGoal=-1;
float celebration=0,match=0;
int minute(){return min(90,1+int(match*.36f));}
int nextGoal=0;
U matchSeed=0;
float times[5];
int scoringTeam[5];
void resetMatch(){
 // Keep the score independent of the weather random sequence.
 auto draw=[](){matchSeed=1664525u*matchSeed+1013904223u;return matchSeed>>16;};
 for(int i=0;i<5;i++){
  times[i]=i?46.f*i+9+draw()%40:14+draw()%14;
  scoringTeam[i]=draw()%2;
 }
 match=0;goals[0]=goals[1]=nextGoal=0;lastGoal=-1;celebration=0;
}
void tick(float dt){
 celebration=max(0.f,celebration-dt);
 match+=dt;
 if(match>=260)resetMatch();
 if(nextGoal<5&&match>=times[nextGoal]){
  lastGoal=scoringTeam[nextGoal];goals[lastGoal]++;
  nextGoal++;celebration=6;
 }
}
void prepare(){
 if(!pathNodes.empty())return;
 constexpr int n=sizeof(control)/sizeof(Pt),steps=20;
 for(int i=0;i<=n*steps;i++){
  int j=i/steps;float t=float(i%steps)/steps;
  auto get=[&](int k){return control[(j+k+n)%n];};
  auto cubic=[&](float a,float b,float c,float d){
   return b+.5f*t*((c-a)+t*((2*a-5*b+4*c-d)+t*(3*(b-c)+d-a)));};
  Pt a=get(-1),b=get(0),c=get(1),d=get(2);
  Pt p={cubic(a.x,b.x,c.x,d.x),cubic(a.z,b.z,c.z,d.z)};
  if(i)length+=dist(pathNodes.back().p,p);
  pathNodes.push_back({p,0,length});
 }
 for(int i=0;i<=n*steps;i++){
  Pt a=pathNodes[(i+n*steps-1)%(n*steps)].p,b=pathNodes[(i+1)%(n*steps)].p;
  pathNodes[i].a=atan2(b.z-a.z,b.x-a.x);
 }
}
Pt side(Node k,float w){return {k.p.x-w*sin(k.a),k.p.z+w*cos(k.a)};}
Node sample(float s){
 float u=fmod(s,length);if(u<0)u+=length;
 auto b=lower_bound(pathNodes.begin()+1,pathNodes.end(),u,[](Node n,float v){return n.s<v;});
 auto a=b-1;float k=(u-a->s)/(b->s-a->s);
 return {{a->p.x+(b->p.x-a->p.x)*k,a->p.z+(b->p.z-a->p.z)*k},a->a+k*angle(b->a-a->a),u};
}
Projection nearest(Pt p){
 float best=1e12;Projection out{};
 for(size_t i=1;i<pathNodes.size();i++){
  const auto &a=pathNodes[i-1],&b=pathNodes[i];
  float x=p.x-a.p.x,z=p.z-a.p.z,dx=b.p.x-a.p.x,dz=b.p.z-a.p.z;
  float q=clamp((x*dx+z*dz)/(dx*dx+dz*dz),0.f,1.f);
  float d=(x-q*dx)*(x-q*dx)+(z-q*dz)*(z-q*dz);
  if(d<best){best=d;out={a.s+q*(b.s-a.s),(z*dx-x*dz)/(b.s-a.s),a.a+q*angle(b.a-a.a)};}
 }
 return out;
}
void spawn(){
 prepare();resetMatch();player=0;grid=sample(0).p;
 me={grid,sample(0).a};traffic.clear();bots.resize(5);route.clear();
 for(int j=1;j<=checkpoints*laps;j++)route.push_back(sample(length*j/checkpoints).p);
 for(int i=0;i<5;i++){
  constexpr float lane[]={-3.75f,4.6f,-8.8f,8.2f,-6.27f};
  pos[i]=i<2?12-i*6:6-i*6;line[i]=lane[i];
  auto node=sample(pos[i]);bots[i]={side(node,line[i]),node.a};
 }
}
void recover(){
 auto n=sample(player);int goal=me.goal;reset();me={n.p,n.a,0,goal};tracks.clear();
}
float curvature(float s,float distance){
 return angle(sample(s+distance).a-sample(s).a)/distance;
}
void race(float dt){
 auto proj=nearest(me.p);
 player+=remainder(proj.s-player,length);
 if(mode>=2)return;
 if(player>=length*(me.goal+1)/checkpoints){
  if(++me.goal==laps*checkpoints){finish(true);return;}
  nitro=min(1.f,nitro+.23f);note(me.goal==checkpoints?"VOLTA FINAL":"PORTAL + NITRO");
 }
 for(int i=0;i<5;i++){
  auto &bot=bots[i];contact(bot);
  float k=max(abs(curvature(pos[i]+10,35)),abs(curvature(pos[i]+49,35)));
  float cap=min(32.f+difficulty*4.3f+i*.85f,sqrt((12.8f+difficulty*2.5f)/max(.001f,k)));
  cap*=1-.104f*skyNow().water;
  bot.s+=clamp(cap-bot.s,-11.f*dt,(5.1f+i*.32f+difficulty*.7f)*dt);
  pos[i]+=bot.s*dt;
  if(pos[i]>=length*laps){finish(false);return;}
  Node n=sample(pos[i]);bot.a=n.a;
  bot.p=side(n,line[i]+sin(pos[i]*.013f+i)*.31f);
  bot.goal=max(0,int(pos[i]*checkpoints/length));
 }
}
}
