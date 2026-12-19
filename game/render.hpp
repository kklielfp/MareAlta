// World materials. Vertex attribute 0 of the legacy texture coordinates
// carries a surface ID. Position is converted back to world space for lighting.
const char *vertex=R"GLSL(#version 300 es
precision highp float;
layout(location=0) in vec3 xyz;
layout(location=1) in vec2 uv;
layout(location=2) in vec3 normalIn;
layout(location=3) in vec4 color;
uniform mat4 mv,proj;
uniform vec4 view,eye,env,meteo;
out vec3 p,sculptNormal,relativePos;
out vec4 base;
out vec2 mat;
void main(){
 vec4 pos=vec4(xyz,1.);
 if(uv.x==15.){
   float w=uv.y;
   pos.y+=w*(.26*sin(env.z*5.+pos.x*.9+pos.z*.4)+.17*sin(env.z*8.+pos.z*.8));
   pos.z+=w*.29*sin(env.z*4.+pos.x*1.8+pos.z);
 }
 if(uv.x==16.)
   pos.y+=uv.y*(.17+.13*meteo.w)*max(0.,sin(env.z*8.+floor(pos.x)*.42+floor(pos.z)*.31));
 vec4 q=mv*pos;
 gl_Position=proj*q;
 float z=q.z*view.w-q.y*view.z;
 relativePos=vec3(-view.y*q.x-view.x*z, q.y*view.w+q.z*view.z, view.x*q.x-view.y*z);
 p=eye.xyz+relativePos;sculptNormal=normalIn; base=color;mat=uv.xy;
}
)GLSL";
const char *fragment=R"GLSL(#version 300 es
precision highp float;
out vec4 outputColor;
uniform vec4 eye,env,head,frame,meteo,rig,rigColor;
uniform sampler2D noiseMap,mirror;
in vec3 p,sculptNormal,relativePos;
in vec4 base;
in vec2 mat;
float noise2d(vec2 q){return texture(noiseMap,q).r;}
float hash(vec2 q){return fract(sin(dot(q,vec2(37.23,7.53)))*1391.97);}
float sat(float a){return clamp(a,0.,1.);}
void main(){
 float cloud=meteo.x,water=meteo.y,flash=meteo.z;
 float day=env.x,rain=env.y,sec=env.z,high=env.w;
 vec3 ray=normalize(p-eye.xyz);
 float len=length(p-eye.xyz);
 vec3 sun=normalize(vec3(.95,.22+.17*day,-.42));
 vec3 horizon=mix(vec3(.14,.15,.26),vec3(1.,.806,.616),day);
 vec3 sky=mix(vec3(.014,.023,.073),vec3(.142,.52,.79),day);
 horizon=mix(horizon,vec3(.65,.742,.81)*(.41+.59*day),cloud);
 sky=mix(sky,vec3(.22,.31,.44)*(.4+.6*day),cloud);
 float dusk=1.-abs(day*2.-1.);
 horizon+=vec3(.29,.092,.012)*dusk*(1.-cloud);
 sky+=flash*vec3(.28,.34,.5);horizon+=flash*.36;
 vec3 fog=mix(horizon,sky,.26);
 vec3 c=base.rgb;
 float alpha=base.a;
 int id=int(mat.x+.5);
 if(frame.w>.5){float letter=texture(noiseMap,mat).r;if(letter<.33)discard;outputColor=vec4(c,letter);return;}
 float spec=sat(dot(ray,sun));
 if(id==1){
   float h=max(ray.y,0.);
   c=mix(horizon,sky,1.-exp(-h*4.1));
   vec2 st=ray.xz/(h+.073)*.021+vec2(sec*.00055,0.);
   float f=noise2d(st)+.51*noise2d(st*2.3)+.26*noise2d(st*5.2);
   if(high>.5)f+=.12*noise2d(st*11.);
   float clouds=smoothstep(1.02-.37*cloud,1.34-.21*cloud,f)*smoothstep(.005,.14,h);
   c=mix(c,mix(vec3(.15,.17,.23),vec3(1.,.936,.83)-cloud*.44,day)+flash*.35,clouds*.9);
   if(high>.5){
    float silver=pow(sat(1.-abs(clouds-.46)*1.9),2.);
    c+=vec3(1.,.72,.42)*(.17*silver+.32*pow(spec,5.))*day*(1.-cloud);
    c*=1.-.19*clouds*smoothstep(1.24,1.71,f);
    c+=vec3(.52,.19,.064)*exp(-h*8.)*day*(1.-cloud);
   }
   float glow=pow(spec,14.)*.31+pow(spec,250.)*.7+smoothstep(.99928,.99948,spec);
   c+=glow*mix(vec3(.36,.45,.61),vec3(1.,.73,.39),day)*(1.-cloud*.97)*(1.-.7*clouds);
   if(day<.4)c+=step(.998,hash(floor(ray.xy*570.)))*(.4-day)*smoothstep(.1,.6,h);
   outputColor=vec4(c,1.);return;
 }
 vec3 n=normalize(cross(dFdx(relativePos),dFdy(relativePos)));
 vec3 refl=reflect(ray,n);
 vec3 illumination=mix(vec3(.29,.36,.55),vec3(1.0,.944,.86),day);
 illumination*=1.-cloud*.23;illumination+=flash*.3;
 float shade=.72+.38*max(0.,dot(sun,n))+.1*n.y;
 if(id==2){
   // Asphalt, aggregate, lane wear and reflected sky.
   vec2 st=p.xz;
   float grain=noise2d(st*.369);
   float coarse=noise2d(st*.0062);
   float r=abs(mod(st.y+60.,120.)-60.);
   float u=abs(mod(st.x+90.,180.)-90.);
   bool freeLot=st.x>5580.&&st.x<5760.&&st.y>120.&&st.y<240.;
   if(st.x>2160.&&st.x<3960.&&abs(st.y-240.)<50.){
      float a=(st.x-2160.)*.0174532925;
      r=abs(st.y-240.-29.*sin(a)*sin(a)*cos(a));}
   if(st.x>=7200.&&st.x<=8100.&&abs(st.y-240.)<50.){
     float wave=sin((st.x-7200.)*.0174532925);
     r=abs(st.y-240.-17.*wave*abs(wave));}
   float lane=(r<u)?r:u;
   float along=(r<u)?st.x:st.y;
   bool circuit=mat.y>20.;
   if(circuit){lane=abs(mat.y-40.);along=sculptNormal.x;freeLot=false;}
   float tire=1.-smoothstep(.18,.62,abs(mod(lane+1.25,2.5)-1.25));
   c=vec3(.243,.263,.3)*(.884+.16*coarse+.32*(grain-.5)-.06*tire);
   c*=illumination;
   float verge=smoothstep(7.,11.,lane);
   c*=1.-.22*verge;
   if(high>.5){
     float roadPatch=noise2d(st*.098);
     c+=vec3((roadPatch-.5)*.068);
     float h=length(vec2(mod(along+16.,36.)-18.,lane-8.5));
     if(h<.355)c*=h>.30?.44:.68+.12*cos(h*123.);
   }
   float aa=min(.25,max(.016,fwidth(lane)*.53));
   float center=1.-smoothstep(.052,.052+aa,abs(lane-.136));
   float dash=1.-smoothstep(.058,.058+aa,abs(lane-5.));
   float edge=1.-smoothstep(.08,.08+aa,abs(lane-10.));
   if(circuit||(!freeLot&&max(r,u)>11.)){
     c=mix(c,vec3(1.,.68,.12)*illumination,center*.92);
     float stripe=(mod(along,9.)<4.1?dash:0.)+edge;
     if(!circuit&&max(r,u)<14.5&&lane<9.7&&mod(lane,1.45)<.74)stripe=.91;
     c=mix(c,illumination,min(stripe,1.)*(.57+grain*.29));
   }
   float shine=pow(sat(dot(refl,sun)),19.)*(.1+.25*water)*(1.-cloud*.9);
   c+=shine*vec3(1.,.81,.6)*day;
   float damp=water*smoothstep(.52-.28*water,.84-.20*water,coarse+grain*.1);
   c*=1.-.22*water;
   if(circuit){
     float flood=1.-smoothstep(0.,21.,abs(mod(along+21.,42.)-21.));
     c+=vec3(.12,.15,.19)*flood*(.37+.63*(1.-day));
   }
   if(frame.z>.5){
     vec2 uv=gl_FragCoord.xy/frame.xy;
     uv.y+=.025*(grain-.5)+.014*(coarse-.5);
     c=mix(c,texture(mirror,uv).rgb,(.10*water+.39*damp)*(1.-abs(ray.y)*.68));
   }else c=mix(c,horizon,.19*damp);
   vec2 delta=p.xz-head.xy;
   float front=dot(delta,head.zw);
   float side=abs(dot(delta,vec2(-head.w,head.z)));
   if(front>.15)c+=vec3(.88,.91,1.)*smoothstep(.15,3.65,front)*(1.-smoothstep(.6,1.9+.26*front,abs(side-.7)))*(1.-smoothstep(4.,32.,front))*(.435-.37*day);
   float pole=length(vec2(mod(st.x+12.,24.)-12.,lane-9.));
   float baseX=floor((st.x+12.)/24.)*24.;
   float local=mod(baseX,180.);
   if(!circuit&&local>=17.&&local<=163.&&r<u&&!freeLot&&!(st.x>=7200.&&st.x<=8100.&&abs(st.y-240.)<50.)&&!(st.x>2160.&&st.x<3960.&&abs(st.y-240.)<50.))
   c+=vec3(1.,.68,.31)*exp(-.038*pole*pole)*(.35-.33*day);
 }else if(id==3){
   // Curtain walls with independent panes, railings and lit apartments.
   float x=(abs(n.z)>.5?p.x:p.z);
   vec2 g=vec2(x/2.8,(p.y-3.7)/3.32);
   vec2 t=fract(g);float rand=hash(floor(g));
   vec3 wall=c*illumination*shade;
   vec3 glass=mix(vec3(.069,.15,.22),sky,.17+.5*sat(refl.y+.5))*(.56+.49*rand);
   glass+=vec3(.24,.18,.115)*pow(sat(dot(refl,sun)),14.);
   if(rand>.76)glass+=vec3(1.,.68,.34)*(.86-day*.82);
   c=mix(glass,wall,step(t.y,.15)+0.);
   if(t.x<.046||t.x>.96||t.y>.94)c=wall*.82;
   if(mat.y>.5&&t.y<.4)c=mix(c,wall,.39);
   if(t.y<.19)c*=.72;
   if(high>.5){
     float az=atan(refl.x,refl.z)*4.;
     float line=.08+.42*hash(vec2(floor(az),17.));
     float buildings=1.-smoothstep(line-.013,line+.013,refl.y);
     float panes=step(.19,fract(az*6.))*step(.15,fract(refl.y*23.));
     if(t.x>.05&&t.x<.95&&t.y>.2&&t.y<.93){
      c*=1.-buildings*(.21+.14*panes);
      c+=mix(horizon,sky,sat(refl.y*2.))*(1.-buildings)*.28;
      c+=vec3(.46,.29,.115)*(1.-day)*step(.52,rand)*smoothstep(.34,.92,t.y);
     }
     c*=.66+.34*smoothstep(.0,.35,1.-t.y);
   }
 }else if(id==4||id==5){
   // Clear coat and automotive glass.
   float fr=pow(1.-abs(dot(ray,n)),3.);
   vec3 reflection=mix(vec3(.036,.057,.088),horizon,smoothstep(-.21,.05,refl.y));
   reflection=mix(reflection,sky,smoothstep(.05,.66,refl.y));
   if(refl.z>0.&&refl.y<.64)reflection*=.42+.22*step(.44,fract(refl.x*12.));
   if(high>.5){
    float az=atan(refl.z,refl.x)*6.5;
    float tower=hash(vec2(floor(az),3.));
    float gap=smoothstep(.0,.025,fract(az));
    float height=.08+.48*tower*gap;
    float band=smoothstep(-.09,.0,refl.y)*(1.-smoothstep(height-.018,height,refl.y));
    float win=step(.22,fract(az*5.))*step(.23,fract(refl.y*26.));
    reflection=mix(reflection,vec3(.09,.17,.27)*(.28+.6*day)+win*vec3(.22,.145,.065)*(1.-day),band*.86);
    reflection+=vec3(.29,.32,.34)*smoothstep(.39,.72,refl.y)*day*noise2d(refl.xz*.12);
   }
   float hot=pow(sat(dot(refl,sun)),79.);
   if(id==4){
     c=c*illumination*(.51+.32*max(n.y,0.)+.33*sat(dot(n,sun)))+reflection*(.105+.49*fr);
     c+=vec3(.14,.16,.2)*pow(sat(1.-abs(refl.y-.04)),28.)*(.42+day*.55);
   }
   else c=vec3(.022,.044,.066)+reflection*(.42+.49*fr);
   c+=vec3(1.,.88,.68)*hot*.89;
 }else if(id==6){
   vec2 w=p.xz*vec2(.015,.07)+vec2(0.,sec*.012);
   float rip=noise2d(w)+noise2d(w*2.4-sec*.007)*.41;
   c=mix(vec3(.016,.47,.55),sky,sat(rip-.13))*(.48+.52*day);
   c+=vec3(1.,.78,.57)*pow(spec,9.)*smoothstep(.74,.98,rip);
   if(high>.5){
    float swell=noise2d(w*vec2(2.1,4.)+sec*.016);
    float small=noise2d(p.xz*vec2(.075,.62)-sec*.042);
    float glint=sat(.53*rip+.38*swell+.34*small);
    c=mix(c,vec3(.014,.205,.29)*(.32+.68*day),smoothstep(42.,160.,-p.z)*.85);
    c+=vec3(.99,.87,.54)*pow(glint,10.)*(.14+1.74*pow(spec,7.))*day;
    float surf=sin(p.z*1.65+sec*1.41+rip*6.+swell*3.);
    c+=.46*smoothstep(.72,1.,surf)*(1.-smoothstep(43.,58.,-p.z))*day*step(p.z,-41.);
   }
   c+=.55*(1.-smoothstep(.1,1.4,abs(p.z+42.+rip*2.+sin(sec*.8))));
 }else if(id==7){c*=1.22;}
 else if(id==8){c*=illumination*(.68+.37*noise2d(p.xz*.05));}
 else if(id==9){c*=illumination*(.79+.3*noise2d(p.xz*.16));}
 else if(id==10){c*=illumination*(.67+.48*abs(dot(n,sun)));}
 else if(id==11){c*=.68+.32*day;}
 else if(id==15||id==16){c*=.75+.25*day+flash*.15;}
 else if(id==17){
   vec2 panel=vec2(atan(p.z*1.2,p.x)*61.115,p.y*1.8);
   float hole=1.-smoothstep(.18,.38,length(fract(panel)-.5));
   c*=.83+.17*day-.42*hole;
   c+=vec3(.14,.19,.23)*pow(sat(refl.y+.55),4.);
 }
 else if(id==18){alpha*=smoothstep(.22,.65,day)*(1.-cloud);c*=.7+.3*day;}
 else if(id==13){
   vec3 N=normalize(sculptNormal);
   vec3 L=normalize(vec3(-.57,.78,.63));
   float key=max(0.,dot(N,L));
   float edge=pow(1.-sat(dot(-ray,N)),3.);
   float gloss=pow(sat(dot(reflect(ray,N),L)),18.);
   c=c*(.33+.69*key+.11*N.y)+vec3(.79,.58,.38)*gloss*.73+vec3(.21,.16,.12)*edge;
   c*=mix(vec3(.67,.61,.58),vec3(1.),day);
 }else if(id==14){
   vec2 uv=vec2(abs(n.z)>.5?p.x:p.z,p.y)*vec2(.91,1.08);
   vec2 a=abs(fract(uv)-.5);
   float seam=smoothstep(.487,.5,max(a.x,a.y));
   c=(c*(.68+noise2d(uv*.13)*.37+noise2d(uv*.027)*.26)+.037*seam)*illumination;
 }else c*=illumination*shade;
 // The nearest sound system spills light into the street, with long
 // highlights along the viewing direction on wet pavement.
 if(rig.w>0. && id!=1 && id!=7 && len<160.){
  vec3 delta=p-vec3(rig.x,1.76,rig.y);
  float dist2=dot(delta,delta);
  float spill=max(0.,1.-dist2*.0044);
  float amount=spill*spill*.19;
  if(id==2){
   vec2 axis=normalize(rig.xy-eye.xz+vec2(.0001));
   float along=dot(delta.xz,axis);
   float lateral=dot(delta.xz,vec2(axis.y,-axis.x));
   float shine=sat(1.-abs(lateral)*.64)*sat(1.-abs(along)*.074);
   amount+=water*shine*shine*(.68+.48*noise2d(p.xz*.39));
  }
  c+=rigColor.rgb*amount*rig.w;
 }
 float haze=smoothstep(.05,1.,len/eye.w*(1.+.43*rain));
 if(high>.5){
   c=mix(vec3(dot(c,vec3(.2126,.7152,.0722))),c,1.105);
   c+=.095*c*(1.-c)*(2.*c-1.);
   fog+=vec3(.12,.055,.012)*day*pow(spec,5.);
   haze=max(haze,.155*smoothstep(12.,146.,len));
 }
 outputColor=vec4(mix(c,fog,haze),alpha);
}
)GLSL";
U program;
void uniform4(const char*k,float a,float b,float c,float d){glUniform4f(glGetUniformLocation(program,k),a,b,c,d);}
void initRender(){
 program=glCreateProgram();
 char log[4096];int ok;
 for(U t:{35633u,35632u}){
 U sh=glCreateShader(t);const char*src=t==35633?vertex:fragment;
 glShaderSource(sh,1,&src,nullptr);glCompileShader(sh);glGetShaderiv(sh,35713,&ok);
 if(!ok){glGetShaderInfoLog(sh,4096,nullptr,log);throw runtime_error(log);}glAttachShader(program,sh);}
 glLinkProgram(program);glGetProgramiv(program,35714,&ok);
 if(!ok){glGetProgramInfoLog(program,4096,nullptr,log);throw runtime_error(log);}
 glUseProgram(program);glUniform1i(glGetUniformLocation(program,"mirror"),1);
 glBindTexture(3553,1);static B noise[256*256];srand(98);
 for(auto&b:noise)b=rand()%256;
 glTexImage2D(3553,0,GL_R8,256,256,0,GL_RED,5121,noise);glGenerateMipmap(3553);
 glTexParameteri(3553,10241,9987);glTexParameteri(3553,10240,9729);
 glActiveTexture(33985);glBindTexture(3553,2);glTexParameteri(3553,10241,9729);
 glTexParameteri(3553,10242,33071);glTexParameteri(3553,10243,33071);
 glActiveTexture(33984);glBindTexture(3553,0);glUseProgram(0);}
void mat(int id,float style=0){glTexCoord2f(id,style);}

