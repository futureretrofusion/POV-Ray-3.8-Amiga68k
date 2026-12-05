/* SPDX-License-Identifier: AGPL-3.0-or-later */
/* FRF POV-Ray 3.8 native Amiga launcher. */
#include <exec/types.h>
#include <exec/libraries.h>
#include <exec/lists.h>
#include <intuition/intuition.h>
#include <intuition/intuitionbase.h>
#include <graphics/gfxbase.h>
#include <libraries/gadtools.h>
#include <libraries/asl.h>
#include <dos/dos.h>
#include <dos/dostags.h>
#include <proto/exec.h>
#include <proto/dos.h>
#include <proto/intuition.h>
#include <proto/graphics.h>
#include <proto/gadtools.h>
#include <proto/asl.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

struct IntuitionBase *IntuitionBase;
struct GfxBase *GfxBase;
struct Library *GadToolsBase,*AslBase;
static struct Screen *screen;
static struct Window *win;
static struct Gadget *glist,*last,*gad[32];
static APTR vi;
static struct TextAttr font={"topaz.font",8,0,0};
static char base[512],scene[512]="test.pov",output[512]="test.png",includes[512]="include";
static char status[100]="Ready. Choose a scene and press Render.";
static char marker[100],scriptname[100],jobbase[100],jobini[128],laststate[40];
static ULONG serial;
static BOOL active=FALSE;
enum {SCENE=1,OPENSCENE,OUTPUT,OPENOUT,INCLUDES,OPENINC,WIDTH,HEIGHT,QUALITY,FORMAT,AA,ALPHA,CONT,THREADS,RENDER,SAVEINI,VIEW,HELP,PRESET,QUIT,ADVANCED,PREVIEW,PAUSEBTN,RESUMEBTN,CANCELBTN};
static STRPTR formats[]={"PNG","Targa","PPM","BMP","HDR","JPEG",NULL};
static STRPTR qualities[]={"0","1","2","3","4","5","6","7","8","9",NULL};
static STRPTR presets[]={"Custom","320 x 240","640 x 480","800 x 600","1280 x 720","1920 x 1080",NULL};
static int format=0,quality=9,preset=0,preview=1;
static STRPTR previews[]={"Off","RTG window","RTG screen",NULL};
struct Setting { const char *key,*type; char value[256]; };
static struct Setting settingsTable[]={
 {"All_Console","Bool",""},
 {"All_File","UCS2String",""},
 {"Antialias","Bool",""},
 {"Antialias_Confidence","Float",""},
 {"Antialias_Depth","Int",""},
 {"Antialias_Gamma","Float",""},
 {"Antialias_Threshold","Float",""},
 {"Append_File","Bool",""},
 {"Bits_Per_Color","Int",""},
 {"Bits_Per_Colour","Int",""},
 {"Bounding","Bool",""},
 {"Bounding_Method","Int",""},
 {"Bounding_Threshold","Int",""},
 {"BSP_BaseAccessCost","Float",""},
 {"BSP_ChildAccessCost","Float",""},
 {"BSP_ISectCost","Float",""},
 {"BSP_MaxDepth","Int",""},
 {"BSP_MissChance","Float",""},
 {"Builtin_Includes","Bool",""},
 {"Clock","Float",""},
 {"Clockless_Animation","Bool",""},
 {"Compression","Int",""},
 {"Continue_Trace","Bool",""},
 {"Create_Continue_Trace_Log","Bool",""},
 {"Create_Ini","UCS2String",""},
 {"Cyclic_Animation","Bool",""},
 {"Debug_Console","Bool",""},
 {"Debug_File","UCS2String",""},
 {"Declare","Special",""},
 {"Display","Bool",""},
 {"Display_Gamma","Special",""},
 {"Dither","Bool",""},
 {"Dither_Method","Special",""},
 {"Draw_Vistas","Bool",""},
 {"End_Column","Float",""},
 {"End_Row","Float",""},
 {"Fatal_Console","Bool",""},
 {"Fatal_Error_Command","Special",""},
 {"Fatal_Error_Return","Special",""},
 {"Fatal_File","UCS2String",""},
 {"Field_Render","Bool",""},
 {"File_Gamma","Special",""},
 {"Final_Clock","Float",""},
 {"Final_Frame","Int",""},
 {"Frame_Step","Int",""},
 {"Grayscale_Output","Bool",""},
 {"Greyscale_Output","Bool",""},
 {"Height","Int",""},
 {"High_Reproducibility","Bool",""},
 {"Initial_Clock","Float",""},
 {"Initial_Frame","Int",""},
 {"Input_File_Name","UCS2String",""},
 {"Include_Header","UCS2String",""},
 {"Include_Ini","Special",""},
 {"Jitter_Amount","Float",""},
 {"Jitter","Bool",""},
 {"Library_Path","Special",""},
 {"Light_Buffer","Bool",""},
 {"Max_Image_Buffer_Memory","Int",""},
 {"Odd_Field","Bool",""},
 {"Output_Alpha","Bool",""},
 {"Output_File_Name","UCS2String",""},
 {"Output_File_Type","Special",""},
 {"Output_To_File","Bool",""},
 {"Palette","Special",""},
 {"Pause_When_Done","Bool",""},
 {"Post_Frame_Command","Special",""},
 {"Post_Frame_Return","Special",""},
 {"Post_Scene_Command","Special",""},
 {"Post_Scene_Return","Special",""},
 {"Preview_End_Size","Int",""},
 {"Preview_Start_Size","Int",""},
 {"Pre_Frame_Command","Special",""},
 {"Pre_Frame_Return","Special",""},
 {"Pre_Scene_Command","Special",""},
 {"Pre_Scene_Return","Special",""},
 {"Quality","Int",""},
 {"Radiosity_File_Name","UCS2String",""},
 {"Radiosity_From_File","Bool",""},
 {"Radiosity_To_File","Bool",""},
 {"Radiosity_Vain_Pretrace","Bool",""},
 {"Real_Time_Raytracing","Bool",""},
 {"Remove_Bounds","Bool",""},
 {"Render_Block_Size","Int",""},
 {"Render_Block_Step","Int",""},
 {"Render_Console","Bool",""},
 {"Render_File","UCS2String",""},
 {"Render_Pattern","Int",""},
 {"Sampling_Method","Int",""},
 {"Shared_Memory_File","UCS2String",""},
 {"Split_Unions","Bool",""},
 {"Start_Column","Float",""},
 {"Start_Row","Float",""},
 {"Statistic_Console","Bool",""},
 {"Statistic_File","UCS2String",""},
 {"Stochastic_Seed","Int",""},
 {"Subset_End_Frame","Float",""},
 {"Subset_Start_Frame","Float",""},
 {"Test_Abort_Count","Int",""},
 {"Test_Abort","Bool",""},
 {"User_Abort_Command","Special",""},
 {"User_Abort_Return","Special",""},
 {"Verbose","Bool",""},
 {"Version","Float",""},
 {"Video_Mode","Special",""},
 {"Vista_Buffer","Bool",""},
 {"Warning_Console","Bool",""},
 {"Warning_File","UCS2String",""},
 {"Warning_Level","Int",""},
 {"Width","Int",""},
 {"Work_Threads","Int",""},
};
#define SETTINGS_N (sizeof(settingsTable)/sizeof(settingsTable[0]))
static BOOL unsupported(const char *k){
 return strstr(k,"_Command")||strstr(k,"_Return")||!strcmp(k,"Shared_Memory_File");
}
static BOOL main_setting(const char *k){
 return !strcmp(k,"Input_File_Name")||!strcmp(k,"Output_File_Name")||!strcmp(k,"Width")||!strcmp(k,"Height")||!strcmp(k,"Quality")||!strcmp(k,"Output_File_Type")||!strcmp(k,"Antialias")||!strcmp(k,"Output_Alpha")||!strcmp(k,"Work_Threads")||!strcmp(k,"Display")||!strcmp(k,"Library_Path");
}

