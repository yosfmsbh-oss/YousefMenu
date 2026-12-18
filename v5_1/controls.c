#include "controls.h"

static unsigned chord_pressed(uint32_t buttons) {
    const uint32_t first=YFM_BTN_L3|YFM_BTN_R3;
    const uint32_t second=YFM_BTN_L1|YFM_BTN_RIGHT;
    return (buttons & first)==first || (buttons & second)==second;
}

void yfm_controls_init(YfmControls *c) {
    yfm_init(&c->menu);
    c->previous=0; c->connected=0; c->open=0;
}
YfmEvent yfm_controls_sample(YfmControls *c, uint32_t buttons, unsigned connected) {
    if (!connected) {
        const unsigned was_open=c->open;
        yfm_controls_init(c);
        return was_open ? YFM_CLOSED : YFM_NO_CHANGE;
    }
    if (!c->connected) {
        c->connected=1; c->previous=buttons;
        return YFM_NO_CHANGE;
    }
    const uint32_t old=c->previous;
    const uint32_t edge=buttons & ~old;
    c->previous=buttons;
    if (chord_pressed(buttons) && !chord_pressed(old)) {
        c->open=!c->open;
        if (c->open) yfm_init(&c->menu);
        return c->open ? YFM_OPENED : YFM_CLOSED;
    }
    if (!c->open || chord_pressed(buttons)) return YFM_NO_CHANGE;
    YfmInput input;
    if (edge & YFM_BTN_CIRCLE) {
        if (c->menu.page==YFM_HOME) { c->open=0; return YFM_CLOSED; }
        input=YFM_BACK;
    } else if (edge & YFM_BTN_CROSS) input=YFM_SELECT;
    else if (edge & YFM_BTN_UP) input=YFM_UP;
    else if (edge & YFM_BTN_DOWN) input=YFM_DOWN;
    else return YFM_NO_CHANGE;
    YfmResult r=yfm_input(&c->menu,input);
    return r==YFM_NAVIGATED ? YFM_CHANGED : r==YFM_PREVIEW_ONLY ? YFM_ITEM_PREVIEW : YFM_NO_CHANGE;
}
