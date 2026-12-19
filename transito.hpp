// Coordinated signals in free roam along the urban waterfront.
constexpr int crosses[]={540,1080,1620,2160,4320,4860,5400};
int signal06(int x,float t){
 float phase=fmodf(t+x/180*3,32);
 return phase<19?2:phase<22?1:0;
}
void semaforos(Pt p,float range){
 if(mode!=2)return;
 glBegin(7);
 for(int x:crosses)if(abs(p.x-x)<range&&p.z<range){
  int active=signal06(x,elapsed);
  for(int s:{-1,1}){
   mat(11);box(x-s*11,0,s*11.1,.17,6.42,.17,0x364454);
   box(x-s*11,6.32,s*8,.16,.16,6.4,0x364454);
   box(x-s*11,4.76,s*5,.34,1.66,.64,ink);
   for(int k=0;k<3;k++){
    mat(k==active?7:11);
    int lights[]={0xff2417,0xffb209,0x04ff89};
    box(x-s*11.19,5.92-k*.51,s*5,.064,.369,.38,k==active?lights[k]:0x223137);
   }
  }
 }
 mat(0);glEnd();
}
float flowSpeed(const Driver &t,float cruise){
 if(mode!=2||abs(t.p.z)>10)return cruise;
 float dir=cos(t.a);
 for(int x:crosses){
  float d=(x-t.p.x)*dir-(t.large?17:14);
  if(d<-.1||d>140)continue;
  int lightNow=signal06(x,elapsed);
  if(!lightNow||(lightNow==1&&d>t.s*.8))
   cruise=min(cruise,sqrtf(max(0.f,13.f*d)));
 }
 for(auto&u:traffic){
  float dx=(u.p.x-t.p.x)*dir;
  if(dx<=0||dx>135||abs(t.p.z-u.p.z)>2)continue;
  float gap=dx-(t.large?4.5f:2.8f)-(u.large?4.5f:2.8f);
  cruise=min(cruise,sqrtf(max(0.f,12.f*gap+u.s*u.s)));
 }
 return cruise;
}