static struct Gadget *make(ULONG kind,int id,int x,int y,int w,int ht,STRPTR name,ULONG flags,struct TagItem *tags){
 struct NewGadget ng={0}; ng.ng_LeftEdge=x;ng.ng_TopEdge=y;ng.ng_Width=w;ng.ng_Height=ht;
 ng.ng_GadgetText=name;ng.ng_TextAttr=&font;ng.ng_GadgetID=id;ng.ng_Flags=flags;ng.ng_VisualInfo=vi;
 if(!last)return NULL;
 last=CreateGadgetA(kind,last,&ng,tags);gad[id]=last;return last;
}
#define TAGS(...) (struct TagItem[]){__VA_ARGS__,{TAG_DONE,0}}
#define BTN(id,x,y,w,t) make(BUTTON_KIND,id,x,y,w,17,t,PLACETEXT_IN,NULL)
#define STR(id,x,y,w,t,v) make(STRING_KIND,id,x,y,w,17,t,PLACETEXT_LEFT,TAGS({GTST_String,(ULONG)(v)},{GTST_MaxChars,511}))
#define NUM(id,x,y,w,t,v) make(INTEGER_KIND,id,x,y,w,17,t,PLACETEXT_LEFT,TAGS({GTIN_Number,v},{GTIN_MaxChars,5}))
#define CHK(id,x,y,t,v) make(CHECKBOX_KIND,id,x,y,20,15,t,PLACETEXT_RIGHT,TAGS({GTCB_Checked,v}))
static void say(const char *s){
 if(s!=status)snprintf(status,sizeof(status),"%s",s);
 if(win){struct RastPort *r=win->RPort;SetAPen(r,0);RectFill(r,12,220,win->Width-13,237);
 SetAPen(r,1);Move(r,15,232);Text(r,status,strlen(status));}
}
static void refresh(void){
 GT_BeginRefresh(win); GT_EndRefresh(win,TRUE); say(status);
}
static const char *str(int id){return ((struct StringInfo *)gad[id]->SpecialInfo)->Buffer;}
static LONG num(int id){return ((struct StringInfo *)gad[id]->SpecialInfo)->LongInt;}
static BOOL checked(int id){return (gad[id]->Flags&GFLG_SELECTED)!=0;}
static BOOL valid(const char *s){return s&&*s&&!strpbrk(s,"\"*\n\r");}
static void setstr(int id,const char *s){GT_SetGadgetAttrs(gad[id],win,NULL,GTST_String,(ULONG)s,TAG_DONE);}
static void setnum(int id,LONG v){GT_SetGadgetAttrs(gad[id],win,NULL,GTIN_Number,v,TAG_DONE);}
static void browse(int id,BOOL save,BOOL drawer){
 struct FileRequester *fr=AllocAslRequestTags(ASL_FileRequest,ASLFR_Window,(ULONG)win,
 ASLFR_DoSaveMode,save,ASLFR_DrawersOnly,drawer,ASLFR_TitleText,(ULONG)(drawer?"Select include drawer":save?"Select output image":"Select POV scene"),TAG_DONE);
 if(fr){
 if(AslRequestTags(fr,TAG_DONE)){
 char path[512];snprintf(path,sizeof(path),"%s",fr->fr_Drawer);
 if(drawer||AddPart(path,fr->fr_File,sizeof(path)))setstr(id,path);
 }
 FreeAslRequest(fr);}
}
static BOOL settings(void){
 snprintf(scene,sizeof(scene),"%s",str(SCENE));snprintf(output,sizeof(output),"%s",str(OUTPUT));
 snprintf(includes,sizeof(includes),"%s",str(INCLUDES));
 if(!valid(scene)||!valid(output)||(includes[0]&&!valid(includes))||num(WIDTH)<1||num(WIDTH)>8192||num(HEIGHT)<1||num(HEIGHT)>8192||num(THREADS)<1||num(THREADS)>16){say("Invalid paths, size or thread count.");return FALSE;}
 return TRUE;
}
static BOOL writeini(const char *path){
 FILE *f=fopen(path,"w");if(!f)return FALSE;
 fprintf(f,"Input_File_Name=\"%s\"\nOutput_File_Name=\"%s\"\nWidth=%ld\nHeight=%ld\nQuality=%d\nOutput_File_Type=%c\nAntialias=%s\nAntialias_Threshold=0.1\nOutput_Alpha=%s\nContinue_Trace=%s\nWork_Threads=%ld\nDisplay=%s\nPause_When_Done=%s\nVerbose=On\n",scene,output,(long)num(WIDTH),(long)num(HEIGHT),quality,"NTPBHJ"[format],checked(AA)?"On":"Off",checked(ALPHA)?"On":"Off","Off",(long)num(THREADS),preview?"On":"Off",preview?"On":"Off");
 if(includes[0])fprintf(f,"Library_Path=\"%s\"\n",includes);
 for(unsigned i=0;i<SETTINGS_N;i++){
  struct Setting *a=&settingsTable[i];
  if(a->value[0]&&!main_setting(a->key)&&!unsupported(a->key))fprintf(f,"%s=%s\n",a->key,a->value);
 }
 return fclose(f)==0;
}
static void controlbuttons(void){
 if(!win)return;
 GT_SetGadgetAttrs(gad[RENDER],win,NULL,GA_Disabled,active,TAG_DONE);
 GT_SetGadgetAttrs(gad[PAUSEBTN],win,NULL,GA_Disabled,!active||!strcmp(laststate,"PAUSED")||!strcmp(laststate,"PREVIEW")||!strcmp(laststate,"CANCELLING")||!strcmp(laststate,"PAUSING"),TAG_DONE);
 GT_SetGadgetAttrs(gad[RESUMEBTN],win,NULL,GA_Disabled,!active||(!strstr(laststate,"PAUS")&&strcmp(laststate,"PREVIEW")),TAG_DONE);
 GT_SetGadgetAttrs(gad[CANCELBTN],win,NULL,GA_Disabled,!active||!strcmp(laststate,"CANCELLING"),TAG_DONE);
}
static void jobfile(char *dst,size_t n,const char *suffix){snprintf(dst,n,"%s%s",jobbase,suffix);}
static void cleanupjob(void){
 char path[128];const char *suffixes[]={".pause",".resume",".cancel",".state",".tmp",NULL};
 for(int i=0;suffixes[i];i++){jobfile(path,sizeof(path),suffixes[i]);DeleteFile(path);}
 DeleteFile(jobini);DeleteFile(scriptname);
}
static void requestcontrol(const char *suffix,const char *msg){
 char path[128],tmp[128],opposite[128];FILE *f;
 if(!active)return;
 if(!strcmp(laststate,"CANCELLING"))return;
 jobfile(path,sizeof(path),suffix);jobfile(tmp,sizeof(tmp),".tmp");
 if(!strcmp(suffix,".pause")){jobfile(opposite,sizeof(opposite),".resume");DeleteFile(opposite);}
 if(!strcmp(suffix,".resume")){jobfile(opposite,sizeof(opposite),".pause");DeleteFile(opposite);}
 {BPTR l=Lock(path,ACCESS_READ);if(l){UnLock(l);say(msg);return;}}
 f=fopen(tmp,"w");if(!f){say("Cannot send render command.");return;}
 fputs("1\n",f);if(fclose(f)!=0||!Rename(tmp,path)){DeleteFile(tmp);say("Cannot send render command.");return;}
 say(msg);
}
static void launch(void){
 char command[180],engine[512];
 FILE *f; BPTR in,out; LONG rc;
 if(active){say("A render is already running.");return;}
 if(!settings())return;
 snprintf(engine,sizeof(engine),"%s",base);
 if(!AddPart(engine,"POVRay.68k",sizeof(engine))||!valid(engine)){say("Invalid renderer path.");return;}
 {BPTR lk=Lock(engine,ACCESS_READ);if(!lk){say("POVRay.68k missing beside GUI.");return;}UnLock(lk);}
 ++serial;
 snprintf(jobbase,sizeof(jobbase),"T:FRFPOV_%08lx_%lu",(unsigned long)FindTask(NULL),(unsigned long)serial);
 jobfile(jobini,sizeof(jobini),".ini");
 snprintf(marker,sizeof(marker),"T:FRFPOV_%08lx_%lu.done",(unsigned long)FindTask(NULL),(unsigned long)serial);
 snprintf(scriptname,sizeof(scriptname),"T:FRFPOV_%08lx_%lu.run",(unsigned long)FindTask(NULL),(unsigned long)serial);
 DeleteFile(marker);cleanupjob();
 if(!writeini(jobini)){say("Could not write temporary INI.");return;}
 f=fopen(scriptname,"w");if(!f){say("Could not write render script.");return;}
 fprintf(f,"FailAt 21\nStack 1048576\n\"%s\" \"%s\" %s --frf-control=%s\nEcho \"$RC\" >\"%s\"\n",engine,jobini,preview==2?"--frf-preview=screen":preview==1?"--frf-preview=window":"--frf-preview=off",jobbase,marker);
 if(fclose(f)){say("Could not close render script.");return;}
 in=Open("NIL:",MODE_OLDFILE);out=Open("CON:0/0/640/180/POV-Ray Render Log/AUTO/CLOSE/WAIT",MODE_NEWFILE);
 if(!in||!out){if(in)Close(in);if(out)Close(out);say("Cannot open render console.");return;}
 snprintf(command,sizeof(command),"Execute \"%s\"",scriptname);
 rc=SystemTags(command,SYS_Input,in,SYS_Output,out,SYS_Asynch,TRUE,TAG_DONE);
 if(rc!=0){Close(in);Close(out);say("Could not start renderer.");return;}
 active=TRUE;strcpy(laststate,"STARTING");controlbuttons();say("Starting render...");
}
static void poll(void){
 if(!active)return;
 FILE *f=fopen(marker,"r");
 if(f){char b[32];if(fgets(b,sizeof(b),f)&&strchr(b,'\n')){LONG rc=atol(b);fclose(f);active=FALSE;DeleteFile(marker);cleanupjob();controlbuttons();say(rc==0?"Render finished. Click View image.":rc==2?"Render cancelled.":"Renderer returned an error; see console.");return;}fclose(f);}
 char path[128],b[40];jobfile(path,sizeof(path),".state");f=fopen(path,"r");
 if(f){if(fgets(b,sizeof(b),f)&&strchr(b,'\n')){
  b[strcspn(b,"\r\n")]=0;
  if(strcmp(b,laststate)){
   const char *msg=NULL;
   if(!strcmp(b,"STARTING"))msg="Starting render...";
   else if(!strcmp(b,"RENDERING"))msg="Rendering. Pause or Cancel available.";
   else if(!strcmp(b,"PAUSING"))msg="Pause requested; waiting for renderer...";
   else if(!strcmp(b,"PAUSED"))msg="Paused. Click Resume to continue.";
   else if(!strcmp(b,"RESUMING"))msg="Resume requested...";
   else if(!strcmp(b,"PREVIEW"))msg="Frame complete. Resume closes/advances preview.";
   else if(!strcmp(b,"CANCELLING"))msg="Cancelling safely; waiting for renderer...";
   else if(!strcmp(b,"FINISHED"))msg="Render finished; closing renderer...";
   else if(!strcmp(b,"CANCELLED"))msg="Render cancelled; closing renderer...";
   else if(!strcmp(b,"ERROR"))msg="Renderer error; see console.";
   if(msg){strcpy(laststate,b);controlbuttons();say(msg);}
  }
 }fclose(f);}
}
static void saveini(void){
 struct FileRequester *fr;char path[512];
 if(!settings())return;
 fr=AllocAslRequestTags(ASL_FileRequest,ASLFR_Window,(ULONG)win,ASLFR_DoSaveMode,TRUE,ASLFR_InitialFile,(ULONG)"render.ini",TAG_DONE);
 if(fr){if(AslRequestTags(fr,TAG_DONE)){snprintf(path,sizeof(path),"%s",fr->fr_Drawer);if(AddPart(path,fr->fr_File,sizeof(path)))say(writeini(path)?"Render settings saved.":"Could not save settings.");}FreeAslRequest(fr);}
}
static void view(void){
 char cmd[640];const char *path=str(OUTPUT);BPTR in,out,lk;
 if(!valid(path)){say("Invalid image path.");return;}
 lk=Lock(path,ACCESS_READ);if(!lk){say("Output image does not exist yet.");return;}UnLock(lk);
 snprintf(cmd,sizeof(cmd),"SYS:Utilities/MultiView \"%s\"",path);
 in=Open("NIL:",MODE_OLDFILE);out=Open("NIL:",MODE_NEWFILE);
 if(!in||!out){if(in)Close(in);if(out)Close(out);return;}
 if(SystemTags(cmd,SYS_Input,in,SYS_Output,out,SYS_Asynch,TRUE,TAG_DONE)==-1){Close(in);Close(out);say("Cannot launch MultiView.");}
}

