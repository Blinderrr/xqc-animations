#include "geometry.h"
#include "face.h"
#include "body.h"
#include "gear.h"
#include "pets.h"
#include "pile.h"
#define GLFUN(ret,name,...) auto name=(ret(APIENTRY*)(__VA_ARGS__))wglGetProcAddress(#name)
int main(int argc,char**argv){
 int W=argc>1?atoi(argv[1]):1920,H=W*9/16,start=argc>2?atoi(argv[2]):0,end=argc>3?atoi(argv[3]):1006,step=argc>4?atoi(argv[4]):1;
 _setmode(_fileno(stdout),_O_BINARY);
 auto win=CreateWindowA("STATIC","delay",WS_POPUP,0,0,16,16,nullptr,nullptr,nullptr,nullptr);
 auto dc=GetDC(win);PIXELFORMATDESCRIPTOR pf={sizeof(pf),1,PFD_DRAW_TO_WINDOW|PFD_SUPPORT_OPENGL|PFD_DOUBLEBUFFER,PFD_TYPE_RGBA,32};pf.cDepthBits=24;
 SetPixelFormat(dc,ChoosePixelFormat(dc,&pf),&pf);wglMakeCurrent(dc,wglCreateContext(dc));
 fprintf(stderr,"%s\n",glGetString(GL_RENDERER));
 GLFUN(unsigned,glCreateShader,unsigned);GLFUN(void,glShaderSource,unsigned,int,const char**,int*);
 GLFUN(void,glCompileShader,unsigned);GLFUN(void,glGetShaderInfoLog,unsigned,int,int*,char*);
 GLFUN(unsigned,glCreateProgram,void);GLFUN(void,glAttachShader,unsigned,unsigned);GLFUN(void,glLinkProgram,unsigned);
 GLFUN(void,glUseProgram,unsigned);GLFUN(int,glGetUniformLocation,unsigned,const char*);
 GLFUN(void,glUniform1i,int,int);GLFUN(void,glUniform3f,int,float,float,float);
 GLFUN(void,glGenFramebuffers,int,unsigned*);GLFUN(void,glBindFramebuffer,unsigned,unsigned);
 GLFUN(void,glFramebufferTexture2D,unsigned,unsigned,unsigned,unsigned,int);
 GLFUN(void,glActiveTexture,unsigned);
 auto program=[&](const char*vs,const char*fs){
 unsigned p=glCreateProgram();for(int i=0;i<2;i++){
 unsigned s=glCreateShader(i?0x8b30:0x8b31);const char*src=i?fs:vs;glShaderSource(s,1,&src,0);glCompileShader(s);
 char log[2048]={};glGetShaderInfoLog(s,2047,nullptr,log);if(*log)fprintf(stderr,"%s\n",log);glAttachShader(p,s);}glLinkProgram(p);return p;};
 #include "shaders.h"
 const unsigned F=0x8d40,T=GL_TEXTURE_2D,C=0x8ce0,D=0x8d00;
 unsigned fb[3],tex[5];glGenFramebuffers(3,fb);glGenTextures(5,tex);
 for(int i=0;i<5;i++){
 int w=i<2?2048:W,h=i<2?2048:H;bool depth=i%2;
 glBindFramebuffer(F,fb[i/2]);glActiveTexture(0x84c0+i);glBindTexture(T,tex[i]);
 glTexImage2D(T,0,depth?0x81a6:i==4?GL_RGBA8:0x881a,w,h,0,depth?GL_DEPTH_COMPONENT:GL_RGBA,GL_FLOAT,0);
 glTexParameteri(T,GL_TEXTURE_MIN_FILTER,GL_LINEAR);glTexParameteri(T,GL_TEXTURE_MAG_FILTER,GL_LINEAR);
 glTexParameteri(T,GL_TEXTURE_WRAP_S,0x812f);glTexParameteri(T,GL_TEXTURE_WRAP_T,0x812f);
 glFramebufferTexture2D(F,depth?D:C,T,tex[i],0);}
 glActiveTexture(0x84c0);
 vector<unsigned char> pixels(W*H*4);verts.reserve(1800000);
 float lips[1500]={};ifstream in("mouth.txt");for(auto&x:lips)in>>x;
 for(int frame=start;frame<end;frame+=step){
 float t=frame/30.f;
 #include "shots.h"
 auto set=[&](unsigned p,const char*k,V v){glUniform3f(glGetUniformLocation(p,k),v.x,v.y,v.z);};
 for(int i=0;i<3;i++){
 unsigned p=i==0?shadow:i==1?lit:post;glBindFramebuffer(F,fb[i]);glViewport(0,0,i?W:2048,i?H:2048);
 glUseProgram(p);glClearColor(.045,.056,.095,40);glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);
 set(p,"eye",eye);set(p,"target",target);set(p,"cfg",{focal,daylight,t});set(p,"lens",{float(W),float(H),len(target-eye)});
 glUniform1i(glGetUniformLocation(p,"sm"),1);glUniform1i(glGetUniformLocation(p,"film"),2);
 if(i<2){
 glEnable(GL_DEPTH_TEST);auto a=verts.data();int s=sizeof(Vertex);
 glEnableClientState(GL_VERTEX_ARRAY);glVertexPointer(3,GL_FLOAT,s,&a->p);
 glEnableClientState(GL_NORMAL_ARRAY);glNormalPointer(GL_FLOAT,s,&a->n);
 glEnableClientState(GL_COLOR_ARRAY);glColorPointer(4,GL_UNSIGNED_BYTE,s,&a->color);
 glEnableClientState(GL_TEXTURE_COORD_ARRAY);glTexCoordPointer(2,GL_FLOAT,s,&a->rough);
 glDrawArrays(GL_TRIANGLES,0,verts.size());}
 else{glDisable(GL_DEPTH_TEST);glBegin(GL_QUADS);glVertex2f(-1,-1);glVertex2f(1,-1);glVertex2f(1,1);glVertex2f(-1,1);glEnd();}
 }
 glReadPixels(0,0,W,H,GL_RGBA,GL_UNSIGNED_BYTE,pixels.data());
 if(frame==start||frame%90==0)fprintf(stderr,"frame %d triangles %zu GL %x\n",frame,verts.size()/3,glGetError());
 if(fwrite(pixels.data(),1,pixels.size(),stdout)!=pixels.size())return 2;
 }
}
