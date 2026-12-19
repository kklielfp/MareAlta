void signs(Pt player,float range){
 if(player.z>range*.75)return;
 for(int i=0;i<blocks;i++){
 float x=i*180+145;if(abs(x-player.x)>range*.85)continue;
 place(x,0,0);
 mat(0);glBegin(7);
 box(0,.1,11.46,.22,7.1,.22,0x535e69);box(0,7,7.8,.19,.16,7.56,0x535e69);
 box(0,5.45,6.86,.19,1.77,6.35,0xe1e5db);
 box(-.083,5.52,6.86,.09,1.627,6.19,0x006751);
 glEnd();
 glTranslatef(-.146,6.91,4.06);glRotatef(-90,0,1,0);glScalef(.02,-.02,.02);
 uniform4("frame",widthPx,heightPx,0,1);glBindTexture(3553,0);
 txt(0,0,i<2?"PRAIA DE IRACEMA":i<4?"MEIRELES":i<6?"FEIRINHA":i<8?"IRACEMA   <":i<11?"MUCURIPE":i<13?"FAROL":i<21?"PARQUE DO COCÓ":i<30?"PRAIA DO FUTURO":i<34?"MIRANTE":i<38?"JANGADAS":i<40?"PONTE DA FOZ":i<45?"SABIAGUABA":"PARQUE EÓLICO",21,white);
 txt(0,36,i==33?"CENTRO    >":"AV. BEIRA-MAR",16,white);
 uniform4("frame",widthPx,heightPx,mirrorActive,0);glBindTexture(3553,1);mat(0);pop();}}
void particles(float angle1,Pt p){
 if(quality==0)return;
 glDepthMask(0);mat(7);glBegin(7);
 auto cloud=[&](float x,float y,float z,float r,int color,float a){
 for(int j=0;j<9;j++){
 float t=j*2*pi/9,b=t+2*pi/9;
 auto edge=[&](float q){v(x-r*cos(q)*sin(angle1),y+r*sin(q),z+r*cos(q)*cos(angle1));};
 col(color,a);v(x,y,z);col(color,0);edge(t);edge(b);col(color,a);v(x,y,z);}};
 for(auto t:tracks){
 float dt=elapsed-t.t;
 if(dt<0||dt>.66||dist(t.p,p)>24)continue;
 for(int i:{-1,1})cloud(t.p.x-i*.71*sin(t.a),.24+dt*.83,t.p.z+i*.71*cos(t.a),.25+dt*.82,skyNow().water>.5?0x92a6be:0xc6c4bb,.144*(1-dt/.66));}
 // The tyres still throw up spray after the rain stops.
 float spray=skyNow().water*smooth01((abs(me.s)-8)/24);
 if(spray>.001f&&!cam){
  for(int side:{-1,1})for(int i=0;i<6;i++){
   float age=fmod(clock1*3+i/6.f,1.f);
   float back=shapes[C].L-.14f+age*2.65f;
   float spread=side*(.71f+.55f*age);
   float x=me.p.x-back*cos(me.a)-spread*sin(me.a);
   float z=me.p.z-back*sin(me.a)+spread*cos(me.a);
   cloud(x,.14+.43*age,z,.19+age*.51,0xb9cddc,.133*spray*(1-age));
  }
 }
 float halo=smooth01((.85f-light+skyNow().cloud*.38f)/.55f);
 if(halo>.001f){
 if(!stadium)
 for(int i=0;i<=X/24;i++)for(int j=0;j<=4;j++){
 float x=i*24,z=120*j;if(abs(x-p.x)>130||abs(z-p.z)>120)continue;
 if(!goodPole(i*24,j))continue;
 for(int s:{-1,1}){cloud(x,7.08,z+s*8.9,1.34,0xffb961,.35*halo);cloud(x,7.08,z+s*8.9,.57,0xffdb94,.6*halo);}}
 if(braking)for(int s:{-1,1})cloud(me.p.x-shapes[C].L*cos(me.a)-s*.59*sin(me.a),shapes[C].b-.18,me.p.z-shapes[C].L*sin(me.a)+s*.59*cos(me.a),.51,0xff2010,.58*halo);}
 mat(0);glEnd();glDepthMask(1);}
