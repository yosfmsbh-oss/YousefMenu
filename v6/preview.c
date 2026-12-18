#include "overlay.h"
#include <stdio.h>
/* Host-only SVG snapshot of the same draw commands that a future
   verified PS4 renderer would consume. Browser performs Arabic shaping. */
static void xml(const char *s) {
    for(;*s;++s) switch(*s) {
        case '&': fputs("&amp;",stdout); break;
        case '<': fputs("&lt;",stdout); break;
        case '>': fputs("&gt;",stdout); break;
        default: putchar((unsigned char)*s);
    }
}
int main(void) {
    YfmControls s; YfmFrame f;
    yfm_controls_init(&s); s.open=1;
    if(!yfm_overlay_frame(&s,&f)) return 1;
    puts("<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"1280\" height=\"720\" viewBox=\"0 0 1280 720\"><rect width=\"1280\" height=\"720\" fill=\"#10151d\"/>");
    for(size_t i=0;i<f.count;++i) {
        const YfmDraw *d=&f.item[i];
        unsigned rgb=d->rgba>>8;
        double alpha=(d->rgba&255)/255.0;
        if(d->kind==YFM_RECT) printf("<rect x=\"%.2f\" y=\"%.2f\" width=\"%.2f\" height=\"%.2f\" fill=\"#%06x\" opacity=\"%.3f\"/>\n",d->x*1280.,d->y*720.,d->w*1280.,d->h*720.,rgb,alpha);
        else {
            printf("<text x=\"%.2f\" y=\"%.2f\" font-family=\"Arial, sans-serif\" font-size=\"%.2f\" fill=\"#%06x\" direction=\"%s\" text-anchor=\"start\" dominant-baseline=\"middle\">", (d->x+(d->rtl?d->w:0))*1280.,(d->y+d->h*.5)*720.,d->h*720.*.67,rgb,d->rtl?"rtl":"ltr");
            xml(d->text); puts("</text>");
        }
    }
    puts("</svg>");
    return 0;
}
