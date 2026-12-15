namespace performance {
template<int N,int K> void track(float t,const float (&keys)[N][K],float *out){
 int i=0;while(i<N-2&&keys[i+1][0]<t)i++;
 auto a=keys[i?i-1:i],b=keys[i],c=keys[i+1],d=keys[i<N-2?i+2:i+1];
 float h=c[0]-b[0],s=(t-b[0])/h;s=s<0?0:s>1?1:s;
 for(int k=1;k<K;k++){
  float u=(c[k]-a[k])*h/(c[0]-a[0]),v=(d[k]-b[k])*h/(d[0]-b[0]);
  out[k-1]=b[k]+s*s*(3-2*s)*(c[k]-b[k])+s*(1-s)*((1-s)*u-s*v);
 }
}
// Observation times in the supplied livestream. Position and yaw/nod/roll in degrees.
static const float motion[][7]={
{0,0,3.5f,0,15,5,-2},{2.33f,0,3.48f,0,15,4,-2},{2.75f,.12f,3.4f,.18f,23,-2,-4},
{3.22f,.56f,3.34f,.4f,-7,6,-8},{3.68f,.72f,3.27f,.52f,13,4,-7},{4.18f,.88f,3.05f,.78f,-5,2,-14},
{4.65f,.92f,2.92f,.86f,1,-5,-10},{5.2f,.78f,2.82f,.81f,16,9,-9},{5.8f,.68f,2.78f,.88f,-8,10,-12},
{6.3f,.79f,2.76f,.9f,-7,8,-11},{6.7f,.85f,2.73f,.9f,23,7,-5},{7.15f,.76f,2.87f,.86f,-8,3,-10},
{7.56f,.75f,2.85f,.82f,-5,6,-12},{7.77f,.66f,2.78f,.8f,24,9,-8},{8.02f,.55f,3,.67f,0,4,-8},
{8.5f,.42f,3.32f,.53f,-9,6,-10},{8.92f,.4f,3.25f,.48f,9,4,-3},{9.36f,.54f,3.2f,.57f,5,4,-6},
{9.92f,.43f,3.32f,.45f,-7,3,-5},{10.29f,.49f,3.27f,.56f,21,2,-5},{10.8f,.51f,3.24f,.6f,12,1,-6},
{11.42f,.55f,3.18f,.62f,7,4,-5},{11.8f,.65f,3.13f,.69f,12,7,-8},{12.19f,.77f,3.05f,.8f,-7,5,-8},
{12.39f,.64f,3.13f,.75f,21,6,-6},{12.64f,-.14f,3.77f,-.21f,36,-18,9},{12.89f,-.4f,4.05f,-.7f,33,-47,12},
{13.41f,-.48f,4.07f,-.74f,28,-44,12},{13.72f,-.49f,4.06f,-.68f,7,-31,15},{14.2f,-.38f,4,-.55f,8,-25,9},
{14.49f,-.29f,3.92f,-.48f,13,-23,6},{14.89f,-.12f,3.81f,-.35f,20,-9,4},{15.54f,.12f,3.6f,.03f,18,1,-1},
{16.7f,.12f,3.5f,.16f,10,3,-3},{17.8f,.23f,3.47f,.28f,14,6,-3},{18.34f,.28f,3.4f,.4f,-4,4,-8},
{19.2f,.28f,3.39f,.45f,-9,3,-7},{20.21f,.24f,3.46f,.39f,15,-5,-3},{20.55f,.21f,3.34f,.46f,-3,4,-5},
{21.22f,.13f,3.26f,.48f,14,2,-4},{21.86f,.09f,3.2f,.46f,8,3,-5},{22.5f,.2f,3.14f,.58f,1,4,-6},
{23.5f,.3f,3.08f,.63f,0,3,-8},{24.25f,.47f,2.97f,.75f,-5,4,-11},{24.8f,.54f,2.94f,.83f,2,5,-9},
{25.52f,.58f,2.85f,.91f,2,5,-10},{26.22f,.6f,2.79f,.97f,18,8,-7},{26.83f,.62f,2.76f,.97f,12,4,-8},
{27.3f,.64f,2.78f,.97f,-6,4,-10},{28.3f,.65f,2.72f,1,-6,7,-11},{29.1f,.76f,2.65f,1.03f,2,6,-10},
{29.65f,.77f,2.57f,1.06f,2,7,-12},{30.3f,.83f,2.58f,1.07f,-7,8,-12},{31.2f,.8f,2.65f,1.01f,12,5,-9},
{31.83f,.81f,2.61f,1,13,5,-8},{32.04f,.78f,2.72f,.98f,14,1,-9},{32.23f,-.26f,4.38f,-.03f,3,-12,11},
{32.42f,-.39f,4.15f,-.09f,-7,3,9},{32.62f,-.15f,3.68f,.22f,-7,3,3},{33.07f,.34f,2.8f,.91f,1,1,-3},
{33.28f,.32f,2.76f,.93f,11,4,-3},{33.67f,.25f,3.42f,.43f,19,1,-2},{34.31f,.25f,3.58f,.3f,24,3,-2},
{35.1f,.29f,3.35f,.42f,29,6,-3},{35.93f,.29f,3.05f,.72f,32,9,-5},{36.64f,.34f,3.1f,.69f,20,5,-6},
{37.6f,.37f,3.21f,.66f,15,5,-7},{38.67f,.38f,3.17f,.71f,12,2,-7},{39.24f,.37f,3.2f,.71f,2,2,-8},
{40.2f,.44f,3.16f,.75f,13,3,-7},{41.1f,.5f,3.06f,.83f,12,3,-8},{41.87f,.65f,2.96f,.93f,-7,2,-9},
{42.39f,.42f,3.09f,.78f,-6,4,-7},{42.96f,.36f,3.16f,.72f,16,1,-5},{43.52f,.41f,3.25f,.71f,17,-5,-5},
{44.12f,.69f,3.09f,.91f,18,-3,-7},{44.8f,.78f,2.93f,.99f,21,6,-8}};

// Relative to head while raised, absolute rest positions otherwise.
static const float gesture[][7]={
{0,-1.1f,1.28f,2.02f,0,0,0},{7.72f,-1.1f,1.28f,2.02f,0,0,0},
{8.06f,-1.25f,-.65f,1.45f,.48f,1,1},{8.25f,-1.86f,.05f,1.18f,.18f,1,1},
{8.56f,-2.6f,1.48f,1.8f,0,.3f,0},{8.89f,-2.35f,1.65f,1.91f,0,.3f,0},
{9.03f,-1.66f,.05f,1.28f,.59f,1,1},{9.24f,-.49f,.21f,1.02f,.81f,1,1},
{9.61f,-.46f,.21f,.99f,.83f,1,1},{9.86f,-2,.76f,1.43f,.61f,1,1},
{10.15f,-2.42f,1.34f,1.79f,0,.3f,0},{10.38f,-2.6f,2,1.76f,.2f,.45f,0},
{10.68f,-.45f,.41f,1,.86f,1,1},{10.91f,-.42f,.34f,.92f,.84f,1,1},
{11.52f,-.47f,.25f,.97f,.74f,1,1},{11.84f,-.6f,.12f,1.07f,.68f,1,1},
{12.1f,-1.66f,.19f,1.67f,.13f,1,1},{12.27f,-2.06f,.26f,1.61f,.05f,1,1},
{12.61f,-1.45f,1.3f,1.85f,0,0,0},{13.48f,-1.13f,1.3f,2,0,0,0},
{13.74f,.1f,2.89f,1.56f,.62f,.73f,0},{14,.75f,4.68f,1.41f,.65f,1,0},
{14.47f,.89f,4.78f,1.25f,.72f,1,0},{14.72f,1.1f,3.4f,1.75f,1.25f,1,0},
{15.08f,-1.1f,1.28f,2.02f,0,0,0},{44.8f,-1.1f,1.28f,2.02f,0,0,0}};
const int derm=0xe4a285,tee=0x212332;
void orb(V p,float r,int c){ball(p,{r,r,r},c,.61f,0,14);}
void link(V a,V b,float r,int c){rod(a,b,r,c,.68f,0,18);orb(a,r,c);orb(b,r,c);}
void seat(){
 push();move({-.28f,2,-1.97f});rx(-.12f);
 ball({0,0,0},{1.62f,2.84f,.46f},0x20212b);
 box({0,.38f,0},{2.37f,3.78f,.65f},0x20212b);
 ball({0,1.86f,.17f},{1.13f,.95f,.32f},0x30313b);
 for(int s:{-1,1}){
  ball({s*1.31f,.04f,.22f},{.38f,1.75f,.48f},0x191b24);
  link({s*1.45f,1.01f,.52f},{s*1.03f,2.24f,.28f},.127f,0x282935);
  link({s*1.49f,1.01f,.64f},{s*1.05f,2.25f,.4f},.018f,0x9396a0);
  link({s*.45f,1.72f,.44f},{s*.76f,1.73f,.4f},.145f,0x111424);
 }
 pop();
}
void arm(float t,float s,V shoulder,V head){
 float h[6];track(t,gesture,h);
 float w=s<0?sat(h[4]):0;
 V palm=s<0?V{h[0],h[1],h[2]}+head*sat(h[5]):V{2.35f+.05f*sinf(4*t),1.3f,2.08f+.06f*cosf(t*5)};
 V dir=norm(V{sinf(h[3])*w,cosf(h[3])*w,1-w}),side=norm(V{cosf(h[3]*w),-sinf(h[3]*w),0}),up=cross(dir,side);
 auto pulse=[&](float a,float r){float f=(t-a)/r;return expf(-f*f);};
 float whip=s<0?pulse(8.2f,.19f)+pulse(9.08f,.16f)+pulse(9.9f,.16f)+pulse(10.53f,.18f)+pulse(12.14f,.19f)+pulse(13.86f,.22f)+pulse(14.72f,.21f):0;
 palm.y+=whip*.56f;palm.x-=whip*.42f;
 V wrist=palm-dir*.32f;
 V axis=norm(wrist-shoulder),pole={s*.54f,-1,.09f+w*.8f};
 float reach=len(wrist-shoulder)*.5f;
 V elbow=(shoulder+wrist)*.5f+norm(pole-axis*dot(pole,axis))*sqrtf(max(.025f,1.57f*1.57f-reach*reach));
 elbow.y=max(1.24f,elbow.y);
 V mid=shoulder+(elbow-shoulder)*.68f;
 V last=mid;
 for(int j=1;j<=20;j++){
  float u=j*.05f,v=1-u;
  V point=mid*(v*v)+elbow*(2*u*v)+wrist*(u*u)+V{-1.35f,.67f*sinf(18*t+u*5),.42f}*(whip*sinf(PI*u));
  link(last,point,(.223f-.05f*u)*(1-.22f*whip),derm);last=point;
 }
 link(shoulder,mid,.34f,tee);rod(mid,mid+norm(elbow-shoulder)*.085f,.363f,0x30303c);
 push();move(palm);rz(-h[3]*w);rx(-atan2f(w,1-w));
 ball({0,0,0},{.276f,.136f,.35f},derm);pop();
 for(int i=0;i<4;i++){
  float a=(i-1.5f)*s,L=i==3?.32f:i==1?.49f:.445f;
  V p=palm+side*(a*.123f)+dir*.175f;
  V q=p+dir*L*.56f+side*(a*.049f*w)+up*.021f;
  V r=q+dir*L*.45f+side*(a*.043f*w)-up*(.145f-.079f*w+.025f*sinf(t*12+i)*(1-w));
  link(p,q,.071f,derm);link(q,r,.063f,derm);
  link(r+up*.047f,r+up*.053f-dir*.065f,.038f,0xf0b49e);
 }
 V thumb=palm-side*(s*.304f)-up*.045f;
 link(palm-dir*.125f,thumb,.108f,derm);
 link(thumb,thumb+dir*.205f-side*(s*.13f*w)-up*.075f,.085f,derm);
}
}
V headPos;
void body(float t,float mouth){
 using namespace performance;
 float k[6];track(t,motion,k);
 float d=PI/180;
 headPos=V{k[0]+.019f*sinf(10*t),k[1]+.025f*sinf(t*8)+.028f*mouth,k[2]};
 // Recoil gives the descending jaw room above the keyboard.
 auto recoil=[&](float time,float w){float a=(t-time)/w;return expf(-a*a*a*a);};
 headPos.y+=.94f*recoil(4.63f,.57f)+1.03f*recoil(7.13f,.27f)+.31f*recoil(32.95f,.26f);
 V chest={headPos.x*.71f,headPos.y-1.51f+.25f*headPos.z,headPos.z*.67f-.45f};
 seat();
 link(chest,headPos+V{0,-.53f,-.11f},.379f,derm);
 push();move(chest);rz(k[5]*d*.51f);rx(headPos.z*.4f);
 ball({0,-1,0},{1.28f,1.39f,.61f},tee);
 rod({0,-2.5f,0},{0,-.61f,0},.6f,tee);
 ball({0,-.27f,0},{1.46f,.61f,.623f},tee);
 ball({0,.215f,0},{.56f,.16f,.51f},0x10101b);
 ball({0,.308f,0},{.464f,.122f,.43f},derm);
 for(int i=0;i<7;i++){
  float y=-.59f-i*.104f;
  auto pt=[&](float x){return V{x,y,.022f+.61f*sqrtf(1-x*x/1.6384f-(y+1)*(y+1)/1.9321f)};};
  for(int j=-10;j<10;j++)rod(pt(j*.066f),pt((j+1)*.066f),.016f,i==3?0xc77758:0x8d8f9a);
 }
 pop();
 for(int s:{-1,1})arm(t,float(s),chest+V{s*1.134f,-.31f+s*sinf(k[5]*d*.51f),0},headPos);
 push();move(headPos);rz(k[5]*d);ry((k[3]+1.2f*sinf(8*t))*d);rx((k[4]+1.6f*mouth+1.1f*sinf(11*t))*d);
 face(t,mouth);pop();
}

