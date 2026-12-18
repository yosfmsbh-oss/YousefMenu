/* V3 stage A: loader-only diagnostic. No hooks, threads, game memory access,
 * game natives, configuration reads, or Arabic rendering.
 * Entry-point ABI follows the official GoldHEN plugin template.
 */
#include <stddef.h>
#include <stdint.h>
#include <orbis/libkernel.h>

#define PUBLIC __attribute__((used, visibility("default")))
#define HIDDEN __attribute__((visibility("hidden")))

PUBLIC const char *g_pluginName = "YousefMenu_V3_Loader";
PUBLIC const char *g_pluginDesc = "Loader-only diagnostic; no game modifications";
PUBLIC const char *g_pluginAuth = "YousefMenu";
PUBLIC uint32_t g_pluginVersion = 0x00000300;

static volatile unsigned module_seen;

static void marker(const char *msg, size_t count) {
    const int fd = sceKernelOpen("/data/YousefMenu-V3-loader.log",
                                  0x0001 | 0x0008 | 0x0200, 0666);
    if (fd < 0) return;
    (void)sceKernelWrite(fd, msg, count);
    (void)sceKernelClose(fd);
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
    static const char yes[] = "YousefMenu V3 loader: plugin_load; module_start seen; no game hooks\n";
    static const char no[] = "YousefMenu V3 loader: plugin_load; module_start not seen; no game hooks\n";
    if (module_seen) marker(yes, sizeof(yes) - 1);
    else marker(no, sizeof(no) - 1);
    return 0;
}
PUBLIC int32_t plugin_unload(int32_t argc, const char *argv[]) {
    (void)argc; (void)argv;
    static const char msg[] = "YousefMenu V3 loader: plugin_unload\n";
    marker(msg, sizeof(msg) - 1);
    return 0;
}
