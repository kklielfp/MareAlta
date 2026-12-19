void validate06(){
 assert(signal06(540,0)==2&&signal06(540,11)==1&&signal06(540,16)==0);
 string orig=path,origPref=settingsFile;path="validar06-5";settingsFile=path+".ajustes";
 Save legacy;legacy.visits=65535;legacy.car=6;legacy.brasilia.paint=3;
 FILE*f=fopen("validar06-4","wb");assert(f&&fwrite(&legacy,676,1,f)==1);fclose(f);
 assert(loadProgress()&&C==6&&cfgNow.paint==3&&!data1.unlocked);
 menu(2);key(7);assert(C==0);
 Driver approach={{523,7},0,13};mode=2;elapsed=16;assert(flowSpeed(approach,13)<7);
 start(2);B keys[512]={};
 for(int i=16;i<totalSites;i++){
  me.p={sights[i].x,sights[i].z};update(.01,keys);
  assert(bool(data1.unlocked)==(i==totalSites-1));}
 menu(2);key(4);assert(C==7&&cfgNow.wing);
 sel=5;key(7);assert(!cfgNow.wing);
 data1=Save{};assert(loadProgress()&&C==7&&data1.unlocked&&!cfgNow.wing);
 key(7);assert(cfgNow.wing);start(2);station=radio=0;
 for(auto &t:traffic)t.pickup=false;
 mixState();assert(powerLevel>800);key(19);mixState();assert(!powerLevel);key(19);
 key(15);assert(rgbMode==1);rgbMode=0;
 rng06.seed(9);int n=0;
 for(int i=0;i<100000;i++){rollCar(traffic[0]);n+=traffic[0].pickup;}
 printf("Sorteio elegivel %d/100000\n",n);assert(n>900&&n<1100);
 traffic[0]={{100,3},pi,42,0,false,true};
 for(int k=1;k<98;k++){rollCar(traffic[k]);assert(!traffic[k].pickup);}
 C=0;mixState();assert(wallPitch>1000&&powerLevel>0);
 traffic[0].a=0;mixState();assert(wallPitch<1000);
 traffic[0].p.x=510;mixState();assert(!powerLevel);
 C=7;start(2);int16_t buf[4096];mixState();audio(nullptr,(B*)buf,sizeof buf);
 int peak=0;for(int j=0;j<24;j++){audio(nullptr,(B*)buf,sizeof buf);for(auto sample:buf)peak=max(peak,abs(int(sample)));}assert(peak>2000&&peak<30000);printf("Paredao sem radio pico %d/32767\n",peak);
 keys[26]=1;for(int i=0;i<360;i++)update(.01,keys);assert(me.s>4);
 printf("Hilux com paredao %.1f km/h em 3.6s\n",me.s*3.6);
 me.p={7038,3};me.a=0;cam=0;gear=1;me.s=0;spin=0;clearDynamics();
 sunMode=3;weather=2;key(59);key(17);key(25);assert(sunMode==0&&weather==0);aim=1.04;rangePhoto=6.41;altitude=1.97;orbit=-.88;
 quality=2;sunMode=3;weather=2;beatMillis=31;shot("paredao.ppm");
 photo=false;hud=true;shot("piloto.ppm");photo=true;
 sunMode=1;weather=1;me.p={6390,3};orbit=3.93;shot("pickup.ppm");
 cfgNow.wing=0;orbit=-.85;shot("cacamba.ppm");
 C=6;cfgNow.paint=2;rangePhoto=4.87;aim=.72;altitude=1.42;orbit=3.95;shot("classico.ppm");
 orbit=-.87;shot("classico2.ppm");
 C=7;cfgNow.wing=1;photo=false;menu(2);shot("garagem06.ppm");
 start(2);hud=false;me.p={1825,3+120};shot("cais.ppm");me.p={402,-4};shot("palco.ppm");
 assert(!glGetError());remove("validar06-4");remove(path.c_str());remove(settingsFile.c_str());
 path=orig;settingsFile=origPref;puts("0.6: importacao v4, 18 visitas, garagem, Hilux, raridade, audio e Doppler OK");}
