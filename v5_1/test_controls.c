#include "controls.h"
#include <assert.h>
#include <stdio.h>
int main(void) {
    YfmControls c;
    const uint32_t chord=YFM_BTN_L3|YFM_BTN_R3;
    yfm_controls_init(&c);
    assert(yfm_controls_sample(&c,chord,1)==YFM_NO_CHANGE);
    assert(yfm_controls_sample(&c,0,1)==YFM_NO_CHANGE);
    assert(yfm_controls_sample(&c,chord,1)==YFM_OPENED);
    assert(yfm_controls_sample(&c,chord,1)==YFM_NO_CHANGE);
    assert(yfm_controls_sample(&c,0,1)==YFM_NO_CHANGE);
    assert(yfm_controls_sample(&c,YFM_BTN_DOWN,1)==YFM_CHANGED && c.menu.selected==1);
    assert(yfm_controls_sample(&c,YFM_BTN_DOWN,1)==YFM_NO_CHANGE);
    assert(yfm_controls_sample(&c,0,1)==YFM_NO_CHANGE);
    assert(yfm_controls_sample(&c,YFM_BTN_CROSS,1)==YFM_CHANGED && c.menu.page==YFM_PLAYER);
    assert(yfm_controls_sample(&c,0,1)==YFM_NO_CHANGE);
    assert(yfm_controls_sample(&c,YFM_BTN_CROSS,1)==YFM_ITEM_PREVIEW);
    assert(yfm_controls_sample(&c,0,1)==YFM_NO_CHANGE);
    assert(yfm_controls_sample(&c,YFM_BTN_CIRCLE,1)==YFM_CHANGED && c.menu.page==YFM_HOME);
    assert(yfm_controls_sample(&c,0,1)==YFM_NO_CHANGE);
    assert(yfm_controls_sample(&c,YFM_BTN_CIRCLE,1)==YFM_CLOSED);
    assert(yfm_controls_sample(&c,chord,1)==YFM_OPENED);
    assert(yfm_controls_sample(&c,0,0)==YFM_CLOSED);
    assert(yfm_controls_sample(&c,chord,1)==YFM_NO_CHANGE);
    yfm_controls_init(&c);
    const uint32_t alternate=YFM_BTN_L1|YFM_BTN_RIGHT;
    assert(yfm_controls_sample(&c,0,1)==YFM_NO_CHANGE);
    assert(yfm_controls_sample(&c,YFM_BTN_L1,1)==YFM_NO_CHANGE);
    assert(yfm_controls_sample(&c,alternate,1)==YFM_OPENED);
    assert(yfm_controls_sample(&c,alternate|chord,1)==YFM_NO_CHANGE);
    assert(yfm_controls_sample(&c,chord,1)==YFM_NO_CHANGE);
    assert(yfm_controls_sample(&c,0,1)==YFM_NO_CHANGE);
    assert(yfm_controls_sample(&c,alternate,1)==YFM_CLOSED);
    puts("V5.1: original and alternate chords, navigation and disconnect tests passed");
    return 0;
}
