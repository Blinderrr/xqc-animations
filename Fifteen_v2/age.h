// A yearbook in fast forward. Every character derives from the same puppet.
namespace pond {
const int ink=0x182135, butter=0xffb339, white=0xfff5d6, coral=0xec5460, wood=0x64372c;
float ease(float a){ a=sat(a);return a*a*(3-2*a); }
float noise(int i){ return ((i*3571u+5147u)*7620319u%1709)/1709.f; }
void bead(V p,float r,int c){ ball(p,{r,r,r},c,.56f,0,12); }
void frog(float t,float x,float y,float z,float s,int coat,int stage,float yaw=0){
  bool child=stage==0, bride=stage==5, angel=stage==6;
  int green=bride?0xb7cf52:angel?0x9beab0:0x94d665;
  int n=child?22:44;
  push();move({x,y,z});ry(yaw);scale({s,s,s});
  if(stage==1)coat=0x68adf0;
  float a=t*5+x,h=.06f*sinf(a);
  for(float k:{-1.f,1.f}){
    rod({k*.39f,.24f,0},{k*.39f,1,0},.22f,ink);
    ball({k*.42f,.2f,.12f},{.35f,.2f,.48f},green,.45f,0,n);
    if(angel)for(int i=0;i<4;i++){
      push();move({k*(1.16f+.15f*i),1.39f+.26f*i,-.27f});rz(-k*(.96f+.2f*cosf(a)));ball({},{.21f,1.02f,.22f},white,.67f,.4f);pop();
    }
  }
  move({0,h,0});
  ball({0,1.24f,0},{.87f,.94f,.73f},coat,.75f,0,n);
  ball({0,1.97f,0},{.92f,.28f,.74f},coat,.73f,0,n);
  for(float k:{-1.f,1.f}){
    push();move({.68f*k,1.7f,0});rz(k*(stage==3||angel?2.19f+.18f*sinf(a):.24f+.13f*cosf(a)));
    ball({0,-.34f,0},{.245f,.56f,.29f},coat,.7f,0,n);
    bead({0,-.84f,0},.23f,green);pop();
  }
  if(!child){
    for(int i=-1;i<=1;i++)bead({0,1.24f+i*.29f,.725f-.039f*i*i},.066f,butter);
    if(stage==4||stage==3)for(float k:{-1.f,1.f})ball({k*.18f,1.68f,.69f},{.21f,.14f,.09f},coral);
    if(stage==2||stage==3){
      push();move({0,1.11f,.91f});rz(-.21f);
      if(stage==2)for(float k:{-1.f,1.f}){rod({.8f*k,.08f,-.74f},{.86f*k,0,.31f},.17f,coat);bead({.86f*k,.02f,.41f},.206f,green);}
      if(stage==3){
        rod({-.69f,0,0},{.69f,0,0},.17f,white);
        rod({-.13f,0,0},{.13f,0,0},.19f,coral);
      }else for(float k:{-1.f,1.f}){
        push();ry(-k*.39f);box({k*.46f,0,0},{.92f,1.1f,.2f},white);box({k*.48f,0,.11f},{.96f,1.17f,.06f},0x245882);box({k*.47f,.27f,.15f},{.51f,.045f,.02f},butter);pop();
      }
      pop();
    }
  }
  // Round forehead, flat-set eyes, peach muzzle and a delayed shy smile
  float shy=ease((t-16.35f)*2.8f)-ease((t-18.42f)*5);
  float smile=t<21?ease((t-17.17f)*2.6f)-ease((t-18.49f)*6):stage==2?.12f:.84f;
  float beard=t<21?ease((t-18.49f)*3):1;
  float gasp=t<21?ease((t-18.53f)*7)-ease((t-19.61f)*3):angel?.56f:0;
  move({0,2.93f+h,0});rz(.047f*sinf(a*.7f)+.19f*shy-.096f*gasp);ry(.067f*sinf(a*.64f));
  rx(-.045f-.125f*shy+.04f*cosf(a));
  if(child)scale({1.11f,1.1f,1.08f});
  ball({},{1.31f,1.12f,.974f},green,.57f,0,n);
  auto surface=[](float x,float y){return .974f*sqrtf(max(.01f,1-x*x/1.7161f-y*y/1.2544f));};
  if(stage==1&&beard>0)for(int i=-8;i<=8;i++){
    float b=i*.163f;
    ball({1.04f*sinf(b),-.31f-.62f*beard*cosf(b),.42f+.28f*cosf(b)},V{.23f,.43f,.24f}*beard,i%2?0x633724:0x733f29,.84f,0,18);
  }
  for(float k:{-1.f,1.f}){
    float blink=1-.95f*powf(cosf((t-16.57f)*1.68f+x*1.32f),100.f);
    float ex=k*.595f,ey=.096f+.046f*gasp;
    push();move({ex,ey,surface(ex,ey)});ry(k*.357f);rx(-.085f);
    scale({1,blink*(1-.31f*smile),1});
    ball({},{.248f,.189f,.066f},0xfff9db,.36f,0,28);
    float shift=.032f*tanhf(sinf(t*3.1f)*5)-k*.028f;
    ball({shift,.016f,.038f},{.185f,.163f,.078f},0x201928,.21f,0,30);
    ball({shift,.048f,.061f},{.147f,.127f,.065f},0x090c16,.17f,0,24);
    ball({shift-.055f,.095f,.115f},{.053f,.049f,.016f},0xfffefd,.15f,1.1f,16);
    ball({shift+.074f,-.031f,.106f},{.024f,.023f,.013f},0xe0f9ff,.14f,.69f,12);pop();
    push();move({k*.813f,-.16f,surface(.813f,-.16f)});ry(k*.54f);rx(.19f);
    ball({},{.169f+.053f*shy,.082f,.024f},0xff9b85,.71f,0,20);pop();
    for(int j=0;j<2;j++){
      float x=k*(.468f+j*.081f),y=.373f-.035f*j+.033f*gasp;
      float X=x+k*.078f,Y=y-.035f;
      rod({x,y,surface(x,y)},{X,Y,surface(X,Y)},.014f,0x548446);
    }
  }
  float wide=.486f+.247f*smile-.16f*gasp;
  auto muzzle=[&](float u,float v){
    float f=sqrtf(max(0.f,1-u*u)),x=u*wide;
    float y=-.388f+(.185f*smile-.033f)*u*u+v*(.132f+.083f*gasp)*f;
    return V{x,y,surface(x,y)+.016f+.089f*f*(1-v*v)};
  };
  portrait::patch(40,14,0xf49c72,[&](float u,float v){return muzzle(u*2-1,v*2-1);});
  portrait::patch(36,8,0x652e33,[&](float u,float v){
    float X=(u*2-1)*.91f;
    return muzzle(X,(2*v-1)*(.074f+gasp*.48f)*sqrtf(1-X*X))+V{0,0,.008f};
  });
  if(stage==1&&beard>0)for(float k:{-1.f,1.f}){
    push();move({k*.34f,-.29f,1.015f});rz(-k*.39f);
    ball({},V{.376f,.104f,.11f}*beard,0x633724,.74f,0,22);pop();
  }
  if(stage==3){
    move({0,1.16f+max(0.f,sinf((t-24.92f)*4))*.37f,0});ry(.61f);rz(.12f);
    rod({0,-.44f,0},{},.57f,ink);box({},{1.81f,.116f,1.81f},ink);
    rod({.87f,0,.81f},{.93f,-.59f,.89f},.032f,butter);bead({.93f,-.6f,.89f},.092f,butter);
  }else if(bride){
    for(int i=-3;i<=3;i++)bead({.26f*i,1.05f-.012f*i*i,.33f},.17f,i%2?white:coral);
  }else if(angel)for(int i=0;i<32;i++){
    auto halo=[](float u)->V{return {.89f*cosf(u),1.37f+.12f*sinf(u),.89f*sinf(u)};};
    rod(halo(i*PI/16),halo((i+1)*PI/16),.059f,0xffac17,.35f,1.1f);
  }
  pop();
}
}
void age(float t){
  using namespace pond;
  bool dark=t>=28.03f&&t<28.96f, dawn=t>=28.96f, wedding=t>=25.86f&&!dark&&!dawn;
  int lawn=dark?0x31505d:wedding?0xab9148:0x599864;
  box({0,4,-9},{40,28,.1f},dark?0x1a2145:wedding?0xfca17c:dawn?0xfde696:0x7bd4e2,.8f,.7f);
  ball({dark?4.5f:-4.5f,5.7f+sinf(t),-8.49f},{1.55f,1.55f,.37f},dark?0xc8eaff:0xffedaa,.8f,1.4f);
  box({0,-.24f,0},{35,.48f,29},lawn);
  for(int i=-4;i<=4;i++){
    float x=i*2.4f;
    ball({x,-.46f,-5},{3,1.91f+.32f*fabsf(x),2},dark?0x283853:i%2?0x387673:0x418b76,.8f,0,16);
    if(abs(i)>1){
      rod({x,0,-3},{x,4,-3},.135f,wood);
      for(int j=0;j<3;j++)ball({x,2.44f+j*.94f+noise(i),-3},{1.11f-.22f*j,1.39f,.97f},dark?0x27334a:wedding?0xc85435:0x256454,.77f,0,16);
    }
  }
  for(int i=0;i<46;i++){
    float x=(i%2?-1:1)*(2.71f+noise(i)*3),z=4*noise(i+73)-1.72f,r=.05f+.14f*noise(i+42);
    ball({x,0,z},{r,r*2,r},i%3?lawn:dark?0x8da4af:i%2?butter:white,.8f,0,8);
  }
  for(int i=0;i<62;i++){
    float x=noise(i)*12-6+.35f*sinf(t+i),y=fmodf(30+10*noise(i+3)-t*(dark?.39f:.91f),7.f),z=noise(i+13)*5-3;
    if(fabsf(x)<2)z=-2;
    push();move({x,y,z});rz(t*3+i);rx(i+t*2);
    if(dark||dawn)ball({},{.03f,.03f,.03f},white,.6f,1.5f,6);
    else box({},{.061f,.122f,.024f},i%3?butter:i%2?coral:white,.55f,.29f);
    pop();
  }
  if(dark){
    box({0,1.31f,0},{2.27f,2.62f,.62f},0x748494);
    rod({0,2.6f,-.31f},{0,2.6f,.31f},1.135f,0x748494,.63f,0,44);
    box({0,.18f,0},{2.7f,.36f,.92f},0x506070);
    box({0,2.2f,.34f},{.22f,1.76f,.09f},ink);
    box({0,2.58f,.34f},{1.16f,.22f,.09f},ink);
    for(int i=-3;i<=3;i++)bead({i*.25f,.46f,.57f},.17f,i%2?white:coral);
  }else if(dawn){
    float u=ease((t-28.96f)*3);
    frog(t,0,-4+4.66f*u+.17f*sinf(t*6),0,.9f,white,6);
  }else{
    float w=ease((t-25.86f)*4),s=(.79f+.32f*ease((t-22.43f)*3))*(1-.13f*w);
    frog(t,-1.29f*w,0,0,s,wedding?ink:butter,wedding?4:t>=24.96f?3:t>=23.98f?2:1,-.15f+.47f*w);
    if(wedding)frog(t,1.32f+(1-w)*5,0,0,.91f,white,5,-.33f);
    int kids=t>=26.78f?6:t>=23.09f&&t<23.98f?1:0;
    for(int i=0;i<kids;i++){
      float u=t-(kids==1?23.09f:26.78f)-i*.101f;
      if(u<0)continue;
      float x=kids==1?1.8f:(i-2.5f)*1.18f;
      frog(t,x,.4f*fabsf(sinf(u*6)),1.29f,(kids==1?.56f:.435f)*ease(u*6),i%3==0?coral:i%3==1?0x439ce0:butter,0,-.09f*x);
    }
  }
}

