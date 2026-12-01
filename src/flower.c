#include <stdint.h>
typedef struct { float x,y,z,r,g,b,size,seed,kind; } Vertex;
static int part_id;
#define MAX_POINTS 260000
#define PI 3.14159265358979323846f
#define TAU 6.28318530717958647692f
static Vertex points[MAX_POINTS];
static int point_count;
static uint32_t rng=0x71A5C93Du;
static const float LIGHT[3]={-0.32f,0.48f,0.82f};
static float rnd(void){rng^=rng<<13;rng^=rng>>17;rng^=rng<<5;return (float)(rng&0x00ffffffu)/16777216.0f;}
static float rangef(float a,float b){return a+(b-a)*rnd();}
static float clampf(float x,float a,float b){return x<a?a:(x>b?b:x);}
static float mixf(float a,float b,float t){return a+(b-a)*t;}
static float absf(float x){return x<0?-x:x;}
static float sqrtf2(float x){if(x<=0)return 0;float g=x>1?x:1;for(int i=0;i<7;i++)g=.5f*(g+x/g);return g;}
static float sinf2(float x){while(x>PI)x-=TAU;while(x< -PI)x+=TAU;float q=x*x;return x*(1-q/6+q*q/120-q*q*q/5040+q*q*q*q/362880);}
static float cosf2(float x){return sinf2(x+PI*.5f);}
static void norm(float*v){float l=sqrtf2(v[0]*v[0]+v[1]*v[1]+v[2]*v[2]);if(l<1e-6f)return;for(int i=0;i<3;i++)v[i]/=l;}
static void cross(const float*a,const float*b,float*o){o[0]=a[1]*b[2]-a[2]*b[1];o[1]=a[2]*b[0]-a[0]*b[2];o[2]=a[0]*b[1]-a[1]*b[0];}
static void mix3(const float*a,const float*b,float t,float*o){for(int i=0;i<3;i++)o[i]=mixf(a[i],b[i],t);}
static float smooth(float a,float b,float x){float t=clampf((x-a)/(b-a),0,1);return t*t*(3-2*t);}
static void put(float x,float y,float z,float r,float g,float b,float size){if(point_count>=MAX_POINTS)return;Vertex*p=&points[point_count++];p->x=x*.77f;p->y=y;p->z=z;p->r=clampf(r,0,1);p->g=clampf(g,0,1);p->b=clampf(b,0,1);p->size=size;p->seed=rnd();p->kind=(float)part_id;}
static void basis(const float*a0,float*U,float*V,float*A){for(int i=0;i<3;i++)A[i]=a0[i];norm(A);float ref[3]={0,0,1};if(absf(A[2])>.92f){ref[1]=1;ref[2]=0;}cross(ref,A,U);norm(U);cross(A,U,V);norm(V);}
static void petal_point(const float*c,const float*U,const float*V,const float*A,float angle,float L,float W,float u,float v,float*out){
 float ca=cosf2(angle),sa=sinf2(angle),D[3]={U[0]*ca+V[0]*sa,U[1]*ca+V[1]*sa,U[2]*ca+V[2]*sa},T[3]={-U[0]*sa+V[0]*ca,-U[1]*sa+V[1]*ca,-U[2]*sa+V[2]*ca};
 float s=sinf2(PI*u);if(s<0)s=0;float w=W*sqrtf2(s)*sqrtf2(sqrtf2(s)),rad=.075f+L*u+.025f*sinf2(PI*u),side=v*w,curl=.075f*s-.16f*u*u*u+.105f*v*v*s+.018f*sinf2(u*TAU*1.4f+angle)*v*v+.012f*sinf2(u*PI*2.0f+angle)*v;
 for(int j=0;j<3;j++)out[j]=c[j]+D[j]*rad+T[j]*side+A[j]*curl;
}
static void petal_back_point(const float*c,const float*U,const float*V,const float*A,float angle,float L,float W,float u,float v,float*out){
 petal_point(c,U,V,A,angle,L,W,u,v,out);
 float s=sinf2(PI*u);if(s<0)s=0;
 float thickness=.026f+.012f*s;
 for(int j=0;j<3;j++)out[j]-=A[j]*thickness;
}
static void add_petal(const float*c,const float*U,const float*V,const float*A,float angle,float L,float W,int samples,int layer){
 part_id=6;
 const float g0[3]={1,.66f,.035f},g1[3]={1,.88f,.18f},g2[3]={1,.97f,.60f},amber[3]={.93f,.34f,.015f};
 float D[3]={U[0]*cosf2(angle)+V[0]*sinf2(angle),U[1]*cosf2(angle)+V[1]*sinf2(angle),U[2]*cosf2(angle)+V[2]*sinf2(angle)};
 for(int i=0;i<samples;i++){float u=.015f+rangef(0,.97f),v=rangef(-1,1),av=absf(v),p[3],col[3];petal_point(c,U,V,A,angle,L,W,u,v,p);mix3(g0,g1,smooth(.05f,.72f,u),col);mix3(col,g2,smooth(.68f,.99f,u)*.75f,col);float nectar=(1-smooth(.11f,.46f,u))*(1-smooth(.08f,.30f,av));mix3(col,amber,nectar*.78f,col);mix3(col,g2,smooth(.82f,1,av)*.24f,col);
  float n[3]={A[0]*.72f+D[0]*.28f,A[1]*.72f+D[1]*.28f,A[2]*.72f+D[2]*.28f};norm(n);float light=clampf(n[0]*LIGHT[0]+n[1]*LIGHT[1]+n[2]*LIGHT[2],0,1),shade=(.62f+.48f*light)*rangef(.91f,1.09f)*(1-.10f*av);put(p[0],p[1],p[2],col[0]*shade,col[1]*shade,col[2]*shade,rangef(1.25f,2.05f));
  const float underside[3]={.58f,.30f,.035f};float pb[3],bc[3];petal_back_point(c,U,V,A,angle,L,W,u,v,pb);mix3(col,underside,.34f,bc);float bs=shade*.82f*rangef(.94f,1.05f);put(pb[0],pb[1],pb[2],bc[0]*bs,bc[1]*bs,bc[2]*bs,rangef(1.15f,1.85f));
 }
 for(int rib=-2;rib<=2;rib++)for(int k=0;k<=42;k+=2){float u=.08f+.88f*(float)k/42,v=(float)rib*.34f,p[3],pb[3];petal_point(c,U,V,A,angle,L,W,u,v,p);petal_back_point(c,U,V,A,angle,L,W,u,v,pb);float b=rib==0?.22f:.10f;put(p[0],p[1],p[2]+A[2]*.006f,.98f,.77f,.20f,b*1.7f);put(pb[0],pb[1],pb[2],.66f,.39f,.055f,b*1.15f);}
 for(int side=-1;side<=1;side+=2)for(int k=0;k<36;k++){float u=.06f+.90f*(float)k/35,v=(float)side*1.015f,p[3],pb[3];petal_point(c,U,V,A,angle,L,W,u,v,p);petal_back_point(c,U,V,A,angle,L,W,u,v,pb);put(p[0],p[1],p[2],1,.85f,.34f,1.45f);put(pb[0],pb[1],pb[2],.65f,.36f,.045f,1.15f);}
 if(layer==0)for(int j=0;j<75;j++){float u=rangef(.06f,.34f),v=rangef(-.88f,.88f),p[3];petal_point(c,U,V,A,angle,L,W,u,v,p);put(p[0],p[1],p[2]+.008f,1,.72f,.12f,rangef(1,1.8f));}
}
static void add_center(const float*c,const float*A,float radius){
 part_id=7;
 float U[3],V[3],AA[3];basis(A,U,V,AA);
 for(int i=0;i<3900;i++){float t=(float)i/3900,r=radius*sqrtf2(t),a=(float)i*2.39996323f,cs=cosf2(a),sn=sinf2(a);float x=c[0]+U[0]*cs*r+V[0]*sn*r+A[0]*.055f,y=c[1]+U[1]*cs*r+V[1]*sn*r+A[1]*.055f,z=c[2]+U[2]*cs*r+V[2]*sn*r+A[2]*.055f;float pick=rnd(),sh=rangef(.75f,1.18f),cr=pick<.55f?.50f:.86f,cg=pick<.55f?.19f:.48f,cb=pick<.55f?.018f:.06f;put(x,y,z,cr*sh,cg*sh,cb*sh,rangef(1.25f,2.25f));}
 for(int i=0;i<6;i++){float a=TAU*i/6,dx=U[0]*cosf2(a)+V[0]*sinf2(a),dy=U[1]*cosf2(a)+V[1]*sinf2(a),dz=U[2]*cosf2(a)+V[2]*sinf2(a);float tx=c[0]+dx*radius*.75f,ty=c[1]+dy*radius*.75f,tz=c[2]+dz*radius*.75f;
  for(int k=0;k<280;k++){float t=(float)k/279,wig=sinf2(t*PI)*.035f;put(tx*(1-t)+(c[0]+A[0]*.34f)*t+dx*wig,ty*(1-t)+(c[1]+A[1]*.34f)*t+dy*wig,tz*(1-t)+(c[2]+A[2]*.34f)*t+dz*wig,1,.78f,.18f,rangef(1.05f,1.8f));}
  float ex=c[0]+A[0]*.35f+dx*.018f,ey=c[1]+A[1]*.35f+dy*.018f,ez=c[2]+A[2]*.35f+dz*.018f;for(int k=0;k<150;k++){float a2=rnd()*TAU,rr=rangef(.012f,.035f);put(ex+cosf2(a2)*rr,ey+sinf2(a2)*rr,ez+rangef(-.015f,.015f),1,.55f,.045f,rangef(1.3f,2.1f));}
 }
}
static void add_bloom(const float*c,const float*axis,float L,float seed){float U[3],V[3],A[3];basis(axis,U,V,A);for(int i=0;i<6;i++){float a=seed+TAU*i/6+rangef(-.035f,.035f),len=L*(i%2?1.02f:.90f),w=L*(i%2?.235f:.205f);add_petal(c,U,V,A,a,len,w,3300,i%2);}add_center(c,A,L*.205f);}
static void add_stem(const float*a,const float*ctrl,const float*b,float radius){
 part_id=0;for(int i=0;i<5200;i++){float t=rnd(),m=1-t,ang=rnd()*TAU,center[3];for(int j=0;j<3;j++)center[j]=m*m*a[j]+2*m*t*ctrl[j]+t*t*b[j];float dx=cosf2(ang),dz=sinf2(ang),r=radius*(1.18f-.43f*t)*rangef(.75f,1.15f),sh=rangef(.78f,1.14f);put(center[0]+dx*r,center[1]+rangef(-.012f,.012f),center[2]+dz*r,.12f*sh,.34f*sh,.055f*sh,rangef(1,1.65f));}}
