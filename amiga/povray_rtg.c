/* SPDX-License-Identifier: AGPL-3.0-or-later */
#include <exec/types.h>
#include <exec/libraries.h>
#include <intuition/intuition.h>
#include <intuition/intuitionbase.h>
#include <graphics/gfxbase.h>
#include <proto/exec.h>
#include <proto/intuition.h>
#include <proto/graphics.h>
#include <proto/cybergraphics.h>
#include <proto/Picasso96.h>
#include <cybergraphx/cybergraphics.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
struct IntuitionBase *IntuitionBase;
struct GfxBase *GfxBase;
struct Library *CyberGfxBase,*P96Base;
static int usep96,p96screen;
static struct Screen *screen, *pub;
static struct Window *win;
static unsigned char *scaled;
static size_t capacity;
static int closed, pending_command;
int frf_rtg_command(void){int c=pending_command;pending_command=0;return c;}
void frf_rtg_close(void){
 if(win){CloseWindow(win);win=NULL;}
 if(screen){if(p96screen)p96CloseScreen(screen);else CloseScreen(screen);screen=NULL;}p96screen=0;
 if(pub){UnlockPubScreen(NULL,pub);pub=NULL;}
 free(scaled);scaled=NULL;capacity=0;
 if(P96Base){CloseLibrary(P96Base);P96Base=NULL;}
 if(CyberGfxBase){CloseLibrary(CyberGfxBase);CyberGfxBase=NULL;}
 if(GfxBase){CloseLibrary((struct Library*)GfxBase);GfxBase=NULL;}
 if(IntuitionBase){CloseLibrary((struct Library*)IntuitionBase);IntuitionBase=NULL;}
}
int frf_rtg_open(int mode,unsigned sw,unsigned sh){
 unsigned w,h; ULONG id=INVALID_ID,depth=0;const char *reason="unknown";
 closed=0;usep96=0;p96screen=0;
 fprintf(stderr,"FRF RTG: opening mode %d, image %ux%u.\n",mode,sw,sh);
 IntuitionBase=(struct IntuitionBase*)OpenLibrary((STRPTR)"intuition.library",39);
 GfxBase=(struct GfxBase*)OpenLibrary((STRPTR)"graphics.library",39);
 CyberGfxBase=OpenLibrary((STRPTR)"cybergraphics.library",40);
 P96Base=OpenLibrary((STRPTR)P96NAME,2);
 fprintf(stderr,"FRF RTG: Picasso96API=%s CyberGraphX=%s.\n",P96Base?"yes":"no",CyberGfxBase?"yes":"no");
 if(!IntuitionBase||!GfxBase){reason="Intuition/graphics library missing";goto fail;}
 if(!CyberGfxBase&&!P96Base){reason="no RTG API library";goto fail;}
 if(mode==2){
  if(P96Base){
   id=p96BestModeIDTags(P96BIDTAG_NominalWidth,1280,P96BIDTAG_NominalHeight,720,P96BIDTAG_Depth,24,TAG_DONE);
   if(id==INVALID_ID)id=p96BestModeIDTags(P96BIDTAG_NominalWidth,640,P96BIDTAG_NominalHeight,480,P96BIDTAG_Depth,16,TAG_DONE);
   if(id!=INVALID_ID){
    w=p96GetModeIDAttr(id,P96IDA_WIDTH);h=p96GetModeIDAttr(id,P96IDA_HEIGHT);depth=p96GetModeIDAttr(id,P96IDA_DEPTH);
    fprintf(stderr,"FRF RTG: P96 mode %08lx %ux%u depth %lu.\n",(unsigned long)id,w,h,(unsigned long)depth);
    screen=p96OpenScreenTags(P96SA_DisplayID,id,P96SA_Width,w,P96SA_Height,h,P96SA_Depth,depth,P96SA_Title,(ULONG)"POV-Ray RTG Preview",P96SA_Type,CUSTOMSCREEN,P96SA_Quiet,TRUE,TAG_DONE);
    if(screen){p96screen=1;usep96=1;}
   }
  }
  if(!screen&&CyberGfxBase){
   id=BestCModeIDTags(CYBRBIDTG_NominalWidth,1280,CYBRBIDTG_NominalHeight,720,CYBRBIDTG_Depth,24,TAG_DONE);
   if(id==INVALID_ID)id=BestCModeIDTags(CYBRBIDTG_NominalWidth,640,CYBRBIDTG_NominalHeight,480,CYBRBIDTG_Depth,16,TAG_DONE);
   if(id!=INVALID_ID){
    w=GetCyberIDAttr(CYBRIDATTR_WIDTH,id);h=GetCyberIDAttr(CYBRIDATTR_HEIGHT,id);depth=GetCyberIDAttr(CYBRIDATTR_DEPTH,id);
    fprintf(stderr,"FRF RTG: CGX mode %08lx %ux%u depth %lu.\n",(unsigned long)id,w,h,(unsigned long)depth);
    screen=OpenScreenTags(NULL,SA_DisplayID,id,SA_Width,w,SA_Height,h,SA_Depth,depth,SA_Title,(ULONG)"POV-Ray RTG Preview",SA_Type,CUSTOMSCREEN,SA_Quiet,TRUE,TAG_DONE);
   }
  }
  if(!screen){reason="cannot open dedicated RTG screen";goto fail;}
  win=OpenWindowTags(NULL,WA_CustomScreen,(ULONG)screen,WA_Left,0,WA_Top,0,WA_Width,screen->Width,WA_Height,screen->Height,WA_Borderless,TRUE,WA_Activate,TRUE,WA_RMBTrap,TRUE,WA_IDCMP,IDCMP_RAWKEY|IDCMP_MOUSEBUTTONS|IDCMP_REFRESHWINDOW,WA_SmartRefresh,TRUE,TAG_DONE);
 }else{
  pub=LockPubScreen(NULL);if(!pub){reason="cannot lock Workbench screen";goto fail;}
  if(P96Base&&p96GetBitMapAttr(pub->RastPort.BitMap,P96BMA_ISP96)){
   depth=p96GetBitMapAttr(pub->RastPort.BitMap,P96BMA_DEPTH);if(depth>=15)usep96=1;
  }
  if(!usep96){
   if(!CyberGfxBase||!GetCyberMapAttr(pub->RastPort.BitMap,CYBRMATTR_ISCYBERGFX)){reason="Workbench is not a supported RTG screen; try RTG screen mode";goto fail;}
   depth=GetCyberMapAttr(pub->RastPort.BitMap,CYBRMATTR_DEPTH);
  }
  if(depth<15){reason="Workbench RTG depth below 15-bit; use true-colour screen";goto fail;}
  if(pub->Width<120||pub->Height<160){reason="Workbench too small";goto fail;}
  w=pub->Width>660?640:pub->Width-20; h=sh*w/sw;
  if(h>pub->Height-60)h=pub->Height-60;
  if(h<80)h=80;
  win=OpenWindowTags(NULL,WA_PubScreen,(ULONG)pub,WA_Title,(ULONG)"POV-Ray RTG - P Pause / R Resume / C Cancel",WA_InnerWidth,w,WA_InnerHeight,h,WA_MinWidth,100,WA_MinHeight,80,WA_MaxWidth,pub->Width,WA_MaxHeight,pub->Height,WA_DragBar,TRUE,WA_DepthGadget,TRUE,WA_CloseGadget,TRUE,WA_SizeGadget,TRUE,WA_Activate,TRUE,WA_SmartRefresh,TRUE,WA_IDCMP,IDCMP_CLOSEWINDOW|IDCMP_RAWKEY|IDCMP_NEWSIZE|IDCMP_REFRESHWINDOW,TAG_DONE);
 }
 if(!win){reason="OpenWindowTags failed";goto fail;}
 fprintf(stderr,"FRF RTG: opened %s preview using %s, depth %lu.\n",mode==2?"screen":"window",usep96?"Picasso96":"CyberGraphX",(unsigned long)depth);
 return 1;
fail:
 fprintf(stderr,"FRF RTG: %s. Rendering continues without preview.\n",reason);
 frf_rtg_close();closed=1;return 0;
}
int frf_rtg_events(void){
 struct IntuiMessage *m;
 if(!win)return 0;
 while((m=(struct IntuiMessage*)GetMsg(win->UserPort))){
 ULONG cls=m->Class;UWORD code=m->Code;
 ReplyMsg((struct Message*)m);
 if(cls==IDCMP_CLOSEWINDOW||(cls==IDCMP_RAWKEY&&code==0x45)){closed=1;}
 if(cls==IDCMP_RAWKEY){
  if(code==0x19 && pending_command!=3)pending_command=1; /* P */
  if(code==0x13 && pending_command!=3)pending_command=2; /* R */
  if(code==0x33)pending_command=3; /* C */
 }
 if(cls==IDCMP_REFRESHWINDOW){BeginRefresh(win);EndRefresh(win,TRUE);}
 }
 if(closed)frf_rtg_close();
 return !closed;
}
void frf_rtg_draw(const unsigned char *rgba,unsigned sw,unsigned sh){
 unsigned iw,ih,w,h,x,y,dx,dy;size_t need;unsigned char *q;
 if(!win||!rgba||!sw||!sh)return;
 iw=win->Width-win->BorderLeft-win->BorderRight;
 ih=win->Height-win->BorderTop-win->BorderBottom;
 if(!iw||!ih||iw>8192||ih>8192)return;
 w=iw;h=(unsigned long)sh*w/sw;
 if(h>ih){h=ih;w=(unsigned long)sw*h/sh;}
 if(!w||!h||w>10922)return;
 need=(size_t)w*h*3;
 if(need>capacity){q=realloc(scaled,need);if(!q)return;scaled=q;capacity=need;}
 for(y=0;y<h;y++){
 const unsigned char *row=rgba+(size_t)(y*sh/h)*sw*4;
 q=scaled+(size_t)y*w*3;
 for(x=0;x<w;x++){const unsigned char *p=row+(x*sw/w)*4;*q++=p[0];*q++=p[1];*q++=p[2];}
 }
 dx=win->BorderLeft+(iw-w)/2;dy=win->BorderTop+(ih-h)/2;
 SetAPen(win->RPort,0);
 if(dx>win->BorderLeft){RectFill(win->RPort,win->BorderLeft,win->BorderTop,dx-1,win->BorderTop+ih-1);RectFill(win->RPort,dx+w,win->BorderTop,win->BorderLeft+iw-1,win->BorderTop+ih-1);}
 if(dy>win->BorderTop){RectFill(win->RPort,win->BorderLeft,win->BorderTop,win->BorderLeft+iw-1,dy-1);RectFill(win->RPort,win->BorderLeft,dy+h,win->BorderLeft+iw-1,win->BorderTop+ih-1);}
 if(usep96){struct RenderInfo ri;memset(&ri,0,sizeof(ri));ri.Memory=scaled;ri.BytesPerRow=w*3;ri.RGBFormat=RGBFB_R8G8B8;p96WritePixelArray(&ri,0,0,win->RPort,dx,dy,w,h);}
 else WritePixelArray(scaled,0,0,w*3,win->RPort,dx,dy,w,h,RECTFMT_RGB);
}
