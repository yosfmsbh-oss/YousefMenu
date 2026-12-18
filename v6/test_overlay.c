#include "overlay.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static void verify(const YfmFrame *f,size_t n) {
    assert(f->count==5+2*n);
    for(size_t i=0;i<f->count;++i) {
        const YfmDraw *d=&f->item[i];
        assert(d->x>=0 && d->y>=0 && d->w>0 && d->h>0);
        assert(d->x+d->w<=1.00001f && d->y+d->h<=1.00001f);
        if(d->kind==YFM_TEXT) assert(d->text && *d->text);
    }
}
int main(void) {
    YfmControls s; YfmFrame f;
    yfm_controls_init(&s);
    assert(yfm_overlay_frame(&s,&f)&&f.count==0);
    assert(yfm_controls_sample(&s,0,1)==YFM_NO_CHANGE);
    assert(yfm_controls_sample(&s,YFM_BTN_L1|YFM_BTN_RIGHT,1)==YFM_OPENED);
    assert(yfm_overlay_frame(&s,&f)); verify(&f,4);
    for(size_t p=0;p<4;++p) {
        s.menu.selected=p;
        assert(yfm_overlay_frame(&s,&f)); verify(&f,4);
        assert(f.item[4+2*p].rgba==0x236e99ff);
        assert(yfm_input(&s.menu,YFM_SELECT)==YFM_NAVIGATED);
        assert(yfm_overlay_frame(&s,&f)); verify(&f,yfm_count(&s.menu));
        assert(yfm_input(&s.menu,YFM_BACK)==YFM_NAVIGATED);
    }
    s.menu.selected=999;
    assert(!yfm_overlay_frame(&s,&f)&&f.count==0);
    s.open=0; assert(yfm_overlay_frame(&s,&f)&&f.count==0);
    assert(!yfm_overlay_frame(&s,NULL));
    puts("V6: menu frame layout, selection, pages, close and bounds passed");
}
