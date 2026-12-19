void validate05(){
 string original=path;path="import-test-5";
 Save old;old.qualified=1;old.cash=5222;old.visits=4095;old.car=5;
 FILE*f=fopen("import-test-3","wb");assert(f&&fwrite(&old,584,1,f)==1);fclose(f);
 assert(loadProgress()&&C==5&&data1.visits==4095&&data1.qualified&&data1.cash==5222);
 menu(2);key(7);assert(C==6&&cfgNow.paint==2);
 cfgNow.motor=1;save();data1=Save{};assert(loadProgress()&&C==6&&cfgNow.motor==1);
 remove("import-test-3");remove(path.c_str());remove((path+".ajustes").c_str());path=original;
 data1=Save{};C=6;start(2);cam=0;quality=2;sunMode=1;weather=1;clock1=12;cycle=120;elapsed=12;
 clearDynamics();spin=0;photo=true;hud=false;aim=.74;altitude=1.32;rangePhoto=4.78;orbit=3.95;me.p={6378,-4};shot("brasilia.ppm");
 orbit=-.81;altitude=1.56;me.p={7066,2};shot("foz.ppm");
 photo=false;hud=true;me.p={7023,3};shot("ponte.ppm");
 me.p={8299,243};shot("eolico.ppm");
 me.p={7562,243};shot("dunas.ppm");
 me.p={1155,3};shot("centro.ppm");
 weather=2;sunMode=3;me.p={7040,3};shot("noite05.ppm");
 weather=1;sunMode=1;cam=0;B gas[512]={};gas[26]=1;
 start(2);for(int i=0;i<3200;i++)update(.01,gas);
 printf("Brasilia a 32 s: %.1f km/h\n",me.s*3.6);assert(me.s>30&&me.s<39.4&&isfinite(me.a));
 for(int q:{0,1,2}){
  quality=q;me.p={7060,3};draw(800,450);assert(glGetError()==0);}
 for(int i=0;i<7;i++){C=i;start(2);for(int j=0;j<60;j++)update(.01,gas);assert(me.s>0);draw(640,360);}
 assert(glGetError()==0);puts("Importacao v3, garagem 7, persistencia e render 0.5 OK");
}
