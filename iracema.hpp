// Silhueta em coordenadas locais. Z separa os membros próximos e distantes.
// A curva cúbica interpola posição e raio. Os anéis formam a malha fechada.
extern "C" void glNormal3f(float,float,float);
namespace escultura {
struct No{float x,y,z,r;
 No operator+(No b)const{return {x+b.x,y+b.y,z+b.z,r+b.r};}
 No operator*(float k)const{return {x*k,y*k,z*k,r*k};}};
void ponto(No p){v((p.x-522)*.0145f,4.04f+(438-p.y)*.0145f,p.z*.0145f);}
void curva(vector<No> path,int lados=12,int passos=3){
 int n=int(path.size());vector<No> rings;
 for(int i=0;i<n-1;i++){
 auto a=path[i],b=path[i+1],da=(b+path[max(i-1,0)]*(-1))*.5f,db=(path[min(i+2,n-1)]+a*(-1))*.5f;
 for(int j=0;j<passos;j++){
 float t=float(j)/passos,k=1-t;
 rings.push_back(a*(k*k*(1+2*t))+da*(t*k*k)+b*(t*t*(3-2*t))+db*(-t*t*k));}}
 rings.push_back(path.back());int last=int(rings.size())-1;
 auto vertexAt=[&](int i,int j){
 No a=rings[i],d=rings[min(last,i+1)]+rings[max(0,i-1)]*(-1);
 float angle=j*2*pi/lados,c=cos(angle),s=sin(angle),h=max(.0001f,hypot(d.x,d.y));
 float tx=d.x/h,ty=d.y/h,nx=-ty*c,ny=tx*c;
 float slope=clamp((d.r+d.z*s)/h,-3.f,3.f);
 glNormal3f(nx-tx*slope,-ny+ty*slope,s);
 ponto(a+No{nx,ny,s,0}*max(.001f,a.r));};
 for(int i=0;i<last;i++)for(int j=0;j<lados;j++){
 vertexAt(i,j);vertexAt(i+1,j);vertexAt(i+1,j+1);vertexAt(i,j+1);}}
}
void monument(){
 using namespace escultura;
 mat(14);col(0x424145);
 for(int sign:{-1,1}){
 v(-3.50,0,sign*2.25);v(3.50,0,sign*2.25);v(2.12,4.04,sign*1.29);v(-2.12,4.04,sign*1.29);
 v(sign*3.50,0,-2.25);v(sign*3.50,0,2.25);v(sign*2.12,4.04,1.29);v(sign*2.12,4.04,-1.29);}
 slab(0,0,4.24,2.58,4.04,0x57565b);
 box(0,.015,0,7.41,.17,4.92,0x464347);
 mat(13);col(0xbd7849);
 // Arco sem corda, da base até as mãos.
 curva({{479,433,-3,0},{452,434,-3,4.8},{390,429,-3,4.8},{325,402,-3,5},
 {270,347,-3,5.3},{240,275,-3,5.6},{241,197,-3,5.6},{269,133,-3,5.4},
 {313,83,-3,5.1},{374,48,-3,4.6},{438,37,-3,4.3},{504,48,-3,4.2},
 {566,80,-3,4.5},{591,98,-3,4.6},{614,127,-3,4.8},{616,129,-3,0}},10,5);
 // Perna apoiada no pedestal e pé traseiro.
 curva({{521,307,-12,0},{519,327,-12,23},{495,364,-14,19},{467,406,-14,12},
 {461,425,-14,12},{492,428,-14,11},{525,425,-14,13},{583,417,-14,7.4},
 {608,413,-14,9},{611,430,-14,8},{616,439,-14,6},{621,440,-14,0}});
 // Braço distante, cotovelo dobrado.
 curva({{559,223,-14,0},{561,204,-15,12},{540,173,-15,9},{522,139,-14,7.7},
 {537,122,-14,7.5},{568,99,-12,5.6},{581,92,-9,9},{591,95,-7,6},{594,100,-7,0}});
 // Corpo arqueado.
 curva({{518,355,0,0},{520,349,0,19},{520,333,0,31},{518,313,0,29},
 {521,286,0,19.8},{537,255,0,17},{550,236,0,21},{563,218,0,19},
 {568,206,0,14},{568,197,0,0}},18,4);
 curva({{554,239,0,0},{549,232,0,12},{536,230,0,11},{527,232,0,8},{522,232,0,0}});
 // Pescoço e cabeça inclinada.
 curva({{564,220,0,0},{561,207,0,10},{551,191,0,9},{541,178,0,0}});
 curva({{544,154,1,0},{544,157,1,12},{543,166,1,20},{540,179,1,22},
 {536,191,1,18},{535,198,1,10},{534,200,1,0}},18,4);
 // Joelho levantado e pé junto ao arco.
 curva({{546,337,13,0},{532,331,14,20},{514,320,15,27},{482,299,16,19},
 {448,280,17,14},{434,278,17,14},{436,301,18,12},{449,337,18,13},
 {463,388,17,8.8},{473,416,16,10},{469,426,16,11},{443,434,14,5},{437,435,14,0}},16,4);
 // Braço próximo, punho e dedos.
 curva({{555,235,11,0},{566,218,14,16},{579,193,14,15},{571,168,14,12},
 {547,119,13,8.6},{554,110,13,7.9},{580,101,11,6},{591,99,6,9},{600,103,4,0}},14,4);
 for(int j=0;j<4;j++){
 float x=567+4*j,y=79+j*2.3f;
 curva({{x+5,y-2,0,0},{x+3,y,1,2.4},{x,y+5,3,2.5},{x-2,y+11,2,1.1}},7,2);}
 mat(0);glNormal3f(0,0,1);}
