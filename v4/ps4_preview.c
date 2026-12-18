/* V4 preview: known V3 loader ABI plus portable menu model.
 * One system notification only; no hooks, game natives, threads or game memory changes.
 */
#include <stddef.h>
#include <stdint.h>
#include <orbis/libkernel.h>
#include "menu.h"
#define PUBLIC __attribute__((used, visibility("default")))
#define HIDDEN __attribute__((visibility("hidden")))

PUBLIC const char *g_pluginName = "YousefMenu_V4_Preview";
PUBLIC const char *g_pluginDesc = "Arabic menu model and notification preview";
PUBLIC const char *g_pluginAuth = "YousefMenu";
PUBLIC uint32_t g_pluginVersion = 0x00000400;

static volatile unsigned module_seen;
static unsigned displayed;

static size_t length(const char *s) {
    size_t n = 0;
    while (s[n]) ++n;
    return n;
}
static void marker(const char *msg) {
    int fd = sceKernelOpen("/data/YousefMenu-V4-preview.log", 0x0001 | 0x0008 | 0x0200, 0666);
    if (fd < 0) return;
    (void)sceKernelWrite(fd, msg, length(msg));
    (void)sceKernelClose(fd);
}
static int append(char *dst, size_t cap, size_t *used, const char *src) {
    size_t n = length(src);
    if (*used >= cap || n >= cap - *used) return 0;
    for (size_t i = 0; i < n; ++i) dst[(*used)++] = src[i];
    dst[*used] = 0;
    return 1;
}
static int check_model(YfmMenu *m) {
    yfm_init(m);
    if (yfm_count(m) != 4) return 0;
    for (size_t i = 0; i < 4; ++i) {
        if (m->page != YFM_HOME || m->selected != i || !yfm_label(m,i)) return 0;
        if (yfm_input(m,YFM_SELECT) != YFM_NAVIGATED || yfm_count(m) < 2) return 0;
        if (yfm_input(m,YFM_BACK) != YFM_NAVIGATED || m->selected != i) return 0;
        if (yfm_input(m,YFM_DOWN) != YFM_NAVIGATED) return 0;
    }
    return m->page == YFM_HOME && m->selected == 0;
}
static void preview(const YfmMenu *m) {
    OrbisNotificationRequest req = {0};
    req.type = NotificationRequest;
    req.targetId = -1;
    req.useIconImageUri = 1;
    size_t used = 0, icon = 0;
    if (!append(req.iconUri, sizeof(req.iconUri), &icon, "cxml://psnotification/tex_icon_system")) return;
    if (!append(req.message, sizeof(req.message), &used, yfm_title(m))) return;
    if (!append(req.message, sizeof(req.message), &used, " V4 | ")) return;
    for (size_t i = 0; i < yfm_count(m); ++i) {
        if (i && !append(req.message,sizeof(req.message),&used," | ")) return;
        const char *item = yfm_label(m,i);
        if (!item || !append(req.message,sizeof(req.message),&used,item)) return;
    }
    marker("V4 preview: requesting system notification\n");
    int rc = sceKernelSendNotificationRequest(0, &req, sizeof(req), 0);
    marker(rc >= 0 ? "V4 preview: notification accepted\n" : "V4 preview: notification failed\n");
}
HIDDEN int module_start(size_t argc, const void *args) {
    (void)argc; (void)args;
    module_seen = 1;
    return 0;
}
HIDDEN int module_stop(size_t argc, const void *args) {
    (void)argc; (void)args;
    return 0;
}
PUBLIC int32_t plugin_load(int32_t argc, const char *argv[]) {
    (void)argc; (void)argv;
    marker(module_seen ? "V4 preview: module_start seen; plugin_load\n" : "V4 preview: module_start not seen; plugin_load\n");
    YfmMenu menu;
    if (!check_model(&menu)) {
        marker("V4 preview: menu model FAIL; inert\n");
        return 0;
    }
    marker("V4 preview: menu model PASS; no game hooks\n");
    if (!displayed) { displayed = 1; preview(&menu); }
    return 0;
}
PUBLIC int32_t plugin_unload(int32_t argc, const char *argv[]) {
    (void)argc; (void)argv;
    displayed = 0;
    marker("V4 preview: plugin_unload\n");
    return 0;
}
