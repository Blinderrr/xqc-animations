#define NOMINMAX
#include <windows.h>
#include <gl/gl.h>
#include <algorithm>
#include <array>
#include <vector>
#include <string>
#include <cmath>
#include <cstdio>
#include <fstream>
#include <random>
#include <io.h>
#include <fcntl.h>
using namespace std;
constexpr float PI=3.14159265f;
float daylight;
struct V{float x,y,z;};
V operator+(V a,V b){return {a.x+b.x,a.y+b.y,a.z+b.z};}
V operator-(V a){return {-a.x,-a.y,-a.z};}
V operator-(V a,V b){return a+(-b);}
V operator*(V a,float f){return {a.x*f,a.y*f,a.z*f};}
V operator*(float f,V a){return a*f;}
V operator/(V a,float f){return a*(1/f);}
float dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}
V cross(V a,V b){return {a.y*b.z-b.y*a.z,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}
float len(V a){return sqrtf(dot(a,a));}
V norm(V a){return a/max(1e-9f,len(a));}
float sat(float x){return clamp(x,0.f,1.f);}
struct Basis{
 V o={},x={1,0,0},y={0,1,0},z={0,0,1};
 V dir(V a){return x*a.x+y*a.y+z*a.z;}
 V pos(V a){return o+dir(a);}
} M,stackM[128];
int sp;
void push(){stackM[sp++]=M;}
void pop(){M=stackM[--sp];}
void move(V v){M.o=M.pos(v);}
void turn(V&a,V&b,float t){V c=a*cosf(t)+b*sinf(t);b=b*cosf(t)-a*sinf(t);a=c;}
void rx(float t){turn(M.y,M.z,t);}
void ry(float t){turn(M.z,M.x,t);}
void rz(float t){turn(M.x,M.y,t);}
void scale(V v){M.x=M.x*v.x;M.y=M.y*v.y;M.z=M.z*v.z;}
struct Vertex{V p,n;unsigned color;float rough,emit;};
vector<Vertex> verts;
void tri(V a,V b,V c,V na,V nb,V nc,int color,float rough=.55f,float emit=0){
 unsigned u=0xff000000u|((color&255)<<16)|(color&65280)|((color>>16)&255);
 verts.push_back({M.pos(a),M.dir(na),u,rough,emit});
 verts.push_back({M.pos(b),M.dir(nb),u,rough,emit});
 verts.push_back({M.pos(c),M.dir(nc),u,rough,emit});
}
void ball(V p,V r,int c,float q=.55f,float e=0,int n=20){
 static vector<V> grid[257]; n=clamp(n,4,256);
 auto& g=grid[n];int h=n/2;
 if(g.empty())for(int i=0;i<=h;i++)for(int j=0;j<=n;j++){
 float a=PI*(float(i)/h-.5f),b=2*PI*j/n;g.push_back({cosf(a)*cosf(b),sinf(a),cosf(a)*sinf(b)});}
 V P[2][257],N[2][257];
 for(int i=0;i<=h;i++){int k=i&1,l=1-k;for(int j=0;j<=n;j++){
 V a=g[i*(n+1)+j];P[k][j]=p+V{a.x*r.x,a.y*r.y,a.z*r.z};N[k][j]={a.x/max(.00001f,r.x),a.y/max(.00001f,r.y),a.z/max(.00001f,r.z)};
 if(i&&j){tri(P[l][j-1],P[k][j-1],P[k][j],N[l][j-1],N[k][j-1],N[k][j],c,q,e);
 tri(P[l][j-1],P[k][j],P[l][j],N[l][j-1],N[k][j],N[l][j],c,q,e);}
 }}
}
void box(V p,V d,int c,float q=.55f,float e=0){
 V A[]={{1,0,0},{0,1,0},{0,0,1}};float r[]={d.x/2,d.y/2,d.z/2};
 for(int i=0;i<3;i++)for(int s:{-1,1}){
 V n=A[i]*s,o=p+n*r[i],u=A[(i+1)%3]*r[(i+1)%3]*s,v=A[(i+2)%3]*r[(i+2)%3];
 tri(o-u-v,o+u-v,o+u+v,n,n,n,c,q,e);tri(o-u-v,o+u+v,o-u+v,n,n,n,c,q,e);}
}
void rod(V a,V b,float r,int c,float q=.55f,float e=0,int n=12){
 V w=norm(b-a),u=norm(cross(w,abs(w.y)<.9f?V{0,1,0}:V{1,0,0})),v=cross(w,u),z=u;
 for(int i=1;i<=n;i++){float t=2*PI*i/n;V h=u*cosf(t)+v*sinf(t),j=z*r,k=h*r;
 tri(a,a+k,a+j,-w,-w,-w,c,q,e);tri(b,b+j,b+k,w,w,w,c,q,e);
 tri(a+j,a+k,b+k,z,h,h,c,q,e);tri(a+j,b+k,b+j,z,h,z,c,q,e);z=h;}
}
