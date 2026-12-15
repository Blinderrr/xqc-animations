namespace studio {
inline float rand01(unsigned key) {
    key ^= key>>16; key *= 0x7feb352dU; key ^= key>>15; key *= 0x846ca68bU;
    return float((key ^ (key>>16))&65535) / 65535.f;
}
inline unsigned blendRGB(unsigned a,unsigned b,float k) {
    unsigned out=0;
    for(int i=0;i<24;i+=8)out|=unsigned(((a>>i)&255)*(1-k)+((b>>i)&255)*k+.5f)<<i;
    return out;
}
void window(float t) {
    // Distant haze, then staggered strata of windows, antennas and rooflines.
    float d=daylight;
    int top=blendRGB(0x101536,0x388ed1,d),bottom=blendRGB(0xb0525a,0xffe9c4,d);
    for(int i=0;i<100;i++)box({-5,-5+i*.35f,-29},{43,.36f,.05f},blendRGB(bottom,top,sat((i-20)*.014f)),.9f,.85f);
    for(int j=0;j<3;j++)for(int i=0;i<24;i++){
        unsigned seed=500*(j+1)+i*67;
        float w=.95f+rand01(seed)*1.3f,x=-27.f+i*1.53f,z=-22+j*5.f+rand01(seed+1),h=1+rand01(seed+2)*5.f-j*.82f;
        int col=blendRGB(blendRGB(0x6a587f,0x131a30,j*.5f),blendRGB(0xbbc5d1,0x37526e,j*.5f),d);
        box({x,h-6,z},{w,12,1},col,.8f,.38f);
        box({x,h,z},{w*.65f,.4f,.5f},col,.7f,.4f);
        if(seed%3==0){
            rod({x,h,z},{x,h+1.2f,z},.024f,col);
            ball({x,h+1.2f,z},{.045f,.045f,.045f},0xff3622,.4f,2+1.8f*sinf(t*4+i),8);
        }
        for(int r=0;r<15;r++)for(int k=0;k<5;k++) {
            float p=rand01(10000*seed+r*5+k);
            if(p<.62f)continue;
            box({x+w*(k-2)*.18f,h-.24f-r*.34f,z+.505f},{w*.105f,.16f,.012f},
              blendRGB(p>.74f?0xffbf63:0x6cb6ec,0xaac8dc,d),.6f,(p-.58f)*3.7f*(1-.67f*d));
        }
    }
    int trim=0x312d35;
    for(float x:{-7.f,-4.f,-1.f})box({x,4,-5.95f},{.14f,5.5f,.21f},trim);
    for(float y:{1.3f,5.6f,6.7f})box({-4,y,-5.95f},{6,.11f,.21f},trim);
    box({-4,1.25f,-5.81f},{6.4f,.14f,.61f},0x8a5744);
    for(int i=0;i<5;i++)box({-4,6.66f-.144f*i,-5.78f},{6,.054f,.17f},trim);
}
void bedroom(){
    int plaster=0xab8470,wood=0x794437,ink=0x1a1724,cream=0xffdaa1;
    box({0,-1.58f,0},{16,.15f,22},wood);
    box({0,7.6f,0},{16,.2f,22},plaster);
    for(float s:{-1.f,1.f})box({8*s,3,0},{.18f,9,22},plaster);
    box({3.5f,3,-6.13f},{9,9,.25f},plaster);
    box({-7.5f,3,-6.13f},{1,9,.25f},plaster);
    box({-4,-.1f,-6.13f},{6,2.8f,.25f},plaster);
    box({-4,7.1f,-6.13f},{6,.8f,.25f},plaster);
    // Framed concert prints with concentric grooves and a contrasting center label.
    for(int i=0;i<3;i++){
        float x=.6f+2.48f*i;
        push();move({x,4.72f,-5.94f});rz((i-1)*.018f);
        box({0,0,0},{2.31f,3.18f,.1f},ink);
        box({0,0,.055f},{2.19f,3.06f,.02f},cream);
        int bg=i==0?0x386073:i==1?0x963d32:0x32314a;
        box({0,0,.07f},{2.07f,2.93f,.02f},bg);
        for(int k=0;k<9;k++)rod({0,.19f,.08f},{0,.19f,.092f+.004f*k},.89f-k*.079f,k==8?0xffae63:k%2?0x282539:ink,.32f,0,60);
        rod({0,.19f,.126f},{0,.19f,.14f},.036f,ink);
        for(int k=-11;k<=11;k++)box({k*.073f,-1,.093f},{.047f,.043f+.31f*rand01(37*i+k),.01f},cream);
        pop();
    }
    box({5.23f,.46f,-5.72f},{5.33f,4,.38f},wood);
    box({5.23f,-.74f,-2.39f},{5.33f,1.5f,6.55f},ink);
    box({5.23f,.33f,-2.39f},{5.29f,.68f,6.55f},0x354166);
    for(int i=0;i<2;i++){
        push();move({4.f+i*2.42f,1.13f,-4.69f});rx(.54f);rz(i*.18f-.1f);
        ball({0,0,0},{1.24f,.58f,.88f},0xffe7cf);pop();
    }
    for(int i=0;i<16;i++)ball({2.85f+i*.32f,.68f+.06f*sinf(i*1.8f),-1.4f},{.42f,.28f,2.55f},0x344063);
    box({1.46f,-.3f,-4.66f},{1.8f,2.4f,1.66f},wood);
    rod({1.46f,.92f,-4.66f},{1.46f,1.67f,-4.66f},.058f,ink);
    rod({1.46f,.91f,-4.66f},{1.46f,.98f,-4.66f},.39f,ink);
    rod({1.46f,1.53f,-4.66f},{1.46f,2.3f,-4.66f},.6f,0xffab5b,.84f,1.55f,40);
    for(float y:{1.54f,2.29f})rod({1.46f,y,-4.66f},{1.46f,y+.028f,-4.66f},.61f,wood,.4f,0,40);
}
void desk(float t){
    int iron=0x1c1a25,brass=0xcb8250,slate=0x393445;
    box({0,.87f,3},{11,.26f,4},0xb36a44);
    box({0,1.015f,2.27f},{6.6f,.029f,2.36f},0x232134);
    box({-.87f,1.1f,2.21f},{3.5f,.14f,1.26f},iron);
    for(int i=0;i<5;i++)for(int j=0;j<14;j++){
        if(i==0&&j>3&&j<9)continue;
        bool space=i==0&&j==3;
        V p={-2.39f+.232f*j+.029f*i+(space?.58f:0),1.185f,1.75f+.226f*i};
        box(p,{space?1.37f:.214f,.055f,.21f},blendRGB(0xff6446,0x41bfed,.5f+.5f*sinf(j*.34f+t*1.5f)),.5f,1.35f);
        box(p+V{0,.051f,0},{space?1.35f:.198f,.076f,.19f},j==0||j==13?0xa84139:slate);
    }
    ball({2.35f,1.1f,2.08f},{.36f,.18f,.54f},iron);
    // Secondary display, beveled back casing and status strip.
    push();move({-4.14f,2.62f,3.44f});ry(-.67f);rx(.1f);
    box({0,0,0},{3.89f,2.24f,.14f},iron);
    box({0,0,-.073f},{3.77f,2.12f,.01f},0x77bfff,.46f,1);
    box({0,0,.1f},{2.98f,1.43f,.12f},slate);
    for(int i=-12;i<=12;i++)box({i*.095f,.46f,.165f},{.051f,.35f,.015f},iron);
    box({0,-.52f,.167f},{2.69f,.025f,.014f},0x46ceff,.4f,2);
    box({0,-.85f,.23f},{.36f,1.7f,.29f},iron);
    pop();
    // Balanced double linkage and cable.
    V a={4.47f,1,1.35f},b={3.64f,3.1f,1.52f},c={2.54f,2.22f,1.77f};
    rod(a,a+V{0,.16f,0},.23f,iron);
    for(float y:{-.08f,.08f}){
        V o={0,y,0};
        rod(a+V{y,0,0},b+o,.055f,iron);
        rod(b+o,c+o,.055f,iron);
    }
    for(V p:{a,b,c}){
        rod(p-V{0,0,.13f},p+V{0,0,.13f},.15f,iron,.38f,0,24);
        rod(p+V{0,0,.13f},p+V{0,0,.15f},.073f,brass,.23f);
    }
    push();move(c);ry(.55f);rz(.14f);
    rod({-.21f,0,0},{.4f,0,0},.215f,iron,.45f,0,32);
    rod({-.27f,0,0},{-.21f,0,0},.22f,brass,.27f,0,32);
    rod({-.63f,0,0},{-.27f,0,0},.249f,slate,.83f,0,32);
    ball({-.63f,0,0},{.123f,.249f,.249f},slate,.81f);
    for(int i=0;i<12;i++){
        float x=-.63f+i*.03f;
        rod({x,0,0},{x+.011f,0,0},.251f,iron,.53f,0,32);
    }
    ball({.23f,0,.21f},{.027f,.027f,.027f},0xff3513,.45f,2,8);
    pop();
}
}
void room(float t){studio::window(t);studio::bedroom();studio::desk(t);}

