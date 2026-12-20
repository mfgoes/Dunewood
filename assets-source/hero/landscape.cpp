// Render a cyclic landscape of cut stone, patinated metal and amber inlays.
// Outputs raw RGB24 on stdout. Arguments: width, frame count, first frame, end, samples.
#include <cmath>
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <vector>
#include <thread>
using namespace std;
struct V{
 float x,y,z;
 V operator+(V a)const{return{x+a.x,y+a.y,z+a.z};}
 V operator-(V a)const{return{x-a.x,y-a.y,z-a.z};}
 V operator*(float a)const{return{x*a,y*a,z*a};}
};
float dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}
V norm(V a){return a*(1/sqrtf(dot(a,a)));}
float sat(float v){return clamp(v,0.f,1.f);}
float sq(float a){return a*a;}
float bell(float x){return expf(-x*x);}
float rand2(int x,int y){unsigned a=x*17253313u+y*53974271u;a=(a^(a>>15))*2246822519u;return (a^(a>>13))*2.3283064e-10f;}
struct Block{float h,g,ao,shadow;V col;};
constexpr int N=128;
Block grid[N][N];
V sun;
void setup(float t){
 sun=norm({-.8f+.25f*sinf(t),.45f,.48f+.18f*cosf(t)});
 for(int i=0;i<N;i++)for(int j=0;j<N;j++){
 float x=i-64,y=j-64,u=.84*x+.54*y,v=.84*y-.54*x;
 float ridge=v-3.7f*sinf(u*.15f+t)-.24f*u;
 float r=rand2(i,j),q=rand2(j,i);
 float a=bell((ridge-2)/6)*bell((u-5)/16);
 float b=bell((ridge+11)/5)*bell((u+6)/19);
 float c=bell((ridge-17)/8);
 float h=1+9*a+5*b+6*c+.27f*r+.55f*sinf(.4*u+.18*v+t);
 float seam=abs(ridge+1+.7f*sinf(.31f*u+t));
 float g=sat((1.15f-seam)*2.1f)*(.58f+.42f*q);
 h+=g*.65f;
 V stone={.89,.81,.67},pine={.105,.195,.16},jade={.28,.39,.30};
 float f=sat((ridge-1.6f)*.65f+.45f*r);
 V col=(pine*(1-f)+stone*f);
 col=col+(jade-col)*sat(-7-ridge);
 col=col+(pine-col)*sat(ridge-11);
 grid[i][j]={h,g,0,0,col*(.86f+.14f*q)};
 }
 for(int i=10;i<N-10;i++)for(int j=10;j<N-10;j++){
 auto &p=grid[i][j]; float occ=0,sh=0;
 for(int k=-1;k<=1;k++)for(int l=-1;l<=1;l++)occ+=sat(grid[i+k][j+l].h-p.h);
 for(int k=1;k<=9;k++)sh=max(sh,sat(.5f+(grid[i-k][j+int(roundf(-k*sun.y/sun.x))].h-p.h+k*sun.z/sun.x)*1.3f/k));
 p.ao=1-occ*.092f;p.shadow=1-sh*.76f;
 }
}
V trace(V o,V d,float &depth){
 float t=max(0.f,(13-o.z)/d.z); V p=o+d*t;
 int i=floorf(p.x),j=floorf(p.y);
 int step=d.x>0?1:-1;float dx=1/abs(d.x),dy=1/d.y,tx=t+(step>0?1+i-p.x:p.x-i)*dx,ty=t+(1+j-p.y)*dy;
 const V fog={.9,.83,.68},warm={1,.81,.59};
 while(i>1&&i<N-1&&j>1&&j<N-1){
 auto &b=grid[i][j];
 float z=(b.h-o.z)/d.z;
 if(z<min(tx,ty)){
 float a=tx-dx*.023f,c=ty-dy*.023f;
 float X=tx-dx*.977f,Y=ty-dy*.977f;
 float hit=max({z,X,Y});
 if(hit<min(a,c)){
 depth=hit;V P=o+d*hit;
 float x=P.x-i,y=P.y-j,h=b.h-P.z;
 float ex=min(x,1-x)-.023f,ey=min(y,1-y)-.023f;
 V n=hit==z?V{0,0,1}:hit==X?V{float(-step),0,0}:V{0,-1,0};
 float edge=hit==z?min(ex,ey):min(h,hit==X?ey:ex);
 V ref=d-n*(2*dot(d,n));
 float light=max(0.f,dot(n,sun))*b.shadow;
 float spec=bell((ref.x+.52f)*6)*.19f+bell((ref.y-.83f)*12)*.17f;
 float shade=b.ao*(.42f+.27f*n.z+.38f*light+.11f*n.x)*expf(-.51f*h);
 V col=b.col*shade+fog*(spec*(.22f+.78f*b.g)+.035f*n.z);
 V glass=warm*(.32f+.56f*bell(h*.85f)+.25f*n.z+.19f*bell((ex-.12f)*7))+V{.035,.025,.015};
 col=col*(1-b.g)+glass*b.g;
 col=col+warm*((.078f+.25f*b.g+.27f*light)*bell(edge*42));
 col=col+fog*(.024f*(rand2(int(P.x*64+P.z*23),int(P.y*64+P.z*13))-.5f));
 float mist=sat((hit-34)*.019f);
 return col*(1-mist)+fog*mist;
 }}
 if(tx<ty){i+=step;tx+=dx;}else{j++;ty+=dy;}
 }
 depth=80;return fog;
}
int main(int argc,char**v){
 int W=atoi(v[1]),H=W*9/16,F=atoi(v[2]),S=atoi(v[5]);
 vector<unsigned char> out(W*H*3);
 for(int frame=atoi(v[3]);frame<atoi(v[4]);frame++){
 float t=6.2831853f*frame/F;setup(t);
 float angle=.59f+.11f*sinf(t),elev=.57f+.13f*cosf(t),dist=36-13*cosf(t);
 V right={cosf(angle),sinf(angle),0},fw={-right.y*cosf(elev),right.x*cosf(elev),-sinf(elev)},up={-right.y*sinf(elev),right.x*sinf(elev),cosf(elev)};
 V target=V{64,64,6}+right*(-2+2*sinf(t));
 V eye=target-fw*dist;
 vector<thread> pool;
 for(int l=0;l<6;l++)pool.emplace_back([&,l]{
 for(int y=l;y<H;y+=6)for(int x=0;x<W;x++){
 V sum={};float depth=0;
 for(int k=0;k<S;k++){
 float u=(x+(k+.5f)/S-W*.5f)/W,w=(H*.5f-y-fmodf((k+.5f)*.618034f,1.f))/W;
 V dir=fw+right*u+up*w;
 float r=.49f*sqrtf((k+.5f)/S),a=k*2.39996f+rand2(x,y)*6.283f;
 V offset=right*(r*cosf(a))+up*(r*sinf(a));
 sum=sum+trace(eye+offset,dir-offset*(1/dist),depth);
 }
 float vignette=1-.46f*(sq(float(x)/W-.5f)+sq(float(y)/H-.5f));
 sum=sum*(vignette/S);
 int m=(y*W+x)*3;
 for(float f:{sum.x,sum.y,sum.z})out[m++]=255*sat(f);
 }
 });
 for(auto &th:pool)th.join();
 fwrite(out.data(),1,out.size(),stdout);
 }
}
