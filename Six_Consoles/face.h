namespace portrait {
inline float sq(float x){return x*x;}
inline float bump(float x,float y){return expf(-x*x-y*y);}
inline float sat(float f){return f<0?0:f>1?1:f;}
inline float signpow(float x,float p){return copysignf(powf(fabsf(x),p),x);}
inline float smooth(float v){v=sat(v);return v*v*(3-2*v);}
// contour samples bottom-up: radius, front, rear
inline void contour(float y,float &radius,float &front,float &rear){
 static const float knots[][4]={
 {-1.18f,.001f,.42f,.42f},{-1.135f,.224f,.598f,.23f},{-1.00f,.405f,.697f,-.077f},
 {-.82f,.56f,.7f,-.35f},{-.62f,.61f,.75f,-.51f},{-.36f,.685f,.749f,-.699f},
 {-.175f,.74f,.751f,-.79f},{.071f,.75f,.773f,-.865f},{.39f,.741f,.769f,-.86f},
 {.65f,.678f,.68f,-.765f},{.894f,.47f,.474f,-.56f},{1.01f,.001f,0,0}};
 int k=0;while(k<10 && knots[k+1][0]<y)++k;
 float t=sat((y-knots[k][0])/(knots[k+1][0]-knots[k][0]));
 auto interp=[&](int i){
  float a=knots[k?k-1:k][i],b=knots[k][i],c=knots[k+1][i],d=knots[k<10?k+2:k+1][i];
  return b+.5f*t*(c-a+t*(2*a-5*b+4*c-d+t*(3*(b-c)+d-a)));
 };
 radius=interp(1);front=interp(2);rear=interp(3);
}
inline float relief(float x,float y){
 float cheek=fabsf(x);
 return .207f*bump(x/.104f,(y+.18f)/.32f)+.177f*bump(x/.118f,(y+.34f)/.107f)
 +.089f*bump((cheek-.123f)/.07f,(y+.376f)/.063f)
 -.069f*bump((cheek-.308f)/.213f,(y+.025f)/.128f)
 +.051f*bump((cheek-.358f)/.217f,(y+.249f)/.135f)
 +.038f*bump((cheek-.28f)/.228f,(y-.142f)/.110f)
 +.037f*bump(x/.165f,(y+.966f)/.102f);
}
template<class F> void patch(int m,int n,int c,F fn,float rough=.55f){
 static V p[131][131],q[131][131];
 for(int j=0;j<=n;j++)for(int i=0;i<=m;i++)p[j][i]=fn(i/float(m),j/float(n));
 for(int j=0;j<=n;j++)for(int i=0;i<=m;i++){
 V N=cross(p[j][min(i+1,m)]-p[j][max(0,i-1)],p[min(j+1,n)][i]-p[max(0,j-1)][i]);
 q[j][i]=dot(N,N)>1.e-17f?norm(N):V{0,0,1};
 }
 for(int j=0;j<n;j++)for(int i=0;i<m;i++){
 tri(p[j][i],p[j][i+1],p[j+1][i],q[j][i],q[j][i+1],q[j+1][i],c,rough);
 tri(p[j+1][i],p[j][i+1],p[j+1][i+1],q[j+1][i],q[j][i+1],q[j+1][i+1],c,rough);
 }
}
template<class F> void strand(int c,float w,F fn,int steps=14,float taper=.8f,float depth=.8f,float tail=0){
 patch(8,steps,c,[&](float u,float v){
 V a=fn(v),dir=norm(fn(v+.001f)-fn(v-.001f));
 V r=norm(cross(dir,V{.02f,0,1})),s=cross(dir,r);
 return a+(r*cosf(u*2*PI)+s*(depth*sinf(u*2*PI)))*(w*(1-taper*powf(v,2))*(1-tail*(1-smooth(v*7))));
 });
}
void draw(float t,float mouth){
 // Performance score. Each cue carries independent facial muscle targets.
 // time, eyes, brow slant, left lift, smile, upper lip, pucker, jaw gain, gaze
 struct Cue{float t,e,b,l,g,u,p,j,x;};
 // Stress and recovery of each noun, using distinct eye and jaw timing.
 static const float beats[]={.4f,.91f,1.88f,2.44f,3.1f,3.84f,4.42f,5.24f,5.97f,6.62f,7.04f,7.72f,8.32f,8.72f,9.63f,10.68f,11.46f,12.16f,12.68f,13.21f,13.82f,14.36f,14.87f,15.67f,16.41f,17.21f,17.74f,18.38f,18.98f,19.53f,20.11f,20.43f,21.13f,21.56f,22.14f,22.63f,23.5f,24.27f,24.65f,25.12f,25.5f,26.01f,26.42f,26.92f,27.28f,28.19f,29.19f,29.82f,30.65f,31.23f,31.92f,32.43f,33.08f};
 int i=0;while(i+1<size(beats)&&t>(beats[i]+beats[i+1])*.5f)i++;
 float u=t-beats[i],strike=bump(u/.185f,0),wind=bump((u+.13f)/.115f,0);
 float force=t<1.5f?.19f:t<7.4f?.74f:t<13.6f?.81f:t<27.67f?1.f:t<31.55f?.46f:.94f;
 float m=sat(mouth*1.14f),grin=.59f*sinf(t*4)-.21f,rage=.37f+.62f*cosf(t*2.79f),arch=.72f*sinf(t*4.1f);
 float lift=sat(.14f+.62f*m+.42f*wind),rounding=.79f*bump((u-.09f)/.09f,0)*(i%3==0),gain=.65f+force*(.43f+.65f*strike),look=tanhf(4*sinf(t*2.1f));
 float blink=0;
 for(float a:{1.3f,3.96f,4.71f,6.28f,9.1f,11.33f,13.55f,15.24f,16.9f,18.55f,20.83f,22.92f,24.83f,26.61f,27.73f,29.48f,31.39f,32.91f})blink+=bump((t-a)/.059f,0);
 float express=clamp(force*(.34f+.65f*sinf(t*5.39f)+.54f*wind-.42f*strike),-.92f,1.f);
 float intensity=express,popEye=sat(intensity)*(1-sat(blink)),squint=sat(-intensity);
 float yell=smooth((gain*m-.45f)/.94f);
 float drop=.39f*m*gain+.76f*yell;
 float snarl=lift*(.52f+.48f*m);
 auto front=[&](float x,float y){
 float r,f,b;contour(y,r,f,b);
 return (f+b)*.5f+(f-b)*.5f*powf(max(.00001f,1-sq(x/r)),.417f)+relief(x,y);
 };
 auto dy=[&](float y){return y+.079f*snarl*bump((y+.36f)/.19f,0)-drop*smooth((-y-.49f)/.38f);};
 int skin=0xffac7d;
 patch(112,86,skin,[&](float u,float v){
 float a=(u-.5f)*2*PI,y=-1.18f+2.19f*v;
 float r,f,b;contour(y,r,f,b);
 float x=r*sinf(a)*(1+.225f*yell*smooth((-y-.35f)/.36f));
 return V{x,dy(y),(f+b)*.5f+(f-b)*.5f*signpow(cosf(a),.834f)+(cosf(a)>0?relief(x,y):0)};
 });
 for(float h:{-1.f,1.f}){
 ball({h*.11f,-.411f+.079f*snarl,.875f},{.04f,.014f,.036f},0x5b2c24);
 // Film eyes, animated eyelids and inset iris
 float o=.006f+(1-sat(blink))*(.137f*(1-.93f*squint)+.149f*popEye)*(1+.23f*h*arch);
 auto eye=[&](float a,float v){
 float x=.315f+(.222f+.065f*popEye)*a;
 float y=-.045f+(.056f*rage-.026f*grin)*a+.03f*arch*h+o*v*powf(max(.00001f,1-a*a),.65f);
 float z=.762f-.32f*(x-.315f)+.056f*(1-a*a)-.024f*v*v*(1-a*a);
 return V{h*x,y,z+popEye*(.048f+.24f*(1-a*a)*(1-.58f*v*v))};
 };
 patch(30,12,0xfff0dc,[&](float u,float v){return eye(h*(2*u-1),2*v-1);},.32f);
 float gx=.088f*look-h*.028f*popEye;
 float gy=-.013f+.052f*sat(-rage)-.021f*popEye;
 for(int k=0;k<3;k++){
 float R=(k==0?.109f:k==1?.09f:.065f)*(1-.31f*popEye);
 patch(20,12,k==0?0x162534:k==1?0x537a89:0x111320,[&](float u,float v){
 float X=(u*2-1)*R,A=h*(gx+X)/(.222f+.065f*popEye);
 float Y=(2*v-1)*sqrtf(max(.0000001f,R*R-X*X))+gy;
 V p=eye(A,max(-.985f,min(.985f,Y/(o*powf(max(.0001f,1-A*A),.65f)))));
 return p+V{0,0,.0025f*(1+k)};
 },.24f);
 }
 if(o>.056f)ball(eye(h*(gx-.021f)/.213f,.27f)+V{0,0,.012f},{.019f,.019f,.012f},0xffffff,.12f,.5f,10);
 for(float j:{-1.f,1.f}){
 strand(j>0?0x532f27:0xc97561,j>0?.019f:.014f,[&](float v){return eye(2*v-1,j);},20,.53f);
 patch(22,5,skin,[&](float u,float v){
 V p=eye(h*j*(2*u-1),j);
 float y=p.y+v*j*.083f;
 return V{p.x,y,p.z*(1-v)+(front(p.x,y)-.023f)*v+.023f*sinf(v*PI)};
 });
 }
 strand(0x604233,.052f,[&](float u){
 float x=.076f+.514f*u,y=.164f+.157f*popEye-.049f*squint+.108f*arch*h+.05f*fabsf(arch)+(.054f+.047f*popEye)*sinf(PI*u)+.131f*rage*(2*u-1)-.036f*u*u;
 y=max(.034f,y);
 return V{h*x,y,front(x,y)+.044f+.082f*popEye};
 },20,.92f,.74f,.81f);
 }
 // Mouth, teeth, tongue, lip roll
 float w=(.275f+.137f*abs(grin)+.092f*lift+.146f*yell+.048f*m)*(1-.59f*rounding*(1-.85f*yell));
 auto lip=[&](float a,float v){
 float x=a*w, f=powf(max(.00001f,1-a*a),.64f);
 float corner=.151f*grin*a*a+.074f*arch*a-.048f*rounding;
 float curl=.048f*snarl*bump((fabsf(a)-.38f)/.25f,0);
 float upper=-.637f+corner+f*(.182f*snarl+.064f*m+.039f*yell+curl+.043f*arch*a);
 float lower=-.65f+corner-f*(.045f*m+drop+.053f*rounding);
 float y=lower+(upper-lower)*v;
 float z=.818f-(.59f-.19f*yell)*x*x+.025f*f+.116f*yell*f+.119f*rounding*f+.031f*snarl*v;
 return V{x,y,z};
 };
 patch(48,18,0x340e1c,[&](float u,float v){return lip(2*u-1,v);});
 float gap=lip(0,1).y-lip(0,0).y;
 if(gap>.055f){
 float tongue=smooth((gap-.13f)/.52f)*(.32f+.1f*sinf(t*13));
 patch(36,8,0xe56875,[&](float u,float v){return lip((u*2-1)*.81f,v*tongue*sqrtf(sinf(PI*.99999f*u)))+V{0,0,.009f};});
 for(int j=-4;j<4;j++)for(int row=0;row<2;row++){
 patch(8,5,row?0xfff3d8:0xfadabf,[&](float u,float v){
 float a=(j+.015f+.97f*u)*.219f;
 float size=min(row?.61f:.34f,(row?.105f+.099f*yell:.046f+.05f*yell)/gap);
 float amt=v*size*(.82f+.18f*sinf(PI*u));
 return lip(a,row?1-amt:amt)+V{0,0,.016f};
 });
 }
 }
 for(float j:{0.f,1.f}) strand(j==0?0xd17a68:0xa85046,j==0?.042f:.034f,[&](float v){
 float a=2*v-1;return lip(a,j)+V{0,0,.018f};
 },36,.69f,1,.71f);
 // Swept-back platinum hair 
 ball({0,.57f,-.112f},{.799f,.559f,.811f},0xfbb52a,.59f,0,34);
 for(int i=-19;i<=19;i++){
 float a=i*.05f,k=sqrtf(1-a*a),x=.772f*a;
 float phase=1.28f*i,high=.019f*sinf(phase)+.047f*cosf(a*4.2f);
 int pal[]={0xffcd30,0xffc22f,0xffe660,0xffdf44,0xffbd23};
 auto lock=[&](float v){
 float angle=v*3.72f-.20f+.066f*sinf(phase)+.061f*sinf(a*4);
 return V{x+.189f*sinf(angle*1.63f)*k*k,.605f-.183f*a*a+(.545f+high)*sinf(angle),-.058f+(.88f+.033f*sinf(phase)-.20f*(1-smooth(v*13)))*k*cosf(angle)};
 };
 strand(pal[(i+20)%5],.083f,lock,32,.97f,1.f,.5f);
 strand(0xffe8ba,.012f,[&](float v){return lock(v)+V{.01f,.067f*sinf(v*3.72f),.063f*cosf(v*3.72f)};},32,.95f,1.f,.99f);
 }
 for(float h:{-1.f,1.f}){
 for(int i=0;i<13;i++){
 float l=i/12.f;
 strand(i%2?0xe6c491:0xf5daab,.058f,[&](float u){return V{h*(.69f+.081f*sinf(u*PI)+.028f*cosf(u*6+i)),.64f-u*(.86f+.37f*sinf(i*4)+.26f*l),.404f-.83f*l+.168f*u*u-.127f*sinf(u*3.14f)};},14,.98f,.88f,.82f);
 }
 if(t>=22.85f&&t<27.49f)continue;
 // layered over-ear pads and suspension
 for(int j=0;j<4;j++){
 float x=.806f+.105f*j;
 ball({x*h,-.116f,-.093f},{j==0?.18f:.127f,.465f-.041f*j,.384f-.037f*j},j==0?0x202028:j==1?0x11141d:j==2?0x657287:0x212433,.4f,0,24);
 }
 ball({h*1.227f,-.116f,-.093f},{.019f,.216f,.171f},0x11131c,.27f);
 rod({h*1.243f,-.21f,-.083f},{h*1.243f,-.016f,-.083f},.021f,0x94eafa,.33f,.65f);
 }
 if(t>=22.85f&&t<27.49f){
  for(int j=-6;j<=6;j++)strand(j%2?0xffdd45:0xffbc21,.153f,[&](float v){
   float a=j/6.f;
   return V{.59f*a+.17f*sinf(10*t+a)*v,.96f-v*(.82f+.16f*cosf(j*3.f)+.12f*sinf(11*t)),.25f+.69f*sinf(v*1.7f)-.14f*a*a};
  },16,1,.82f);
  return;
 }
 for(int j=-1;j<=1;j++)strand(j==0?0x262434:0x131620,.086f,[&](float u){
 return V{1.023f*cosf(PI*u),1.245f*sinf(PI*u),-.089f+.079f*j};
 },44,0,1);
}
}
void face(float t,float mouth){portrait::draw(t,mouth);}

