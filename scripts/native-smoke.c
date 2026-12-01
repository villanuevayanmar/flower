#include <stdio.h>
#include <math.h>
#include "../src/flower.c"
int main(void){
 build_scene();
 if(point_count<100000||point_count>MAX_POINTS)return 1;
 for(int i=0;i<point_count;i++){
  const float v[]={points[i].x,points[i].y,points[i].z,points[i].r,points[i].g,points[i].b,points[i].size,points[i].seed};
  for(int k=0;k<8;k++)if(!isfinite(v[k]))return 2;
  if(points[i].size<=0)return 3;
 }
 printf("Native C smoke test passed: %d flower points.\n",point_count);
 return 0;
}
