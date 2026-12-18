#ifndef YFM_MENU_H
#define YFM_MENU_H
#include <stddef.h>

typedef enum { YFM_HOME, YFM_VEHICLES, YFM_PLAYER, YFM_WEATHER, YFM_SETTINGS, YFM_PAGE_COUNT } YfmPage;
typedef enum { YFM_UP, YFM_DOWN, YFM_SELECT, YFM_BACK } YfmInput;
typedef enum { YFM_NAVIGATED, YFM_PREVIEW_ONLY, YFM_IGNORED } YfmResult;
typedef struct { YfmPage page; size_t selected; } YfmMenu;
void yfm_init(YfmMenu *menu);
const char *yfm_title(const YfmMenu *menu);
size_t yfm_count(const YfmMenu *menu);
const char *yfm_label(const YfmMenu *menu, size_t index);
YfmResult yfm_input(YfmMenu *menu, YfmInput input);
#endif
