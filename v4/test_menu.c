#include "menu.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void) {
    YfmMenu m;
    yfm_init(&m);
    assert(m.page == YFM_HOME && yfm_count(&m) == 4);
    assert(!strcmp(yfm_label(&m,0),"السيارات"));
    assert(yfm_label(&m,4) == NULL);
    assert(yfm_input(&m,YFM_UP) == YFM_NAVIGATED && m.selected == 3);
    assert(yfm_input(&m,YFM_DOWN) == YFM_NAVIGATED && m.selected == 0);
    for (size_t p=0; p<4; ++p) {
        m.selected=p;
        assert(yfm_input(&m,YFM_SELECT)==YFM_NAVIGATED);
        assert(m.page==(YfmPage)(p+1) && m.selected==0);
        assert(yfm_input(&m,YFM_SELECT)==YFM_PREVIEW_ONLY);
        assert(yfm_input(&m,YFM_UP)==YFM_NAVIGATED && m.selected==yfm_count(&m)-1);
        assert(yfm_input(&m,YFM_SELECT)==YFM_NAVIGATED && m.page==YFM_HOME && m.selected==p);
        assert(yfm_input(&m,YFM_SELECT)==YFM_NAVIGATED);
        assert(yfm_input(&m,YFM_BACK)==YFM_NAVIGATED && m.page==YFM_HOME && m.selected==p);
    }
    m.page=(YfmPage)99;
    assert(yfm_input(&m,YFM_DOWN)==YFM_IGNORED && m.page==YFM_HOME);
    m.selected=(size_t)-1;
    assert(yfm_input(&m,YFM_DOWN)==YFM_NAVIGATED && m.selected==1);
    assert(yfm_input(NULL,YFM_SELECT)==YFM_IGNORED);
    assert(yfm_count(NULL)==0);
    puts("V4 menu model: all navigation assertions passed");
    return 0;
}