static void advanced(void){
 static struct List list;static struct Node nodes[SETTINGS_N];static char labels[SETTINGS_N][80];struct Gadget *head=NULL,*g,*lv,*val;struct Window *aw=NULL;struct NewGadget ng={0};int selected=0;BOOL quit=FALSE;
 memset(&list,0,sizeof(list));list.lh_Head=(struct Node*)&list.lh_Tail;list.lh_TailPred=(struct Node*)&list.lh_Head;
 for(unsigned i=0;i<SETTINGS_N;i++){
  struct Setting *a=&settingsTable[i];
  snprintf(labels[i],sizeof(labels[i]),"%c %s [%s]%s",a->value[0]?'*':' ',a->key,a->type,unsupported(a->key)?" (unavailable)":main_setting(a->key)?" (main)":"");
  memset(&nodes[i],0,sizeof(nodes[i]));nodes[i].ln_Name=(STRPTR)labels[i];AddTail(&list,&nodes[i]);
 }
 g=CreateContext(&head);if(!g)return;
 ng.ng_VisualInfo=vi;ng.ng_TextAttr=&font;ng.ng_LeftEdge=12;ng.ng_TopEdge=22;ng.ng_Width=590;ng.ng_Height=122;ng.ng_GadgetID=101;
 lv=g=CreateGadget(LISTVIEW_KIND,g,&ng,GTLV_Labels,(ULONG)&list,GTLV_ShowSelected,0,GTLV_Selected,0,TAG_DONE);
 if(!g)goto out;
 ng.ng_LeftEdge=65;ng.ng_TopEdge=151;ng.ng_Width=537;ng.ng_Height=18;ng.ng_GadgetID=102;ng.ng_GadgetText=(STRPTR)"Value";ng.ng_Flags=PLACETEXT_LEFT;
 val=g=CreateGadget(STRING_KIND,g,&ng,GTST_MaxChars,255,GTST_String,(ULONG)settingsTable[0].value,TAG_DONE);
 if(!g)goto out;
 ng.ng_TopEdge=178;ng.ng_Width=175;ng.ng_LeftEdge=12;ng.ng_GadgetID=103;ng.ng_GadgetText=(STRPTR)"Set override";ng.ng_Flags=PLACETEXT_IN;
 g=CreateGadget(BUTTON_KIND,g,&ng,TAG_DONE);if(!g)goto out;
 ng.ng_LeftEdge=200;ng.ng_GadgetID=104;ng.ng_GadgetText=(STRPTR)"Use default";g=CreateGadget(BUTTON_KIND,g,&ng,TAG_DONE);if(!g)goto out;
 ng.ng_LeftEdge=390;ng.ng_Width=212;ng.ng_GadgetID=105;ng.ng_GadgetText=(STRPTR)"Done";g=CreateGadget(BUTTON_KIND,g,&ng,TAG_DONE);if(!g)goto out;
 aw=OpenWindowTags(NULL,WA_PubScreen,(ULONG)screen,WA_Title,(ULONG)"POV-Ray 3.8 Advanced Settings (* = override)",WA_Width,620,WA_Height,216,WA_Left,0,WA_Top,screen->BarHeight+2,WA_DragBar,TRUE,WA_DepthGadget,TRUE,WA_CloseGadget,TRUE,WA_Activate,TRUE,WA_SmartRefresh,TRUE,WA_Gadgets,(ULONG)head,WA_IDCMP,IDCMP_CLOSEWINDOW|IDCMP_GADGETUP|IDCMP_REFRESHWINDOW,TAG_DONE);
 if(!aw)goto out;
 GT_RefreshWindow(aw,NULL);
 while(!quit){
  struct IntuiMessage *m;Wait(1UL<<aw->UserPort->mp_SigBit);
  while((m=GT_GetIMsg(aw->UserPort))){
   ULONG cls=m->Class;UWORD code=m->Code;int id=cls==IDCMP_GADGETUP?((struct Gadget*)m->IAddress)->GadgetID:0;
   GT_ReplyIMsg(m);
   if(cls==IDCMP_CLOSEWINDOW||id==105){quit=TRUE;continue;}
   if(cls==IDCMP_REFRESHWINDOW){GT_BeginRefresh(aw);GT_EndRefresh(aw,TRUE);}
   if(id==101&&code<SETTINGS_N){selected=code;GT_SetGadgetAttrs(val,aw,NULL,GTST_String,(ULONG)settingsTable[selected].value,TAG_DONE);}
   if(id==103||id==104){
    struct Setting *a=&settingsTable[selected];const char *v=((struct StringInfo*)val->SpecialInfo)->Buffer;
    if(unsupported(a->key)||main_setting(a->key)){
     struct EasyStruct es={sizeof(es),0,(STRPTR)"Setting",(STRPTR)"This setting is controlled by the main window\nor is unavailable in this port.",(STRPTR)"OK"};EasyRequestArgs(aw,&es,NULL,NULL);
    }else if(id==104||!strpbrk(v,"\r\n")){
     if(id==104)a->value[0]=0;else snprintf(a->value,sizeof(a->value),"%s",v);
     GT_SetGadgetAttrs(lv,aw,NULL,GTLV_Labels,~0UL,TAG_DONE);
     labels[selected][0]=a->value[0]?'*':' ';
     GT_SetGadgetAttrs(lv,aw,NULL,GTLV_Labels,(ULONG)&list,GTLV_Selected,selected,TAG_DONE);
     GT_SetGadgetAttrs(val,aw,NULL,GTST_String,(ULONG)a->value,TAG_DONE);
    }
   }
  }
 }
out:
 if(aw)CloseWindow(aw);if(head)FreeGadgets(head);
}