static void add_calyx(const float*center,const float*axis,float radius){
 part_id=1;
 float U[3],V[3],A[3];basis(axis,U,V,A);
 for(int i=0;i<6800;i++){
  float t=rangef(0,1),angle=rnd()*TAU;
  float r=radius*(.035f+.94f*t),back=-.205f+.175f*t;
  float cs=cosf2(angle),sn=sinf2(angle),shade=rangef(.78f,1.12f);
  float x=center[0]+A[0]*back+(U[0]*cs+V[0]*sn)*r;
  float y=center[1]+A[1]*back+(U[1]*cs+V[1]*sn)*r;
  float z=center[2]+A[2]*back+(U[2]*cs+V[2]*sn)*r;
  put(x,y,z,.045f*shade,.23f*shade,.025f*shade,rangef(1.15f,1.85f));
 }
 for(int petal=0;petal<6;petal++){
  float angle=TAU*(float)petal/6;
  float cs=cosf2(angle),sn=sinf2(angle);
  for(int i=0;i<110;i++){
   float t=(float)i/109,back=-.19f+.16f*t,r=radius*(.025f+.78f*t);
   float x=center[0]+A[0]*back+(U[0]*cs+V[0]*sn)*r;
   float y=center[1]+A[1]*back+(U[1]*cs+V[1]*sn)*r;
   float z=center[2]+A[2]*back+(U[2]*cs+V[2]*sn)*r;
   put(x,y,z,.09f,.32f,.035f,1.45f);
  }
 }
}
static void add_leaf(const float*start,const float*dir0,float L,float width,int leaf_id){
 part_id=leaf_id;float dir[3]={dir0[0],dir0[1],dir0[2]};norm(dir);float ref[3]={0,0,1},U[3],V[3];cross(ref,dir,U);norm(U);cross(dir,U,V);norm(V);float angle=rangef(0,TAU),ca=cosf2(angle),sa=sinf2(angle),D[3]={U[0]*ca+V[0]*sa,U[1]*ca+V[1]*sa,U[2]*ca+V[2]*sa},T[3]={-U[0]*sa+V[0]*ca,-U[1]*sa+V[1]*ca,-U[2]*sa+V[2]*ca};
 for(int i=0;i<3400;i++){float u=rangef(.015f,.99f),v=rangef(-1,1),s=sinf2(PI*u);if(s<0)s=0;float side=v*width*sqrtf2(s),curl=.06f*s-.10f*u*u+.035f*v*v*s,p[3];for(int j=0;j<3;j++)p[j]=start[j]+D[j]*(u*L)+T[j]*side+dir[j]*curl;float edge=absf(v),sh=rangef(.76f,1.12f),green=.18f+.12f*u+.17f*(1-edge);put(p[0],p[1],p[2],.035f*sh,green*sh,.02f*sh,rangef(1.1f,1.8f));float pb[3];for(int j=0;j<3;j++)pb[j]=p[j]-dir[j]*(.025f+.008f*s);put(pb[0],pb[1],pb[2],.025f*sh,.14f*sh,.018f*sh,rangef(1.0f,1.55f));}
 for(int k=0;k<38;k++){float u=(float)k/38,s=sinf2(PI*u),p[3];for(int j=0;j<3;j++)p[j]=start[j]+D[j]*(u*L)+dir[j]*(.06f*s-.10f*u*u);put(p[0],p[1],p[2],.38f,.58f,.16f,1.35f);}
}
static void add_bud(const float*c,const float*axis,float L){
 part_id=8;float U[3],V[3],A[3];basis(axis,U,V,A);for(int i=0;i<8200;i++){float u=rangef(.01f,.99f),a=rnd()*TAU,s=sinf2(PI*u);if(s<0)s=0;float r=.24f*L*sqrtf2(s),rib=1+.08f*cosf2(a*3),cs=cosf2(a),sn=sinf2(a),x=c[0]+A[0]*u*L+(U[0]*cs+V[0]*sn)*r*rib,y=c[1]+A[1]*u*L+(U[1]*cs+V[1]*sn)*r*rib,z=c[2]+A[2]*u*L+(U[2]*cs+V[2]*sn)*r*rib,tip=smooth(.34f,.88f,u),sh=rangef(.78f,1.12f);put(x,y,z,mixf(.20f,1.0f,tip)*sh,mixf(.34f,.84f,tip)*sh,mixf(.035f,.16f,tip)*sh,rangef(1.1f,1.85f));}
 for(int k=0;k<3;k++){
  float a=TAU*k/3;
  for(int j=0;j<55;j++){float u=.45f+.52f*j/54,r=.24f*L*sinf2(PI*u),x=c[0]+A[0]*u*L+(U[0]*cosf2(a)+V[0]*sinf2(a))*r,y=c[1]+A[1]*u*L+(U[1]*cosf2(a)+V[1]*sinf2(a))*r,z=c[2]+A[2]*u*L+(U[2]*cosf2(a)+V[2]*sinf2(a))*r;put(x,y,z,1,.75f,.12f,1.4f);}
  for(int j=0;j<950;j++){float u=rangef(.48f,.98f),ang=a+.11f*sinf2(u*PI*1.8f),s=sinf2(PI*u);if(s<0)s=0;float r=.24f*L*sqrtf2(s)*1.012f,cs=cosf2(ang),sn=sinf2(ang),x=c[0]+A[0]*u*L+(U[0]*cs+V[0]*sn)*r,y=c[1]+A[1]*u*L+(U[1]*cs+V[1]*sn)*r,z=c[2]+A[2]*u*L+(U[2]*cs+V[2]*sn)*r,shine=rangef(.86f,1.12f);put(x,y,z,shine,rangef(.68f,.86f),rangef(.10f,.20f),rangef(1.15f,1.9f));}
 }
}
__attribute__((visibility("default"))) void build_scene(void){
 point_count=0;rng=0x71A5C93Du;
 const float root1[3]={-.17f,-2.40f,-.18f},root2[3]={.02f,-2.43f,-.15f},root3[3]={.19f,-2.40f,-.12f},rootb[3]={.38f,-2.34f,-.28f};
 const float c1[3]={-.20f,1.18f,.12f},a1[3]={-.14f,.25f,.94f},c2[3]={.20f,.34f,.34f},a2[3]={.14f,.10f,.98f},c3[3]={-.10f,-.58f,.20f},a3[3]={-.28f,-.12f,.95f},bud[3]={.42f,1.70f,-.32f},ab[3]={.16f,.91f,.38f};
 const float s1[3]={-.175f,1.135f,-.049f},s2[3]={.176f,.323f,.173f},s3[3]={-.052f,-.560f,.039f},sb[3]={.401f,1.564f,-.377f},k1[3]={-.12f,-.30f,-.10f},k2[3]={.12f,-.72f,-.12f},k3[3]={.08f,-1.48f,-.12f},kb[3]={.27f,.42f,-.24f};
 add_stem(s1,k1,root1,.024f);add_stem(s2,k2,root2,.024f);add_stem(s3,k3,root3,.022f);add_stem(sb,kb,rootb,.020f);
 add_leaf((float[3]){-.22f,.34f,-.20f},(float[3]){-.72f,.40f,.18f},1.28f,.24f,2);
 add_leaf((float[3]){.12f,-.48f,-.18f},(float[3]){.85f,.25f,.15f},1.30f,.25f,3);
 add_leaf((float[3]){-.04f,-1.12f,-.18f},(float[3]){-.82f,.18f,.10f},1.15f,.23f,4);
 add_leaf((float[3]){.14f,-1.65f,-.15f},(float[3]){.74f,.30f,.14f},.94f,.20f,5);
 add_calyx(c1,a1,.155f);add_calyx(c2,a2,.160f);add_calyx(c3,a3,.140f);add_calyx(bud,ab,.105f);
 add_bloom(c1,a1,.86f,.22f);add_bloom(c2,a2,.90f,1.18f);add_bloom(c3,a3,.78f,2.05f);add_bud(bud,ab,.70f);
 part_id=9;
 for(int i=0;i<1700;i++){float x=rangef(-1.65f,1.65f),y=rangef(-.05f,2.45f),z=rangef(-.65f,.8f);if(rnd()>.38f)continue;float sh=rangef(.55f,1);put(x,y,z,1,.68f*sh,.16f*sh,rangef(1,2.1f));}
}
__attribute__((visibility("default"))) int get_points_ptr(void){return (int)(uintptr_t)points;}
__attribute__((visibility("default"))) int get_points_count(void){return point_count;}
__attribute__((visibility("default"))) int get_points_stride(void){return (int)(sizeof(Vertex)/sizeof(float));}
