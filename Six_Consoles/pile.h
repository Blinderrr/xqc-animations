
struct Drop{float time;int id,index;};
#include "events.h"
#include "dimensions.h"
namespace physical {
constexpr int dark=0x191327,steel=0x38344b,aqua=0x29e6ee,amber=0xffcb34,hot=0xff4b37;
float noise(int j){unsigned x=unsigned(j)*2654435761u;x^=x>>16;x*=2246822519u;return (x>>8)/16777216.f;}
float smooth01(float v){v=sat(v);return v*v*(3-2*v);}
void tower(int i,float t){
 // 230 x 460 x 450 mm. Feet, mesh front, tempered panel, exhaust and rear I/O.
 int col=i%3==0?aqua:i%3==1?0xff45ab:amber;
 box({0,2.34f,0},{2.28f,4.46f,4.43f},dark);
 for(float side:{-1.f,1.f}){
  for(float z:{-1.76f,1.76f})box({.85f*side,.07f,z},{.38f,.14f,.45f},steel);
  box({1.14f*side,2.68f,0},{.02f,3.47f,4.13f},0x453864);
  box({1.14f*side,.59f,0},{.02f,.8f,4.21f},steel);
  box({1.15f*side,2.03f,.18f},{.018f,.39f,3.05f},dark);
  box({1.15f*side,2.12f,.18f},{.02f,.05f,2.84f},col,.3f,.7f);
  for(int j=0;j<2;j++)box({side*1.15f,3.41f,-.18f+.23f*j},{.02f,1.17f,.105f},col);
  rod({side*1.14f,3.39f,-1.09f},{side*1.16f,3.39f,-1.09f},.51f,dark);
  rod({side*1.16f,3.39f,-1.09f},{side*1.17f,3.39f,-1.09f},.38f,col);
 }
 box({0,2.31f,2.22f},{2.23f,4.38f,.042f},steel);
 for(int k=0;k<3;k++){
  push();move({0,.9f+1.35f*k,2.23f});
  rod({0,0,0},{0,0,.03f},.655f,dark,.4f,0,32);
  rod({0,0,.031f},{0,0,.049f},.619f,col,.25f,.52f,32);
  rod({0,0,.05f},{0,0,.062f},.54f,0x15142b,.47f,0,32);
  rz(t*(2+i%3));for(int j=0;j<7;j++){rz(2*PI/7);box({.31f,.058f,.08f},{.41f,.155f,.028f},0x514767);}
  rod({0,0,.081f},{0,0,.107f},.157f,steel);pop();
 }
 for(int k=0;k<2;k++)box({-.67f+.34f*k,4.32f,2.25f},{.23f,.09f,.03f},dark);
 rod({.69f,4.31f,2.25f},{.69f,4.31f,2.27f},.093f,col,.3f,1);
 for(int k=0;k<9;k++)box({0,4.58f,-1.74f+.29f*k},{1.67f,.03f,.11f},steel);
}
void tree(){
 const int cream=0xffd9a1,wood=0xd99359;
 box({0,.18f,0},{6.4f,.36f,5.8f},wood);
 auto pole=[&](float x,float y,float end,float z){
  rod({x,y,z},{x,end,z},.46f,cream);
  for(float h=y+.18f;h<end;h+=.24f)rod({x,h,z},{x,h+.046f,z},.47f,wood);
 };
 for(float x:{-2.f,2.f})pole(x,.36f,4.95f,-.85f);
 box({0,5,0},{6.2f,.33f,4.85f},cream);
 box({-1.01f,6.88f,0},{3.9f,3.53f,4.24f},wood);
 rod({-1.01f,6.72f,2.12f},{-1.01f,6.72f,2.16f},1.19f,dark,.7f,0,32);
 box({-.52f,8.76f,0},{5.26f,.3f,4.62f},cream);
 pole(2.17f,5.1f,12.2f,1.01f);pole(-1.42f,8.8f,15.61f,-.46f);
 rod({1.37f,12.15f,1.01f},{1.37f,12.51f,1.01f},1.82f,cream,.6f,0,32);
 rod({-1.17f,15.55f,0},{-1.17f,16.5f,0},2.02f,cream,.6f,0,32);
 rod({.42f,16,1},{.42f,14.22f,1},.037f,dark);
 ball({.42f,14.11f,1},{.36f,.36f,.36f},hot);
}
// Fit the actual generated vertices, including handles, ears and feet.
void fit(size_t start,V dim){
 V lo={1e5f,1e5f,1e5f},hi=-lo;
 for(size_t j=start;j<verts.size();j++){
  V p=verts[j].p;
  lo={min(p.x,lo.x),min(p.y,lo.y),min(p.z,lo.z)};
  hi={max(p.x,hi.x),max(p.y,hi.y),max(p.z,hi.z)};
 }
 V o={(lo.x+hi.x)*.5f,lo.y,(lo.z+hi.z)*.5f},d=hi-lo;
 V s={dim.x/max(.001f,d.x),dim.y/max(.001f,d.y),dim.z/max(.001f,d.z)};
 for(size_t j=start;j<verts.size();j++){
  auto& v=verts[j];V q=v.p-o;
  v.p={q.x*s.x,q.y*s.y,q.z*s.z};v.n=norm({v.n.x/s.x,v.n.y/s.y,v.n.z/s.z});
 }
}
void model(int id,int i,float t){
 size_t k=verts.size();
 if(id==9)tower(i,t);
 else if(id==18)tree();
 else if(id==10){
  // 2 m coil, 8 mm jacket. Circumference determines the turn count.
  V a={1.46f,.04f,0};
  for(int j=1;j<=96;j++){
   float u=j/96.f,angle=20*u/1.46f;
   V b={1.46f*cosf(angle),.04f+.52f*u,1.46f*sinf(angle)};
   rod(a,b,.04f,i%2?aqua:amber,.6f,0,7);a=b;
  }
  box(a,{.17f,.12f,.29f},dark);return;
 }
 else if(id<15){push();if(id==7)rz(.77f);gear(id,i);pop();}
 else pet(id,i,t);
 fit(k,cm[id]*.1f);
}
constexpr float boom=32.02f;
void coat(size_t first,float amount){
 for(size_t i=first;i<verts.size();i++){
  auto& v=verts[i];unsigned c=v.color;
  auto ch=[&](int k,int base){return unsigned(((c>>k)&255)*(1-amount)+base*amount)<<k;};
  v.color=0xff000000u|ch(0,39)|ch(8,30)|ch(16,48);v.emit*=1-amount;
 }
}
void fly(size_t start,V pivot,V at,float spin,float pitch){
 push();move(at);rz(spin);rx(pitch);
 for(size_t j=start;j<verts.size();j++){
  auto& v=verts[j];v.p=M.pos(v.p-pivot);v.n=M.dir(v.n);
 }
 pop();
}
void scene(float t,float& kick){
 float u=max(0.f,t-boom);
 auto toss=[&](size_t k,V p,int j,bool soft){
  if(u<=0)return;
  float s=p.x<0?-1.f:1.f;
  V v={s*(9+16*noise(j)),11+16*noise(j+66),-8+15*noise(j+17)};
  if(!soft)coat(k,.82f);
  fly(k,p,p+v*u-V{0,22*u*u,0},s*u*(3+noise(j)*7),u*4);
 };
 // 180 x 75 x 75 cm desk. Floor at -7.
 if(u<.95f){
  size_t k=verts.size();
  box({0,.34f,2.36f},{18,.32f,7.5f},0x372248);
  box({0,.39f,6.12f},{17.9f,.08f,.04f},aqua);
  for(int s:{-1,1})for(float z:{-.8f,5.5f})box({8.3f*s,-3.41f,z},{.47f,7.18f,.47f},steel);
  box({0,.6f,2.69f},{4.4f,.2f,1.46f},dark);
  for(int x=-7;x<=7;x++)for(int y=0;y<5;y++)box({x*.282f,.745f,2.16f+.26f*y},{.248f,.09f,.224f},y==4?aqua:steel);
  toss(k,{0,0,2},58,false);
 }
 if(u<=0)box({0,-7.24f,0},{61,.48f,26},0x231938);
 int n=0;
 for(auto d:drops){
  int id=d.id,i=d.index,j=n++;float age=t-d.time;
  if(age<-.45f)break;
  float s=i%2?1.f:-1.f;
  V p={};float yaw=0,tilt=0;
  switch(id){
   case 0:p={-3.41f,.5f,3.48f};break;
   case 1:p={6.31f,.5f,3.6f};break;
   case 2:p={-6.54f,.5f,1.2f};break;
   case 3:p={3.45f,.5f,1.53f};break;
   case 4:p={s*(i<2?5.7f:i<4?11.85f:8.76f),i<4?-7.f:-2.6f,9.15f};break;
   case 5:p={s*1.3f,-7,7.4f};break;
   case 6:p={s*16.82f,-7,8};break;
   case 7:p={s*16.84f,-3.8f,8};tilt=-s*.078f;break;
   case 8:p={s*(5.16f+3.62f*(i/2)),i/2==1?1.8f:-2.6f,9.15f};break;
   case 9:{
    int col=i/2;
    float x[]={5.12f,12.47f,8.76f,5.12f,12.47f};
    p={s*x[col],col==2?2.6f:col>=3?2.8f:-1.8f,9.15f};
    yaw=s*.08f;break;
   }
   case 10:p={s*3.8f,.5f+.6f*(i/2),-.04f};break;
   case 11:p={s*6.57f,(i==0?.5f:1.9f),3.72f};break;
   case 12:p={s*8.76f,7.2f,9.15f};break;
   case 13:p={12.47f,7.4f,9.15f};break;
   case 14:p={-19.36f,-7,-3};break;
   case 15:p=j==42?V{-5.12f,7.4f,9.15f}:V{(i-1)*4.2f,-7,11};break;
   case 16:p={-8.76f,10.8f,9.15f};break;
   case 17:p={8.76f,10.8f,9.15f};break;
   case 18:p={21.94f,-7,7.4f};break;
   case 19:p={-12.47f,7.4f,7.5f};break;
  }
  float q=sat(-age/.45f),b=max(0.f,age),bounce=.48f*fabsf(sinf(22*b))*expf(-8*b);
  float dy=(26-p.y)*q*(2-q)+bounce;
  if(age>=0)kick+=expf(-14*b)*sinf(58*b);
  size_t k=verts.size();
  model(id,i,t);
  fly(k,{},p+V{0,dy,0},tilt+q*.51f*cosf(j*4.f),q*.26f);
  if(yaw!=0){
   push();move(p);ry(yaw);
   for(size_t m=k;m<verts.size();m++){auto& v=verts[m];v.p=M.pos(v.p-p);v.n=M.dir(v.n);}pop();
  }
  // Pets leap clear. Only the hardware chars.
  toss(k,p+V{0,.05f*cm[id].y,0},j,id==15||id==19);
  if(age>=0&&age<.2f){
   for(int h=0;h<7;h++){
    V a={cosf(PI*h/6),sinf(PI*h/6),0},o=p+V{0,0,2.5f}+a*(.7f+age*8);
    V v={a.y*.24f,-a.x*.24f,0},N={0,0,1};
    tri(o+v,o-v,o+a*(1.6f*(1-age*5)),N,N,N,h%2?amber:0xfff8cd,.6f,1);
   }
  }
 }
 // Cartoon launch vehicle, 2.6 m diameter and 22 m visible length
 if(t>31.28f&&u<=0){
  push();move({-3,-5+39*powf(sat((boom-t)/.74f),1.46f),11.2f});
  rod({0,2,0},{0,18,0},13,0xfff6df,.45f,0,44);
  // Dimensions in decimetres
  rod({0,18,0},{0,175,0},13,0xfff6df,.45f,0,44);
  ball({0,175,0},{13,45,13},hot);
  for(int i=0;i<8;i++)rod({0,5.f+26*i,0},{0,9.f+26*i,0},13.08f,i%2?dark:hot,.55f,0,44);
  rod({0,20,12.9f},{0,20,13.2f},5,0x294bb7,.3f,0,36);
  push();move({0,20,13.37f});rz(.57f);ball({},{7,.66f,.25f},hot);pop();
  for(int i=-1;i<=1;i++){
   float x=i*7.5f;
   rod({x,0,0},{x,2,0},3.4f,steel);
   ball({x,-4,0},{3.22f,7+sinf(t*51),3.22f},amber,.5f,1);
  }
  pop();
 }
 if(u<=0)return;
 // Layered flash, soot clouds, flying shards, spinning fasteners.
 for(int i=0;i<42;i++){
  float a=2*PI*i/42,r=(11+noise(i)*15)*sqrtf(u);
  float radius=(2+3*noise(i+8))*(1-expf(-30*u));
  V o={r*cosf(a),1+r*sinf(a)+u*6,-5+noise(i+2)*7};
  if(u<.35f)o.z+=10*(1-u/.35f);
  ball(o,{radius,radius,radius},u<.15f?amber:u<.31f?hot:i%2?0x503855:0x342944,.8f,u<.29f?.8f:0,14);
 }
 for(int i=0;i<330;i++){
  float a=noise(i+41)*2*PI,r=(6+noise(i)*31)*u;
  V p={r*cosf(a),1+r*sinf(a)+u*(14-15*u),noise(i+16)*15-6};
  if(u>.43f&&abs(p.x)<2.6f)p.z=-5;
  push();move(p);rz(a+u*11);ry(i+u*12);
  float w=.08f+.62f*noise(i+37);
  box({},{w,.43f*w,.37f*w},i%7==0?amber:i%3==0?steel:dark,.6f,i%7==0?.74f:0);
  pop();
 }
}
}
