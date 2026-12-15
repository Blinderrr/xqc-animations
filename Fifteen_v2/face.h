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
 static const Cue score[]={
 {0,.15f,0,0,0,0,0,1,0},{1.45f,-.4f,0,.3f,0,0,0,1,-1},
 {1.94f,-.64f,.3f,.94f,-.6f,.2f,.28f,.6f,1},
 {2.16f,.96f,-.7f,-.26f,-.5f,.4f,0,1.3f,0},
 {2.39f,-.8f,.9f,.5f,.38f,1,0,.45f,0},
 {2.61f,.28f,.5f,.83f,.72f,.85f,0,1.2f,-1},
 {2.84f,-.63f,.5f,.4f,.3f,.24f,.83f,.3f,-1},
 {3.14f,.91f,-.7f,-.6f,-.4f,.9f,.05f,1.3f,0},
 {3.39f,-.73f,.6f,.32f,.85f,1,0,.4f,.5f},
 {3.66f,-.62f,.94f,.12f,-.72f,1,0,.24f,.5f},
 {3.86f,.55f,.2f,0,-.36f,.74f,.88f,.86f,0},
 {4.08f,-.8f,1,.4f,.68f,1,0,.24f,0},
 {4.24f,1,-.5f,0,.42f,1,0,1.5f,0},
 {4.53f,-.93f,1,.18f,-.45f,.8f,.32f,1.4f,-.4f},
 {4.82f,.95f,.18f,-.5f,.33f,1,0,1.56f,0},
 {5.09f,.32f,-.68f,.88f,0,.18f,.97f,1,0},
 {5.27f,-.65f,-.1f,0,0,0,0,.04f,0},
 {5.93f,-.65f,-.1f,0,0,0,0,.04f,0},
 {6.05f,-.66f,-.1f,.87f,-.32f,0,0,.1f,-1},
 {6.59f,-.67f,.1f,.86f,-.31f,0,0,.1f,-1},
 {6.82f,-.95f,1,0,-.55f,1,0,.1f,0},
 {7.02f,1,-.52f,0,0,.97f,.1f,1.55f,0},
 {7.24f,-.93f,1,0,.52f,1,0,1.62f,0},
 {7.46f,-.54f,0,0,-.32f,0,.7f,.35f,.46f},
 {7.72f,-.46f,0,0,-.32f,0,0,.15f,.46f},
 {8.08f,.94f,-.87f,.54f,-.82f,.9f,0,1.33f,-1},
 {8.95f,.27f,.58f,-.33f,.37f,.4f,.44f,.8f,.8f},
 {9.32f,-.92f,.72f,.14f,-.9f,.8f,0,.78f,0},
 {10.05f,.86f,-.58f,1,-.28f,.6f,.17f,1.32f,1},
 {10.78f,-.76f,.91f,0,-.6f,.95f,0,.52f,0},
 {11.69f,-.38f,.73f,-.3f,-.72f,.5f,.69f,1,-1},
 {12.17f,.69f,.78f,0,-.56f,1,0,1.36f,-1},
 {12.7f,-.69f,.27f,0,.9f,.97f,0,.2f,0},
 {13.34f,-.87f,-.3f,-.23f,1,.7f,0,1.27f,0},
 {14.13f,.86f,-.6f,.37f,1,.78f,0,1.33f,.6f},
 {14.9f,.33f,-.3f,.88f,.6f,.4f,.89f,.92f,1},
 {15.53f,-.42f,0,0,.83f,.69f,0,1,0},
 {20.82f,.63f,-.4f,.84f,1,.77f,.3f,1.1f,.6f},
 {21.47f,-.4f,-.58f,-.7f,1,.5f,0,.87f,0},
 {22.32f,.95f,.52f,.54f,-.42f,.76f,0,1.27f,-.8f},
 {30.91f,-.75f,.88f,0,-.8f,.91f,0,.32f,0},
 {31.45f,.94f,.5f,.29f,-.59f,.91f,.2f,1.36f,0},
 {32.18f,-.9f,.95f,0,-.68f,.93f,0,1.64f,0},
 {32.54f,-.6f,.96f,.37f,-.62f,1,0,.1f,0},
 {32.9f,1,.94f,0,-.56f,1,0,1.52f,0},
 {33.33f,-.68f,.87f,-.28f,-.7f,.59f,.62f,.65f,0},
 {34.2f,.49f,.8f,.53f,-.5f,.75f,0,1.12f,1},
 {35.2f,-.46f,.73f,-.35f,-.38f,.57f,.4f,.85f,1},
 {36.43f,.48f,.85f,.56f,-.65f,.89f,0,1.09f,-1},
 {37.18f,-.58f,.54f,.92f,-.67f,0,0,.45f,1},
 {37.67f,.88f,-.66f,.35f,0,.85f,0,1.2f,0},
 {38.36f,-.63f,.81f,-.38f,.36f,.94f,0,.6f,1},
 {39.17f,.73f,-.4f,.84f,-.5f,.65f,.87f,1.1f,-1},
 {39.84f,-.56f,.57f,0,-.52f,.3f,0,.8f,0},
 {40.72f,.65f,.8f,-.82f,.25f,.83f,0,1.08f,.55f},
 {41.9f,-.48f,.5f,.4f,-.5f,.24f,.47f,.55f,1},
 {42.86f,-.73f,0,.91f,-.52f,0,0,.2f,-1},
 {43.33f,-.7f,.83f,.33f,.7f,.96f,0,.45f,0},
 {43.7f,.95f,-.56f,0,-.6f,.9f,0,1.26f,0},
 {44.14f,.6f,.5f,-.67f,.2f,.83f,.58f,1.21f,0},
 {44.48f,-.5f,.46f,.93f,-.5f,.17f,0,.36f,-1},
 {45,-.5f,.46f,.93f,-.5f,.17f,0,.36f,-1}};
 int i=0;while(i+2<int(size(score))&&score[i+1].t<t)i++;
 auto A=score[i],B=score[i+1];
 float phase=smooth((t-A.t)/(B.t-A.t));
 auto mix=[&](float a,float b){return a+(b-a)*phase;};
 float m=sat(mouth),grin=mix(A.g,B.g),rage=mix(A.b,B.b),arch=mix(A.l,B.l);
 float lift=mix(A.u,B.u),rounding=mix(A.p,B.p),gain=mix(A.j,B.j),look=mix(A.x,B.x);
 float blink=0;
 for(float a:{1.1f,3.55f,5.18f,6.67f,9.46f,10.86f,11.94f,12.9f,14.8f,21.46f,32.2f,34.85f,38.9f,42.4f})blink+=bump((t-a)/.065f,0);
 float intensity=mix(A.e,B.e),popEye=sat(intensity)*(1-sat(blink)),squint=sat(-intensity);
 float yell=smooth((gain*m-.45f)/.94f);
 float drop=.39f*m*gain+.76f*yell;
 float snarl=lift*(.52f+.48f*m);
 auto front=[&](float x,float y){
 float r,f,b;contour(y,r,f,b);
 return (f+b)*.5f+(f-b)*.5f*powf(max(.00001f,1-sq(x/r)),.417f)+relief(x,y);
 };
 auto dy=[&](float y){return y+.079f*snarl*bump((y+.36f)/.19f,0)-drop*smooth((-y-.49f)/.38f);};
 int skin=0xefaa89;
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
 ball({0,.57f,-.112f},{.799f,.559f,.811f},0xc5a477,.59f,0,34);
 for(int i=-19;i<=19;i++){
 float a=i*.05f,k=sqrtf(1-a*a),x=.772f*a;
 float phase=1.28f*i,high=.019f*sinf(phase)+.047f*cosf(a*4.2f);
 int pal[]={0xf8dda1,0xe8ca90,0xffe9b6,0xe8c98f,0xdaba84};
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
 // layered over-ear pads and suspension
 for(int j=0;j<4;j++){
 float x=.806f+.105f*j;
 ball({x*h,-.116f,-.093f},{j==0?.18f:.127f,.465f-.041f*j,.384f-.037f*j},j==0?0x202028:j==1?0x11141d:j==2?0x657287:0x212433,.4f,0,24);
 }
 ball({h*1.227f,-.116f,-.093f},{.019f,.216f,.171f},0x11131c,.27f);
 rod({h*1.243f,-.21f,-.083f},{h*1.243f,-.016f,-.083f},.021f,0x94eafa,.33f,.65f);
 }
 for(int j=-1;j<=1;j++)strand(j==0?0x262434:0x131620,.086f,[&](float u){
 return V{1.023f*cosf(PI*u),1.245f*sinf(PI*u),-.089f+.079f*j};
 },44,0,1);
}
}
void face(float t,float mouth){portrait::draw(t,mouth);}

