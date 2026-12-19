// Single track steering with velocity-dependent steering lock, lagged
// slip, shared grip budget, power/drag and an optional corner assist.
void drive(float dt,const B*k){
 Motor spec=activeMotor();float &s=me.s,V=abs(s);
 auto damp=[&](float&x,float target,float rate){x+=(target-x)*(1-exp(-rate*dt));};
 float input=int(k[7])-int(k[4]);
 damp(steer,input,input==0?10.5:7.7);
 bool hand=k[44],gas=k[26],brake=k[22];
 drift=hand&&s>7&&abs(steer)>.23;
 float traction=spec.mu*(1-.23f*skyNow().water)+cfgNow.tires*.054f;
 float top=redline(6);
 boost=(k[225]||k[229])&&nitro>(boost?.001:.079)&&s>3&&!brake;
 nitro=clamp(nitro+dt*(boost?-.275f:drift?.13f:.025f),0.f,1.f);
 damp(air,boost?1:0,6);
 shiftTime=max(0.f,shiftTime-dt);shake*=exp(-6*dt);hitSound*=exp(-11*dt);impactWait-=dt;
 if(!data1.manual&&shiftTime<=0){
 int old=gear;
 if(gear<6&&s>redline(gear)*.96)gear++;
 else if(gear>1&&s<redline(gear-1)*.795)gear--;
 if(old!=gear)shiftTime=.128;
 }
 float rev=max(0.f,s)/redline(gear);
 damp(engine,max(.128f,min(1.035f,rev)),19);
 float hp=spec.kw*(1+cfgNow.motor*.129f);
 float driveLimit=hp*905/(spec.mass*max(8.f,redline(gear)*.66f));
 float accel=min(traction*8.75f,driveLimit*(.83f+.21f*sin(min(1.f,rev)*pi)));
 if(legendary())accel*=1.62f;
 float resist=.16+.6*spec.drag*V*V/spec.mass;
 float force=(gas?(s<0?11:accel*(shiftTime>0?.25f:1.f)):0)+(boost?6.5f:0);
 if(!boost&&rev>1)force=min(force,-4.f);
 if(boost&&s>top+11)force=0;
 if(brake)force=s>0?-12.1f*traction:-3.9f;
 bool assist=false;
 if(stadium&&portalBrake&&mode<2&&!data1.manual&&!boost){
 float bendAhead=max(abs(arena::curvature(arena::player+12,33)),abs(arena::curvature(arena::player+47,33)));
 if(s*s*bendAhead>17*traction){force=-10*traction;assist=true;}}
 if(!stadium&&portalBrake&&mode<2&&!data1.manual&&!boost&&me.goal+1<int(route.size())){
 float d=dist(me.p,route[me.goal]);
 float target=sqrt(14*14+20*traction*max(0.f,d-17));
 if(s>target){force=-11.5f*traction;assist=true;}}
 if(hand&&s>0)force=min(force,-5.91f);
 braking=brake||hand||assist;
 float longitudinal=clamp(force/13,-1.f,1.f);
 float grip=traction*sqrt(1-.36f*longitudinal*longitudinal);
 if(s!=0)force-=copysign(resist+(!gas&&!brake?.65f:0.f),s);
 float next=s+force*dt;
 s=(!gas&&!brake&&s*next<0)?0:clamp(next,-11.f,top+14);
 if(legendary())s=min(s,top);
 // Keep low-speed response sharp while limiting high-speed yaw.
 float lock=.535f/(1+.0115f*V+.00069f*V*V);
 wheelAngle=steer*lock;
 float requested=s*tan(wheelAngle)/(shapes[C].L*1.31f);
 float limit=(13.8f*grip+4.4f)/max(V,4.f);
 float desired=clamp(requested,-limit,limit);
 if(drift)desired=steer*min(2.1f,limit*1.58f+.24f);
 damp(yawRate,desired,drift?7.1:11.8);
 float slipGoal=drift?.62*steer:clamp((requested-desired)*.041f,-.086f,.086f);
 damp(slide,slipGoal,(drift?5.4:6.7)*traction);
 me.a=angle(me.a+yawRate*dt);
 damp(follow,slide*.65+yawRate*.105,7.4);
 damp(lean,clamp(yawRate*s*.191f,-3.6f,3.6f),7);
 damp(pitchBody,clamp(force*.124f,-1.64f,1.1f),7.5);
 spin=fmod(spin+dt*s*57.296/shapes[C].wheel,360.f);
 Pt old=me.p;auto&p=me.p;
 float course=me.a-slide;
 p.x+=dt*s*cos(course);p.z+=dt*s*sin(course);
 bool hit=false;
 if(stadium){
  auto proj=arena::nearest(p);
  if(abs(proj.offset)>arena::edge){
   hit=true;float delta=angle(course-proj.a);
   impact(clamp(abs(s*sin(delta))/19,.08f,1.f));
   float side=clamp(proj.offset,-arena::edge+.16f,arena::edge-.16f);
   p=arena::side(arena::sample(proj.s),side);
   if(abs(cos(delta))>.53f){
    s*=abs(cos(delta))*.92f;me.a=angle(proj.a+(cos(delta)<0?pi:0));
   }else s*=-.18f;
   slide=yawRate=0;
  }
 }else if((hit=!valid(p))){
 bool xwall=!valid({p.x,old.z});
 float normal=xwall?cos(course):sin(course),tangent=xwall?sin(course):cos(course);
 impact(clamp(abs(normal*s)/19,.08f,1.f));
 p=old;
 if(abs(normal)<.81){
 s*=abs(tangent)*.94;
 me.a=xwall?copysign(pi/2,tangent):tangent>0?0:pi;
 if(xwall)p.x-=copysign(.17,normal*(s>=0?1:-1));else p.z-=copysign(.17,normal*(s>=0?1:-1));
 if(!valid(p))p=old;
 }else s*=-.21;
 slide=yawRate=0;}
 if(drift&&!hit){
 chain=1.06;combo=min(4.f,combo+dt*.39f);
 driftPoints+=abs(slide)*s*dt*26*combo;score=int(driftPoints);}
 else{chain-=dt;if(chain<0)combo=1;}
 if((abs(slide)>.19||(braking&&V>15))&&
 (tracks.empty()||dist({p.x-1.22f*cos(me.a),p.z-1.22f*sin(me.a)},tracks.back().p)>.49)){
 tracks.push_back({{p.x-1.22f*cos(me.a),p.z-1.22f*sin(me.a)},me.a,elapsed});
 if(tracks.size()>750)tracks.erase(tracks.begin(),tracks.begin()+128);}
}
void contact(Driver&t){
 float dx=me.p.x-t.p.x,dz=me.p.z-t.p.z;
 if(abs(dx)>7||abs(dz)>7)return;
 float ct=cos(t.a),st=sin(t.a),cs=cos(me.a),ss=sin(me.a);
 float proj=dx*ct+dz*st,side=dz*ct-dx*st;
 float longitudinal=abs(cos(me.a-t.a)),lateral=abs(sin(me.a-t.a));
 float r=(t.large?4.2:t.pickup?2.55:1.94)+longitudinal*(C==7?2.45:1.79)+.7*lateral,b=(t.large?1.17:.88)+.865*longitudinal+lateral*(C==7?2.4:1.68);
 if(abs(proj)>=r||abs(side)>=b)return;
 bool front=(r-abs(proj))<(b-abs(side));
 float direction=(front?proj:side)>=0?1:-1,nx=direction*(front?ct:-st),nz=direction*(front?st:ct);
 float rel=(me.s*cs-t.s*ct)*nx+(me.s*ss-t.s*st)*nz;
 if(rel>=0)return;
 impact(min(1.f,abs(rel)/18));
 float impulse=-.76*rel;
 me.s+=impulse*(nx*cs+nz*ss);
 t.s=clamp(t.s-impulse*(nx*ct+nz*st),1.f,46.f);
 me.a=angle(me.a+clamp((nz*cs-nx*ss)*impulse*.013f,-.14f,.14f));
 Pt q={me.p.x+nx*.19f,me.p.z+nz*.19f};
 if(stadium?abs(arena::nearest(q).offset)<arena::edge:valid(q))me.p=q;}
