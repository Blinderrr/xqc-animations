const char* vs=R"(#version 330 compatibility
uniform vec3 eye,target,cfg;
out vec3 P,N,al;out vec2 mat;
void main(){
 P=gl_Vertex.xyz;N=gl_Normal;al=gl_Color.rgb;mat=gl_MultiTexCoord0.xy;
 vec3 f=normalize(target-eye),r=normalize(cross(f,vec3(0,1,0))),u=cross(r,f),d=P-eye;
 float z=dot(f,d);
 gl_Position=vec4(dot(r,d)*cfg.x*.5625,dot(u,d)*cfg.x,z*1.002-.2002,z);
})";
unsigned shadow=program(R"(#version 330 compatibility
void main(){
 vec3 d=gl_Vertex.xyz-vec3(0,3,0);
 gl_Position=vec4(dot(d,vec3(.7071,0,.7071))/9.,dot(d,vec3(.40825,.8165,-.40825))/9.,dot(d,vec3(1,-1,-1))*.0288675,1.);
})",R"(#version 330 compatibility
void main(){gl_FragColor=vec4(1);}
)");
unsigned lit=program(vs,R"(#version 330 compatibility
in vec3 P,N,al;in vec2 mat;
uniform vec3 eye,cfg;uniform sampler2D sm;
float sat(float x){return clamp(x,0.,1.);}
void main(){
 vec3 n=normalize(N),v=normalize(eye-P),l=normalize(vec3(-1,1,1));
 vec3 d=P+n*.016-vec3(0,3,0);
 vec2 uv=vec2(dot(d,vec3(.7071,0,.7071)),dot(d,vec3(.40825,.8165,-.40825)))/18.+.5;
 float z=dot(d,vec3(1,-1,-1))*.01443375+.49965;
 float vis=0.;
 for(int j=-2;j<=2;j++)for(int i=-2;i<=2;i++)vis+=smoothstep(-.0006,.0006,texture(sm,uv+vec2(i,j)*.00076).r-z)*.04;
 float k=cfg.y,rough=clamp(mat.x,.08,1.);
 vec3 key=mix(vec3(.45,.75,1.28),vec3(1.42,1.12,.89),k);
 vec3 base=al*al;
 vec3 amb=mix(vec3(.17,.19,.31),vec3(.44,.48,.57),k)*(.82+.31*n.y);
 float rim=pow(1.-sat(dot(n,v)),3.);
 float back=sat(dot(n,normalize(vec3(.95,.6,-.65))));
 vec3 fill=vec3(1.,.41,.19)*(back*back*.87+rim*back*1.2);
 vec3 screen=vec3(.23,.51,.84)*sat(dot(n,normalize(vec3(-.46,-.15,1))))*(1.-k*.73);
 float spec=pow(sat(dot(n,normalize(v+l))),5.+4./(rough*rough));
 vec3 color=base*(amb+key*sat((dot(n,l)+.15)/1.15)*(.12+.88*vis)+fill+screen+mat.y);
 color+=key*spec*vis*(.024+.2*pow(1.-rough,3.))+rim*(.026+back*.16)*vec3(1,.72,.54);
 float dist=1./gl_FragCoord.w;
 // Two-tone screen print lighting with warm highlights and purple shadows
 float keylight=dot(n,l)*(.28+.72*vis);
 vec3 ink=mix(vec3(.58,.43,.71),vec3(.97,.90,1.),smoothstep(.04,.085,keylight));
 ink+=vec3(.15,.13,.045)*smoothstep(.61,.66,keylight);
 vec3 paint=al*ink+vec3(.12,.03,.16)*back*back+al*min(mat.y,.72);
 paint+=vec3(1.,.77,.41)*step(.66,spec)*.24+vec3(.03,.21,.25)*step(.58,rim);
 gl_FragColor=vec4(paint,dist);
})");
unsigned post=program(R"(#version 330 compatibility
void main(){gl_Position=gl_Vertex;}
)",R"(#version 330 compatibility
uniform sampler2D film;uniform vec3 lens,cfg;
void main(){
 vec2 uv=gl_FragCoord.xy/lens.xy, p=(uv-.5)*vec2(1.778,1);
 vec4 q=texture(film,uv);float z=q.a,t=cfg.z;
 float r=length(p),theta=atan(p.y,p.x);
 vec2 dotUV=mat2(.866,.5,-.5,.866)*p*122.;
 float dotmask=length(fract(dotUV)-.5);
 vec3 c=q.rgb;
 if(abs(z-40.)<.012){
  float hue=smoothstep(6.,8.,t)-smoothstep(13.,14.,t)+smoothstep(19.,20.,t)-smoothstep(27.,28.,t);
  vec3 lo=mix(vec3(.87,.085,.23),vec3(.15,.08,.39),hue);
  vec3 hi=mix(vec3(1.,.59,.095),vec3(.065,.86,.91),hue);
  float a=theta*19.+.36*sin(t*1.6);
  float rays=step(.28,sin(a+.61*sin(a*2.)));
  c=mix(hi,lo,clamp(r*1.2-.12+.16*rays,0.,1.));
  c*=1.-.19*(1.-smoothstep(.24,.31,dotmask));
  float speed=fract(sin(floor(theta*77.))*1963.97);
  c+=.36*step(.88,speed)*step(.45+.24*fract(speed*23.-floor(t*12.)*.12),r);
 }else{
  vec2 d=vec2(.00155*0.5625,.00155);
  float edge=0.;
  for(int j=0;j<8;j++){
   float a=float(j)*.785398;
   vec4 n=texture(film,uv+d*vec2(cos(a),sin(a)));
   edge=max(edge,max(smoothstep(.065,.34,abs(z-n.a)),.69*smoothstep(.38,.83,length(q.rgb-n.rgb))));
  }
  c*=1.-.105*(1.-smoothstep(.17,.28,dotmask));
  c=mix(c,vec3(.068,.028,.113),edge);
 }
 c*=1.04-.16*r*r;

 float dt=t-32.02;
 if(dt>=0.){
  float flash=1.-smoothstep(.035,.17,dt);
  c=mix(c,vec3(1.,.97,.77),flash);
 }
 gl_FragColor=vec4(c,1);
})");
