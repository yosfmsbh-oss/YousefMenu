#ifndef YFM_OVERLAY_H
#define YFM_OVERLAY_H
#include "../v5_1/controls.h"
#include <stddef.h>
#include <stdint.h>
/* Screen coordinates are normalized, top-left origin. Text is UTF-8 RTL. */
typedef enum { YFM_RECT, YFM_TEXT } YfmDrawKind;
typedef struct { YfmDrawKind kind; float x,y,w,h; uint32_t rgba; const char *text; unsigned rtl; } YfmDraw;
#define YFM_DRAW_MAX 24
typedef struct { size_t count; YfmDraw item[YFM_DRAW_MAX]; } YfmFrame;
/* Called from a verified renderer, not from the controller polling thread.
   Input is an immutable snapshot. No game calls, allocation, or memory patching. */
int yfm_overlay_frame(const YfmControls *state,YfmFrame *out);
#endif
