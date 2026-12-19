package br.marealta.game;
import android.app.*;
import android.content.*;
import android.opengl.GLSurfaceView;
import android.media.*;
import android.os.*;
import android.view.*;
import android.widget.*;
import java.io.*;
import javax.microedition.khronos.opengles.GL10;
import javax.microedition.khronos.egl.EGLConfig;

public class Main extends Activity implements GLSurfaceView.Renderer {
 static {System.loadLibrary("mare");}
 static native String init(String dir);
 static native int render(int w,int h);
 static native void input(int id,int action,int x,int y);
 static native void sound(short[] samples);
 static native void suspend();
 static native void back();
 static native byte[] getSave();
 static native boolean putSave(byte[] bytes);
 GLSurfaceView game;
 int w,h,q=1;
 boolean ready;
 volatile boolean playing;
 Thread mixer;
 void immersive(){getWindow().getDecorView().setSystemUiVisibility(5894);}
 public void onWindowFocusChanged(boolean focus){super.onWindowFocusChanged(focus);if(focus)immersive();}
 public void onCreate(Bundle b){
  super.onCreate(b);immersive();
  try{
   new java.io.File(getFilesDir(),"torcidas").mkdirs();
   for(String name:new String[]{"fonte.bin","torcidas/tuf.wav","torcidas/cearamor.wav","torcidas/vaias.wav","torcidas/gol.wav"})
   try(InputStream in=getAssets().open(name);OutputStream out=new FileOutputStream(new File(getFilesDir(),name))){
   byte[] buf=new byte[16384];int n;while((n=in.read(buf))>0)out.write(buf,0,n);}
  }catch(IOException err){notice("Falha ao carregar recursos");finish();return;}
  game=new GLSurfaceView(this);game.setKeepScreenOn(true);
  game.setEGLContextClientVersion(3);game.setEGLConfigChooser(8,8,8,8,24,0);
  game.setPreserveEGLContextOnPause(true);game.setRenderer(this);
  resolution(1);
  FrameLayout box=new FrameLayout(this);box.setBackgroundColor(0xff000000);
  box.addView(game,new FrameLayout.LayoutParams(16,9,Gravity.CENTER));
  box.addOnLayoutChangeListener((v,l,t,r,bottom,ol,ot,or,ob)->{
   int s=Math.min((r-l)/16,(bottom-t)/9);
   if(s>0&&game.getLayoutParams().width!=16*s)game.setLayoutParams(new FrameLayout.LayoutParams(16*s,9*s,Gravity.CENTER));
  });
  game.setOnTouchListener((v,event)->{
   int a=event.getActionMasked();
   if(a==MotionEvent.ACTION_CANCEL){game.queueEvent(()->input(0,3,0,0));return true;}
   int action=a==2?2:(a==0||a==5?0:1);
   for(int i=0;i<event.getPointerCount();i++){
    if(action!=2&&i!=event.getActionIndex())continue;
    int id=event.getPointerId(i),x=(int)(event.getX(i)*1280/v.getWidth()),y=(int)(event.getY(i)*720/v.getHeight());
    game.queueEvent(()->input(id,action,x,y));
   }return true;
  });
  setContentView(box);
 }
 void resolution(int level){int size=new int[]{50,60,80}[level];game.getHolder().setFixedSize(size*16,size*9);}
 public void onSurfaceCreated(GL10 gl,EGLConfig cfg){
  String error=init(getFilesDir().getAbsolutePath());ready=error==null;
  if(!ready)runOnUiThread(()->{notice(error);finish();});
 }
 public void onSurfaceChanged(GL10 gl,int width,int height){w=width;h=height;}
 public void onDrawFrame(GL10 gl){
  if(!ready||w==0||h==0)return;
  int result=render(w,h);
  if(result<0){ready=false;runOnUiThread(()->finish());return;}
  int next=result%10;if(q!=next){q=next;runOnUiThread(()->resolution(next));}
  if(result>=10)runOnUiThread(()->documents(result/10));
 }
 public void onBackPressed(){game.queueEvent(()->back());}
 public void onResume(){
  super.onResume();if(game==null)return;game.onResume();playing=true;
  mixer=new Thread(()->{
   AudioTrack track=null;
   try{
    int size=AudioTrack.getMinBufferSize(44100,AudioFormat.CHANNEL_OUT_STEREO,AudioFormat.ENCODING_PCM_16BIT);
    track=new AudioTrack(AudioManager.STREAM_MUSIC,44100,AudioFormat.CHANNEL_OUT_STEREO,AudioFormat.ENCODING_PCM_16BIT,Math.max(8192,size),AudioTrack.MODE_STREAM);
    short[] buf=new short[1024];track.play();
    while(playing){sound(buf);if(track.write(buf,0,1024)<0)break;}
   }catch(RuntimeException ex){android.util.Log.w("MareAlta","Audio",ex);}
   finally{if(track!=null)track.release();}
  });mixer.start();
 }
 public void onPause(){
  if(game!=null){playing=false;game.queueEvent(()->suspend());game.onPause();
   try{if(mixer!=null)mixer.join();}catch(InterruptedException ex){Thread.currentThread().interrupt();}}
  super.onPause();
 }
 void notice(String message){Toast.makeText(this,message,Toast.LENGTH_LONG).show();}
 void choose(int action){
  Intent i=new Intent(action==1?Intent.ACTION_OPEN_DOCUMENT:Intent.ACTION_CREATE_DOCUMENT);
  i.addCategory(Intent.CATEGORY_OPENABLE);i.setType(action==1?"*/*":"application/octet-stream");
  if(action==2)i.putExtra(Intent.EXTRA_TITLE,"MareAlta.sav");
  try{startActivityForResult(i,action);}catch(ActivityNotFoundException e){notice("Gerenciador de arquivos indisponível");}
 }
 void documents(int action){
  if(action==2){choose(2);return;}
  new AlertDialog.Builder(this).setTitle("Importar progresso?").setMessage("Um arquivo válido vai substituir seu progresso neste celular. Exporte uma cópia antes se quiser guardá-lo.").setPositiveButton("Escolher arquivo",(d,b)->choose(1)).setNegativeButton("Cancelar",null).show();
 }
 protected void onActivityResult(int request,int result,Intent data){
  super.onActivityResult(request,result,data);
  if(result!=RESULT_OK||data==null||data.getData()==null)return;
  android.net.Uri uri=data.getData();
  if(request==1){
   try(InputStream in=getContentResolver().openInputStream(uri)){
    byte[] buf=new byte[773];int total=0,n;
    while(total<773&&(n=in.read(buf,total,773-total))>0)total+=n;
    if(total!=584&&total!=676&&total!=772){notice("Arquivo incompatível");return;}
    final int size=total;game.queueEvent(()->{boolean ok=putSave(java.util.Arrays.copyOf(buf,size));runOnUiThread(()->notice(ok?"Progresso importado":"Arquivo incompatível"));});
   }catch(Exception e){notice("Falha ao abrir o arquivo");}
  }else if(request==2)game.queueEvent(()->{
   byte[] buf=getSave();
   runOnUiThread(()->{
    try(OutputStream out=getContentResolver().openOutputStream(uri,"wt")){out.write(buf);out.flush();}
    catch(Exception e){notice("Falha ao exportar");return;}notice("Progresso exportado");
   });
  });
 }
}

