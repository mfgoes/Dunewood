// Orthographic ray intersections with split annular extrusions, z up.
// RGB24 output. Arguments: width, cycle length, start, end (exclusive), samples.
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <algorithm>
#include <vector>
#include <thread>
using namespace std;
struct V{
 float x,y,z;
 V operator+(V a)const{return{x+a.x,y+a.y,z+a.z};}
 V operator-(V a)const{return{x-a.x,y-a.y,z-a.z};}
 V operator*(float f)const{return{x*f,y*f,z*f};}
};
float dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}
V unit(V a){return a*(1/sqrtf(dot(a,a)));}
float sat(float x){return clamp(x,0.f,1.f);}
float sq(float x){return x*x;}
float gauss(float x){return expf(-x*x);}
float noise(int x,int y){unsigned a=x*17253313u+y*53974271u;a=(a^(a>>15))*2246822519u;return (a^(a>>13))*2.3283064e-10f;}
struct Ring{float r,R,z;V cut;int mat;};
vector<Ring> parts;
V origin,dir,light;
void setup(float t){
 parts.clear();
 auto ring=[](float r,float R,float z,float a,int mat,float gap){
 parts.push_back({r,R,z,{cosf(a),sinf(a),cosf(gap)},mat});};
 float a=-.86f;
 ring(0,3.54,.33,0,0,0);
 ring(0,3.49,.38,0,2,0);
 ring(2.69,3.47,.94,a+1.23f*(1-cosf(t)),0,.36);
 ring(2.58,2.65,1.01,0,2,0);
 ring(1.94,2.53,1.34,a-.93f*(1-cosf(t)),1,.47);
 ring(1.78,1.89,1.43,a+.9f*(1-cosf(t)),2,.55);
 ring(1.06,1.73,1.76,a+.66f*(1-cosf(t)),0,.65);
 ring(0,1.0,1.84,0,2,0);
 ring(0,.92,1.88,0,1,0);
 float angle=.45f+.16f*sinf(t);
 dir=unit({-sinf(angle),cosf(angle),-.83f-.15f*cosf(t)});
 light=unit({-.8f,.3f+.55f*sinf(t),1.25f});
 origin=V{0,0,.92f}-dir*12;
}
struct Hit{float t;V normal;int id;};
Hit trace(V o,V d){
 Hit h={-o.z/d.z,{0,0,1},-1};
 if(h.t<0)h.t=100;
 float A=d.x*d.x+d.y*d.y,B=o.x*d.x+o.y*d.y,C=o.x*o.x+o.y*o.y;
 for(int k=0;k<(int)parts.size();k++){
 auto &s=parts[k];
 if(d.z>0&&o.z>=s.z)continue;
 auto inside=[&](V p,float r){return p.x*s.cut.x+p.y*s.cut.y<=s.cut.z*r;};
 float top=(s.z-o.z)/d.z;
 if(top>0&&top<h.t){
 V p=o+d*top;float rr=p.x*p.x+p.y*p.y;
 if(rr>=sq(s.r)&&rr<=sq(s.R)&&inside(p,sqrtf(rr)))h={top,{0,0,1},k};
 }
 if(d.z<0&&top>=h.t)continue;
 for(float sign:{1.f,-1.f}){
 float r=sign>0?s.R:s.r;if(!r)continue;
 float disc=B*B-A*(C-r*r);if(disc<0)continue;
 float t=(-B-sign*sqrtf(disc))/A;
 if(t<=0||t>=h.t)continue;
 V p=o+d*t;
 if(p.z<=s.z&&inside(p,r))h={t,{p.x/r*sign,p.y/r*sign,0},k};
 }
 if(s.cut.z<1){
 float sn=sqrtf(1-sq(s.cut.z));
 for(float sign:{-1.f,1.f}){
 V n={sn*s.cut.x+sign*s.cut.y*s.cut.z,sn*s.cut.y-sign*s.cut.x*s.cut.z,0};
 float q=dot(n,d);if(q>=0)continue;
 float t=-dot(n,o)/q;if(t<=0||t>=h.t)continue;
 V p=o+d*t;float rr=p.x*p.x+p.y*p.y;
 if(p.z<s.z&&rr>sq(s.r)&&rr<sq(s.R)&&p.x*s.cut.x+p.y*s.cut.y>0)h={t,n,k};
 }}
 }
 return h;
}
V shade(V o,float rx,float ry){
 Hit h=trace(o,dir);V p=o+dir*h.t,n=h.normal;
 float r=hypotf(p.x,p.y),phi=atan2f(p.y,p.x);
 V L=unit(light+V{rx,ry,0}*.24f);
 float shadow=trace(p+n*.0005f,L).t<99?.0f:1.f;
 float grit=noise(p.x*190+900,p.y*190+900)-.5f;
 V ivory={.95,.93,.85},sage={.6,.69,.59},pine={.15,.22,.165};
 if(h.id<0){
 // Dark studio ground.
 const V ground={.16,.22,.18};
 float contact=expf(-max(0.f,r-3.54f)*4.5f);
 return ground*(1-.37f*contact-.15f*(1-shadow));}
 Ring s=parts[h.id];float edge=s.r?min(s.R-r,r-s.r):s.R-r;
 if(n.z==0)edge=s.z-p.z;
 float bevel=gauss(edge/.015f);
 float ao=1;
 for(auto &b:parts)if(b.z>p.z+.001f){
 float gap=max(max(b.r-r,r-b.R),0.f);
 if(b.cut.z<1)gap=max(gap,2*(p.x*b.cut.x+p.y*b.cut.y-b.cut.z*r));
 ao=min(ao,1-.49f*expf(-gap*6)*sat((b.z-p.z)*4));}
 float illum=(.56f+.27f*n.z+.23f*max(dot(n,L),0.f)*shadow)*ao;
 V reflect=dir-n*(2*dot(n,dir));
 float sheen=gauss((reflect.x+.76f)*5)+.52f*gauss((reflect.y+.13f)*10);
 float band=.5f+.5f*cosf(4*phi+.8f+light.y*3);
 float shine=gauss((band-.92f)*10);
 V col=(s.mat==0?pine:ivory)*illum;
 if(s.mat==2)col=sage*((.68f+.27f*band+.08f*shine+.12f*sheen)*(.75f+.25f*shadow)*ao);
 if(s.mat==0){
 col=col+ivory*(.14f*sheen+.042f*shine);
 if(n.z==0)col=col*(.83f+.17f*cosf(phi*240));
 }
 return col+ivory*(bevel*(.1f+.24f*shadow)+grit*(s.mat==1?.11f:.035f));
}
int main(int argc,char** argv){
 int w=atoi(argv[1]),h=w,F=atoi(argv[2]),S=atoi(argv[5]);vector<unsigned char> data(w*h*3);
 for(int f=atoi(argv[3]);f<atoi(argv[4]);f++){
 float t=6.2831853f*f/F;setup(t);
 V right=unit({dir.y,-dir.x,0}),up=V{right.y*dir.z,-right.x*dir.z,hypotf(dir.x,dir.y)};
 vector<thread> threads;
 for(int j=0;j<6;j++)threads.emplace_back([&,j]{
 for(int y=j;y<h;y+=6)for(int x=0;x<w;x++){
 V sum={};float scale=(4.45f+.35f*cosf(t))/w;
 for(int k=0;k<S;k++){
 float u=(x-w*.5f+(k+.5f)/S)*scale,v=(h*.5f-y-fmodf((k+.5f)*.618034f,1.f))*scale;
 sum=sum+shade(origin+right*(u-1.17f)+up*(v-1.23f),noise(x+k*83,y)*2-1,noise(y+k*7,x)*2-1);}
 int i=(y*w+x)*3;
 for(float a:{sum.x,sum.y,sum.z})data[i++]=255*sat(a/S);
 }});
 for(auto &th:threads)th.join();
 fwrite(data.data(),1,data.size(),stdout);
 }}
