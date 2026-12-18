#include "overlay.h"
static int push(YfmFrame *f,YfmDraw d) {
    if(f->count>=YFM_DRAW_MAX) return 0;
    f->item[f->count++]=d; return 1;
}
static int rect(YfmFrame *f,float x,float y,float w,float h,uint32_t color) {
    return push(f,(YfmDraw){YFM_RECT,x,y,w,h,color,NULL,0});
}
static int text(YfmFrame *f,float x,float y,float w,float h,uint32_t color,const char *s,unsigned rtl) {
    return s && push(f,(YfmDraw){YFM_TEXT,x,y,w,h,color,s,rtl});
}
int yfm_overlay_frame(const YfmControls *s,YfmFrame *f) {
    if(!f) return 0;
    f->count=0;
    if(!s || !s->open) return 1;
    size_t n=yfm_count(&s->menu);
    if(!n || n>6 || s->menu.selected>=n) return 0;
    const float x=.64f,y=.12f,w=.31f,head=.085f,row=.06f,footer=.055f;
    if(!rect(f,x,y,w,head+row*(float)n+footer,0x141b27ef) ||
       !rect(f,x,y,w,head,0x243b59ff) ||
       !text(f,x+.012f,y+.005f,w-.024f,.04f,0xffffffff,"YousefMenu V6",0) ||
       !text(f,x+.012f,y+.045f,w-.024f,.035f,0xe6eaf0ff,yfm_title(&s->menu),s->menu.page!=YFM_HOME)) goto fail;
    for(size_t i=0;i<n;++i) {
        float ry=y+head+row*(float)i;
        if(!rect(f,x,ry,w,row,i==s->menu.selected?0x236e99ff:0x1b2535f0) ||
           !text(f,x+.012f,ry+.006f,w-.024f,row-.012f,0xffffffff,yfm_label(&s->menu,i),1)) goto fail;
    }
    if(!text(f,x+.012f,y+head+row*(float)n,w-.024f,footer,0xc0cbd8ff,"اختيار / رجوع",1)) goto fail;
    return 1;
fail:
    f->count=0; return 0;
}
