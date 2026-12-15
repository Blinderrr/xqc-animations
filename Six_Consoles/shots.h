verts.clear();M={};sp=0;daylight=1;
body(t,lips[frame]);stage(t);float kick=pile(t);
float height=8.97f,cy=3.18f,cx=0,angle=.51f*sinf(t*1.29f);
if(t<1.65f){height=4.1f;cy=headPos.y-.26f;cx=headPos.x;}
else if(t<7.42f){height=t<4.9f?6.51f:7.16f;cy=2.19f;}
else if(t>9.16f&&t<10.26f){height=6.3f;cy=2.36f;}
else if(t>17.04f&&t<18.71f){height=8.61f;cy=3.11f;}
else if(t>=21.2f&&t<25.8f){height=9.7f;cy=3.7f;}
else if(t>=25.8f&&t<28.96f){height=10.95f;cy=4.38f;}
else if(t>=28.96f&&t<31.33f){height=4.35f;cy=headPos.y-.12f;cx=headPos.x;}
else if(t>=31.33f){height=7.3f;cy=2.58f;}
V target={cx+.047f*kick,cy+.117f*kick,0},eye={cx+angle,cy+1.27f,16};
float focal=32.f/height*(1+.018f*kick);

