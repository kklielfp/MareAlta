void classic06(int paint,bool stop){
 struct Face{short xyz[9],id;};
 static const Face shell[]={
 #include "casco.inc"
 };
 static int previous=-1;
 int key=paint*2+stop;
 glEnd();
 if(previous!=key||!mobileGL::lists[680].id){
  previous=key;glNewList(680,4864);glBegin(4);
  int colors[]={paint,0x13151a,0xbfc7d0,ink,stop?0xff5025:0xbe0613,0xff8912,white,0x513c0e};
  int surfaces[]={4,11,4,5,7,7,7,11};
  for(auto &f:shell){
   mat(surfaces[f.id]);col(colors[f.id]);
   for(int i=0;i<9;i+=3)v(f.xyz[i]*.001,f.xyz[i+1]*.001,f.xyz[i+2]*.001);
  }
  glEnd();glEndList();
 }
 glCallList(680);glBegin(7);
}
