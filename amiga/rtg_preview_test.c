/* SPDX-License-Identifier: AGPL-3.0-or-later */
#include <stdio.h>
#include <stdlib.h>
#include <proto/dos.h>
extern int frf_rtg_open(int,unsigned,unsigned);
extern int frf_rtg_events(void);
extern void frf_rtg_draw(const unsigned char*,unsigned,unsigned);
extern void frf_rtg_close(void);
int main(int argc,char **argv){
 unsigned w=320,h=240;
 int mode=argc>1&&argv[1][0]=='s'?2:1;
 unsigned char *pixels=malloc(w*h*4);
 if(!pixels)return 20;
 for(unsigned y=0;y<h;y++)for(unsigned x=0;x<w;x++){
 unsigned char *q=pixels+(y*w+x)*4;
 q[0]=x*255/(w-1);q[1]=y*255/(h-1);q[2]=((x/20+y/20)&1)*255;q[3]=255;
 }
 if(!frf_rtg_open(mode,w,h)){free(pixels);return 20;}
 puts("RTG test pattern: red/green gradients and blue checkerboard. Escape closes.");
 while(frf_rtg_events()){frf_rtg_draw(pixels,w,h);Delay(10);}
 frf_rtg_close();free(pixels);return 0;
}
