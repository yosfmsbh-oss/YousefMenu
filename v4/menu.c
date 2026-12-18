#include "menu.h"

typedef struct { const char *title; const char *const *items; size_t count; } Page;
#define COUNT(a) (sizeof(a)/sizeof((a)[0]))
static const char *const home[] = {"السيارات", "اللاعب", "الطقس", "الإعدادات"};
static const char *const vehicles[] = {"قائمة السيارات", "ألوان السيارات", "العودة"};
static const char *const player[] = {"معلومات اللاعب", "الملابس", "العودة"};
static const char *const weather[] = {"مشمس", "غائم", "ممطر", "العودة"};
static const char *const settings[] = {"اللغة العربية", "مظهر القائمة", "العودة"};
static const Page pages[] = {
    {"YousefMenu", home, COUNT(home)},
    {"السيارات", vehicles, COUNT(vehicles)},
    {"اللاعب", player, COUNT(player)},
    {"الطقس", weather, COUNT(weather)},
    {"الإعدادات", settings, COUNT(settings)}
};
static int valid(const YfmMenu *m) {
    return m && (unsigned)m->page < (unsigned)YFM_PAGE_COUNT;
}
void yfm_init(YfmMenu *m) {
    if (m) { m->page = YFM_HOME; m->selected = 0; }
}
const char *yfm_title(const YfmMenu *m) {
    return valid(m) ? pages[m->page].title : "";
}
size_t yfm_count(const YfmMenu *m) {
    return valid(m) ? pages[m->page].count : 0;
}
const char *yfm_label(const YfmMenu *m, size_t i) {
    return valid(m) && i < yfm_count(m) ? pages[m->page].items[i] : NULL;
}
static void back(YfmMenu *m) {
    size_t i = (size_t)m->page - 1;
    m->page = YFM_HOME; m->selected = i;
}
YfmResult yfm_input(YfmMenu *m, YfmInput input) {
    if (!m) return YFM_IGNORED;
    if (!valid(m)) { yfm_init(m); return YFM_IGNORED; }
    size_t n = yfm_count(m);
    if (!n) return YFM_IGNORED;
    if (m->selected >= n) m->selected = 0;
    switch(input) {
        case YFM_UP: m->selected = m->selected ? m->selected - 1 : n - 1; return YFM_NAVIGATED;
        case YFM_DOWN: m->selected = (m->selected + 1) % n; return YFM_NAVIGATED;
        case YFM_BACK:
            if (m->page == YFM_HOME) return YFM_IGNORED;
            back(m); return YFM_NAVIGATED;
        case YFM_SELECT:
            if (m->page == YFM_HOME) {
                m->page = (YfmPage)(m->selected + 1); m->selected = 0; return YFM_NAVIGATED;
            }
            if (m->selected == n - 1) { back(m); return YFM_NAVIGATED; }
            return YFM_PREVIEW_ONLY;
        default: return YFM_IGNORED;
    }
}
