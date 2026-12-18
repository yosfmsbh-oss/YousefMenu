#ifndef YFM_CONTROLS_H
#define YFM_CONTROLS_H
#include <stdint.h>
#include "../v4/menu.h"

enum { YFM_BTN_L3=0x2u, YFM_BTN_R3=0x4u, YFM_BTN_UP=0x10u,
       YFM_BTN_DOWN=0x40u, YFM_BTN_RIGHT=0x20u, YFM_BTN_L1=0x400u, YFM_BTN_CIRCLE=0x2000u, YFM_BTN_CROSS=0x4000u };
typedef enum { YFM_NO_CHANGE, YFM_OPENED, YFM_CLOSED, YFM_CHANGED, YFM_ITEM_PREVIEW } YfmEvent;
typedef struct { YfmMenu menu; uint32_t previous; unsigned connected, open; } YfmControls;
void yfm_controls_init(YfmControls *c);
YfmEvent yfm_controls_sample(YfmControls *c, uint32_t buttons, unsigned connected);
#endif
