struct Drop{float time;int id,index;};
#include "events.h"
float heightOf[]={.56,.82,.64,.87,1.38,.48,.88,1.9,.48,1.02,.53,.45,.95,1.5,1.65,1.7,1,1,2.5,1.4};
float pile(float t){
 const float S=.866f;
 float tops[6]={},shake=0;
 int n=0;
 for(auto d:drops){
  float age=t-d.time;
  if(age<-.45f)break;
  int lane=n%6;
  if(n<4)lane=n;
  else if(n<10)lane=d.index;
  else if(n>=16&&n<22)lane=d.index;
  else if(n>=22&&n<32)lane=d.index%6;
  else{
    lane=0;for(int i=1;i<6;i++)if(tops[i]<tops[lane])lane=i;
  }
  float x=(lane%2?1:-1)*(2.49f+1.91f*(lane/2))+.055f*sinf(n*15.f);
  float y=tops[lane]-.28f,z=-.24f+.16f*cosf(3.4f*n);
  tops[lane]+=S*heightOf[d.id];
  float r=sat(-age/.45f),fall=10*r*(2-r);
  float b=max(0.f,age),bounce=.35f*abs(sinf(21*b))*expf(-7*b);
  if(age>=0)shake+=sinf(55*b)*expf(-14*b);
  push();move({x+.58f*r*sinf(n+1.f),y+fall+bounce,z});
  rz(.81f*r*cosf(n*2.f)+bounce*.43f*sinf(n+2.f));ry(.11f*sinf(31.f*n)+1.2f*r);
  float squash=age>=0?.19f*cosf(29*b)*expf(-10*b):0;
  scale({S*(1+.4f*squash),S*(1-squash),S});
  if(d.id==7){box({0,.93f,-.33f},{2.08f,1.86f,.22f},0x372654);box({0,.93f,-.202f},{1.95f,1.73f,.03f},0x67508f);} if(d.id<15)gear(d.id,d.index);else pet(d.id,d.index,t);
  pop();
  if(age>=0&&age<.23f){
   for(int k=0;k<9;k++){
    float a=PI*k/8.f,p=age/.23f;
    V dir={cosf(a),sinf(a),0},o=V{x,y,1}+dir*(.65f+p*.83f);
    V v={dir.y*.13f*(1-p),-dir.x*.13f*(1-p),0},N={0,0,1};
    tri(o+v,o-v,o+dir*(.66f*(1-p)),N,N,N,k%2?0xffeb39:0xfff3dc,.6f,1);
   }
  }
  n++;
 }
 return shake;
}
void stage(float t){
 box({0,-.54f,0},{17,.52f,5.8f},0x38204e);
 for(int i=-8;i<=8;i++)box({float(i),-.47f,2.93f},{.89f,.19f,.06f},i%2?0xffbb00:0xff476d);
 box({0,.34f,2.09f},{3.73f,.36f,1.15f},0x41214e);
 box({0,.45f,2.66f},{3.67f,.071f,.03f},0x23fff2);
 for(int i=0;i<13;i++)for(int j=0;j<3;j++)box({(i-6)*.2f,.565f,1.68f+.2f*j},{.17f,.08f,.18f},(j+i)%3?0x62508c:0xffc43a);
 for(int s:{-1,1})box({1.61f*s,-.03f,2},{.19f,.9f,.86f},0x231227);
 // Landing gag
 if(t>31.31f){
  float u=t-31.31f;
  push();move({-2.87f,1.45f+7*powf(max(0.f,1-u/.93f),2)+.09f*fabsf(sinf(15*u)),3.2f});
  rz(.09f*sinf(8*u));rod({0,-.67f,0},{0,.69f,0},.5f,0xfff3d2);
  ball({0,.67f,0},{.5f,.81f,.5f},0xff395b);rod({0,.18f,.43f},{0,.18f,.54f},.315f,0x271a42);
  rod({0,.18f,.54f},{0,.18f,.57f},.22f,0x25ddff);
  for(int s:{-1,1}){push();move({s*.46f,-.56f,0});rz(s*.52f);ball({},{.19f,.56f,.17f},0xff395b);pop();}
  ball({0,-.95f,0},{.26f,.36f+.17f*sinf(45*t),.26f},0xffbe11,.5f,.8f);pop();
 }
}

