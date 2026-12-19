void stadiumMenu(){
 fade(0,380,.92,0);fade(342,378,0,.98);
 rect(47,44,8,80,mint);txt(75,42,"CASTELÃO",53,white,8);
 txt(78,107,"FORTALEZA   /   CE",18,mint);
 rect(943,45,284,42,ink,.85,13);
 for(int i=0;i<4;i++)rect(967+12*i,55,9,22,i==0?white:i==1?0x424a59:i==2?arena::red:arena::blue,1,6);
 txt(1028,57,"CLÁSSICO-REI",20,white,2);
 rect(941,92,286,34,ink,.85,10);
 txt(962,101,stands::available&&stands::enabled?"ESTÉREO    /    8 BITS":"ESTÉREO    /    BATUCADA",15,mint,1);
 const char* labels[]={"CORRIDA","ROLÊ LIVRE","VOLTAR"};
 for(int i=0;i<3;i++){
  int x=67+i*305;
  rect(x,541,282,57,i==sel?mint:ink,i==sel?1:.9,15);
  txt(x+33,555,labels[i],26,i==sel?ink:white,3);
 }
 txt(74,493,sel==0?"2 VOLTAS   /   "+num(int(round(arena::length*2)))+" M   /   6 PILOTOS   /   R$ 3.200":sel==1?"SEM CRONÔMETRO DE PROVA   /   FOTO NA PAUSA":"VOLTAR À BEIRA-MAR",19,gold,2);
 txt(76,644,"TOQUE NO MODO PARA COMEÇAR",17);
 if(bestTimes[4]>0)txt(965,644,"MELHOR  "+tempo(bestTimes[4]),18,mint);
}
void matchHUD(){
 using namespace arena;
 glPushMatrix();glTranslatef(0,79,0);rect(434,26,408,52,ink,.91,12);
 rect(443,26,103,4,white);rect(737,26,53,4,red);rect(790,26,52,4,blue);
 txt(460,43,"CEA",21,white,3);txt(532,40,num(goals[0])+"   ×   "+num(goals[1]),25,gold);
 txt(653,43,"FOR",21,white,3);txt(755,43,num(minute())+" MIN",17,mint);
 if(match>=250){
  rect(502,83,266,39,ink,.94,10);
  txt(521,92,goals[0]==goals[1]?"FIM   /   EMPATE":goals[0]>goals[1]?"VITÓRIA DO CEARÁ":"VITÓRIA DO FORTALEZA",17,gold,2);
 }else if(celebration>2){
  rect(502,83,266,39,lastGoal==0?ink:blue,.94,10);
  txt(522,91,lastGoal==0?"GOL DO CEARÁ!":"GOL DO FORTALEZA!",20,white,2);}
 glPopMatrix();if(mode<2){
  txt(50,133,"VOLTA   "+num(1+me.goal/checkpoints)+" / 2",18,gold);
  float delta=angle(sample(player+20).a-me.a);
  float curve=angle(sample(player+97).a-sample(player+17).a);
  if(abs(delta)>1.8||abs(curve)>.56){
   rect(42,165,214,36,ink,.89,10);
   txt(64,174,abs(delta)>1.8?"CONTRAMÃO":curve<0?"<   ESQUERDA":"DIREITA   >",18,gold,2);
  }
 }
 glPushMatrix();glTranslatef(0,-218,0);glScalef(.86,.86,1);rect(34,496,323,185,ink,.83,4);txt(54,511,"CASTELÃO",17,white,2);
 txt(234,513,mode==2?"ROLÊ LIVRE":num(int((me.goal+1)*length/checkpoints-player))+" M",15,mint);
 auto mx=[](Pt p){return 234+.337*p.x;};auto my=[](Pt p){return 602+.314*p.z;};
 for(int i=0;i<2;i++){
  for(size_t j=1;j<pathNodes.size();j++){
   auto p=pathNodes[j-1].p,q=pathNodes[j].p;
   float x=mx(p),y=my(p),dx=mx(q)-x,dy=my(q)-y;
   glPushMatrix();glTranslatef(x,y,0);glRotatef(atan2(dy,dx)*180/pi,0,0,1);
   rect(0,i?-1.55:-3.7,hypot(dx,dy)+.9,i?3.1:7.4,i?0x284054:0x8598aa);pop();
  }
 }
 glPushMatrix();glTranslatef(234,602,0);glScalef(1.27,1,1);
 disk(0,0,22,0x586778);disk(0,0,16,ink);rect(-14,-8,28,16,0x327656);rect(-.55,-8,1.1,16,white);pop();
 if(mode<2){
  for(auto b:bots)disk(mx(b.p),my(b.p),3.3,gold);
  Pt target=route[me.goal];disk(mx(target),my(target),5.5,mint);
 }
 glPushMatrix();glTranslatef(mx(me.p),my(me.p),0);glRotatef(me.a*180/pi,0,0,1);
 disk(0,0,7,ink);glBegin(4);col(white);v(9,0);v(-5,-6);v(-5,6);glEnd();pop();glPopMatrix();
}
