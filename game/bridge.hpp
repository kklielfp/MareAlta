#include <jni.h>
using Clock=chrono::steady_clock;
Clock::time_point last;
bool ready=false;atomic<bool> soundReady{false};
#define ENTRY(type,name) extern "C" JNIEXPORT type JNICALL Java_br_marealta_game_Main_##name
ENTRY(jstring,init)(JNIEnv* e,jclass,jstring dir){
 try{
 const char* p=e->GetStringUTFChars(dir,nullptr);string root(p);e->ReleaseStringUTFChars(dir,p);
 if(!ready){restore(root);ready=true;soundReady=true;}running=true;
 fontPath=root+"/fonte.bin";setupGame();last=Clock::now();return nullptr;
 }catch(const exception& t){return e->NewStringUTF(t.what());}}
ENTRY(jint,render)(JNIEnv*,jclass,jint w,jint h){
 auto now=Clock::now();float dt=chrono::duration<float>(now-last).count();last=now;
 fps=.94f*fps+.06f/max(.001f,dt);frame(w,h,min(dt,.1f));int a=docAction;docAction=0;
 return running?quality+10*a:-1;}
ENTRY(void,input)(JNIEnv*,jclass,jint id,jint a,jint x,jint y){tap(id,a,x,y);}
ENTRY(void,back)(JNIEnv*,jclass){clearTouch();key(41);}
ENTRY(void,suspend)(JNIEnv*,jclass){
 if(!ready)return;
 clearTouch();if(screen==1&&!photo&&!atlas)menu(4);save();settings(true);}
ENTRY(void,sound)(JNIEnv*e,jclass,jshortArray out){jshort buf[1024];if(soundReady)audio(nullptr,(B*)buf,sizeof buf);else memset(buf,0,sizeof buf);e->SetShortArrayRegion(out,0,1024,buf);}
ENTRY(jbyteArray,getSave)(JNIEnv*e,jclass){
 auto a=e->NewByteArray(sizeof data1);e->SetByteArrayRegion(a,0,sizeof data1,(jbyte*)&data1);return a;}
ENTRY(jboolean,putSave)(JNIEnv*e,jclass,jbyteArray a){
 int n=e->GetArrayLength(a);if(n>sizeof data1)return false;
 Save tmp;e->GetByteArrayRegion(a,0,n,(jbyte*)&tmp);
 if(!loadSave(&tmp,n))return false;
 save();return true;}