int main(void){
 BPTR dir=GetProgramDir(),old=0,lock=0;BOOL done=FALSE;int rc=20;
 if(dir){lock=DupLock(dir);if(lock){old=CurrentDir(lock);NameFromLock(lock,base,sizeof(base));}}
 if(!base[0])strcpy(base,"PROGDIR:");
 IntuitionBase=(struct IntuitionBase*)OpenLibrary("intuition.library",37);
 GfxBase=(struct GfxBase*)OpenLibrary("graphics.library",37);
 GadToolsBase=OpenLibrary("gadtools.library",37);AslBase=OpenLibrary("asl.library",37);
 if(!IntuitionBase||!GfxBase||!GadToolsBase||!AslBase)goto end;
 screen=LockPubScreen(NULL);if(!screen)goto end;
 if(screen->Width<620||screen->Height<256)goto end;
 vi=GetVisualInfo(screen,TAG_DONE);if(!vi)goto end;
 last=CreateContext(&glist);
 STR(SCENE,93,18,427,"Scene",scene);BTN(OPENSCENE,525,18,76,"Browse");
 STR(OUTPUT,93,40,427,"Output",output);BTN(OPENOUT,525,40,76,"Browse");
 STR(INCLUDES,93,62,427,"Includes",includes);BTN(OPENINC,525,62,76,"Drawer");
 make(CYCLE_KIND,PRESET,93,87,178,17,"Size preset",PLACETEXT_LEFT,TAGS({GTCY_Labels,(ULONG)presets},{GTCY_Active,0}));
 NUM(WIDTH,334,87,70,"Width",320);NUM(HEIGHT,475,87,72,"Height",240);
 make(CYCLE_KIND,QUALITY,93,110,100,17,"Quality",PLACETEXT_LEFT,TAGS({GTCY_Labels,(ULONG)qualities},{GTCY_Active,9}));
 make(CYCLE_KIND,FORMAT,293,110,126,17,"Format",PLACETEXT_LEFT,TAGS({GTCY_Labels,(ULONG)formats},{GTCY_Active,0}));
 NUM(THREADS,512,110,42,"Threads",1);
 CHK(AA,95,137,"Antialias",TRUE);CHK(ALPHA,265,137,"Alpha channel",FALSE);make(CYCLE_KIND,PREVIEW,465,137,136,17,"Preview",PLACETEXT_LEFT,TAGS({GTCY_Labels,(ULONG)previews},{GTCY_Active,1}));
 BTN(RENDER,15,166,125,"Render");BTN(SAVEINI,147,166,109,"Save INI");BTN(VIEW,263,166,112,"View image");BTN(HELP,382,166,104,"Help");BTN(ADVANCED,493,166,108,"Settings...");
 BTN(PAUSEBTN,15,191,186,"Pause");BTN(RESUMEBTN,212,191,186,"Resume");BTN(CANCELBTN,409,191,192,"Cancel render");
 if(!last)goto end;
 win=OpenWindowTags(NULL,WA_PubScreen,(ULONG)screen,WA_Title,(ULONG)"FRF POV-Ray 3.8 - Render Control",WA_Width,620,WA_Height,244,WA_Left,0,WA_Top,screen->BarHeight+1,WA_CloseGadget,TRUE,WA_DepthGadget,TRUE,WA_DragBar,TRUE,WA_Activate,TRUE,WA_SmartRefresh,TRUE,WA_Gadgets,(ULONG)glist,WA_IDCMP,IDCMP_CLOSEWINDOW|IDCMP_GADGETUP|IDCMP_REFRESHWINDOW|IDCMP_INTUITICKS,TAG_DONE);
 if(!win)goto end;
 GT_RefreshWindow(win,NULL);controlbuttons();say("Ready. Choose a scene and press Render.");
 while(!done){struct IntuiMessage *m;Wait(1UL<<win->UserPort->mp_SigBit);
 while((m=GT_GetIMsg(win->UserPort))){ULONG cls=m->Class;UWORD code=m->Code;int id=cls==IDCMP_GADGETUP?((struct Gadget*)m->IAddress)->GadgetID:0;GT_ReplyIMsg(m);
 if(cls==IDCMP_REFRESHWINDOW)refresh();
 else if(cls==IDCMP_INTUITICKS)poll();
 else if(cls==IDCMP_CLOSEWINDOW||id==QUIT){if(active)say("Render active. Click Cancel render first.");else done=TRUE;}
 else switch(id){
 case OPENSCENE:browse(SCENE,FALSE,FALSE);break;
 case OPENOUT:browse(OUTPUT,TRUE,FALSE);break;
 case OPENINC:browse(INCLUDES,FALSE,TRUE);break;
 case PREVIEW:preview=code;break;case ADVANCED:if(!active)advanced();else say("Settings available after render finishes.");break;case FORMAT:format=code;break;case QUALITY:quality=code;break;
 case PRESET:{static const int widths[]={0,320,640,800,1280,1920},heights[]={0,240,480,600,720,1080};preset=code;if(preset>0&&preset<6){setnum(WIDTH,widths[preset]);setnum(HEIGHT,heights[preset]);}break;}
 case PAUSEBTN:requestcontrol(".pause","Pause requested...");break;case RESUMEBTN:requestcontrol(".resume","Resume requested...");break;case CANCELBTN:requestcontrol(".cancel","Cancel requested...");break;case RENDER:launch();break;case SAVEINI:saveini();break;case VIEW:view();break;
 case HELP:{struct EasyStruct es={sizeof(es),0,"POV-Ray 3.8","Choose scene, output, size and quality.\nRender opens a separate progress console.\nSave INI exports settings. View image uses MultiView.\nSee COMMANDS.txt for all switches.\nPNG, TGA, PPM, BMP, HDR and JPEG output. TIFF input.\nSettings: all original INI keys; RTG preview in window or screen.\nPause / Resume / Cancel work during rendering.\nRTG: P pause, R resume, C cancel, Esc hides preview.","OK"};EasyRequestArgs(win,&es,NULL,NULL);break;}
 }
 }}rc=0;
end:
 if(win)CloseWindow(win);if(glist)FreeGadgets(glist);if(vi)FreeVisualInfo(vi);if(screen)UnlockPubScreen(NULL,screen);
 if(AslBase)CloseLibrary(AslBase);if(GadToolsBase)CloseLibrary(GadToolsBase);if(GfxBase)CloseLibrary((struct Library*)GfxBase);if(IntuitionBase)CloseLibrary((struct Library*)IntuitionBase);
 if(lock){CurrentDir(old);UnLock(lock);}return rc;
}
