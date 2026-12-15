// Small stage instruments. Shared dark mouldings, interchangeable trim.
void gear(int id,int i){
    const int D=0x221933,B=0x453459,S=0x100e24,W=0xffefd2,T=0x22ebdf,Y=0xffc124,P=0xff396d;
    int pal[]={T,Y,P},a=pal[i%3],b=pal[(i+1)%3];
    auto panel=[](float x,float y,float z,float w,float h,float d,int c,float e=0.f){box({x,y,z},{w,h,d},c,.37f,e);};
    auto dial=[](float x,float y,float z,float r,int c,float e=0.f){rod({x,y,z},{x,y,z+.045f},r,c,.29f,e,16);};
    auto base=[&](float w,float h,float d){
        panel(0,.04f,0,w-.1f,.08f,d-.08f,D);
        panel(0,h*.51f,0,w,h*.98f,d,B);
        panel(0,h*.77f,0,w+.01f,.035f,d+.015f,a,.26f);
    };
    switch(id){
    case 0:case 11:{
        bool pad=id==11;
        float h=pad?.45f:.56f;
        base(1.6f,h-.10f,1.12f);
        panel(0,h-.11f,0,1.56f,.045f,1.09f,D);
        for(int k=0;k<12;k++){
            float x=(k%4-1.5f)*.37f,z=(k/4-1)*.35f;
            panel(x,h-.05f,z,.32f,.10f,.30f,pad&&k%3?W:pal[(k+i)%3],.24f);
            if(!pad)panel(x,h-.005f,z,.145f,.010f,.11f,S);
        }
        for(int k=0;k<5;k++)panel(-.62f+.11f*k,.15f,.562f,.066f,.043f,.014f,k<3?T:D,.6f);
        break;}
    case 1: case 4:{
        bool tv=id==4;
        float y=tv?.83f:.41f,f=tv?.125f:.455f;
        if(tv){
            panel(0,.055f,0,1,.11f,.66f,D);
            panel(0,.21f,0,.23f,.31f,.18f,B);
            panel(0,y,0,2.02f,1.10f,.25f,D);
        }else base(1.85f,.82f,.91f);
        panel(0,y,f,1.78f,tv?.92f:.71f,.027f,S);
        if(tv){
            panel(0,y,f+.016f,1.80f,.91f,.012f,0x3540aa,.47f);
            int bars[]={W,Y,T,0x49df80,P,0xbd51eb,0x1459fa}; for(int k=0;k<7;k++)panel((k-3)*.22f,y+.021f,f+.031f,.22f,.71f,.013f,bars[k],.37f);
            panel(0,y-.19f,f+.048f,1.56f,.18f,.019f,S);
            panel(.8f,.32f,f,.095f,.03f,.02f,a,.8f);
        }else{
            for(int k=0;k<13;k++){
                float v=.12f+.39f*fabsf(sinf(2.4f*k+i));
                float x=-.79f+k*.098f;
                panel(x,y-.28f+v*.5f,f+.02f,.071f,v,.018f,k>9?P:k>6?Y:T,.5f);
                panel(x,y-.24f+v,f+.02f,.071f,.025f,.018f,W,.4f);
            }
            for(float j:{-.15f,.15f}){dial(.65f,y+j,f,.14f,B);dial(.65f,y+j,f+.04f,.103f,W);}
        }break;}
    case 2:
        panel(0,.06f,0,1.96f,.12f,1,D);
        for(float j:{-.75f,.75f}){
            panel(j,.31f,0,.16f,.46f,.8f,B);
            panel(j,.31f,.405f,.07f,.4f,.018f,a,.33f);}
        panel(0,.55f,0,2.08f,.18f,1.22f,W);
        panel(0,.55f,.613f,1.43f,.073f,.025f,D);break;
    case 3:
        base(1.61f,.87f,1);
        panel(0,.44f,.503f,1.56f,.78f,.035f,D);
        for(int k=-3;k<=3;k++){
            float x=k*.208f;
            panel(x,.47f,.53f,.038f,.53f,.026f,S);
            panel(x,.47f+.17f*sinf(2*k+i*1.f),.57f,.164f,.115f,.12f,k?W:a);
            panel(x,.128f,.53f,.082f,.045f,.03f,k%2?a:b,.6f);
        }break;
    case 5:
        base(.85f,.31f,1.38f);
        panel(0,.37f,.183f,.8f,.22f,.91f,a);
        for(int k=-3;k<=3;k++)panel(0,.47f,.18f+k*.115f,.69f,.02f,.042f,D);
        for(float x:{-.21f,.21f})rod({x,.31f,-.46f},{x,.45f,-.46f},.115f,W);
        dial(0,.17f,.67f,.085f,S);break;
    case 6:
        rod({0,0,0},{0,.86f,0},.64f,a,.34f,0,24);
        for(float h:{0.f,.77f})rod({0,h,0},{0,h+.1f,0},.70f,D,.37f,0,24);
        rod({0,.86f,0},{0,.88f,0},.637f,W,.6f,0,24);
        for(int k=0;k<10;k++){
            float x=.65f*sinf(k*.62832f),z=.65f*cosf(k*.62832f);
            rod({x,.06f,z},{x,.82f,z},.048f,W,.29f,0,6);
        }break;

    case 7:
        ball({-.53f,.42f,0},{.5f,.42f,.145f},a,.33f,0,16);
        ball({-.24f,.67f,0},{.42f,.31f,.135f},a,.33f,0,16);
        push();move({-.53f,.42f,0});rz(-.77f);
        panel(0,.91f,0,.21f,1.44f,.16f,D);
        panel(0,1.715935f,0,.29f,.41f,.18f,W);
        for(int k=0;k<5;k++)panel(0,.76f+k*.14f,.094f,.19f,.093f,.058f,pal[k%3],.31f);
        for(int k=-1;k<=1;k++)panel(k*.05f,.23f,.16f,.013f,.88f,.02f,W);
        panel(0,-.12f,.17f,.34f,.073f,.048f,D);
        dial(.24f,.08f,.125f,.06f,W);pop();break;
    case 8:
        base(1.9f,.48f,1.19f);
        panel(0,.24f,.60f,1.88f,.23f,.026f,D);
        panel(-.25f,.25f,.616f,1.09f,.069f,.017f,S);
        dial(.67f,.24f,.613f,.092f,a,.68f);
        for(int k=0;k<12;k++)panel(.17f+.058f*k,.477f,0,.033f,.006f,.82f,D);
        break;
    case 9:
        base(2,1.02f,1.35f);
        panel(0,.53f,.675f,1.94f,.92f,.022f,S);
        for(float x:{-.48f,.48f}){
            dial(x,.53f,.651f,.422f,x<0?a:b,.5f);
            dial(x,.53f,.66f,.376f,D);
            push();move({x,.53f,.712f});
            for(int k=0;k<8;k++){rz(PI/4);panel(.21f,.056f,0,.26f,.109f,.023f,B);}
            dial(0,0,-.033f,.12f,W);pop();
        }break;
    case 10:{
        V p={.56f,.055386f,0};
        for(int k=1;k<=54;k++){
            float u=k*PI/9;
            V q={.56f*cosf(u),.055386f+.419228f*k/54,.56f*sinf(u)};
            rod(p,q,.064f,a,.35f,0,6);p=q;
        }
        rod({.56f,.064f,0},{.81f,.08f,.38f},.064f,D);
        panel(.81f,.081f,.45f,.19f,.16f,.31f,D);
        panel(.81f,.081f,.644f,.13f,.06f,.12f,W);break;}
    case 12:
        base(.89f,.95f,.88f);
        panel(0,.48f,.439f,.84f,.89f,.04f,D);
        for(float r:{.31f,.138f}){
            float y=r>.2f?.351f:.792f;
            dial(0,y,.456f,r,a);dial(0,y,.474f,r*.87f,S);dial(0,y,.492f,r*.47f,B);
        }break;
    case 13:
        base(1.6f,.35f,.95f);
        for(float s:{-1.f,1.f}){
            V p={s*.52f,.32f,0},q={s*.87f,1.425f,0};
            rod(p,q,.039f,W);rod(p,p+(q-p)*.52f,.074f,D);
            ball(q,{.075f,.075f,.075f},a,.39f,.36f,10);
        }
        for(int k=0;k<5;k++)dial(-.6f+.14f*k,.16f,.456f,.041f,k==4?P:T,.51f);
        break;
    case 14:
        rod({0,0,0},{0,.15f,0},.49f,D,.4f,0,24);
        rod({0,.1f,-.2f},{0,.93f,-.33f},.105f,B);
        push();move({0,.997074f,0});rx(-.49f);
        for(int k=0;k<5;k++){
            float r=.74f-.123f*k,z=-.048f*k;
            rod({0,0,z-.065f},{0,0,z},r,k?W:a,.41f,0,24);}
        for(int k=0;k<3;k++){
            rz(2*PI/3);
            rod({.705f,0,0},{0,0,.61f},.024f,D,.3f,0,8);
        }
        ball({0,0,.61f},{.109f,.109f,.109f},b,.3f,.51f,12);pop();break;
    }
}

