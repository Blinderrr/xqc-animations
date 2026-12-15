verts.clear();M={};sp=0;
V eye,target;float focal=3.1f;
bool cut=(t>=15.53f&&t<20.85f)||(t>=22.38f&&t<30.93f);
daylight=cut?.96f:.63f+.18f*cosf(.43f*t);
if(cut){
 if(t>=28.03f&&t<28.96f)daylight=0; age(t);eye={.45f*sinf(t*1.8f),3,10};target={0,2.55f,0};focal=t>24.9f&&t<25.87f?2.95f:3.25f;
 if(t<21){eye={.13f,2.99f,5.9f};target={0,2.77f,0};focal=3.39f+.34f*sat(t-16.48f)-.52f*sat((t-18.48f)*4);}
}else{
 room(t);body(t,lips[frame]);
 target=headPos*.66f+V{0,1.03f,0};
 eye={2.8f-.55f*t,4.1f,9.7f-.72f*t};
 if(t>=4){eye={2.1f,3.55f,6.65f};target=headPos+V{0,-.21f,0};focal=3.1f+.17f*sinf(5*t);}
 if(t>=7.7f){eye={-1.7f+.72f*(t-8),3.65f,9.5f};target={0,3.1f,0};}
 if(t>=12.12f){eye={1.9f,2.87f,10.6f};target={0,3.45f,0};}
 if(t>=20){eye={3.7f,4,6.2f};target=headPos;}
 if(t>=30.9f){eye={.35f,3.6f,9.7f};target={0,3.24f,0};}
 if(t>=33.15f){eye={2.2f,3.32f,6.63f};target=headPos*.82f+V{0,.47f,0};}
 if(t>=37){eye={-1.2f+.43f*(t-37),4.25f,8.5f-.35f*(t-37)};target=headPos*.73f+V{0,.81f,0};}
}
 if(!cut){
   float punch=expf(-powf((t-4.82f)/.36f,2))+expf(-powf((t-7.12f)/.22f,2));
   focal+=.41f*punch;
   target.y-=.54f*punch;
   if(t>31.05f&&t<32.66f){target.y+=.5f*(headPos.y-3.25f);focal+=.65f;}
   if(t>43.18f){target=headPos+V{0,-.09f,0};eye=headPos+V{.6f,.18f,5};target.y-=.3f;focal=3.12f+.24f*sat((t-43.2f)*4);}
 }else if(t>26.7f&&t<28.04f){eye.y=4.3f;target.y=1.86f;focal=2.94f;}


 if(t>=3.74f&&t<7.69f){
   bool pause=t>=5.23f&&t<6.82f;
   eye=headPos+V{pause?.14f:.33f,pause?.11f:-.08f,4.27f};
   target=headPos+V{0,pause?-.15f:-.58f,0};
   focal=pause?3.93f:2.32f+.23f*expf(-powf((t-4.77f)/.28f,2));
 }
