// The cameras inherit their ears, fur palette and nose from their subjects.
namespace PetShop {
constexpr int plum=0x312441,cream=0xfff0cf,fur=0xef9335,tabby=0x7985b2,pink=0xff578b,aqua=0x0bd9cf,gold=0xffcc35;
void dot3(V p,float r,int c){ball(p,{r,r,r},c,.43f,0,12);}
void ears(int c){
 for(float k:{-1.f,1.f}){
  push();move({.34f*k,.274f,0});rz(-.34f*k);
  auto ear=[&](float s,float z,int col){
   auto p=[&](int i,float a,V& n){
    float u=i*.125f,r=.205f*sqrtf(1-u)*(1-.36f*u);
    n=norm(V{cosf(a),.35f+.7f*u*u,1.32f*sinf(a)});
    return V{s*r*cosf(a),s*u*.39f,z+.73f*s*r*sinf(a)};
   };
   for(int i=0;i<8;i++)for(int j=0;j<16;j++){
    float a=PI*j/8,b=PI*(j+1)/8;V A,B,C,D;
    V aa=p(i,a,A),bb=p(i+1,a,B),cc=p(i+1,b,C),dd=p(i,b,D);
    tri(aa,bb,cc,A,B,C,col);tri(aa,cc,dd,A,C,D,col);
   }
  };
  ear(1,0,c);ear(.68f,.064f,0xff978d);pop();
 }
}
void critter(bool cat,float t){
 int c=cat?tabby:fur;
 push();move({.27f,.24f,-.17f});rx(.24f*sinf(t*7));
 V p={};
 for(int j=1;j<=14;j++){
  float a=j*.305f;V q={.325f*sinf(a-.74f)+.22f,.31f-.31f*cosf(a),0};
  int col=j>10?cream:c;
  rod(p,q,.103f,col);dot3(q,.104f,col);p=q;
 }
 pop();
 ball({0,.48f,0},{.427f,.47f,.35f},c);
 ball({0,.46f,.168f},{.302f,.395f,.22f},cream);
 for(float k:{-1.f,1.f}){
  ball({.34f*k,.186f,0},{.206f,.184f,.26f},c);
  ball({.175f*k,.291f,.26f},{.127f,.263f,.129f},c);
  ball({.175f*k,.099f,.31f},{.14f,.099f,.149f},cream);
 }
 ball({0,.698f,0},{.462f,.151f,.392f},cat?pink:aqua);
 dot3({0,.604f,.409f},.094f,gold);
 push();move({0,1.074f,0});rz(.08f*sinf(3*t));ry(.14f*sinf(4*t));
 ears(c);
 ball({},{.63f,.483f,.464f},c,.67f,0,28);
 ball({0,-.171f,.135f},{.562f,.303f,.37f},cream);
 for(float k:{-1.f,1.f}){
  float blink=max(.048f,sat(22*fabsf(sinf(1.53f*t))));
  ball({k*.254f,.034f,.415f},{.076f,.096f*blink,.059f},plum,.17f);
  if(blink>.79f)dot3({k*.254f-.022f,.068f,.469f},.021f,cream);
  ball({k*.224f,.191f,.397f},{.073f,.036f,.03f},cream);
  ball({k*.376f,-.094f,.392f},{.076f,.04f,.038f},0xf38b7f);
  if(cat)for(int j=0;j<2;j++)rod({k*.366f,-.148f-.045f*j,.42f},{k*.682f,-.095f-.143f*j,.422f},.011f,plum);
  ball({k*.087f,-.149f,.474f},{.116f,.089f,.08f},cream);
 }
 ball({0,-.079f,.545f},{.078f,.054f,.053f},cat?pink:plum,.23f);
 ball({0,-.239f,.508f},{.068f,.091f,.041f},pink);
 pop();
}
void cameraPet(bool cat,float t){
 int c=cat?tabby:fur;
 rod({0,.06f,0},{0,.43f,0},.114f,plum);
 ball({0,.081f,0},{.48f,.081f,.309f},plum);
 ball({0,.098f,0},{.445f,.08f,.267f},cat?pink:aqua);
 push();move({0,.486f,0});ry(.192f*sinf(t*3));scale({.86f,.83f,.84f});
 ears(c);
 ball({},{.78f,.427f,.382f},cream);
 ball({0,0,.114f},{.718f,.384f,.329f},plum);
 auto lens=[](float z,float r,int col){rod({0,0,z},{0,0,z+.065f},r,col,.22f,0,32);};
 lens(.348f,.314f,c);lens(.41f,.278f,plum);lens(.47f,.213f,cat?pink:aqua);
 ball({0,0,.514f},{.186f,.186f,.102f},0x132341,.09f);
 dot3({-.06f,.08f,.597f},.036f,cream);
 ball({-.47f,.026f,.377f},{.051f,.051f,.045f},0xff3a69,.28f,1.14f);
 for(int j=-1;j<=1;j++)dot3({.465f,.087f*j,.376f},.026f,cream);
 pop();
}
void tree(float t){
 for(int j=0;j<3;j++){
  float x=j==0?0:j==1?-.307f:.248f,y=.102f+j*.72f;
  float r=j==0?.72f:.59f;
  ball({x,y,0},{r,.107f,.49f},j==0?aqua:j==1?pink:gold);
  if(j<2){
   float u=j==0?-.36f:.135f;
   rod({u,y,0},{u,y+.72f,0},.128f,fur);
   for(int k=1;k<11;k++)rod({u,y+k*.065f,0},{u,y+k*.065f+.048f,0},.14f,cream,.72f,0,16);
  }
 }
 push();move({.26f,1.63f,0});scale({.51f,.51f,.51f});critter(true,t);pop();
 push();move({-.655f,.82f,.123f});rz(.41f*sinf(5*t));rod({},{0,-.377f,0},.013f,plum);dot3({0,-.379f,0},.11f,gold);pop();
}
}
void pet(int id,int i,float t){
 using namespace PetShop;
 t+=.65f*i;
 if(id==15)critter(false,t);
 if(id==16||id==17)cameraPet(id==17,t);
 if(id==18)tree(t);
 if(id==19){
  push();move({-.19f,0,-.16f});scale({.8f,.8f,.8f});critter(true,t);pop();
  push();move({.305f,0,.34f});
  rod({0,.018f,0},{0,.24f,0},.35f,pink,.37f,0,32);
  rod({0,.23f,0},{0,.292f,0},.379f,cream,.37f,0,32);
  rod({0,.289f,0},{0,.297f,0},.321f,plum);
  for(int j=0;j<17;j++)dot3({.245f*sinf(j*2.4f)*sqrtf(j/16.f),.369f-j*.004f,.245f*cosf(j*2.4f)*sqrtf(j/16.f)},.07f,j%2?fur:0x985039);
  dot3({0,.112f,.343f},.058f,cream);
  for(int j=-1;j<=1;j++)dot3({.062f*j,.197f-.022f*j*j,.35f},.024f,cream);
  pop();
 }
}
