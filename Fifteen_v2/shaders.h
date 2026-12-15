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
 color=mix(color,vec3(.18,.21,.32),.19*smoothstep(10.,24.,dist));
 gl_FragColor=vec4(color,dist);
})");
unsigned post=program(R"(#version 330 compatibility
void main(){gl_Position=gl_Vertex;}
)",R"(#version 330 compatibility
uniform sampler2D film;uniform vec3 lens,cfg;
void main(){
 vec2 uv=gl_FragCoord.xy/lens.xy;
 vec4 center=texture(film,uv);
 float z=center.a;
 float blur=clamp(abs(1.-lens.z/z)*.009-.001,0.,.009);
 float occ=0.;vec3 c=center.rgb,bloom=vec3(0);
 vec2 dir=vec2(1,0);float weight=1.;
 for(int i=0;i<24;i++){
 dir=mat2(-.7374,.6755,-.6755,-.7374)*dir;
 vec2 s=dir*vec2(.5625,1)*sqrt((float(i)+.5)/24.);
 vec4 q=texture(film,uv+s*(blur+.00056));
 float w=smoothstep(-.8,-.05,q.a-z);c+=q.rgb*w;weight+=w;
 float dz=z-texture(film,uv+s*.14/z).a;
 occ+=smoothstep(.012,.11,dz)*(1.-smoothstep(.16,.85,dz));
 bloom+=max(texture(film,uv+s*.032).rgb-.92,vec3(0));
 }
 c=c/weight*(1.-.033*occ)+bloom*.004;
 vec2 a=uv-.5;c*=1.09-.72*dot(a,a);
 c=c*(1.+.24*c)/(1.+.83*c);
 c=pow(max(c,vec3(0)),vec3(.485));
 float grain=fract(52.982*fract(dot(gl_FragCoord.xy+cfg.z,vec2(.06711,.005837))));
 gl_FragColor=vec4(c+(grain-.5)*.019,1);
})");
