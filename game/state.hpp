int widthPx=960,heightPx=540,sunMode=0;
float follow=0,shake=0,engine=0,air=0;
struct Track{Pt p;float a,t;};
vector<Track> tracks;
float yawRate=0,shiftTime=0,driftPoints=0,combo=1,chain=0,impactWait=0,hitSound=0;
int difficulty=1;
struct Motor{float mass,kw,drag,mu,ratio;int cylinders;};
constexpr Motor specs[]={{982,66,.65,1.01,47,3},{1110,112,.66,1.07,56,4},{1330,150,.69,1.09,62,4},{1470,302,.61,1.17,78,6},{1435,420,.66,1.21,85,10},{848,51,.67,.986,43.0556,4},{890,48,.76,.948,39.2,4},{2010,155,.97,.969,51,4}};
bool legendary(){return C==5&&cfgNow.wing;}
Motor activeMotor(){if(C==7&&cfgNow.wing)return {2270,155,1.21,.899,49,4};return legendary()?Motor{932,990,.57,1.18,116.66667,4}:specs[C];}
float redline(int gear){
 constexpr float share[]={0,.257,.423,.59,.749,.893,1};
 return (activeMotor().ratio+(legendary()?0:cfgNow.motor*1.6f))*share[gear];}
void clearDynamics(){
 lean=pitchBody=wheelAngle=follow=shake=air=yawRate=shiftTime=impactWait=hitSound=0;
 engine=.133;boost=drift=braking=false;}
void impact(float intensity){
 if(impactWait>0)return;
 impactWait=.32;shake=max(shake,intensity);hitSound=max(hitSound,intensity);
 combo=1;chain=0;}
const char* hours[]={"CICLO","DIA","ENTARDECER","NOITE"};
const char* levels[]={"LEVE","NORMAL","EXPERT"};
bool photo=false,hud=true;
float aim=.73;
float orbit=-.8,rangePhoto=5,altitude=1.46;
float bestTimes[5]={};
int raceID=0;
bool portalBrake=false;
string settingsFile;
void settings(bool write){
 if(settingsFile.empty())return;
 FILE*f=fopen(settingsFile.c_str(),write?"w":"r");if(!f)return;
 if(write)fprintf(f,"%d %d %d %d %d %d %.4f %.4f %.4f %d %.4f\n",quality,sunMode,weather,difficulty,radio,cam,bestTimes[0],bestTimes[1],bestTimes[2],int(portalBrake),bestTimes[4]);
 else{
 int q,h,w,d,r,c;float t[3];
 if(fscanf(f,"%d %d %d %d %d %d %f %f %f",&q,&h,&w,&d,&r,&c,&t[0],&t[1],&t[2])==9){
 int opt=0;portalBrake=fscanf(f,"%d",&opt)==1&&opt==1;
 float record=0;if(fscanf(f,"%f",&record)==1&&record>0&&record<86400)bestTimes[4]=record;
 quality=clamp(q,0,2);sunMode=clamp(h,0,3);weather=clamp(w,0,2);difficulty=clamp(d,0,2);radio=clamp(r,0,3);cam=clamp(c,0,2);
 for(int i=0;i<3;i++)if(t[i]>0&&t[i]<86400)bestTimes[i]=t[i];}}
 fclose(f);}
