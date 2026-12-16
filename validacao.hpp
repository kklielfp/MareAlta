void validateExpansion(){
 data1=Save{};sunMode=1;weather=1;cam=0;quality=1;cycle=0;clock1=0;
 menu(0);sel=6;key(40);assert(atlas);shot("guia.ppm");
 key(41);sel=7;key(40);assert(screen==2);key(4);assert(C==6);key(4);assert(legendary());shot("uno.ppm");
 sel=5;key(7);assert(!legendary());key(7);assert(legendary());key(41);
 sel=4;key(40);assert(screen==0&&!royal);
 start(2);B keys[512]={};keys[26]=1;int oldCash=data1.cash;
 for(int i=0;i<totalSites;i++){
 key(43);selectedSite=i;key(40);assert(valid(me.p));
 for(int j=0;j<260&&!(data1.visits&(1u<<i));j++)update(.01,keys);
 printf("Descoberta %d: %s / estado %u\n",i+1,sights[i].name,data1.visits);
 assert(data1.visits&(1u<<i));}
 assert(data1.cash==oldCash+250*totalSites);
 int count=0;
 for(int x=0;x<X;x+=24)for(int row=0;row<5;row++)if(goodPole(x,row)){
 for(int side:{-1,1}){
 Pt pos={float(x),row*120+11.35f*side};
 assert(!valid(pos)&&abs(remainder(pos.x,180.f))>14.6);count++;}}
 printf("Postes fora de cruzamentos e faixas: %d\n",count);
 for(int x=0;x<=X;x++)for(int j=0;j<=4;j++)assert(valid({float(x),j*120.f+(j==2?bend(x):0)}));
 for(int ladder=0;ladder<2;ladder++){
 cfgNow.wing=ladder;start(2);cycle=0;
 for(int t=0;t<3500;t++)update(.01,keys);
 printf("Uno %s escada: %.1f km/h\n",ladder?"com":"sem",me.s*3.6);
 assert(abs(me.s*3.6-(ladder?420:155))<2);}
 start(2);photo=true;orbit=-1.49;rangePhoto=9.8;altitude=1.68;aim=2.92;
 me.p={1370,-4};clock1=27;shot("iracema.ppm");
 me.p={2053,3};orbit=-1.05;rangePhoto=11.7;aim=4.4;shot("farol.ppm");
 aim=.73;me.p={119,-3};orbit=-.79;rangePhoto=5.7;altitude=1.89;weather=2;sunMode=3;shot("fibra.ppm");
 weather=1;sunMode=1;photo=false;me.p={2530,240+bend(2530)};me.a=.08;elapsed=10;shot("coco.ppm");
 start(2);me.p={5640,180};me.s=28;keys[44]=keys[7]=1;
 for(int j=0;j<127;j++)update(.01,keys);
 shot("derrapagem.ppm");keys[44]=keys[7]=0;
 C=4;data1.manual=0;start(4);cycle=0;wait1=0;assert(royal&&bots.size()==5);shot("rei.ppm");
 for(int j=0;j<26000&&screen==1;j++){
 Pt q=route[me.goal];float diff=angle(atan2(q.z-me.p.z,q.x-me.p.x)-me.a);
 float cmd=diff-steer*.195;
 keys[26]=abs(diff)<1.7;keys[22]=abs(diff)>1.7&&me.s>8;
 keys[4]=cmd<-.028;keys[7]=cmd>.028;update(.01,keys);}
 printf("Rei da Orla: %d portais em %.1fs. Venceu %d / classificado %d\n",me.goal,elapsed,won,data1.qualified);
 assert(won&&data1.qualified);
 Save loadedSave;FILE*vf=fopen(path.c_str(),"rb");assert(vf&&fread(&loadedSave,sizeof(Save),1,vf)==1);fclose(vf);
 assert(loadedSave.qualified&&loadedSave.visits==(1u<<totalSites)-1&&loadedSave.royal>0);
 data1.qualified=0;elapsed=210;finish(true);assert(!data1.qualified);
 elapsed=201;finish(false);assert(!data1.qualified);
 elapsed=209.98;finish(true);assert(data1.qualified);
 puts("Classificação: vitória < 210 s, derrota, limite exato e persistência OK");
 assert(glGetError()==0);
}
