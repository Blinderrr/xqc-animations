
verts.clear();M={};sp=0;daylight=1;
float kick=0,after=max(0.f,t-physical::boom);
push();scale({1.06667f,1.06667f,1.06667f});body(t,lips[frame]);pop();
V skull=headPos*1.06667f;
if(after>0){
 // Soot with contrasting eyes/teeth. Follow the airborne actor during his last line.
 for(auto& v:verts){
  unsigned c=v.color&0xffffff;
  bool eyes=c==0xdcf0ff||c==0xffffff||c==0xd8f3ff||c==0xbfdafa||c==0x7568e5;
  if(!eyes){unsigned tint=unsigned(13*physical::noise(int(75*v.p.x+13*v.p.y+58*v.p.z)));
   v.color=0xff000000u|((c&0xfcfcfc)>>2)+0x1d131c+tint*0x010101u;v.emit=0;}
 }
 float roll=.41f*sinf(after*12)*expf(-1.7f*after);
 V lift={after*5,after*(14-8.4f*after),-after*3};
 physical::fly(0,skull,skull+lift,roll,0);skull=skull+lift;
 for(int i=0;i<12;i++){
  float h=fmodf(i*.53f+after*3,4.f);
  float w=.09f+.08f*h;
  ball(skull+V{.5f*sinf(3*i+h*2),.97f+h,-.41f},{w,w,w},i%2?0x443740:0x69616e,.8f,0,10);
 }
}
physical::scene(t,kick);
float cameraHeight=4.52f,cy=skull.y-.24f,cx=skull.x;
if(t>=1.6f){cameraHeight=7.25f;cy=2.7f;cx=-.49f;}
if(t>=2.88f){cameraHeight=10.9f;cx=0;cy=3.54f;}
if(t>=7.4f){cameraHeight=22.1f;cy=.26f;}
if(t>=9.38f){cameraHeight=26.2f;cy=.14f;}
if(t>=13.57f){cameraHeight=21.6f;cy=.54f;}
if(t>=15.46f){cameraHeight=21.6f;cy=1.51f;}
if(t>=17.03f){cameraHeight=13.8f;cy=2.67f;}
if(t>=19.77f){cameraHeight=21.3f;cy=4.13f;}
if(t>=20.82f){cameraHeight=28.4f;cy=5.87f;}
if(t>=21.84f){cameraHeight=34.f;cy=4.55f;}
if(t>=23.16f){cameraHeight=21.1f;cy=5.72f;}
if(t>=25.75f){cameraHeight=36.3f;cy=4.04f;}
if(t>=28.91f){cameraHeight=4.9f;cy=skull.y-.16f;cx=skull.x;}
if(t>=31.28f){cameraHeight=36;cy=5.3f;cx=0;}
if(after>0){
 float reveal=physical::smooth01((after-.21f)/.54f);
 cameraHeight=38-33.42f*reveal;cx=skull.x*reveal;cy=5.3f+(skull.y-.23f-5.3f)*reveal;
 kick+=12*sinf(after*67)*expf(-5*after);
}
V target={cx+.073f*kick,cy+.11f*kick,0};
if(after>0)target.z=skull.z*physical::smooth01((after-.21f)/.54f);
V eye=target+V{2.9f*sinf(.86f*t),cameraHeight*.22f,68};
float focal=136.f/cameraHeight*(1+.012f*kick);
