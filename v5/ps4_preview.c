/* V5: bounded controller/notification preview. No hooks or game memory changes. */
#include <stddef.h>
#include <stdint.h>
#include <orbis/libkernel.h>
#include <orbis/Pad.h>
#include <orbis/UserService.h>
#include "controls.h"
#define PUBLIC __attribute__((used, visibility("default")))
#define HIDDEN __attribute__((visibility("hidden")))

PUBLIC const char *g_pluginName="YousefMenu_V5_Preview";
PUBLIC const char *g_pluginDesc="Read-only controller and Arabic notification preview";
PUBLIC const char *g_pluginAuth="YousefMenu";
PUBLIC uint32_t g_pluginVersion=0x00000500;

static OrbisPthread thread;
static unsigned stopping, started;
static size_t length(const char *s) { size_t n=0; while(s[n]) ++n; return n; }
static void logline(const char *s) {
    int fd=sceKernelOpen("/data/YousefMenu-V5-preview.log",0x0001|0x0008|0x0200,0666);
    if(fd<0) return;
    (void)sceKernelWrite(fd,s,length(s)); (void)sceKernelClose(fd);
}
static int append(char *dst,size_t cap,size_t *n,const char *s) {
    size_t len=length(s);
    if(*n>=cap || len>=cap-*n) return 0;
    for(size_t i=0;i<len;++i) dst[(*n)++]=s[i];
    dst[*n]=0; return 1;
}
static void notify(const YfmControls *c,YfmEvent ev) {
    OrbisNotificationRequest r={0};
    r.type=NotificationRequest; r.targetId=-1; r.useIconImageUri=1;
    size_t n=0,icon=0;
    if(!append(r.iconUri,sizeof(r.iconUri),&icon,"cxml://psnotification/tex_icon_system")) return;
    if(!append(r.message,sizeof(r.message),&n,"YousefMenu V5 | ")) return;
    if(ev==YFM_CLOSED) {
        if(!append(r.message,sizeof(r.message),&n,"تم إغلاق المعاينة")) return;
    } else {
        const char *label=yfm_label(&c->menu,c->menu.selected);
        if(!label || !append(r.message,sizeof(r.message),&n,yfm_title(&c->menu)) ||
           !append(r.message,sizeof(r.message),&n," | ") ||
           !append(r.message,sizeof(r.message),&n,label)) return;
        if(ev==YFM_ITEM_PREVIEW && !append(r.message,sizeof(r.message),&n," (معاينة فقط)")) return;
    }
    int rc=sceKernelSendNotificationRequest(0,&r,sizeof(r),0);
    logline(rc>=0 ? "V5: notification accepted\n" : "V5: notification failed\n");
}
static void *worker(void *arg) {
    (void)arg;
    YfmControls c; yfm_controls_init(&c);
    /* Allow startup time; borrow only an already-open standard controller.
       Do not initialize, open, close, remap or intercept controller input. */
    for(unsigned i=0;i<100 && !__atomic_load_n(&stopping,__ATOMIC_ACQUIRE);++i)
        (void)sceKernelUsleep(100000);
    unsigned cooldown=0, seen=0;
    int32_t handle=-1;
    YfmEvent pending=YFM_NO_CHANGE;
    for(unsigned i=0;i<3000 && !__atomic_load_n(&stopping,__ATOMIC_ACQUIRE);++i) {
        if(handle<0 && i%10==0) {
            int32_t user=-1;
            if(sceUserServiceGetForegroundUser(&user)==0 && user>=0)
                handle=scePadGetHandle(user,ORBIS_PAD_PORT_TYPE_STANDARD,0);
        }
        OrbisPadData data={0};
        unsigned valid=0;
        if(handle>=0) {
            int rc=scePadReadState(handle,&data);
            if(rc==0 && data.connected) valid=1;
            else handle=-1;
        }
        if(valid && !seen) { logline("V5: existing controller read OK\n"); seen=1; }
        YfmEvent ev=yfm_controls_sample(&c,data.buttons,valid);
        if(ev!=YFM_NO_CHANGE) pending=ev;
        if(cooldown) --cooldown;
        if(pending!=YFM_NO_CHANGE && !cooldown) {
            notify(&c,pending); pending=YFM_NO_CHANGE; cooldown=8;
        }
        (void)sceKernelUsleep(100000);
    }
    logline(seen ? "V5: worker ended\n" : "V5: no existing controller handle; worker ended\n");
    return NULL;
}
static int stop(void) {
    __atomic_store_n(&stopping,1u,__ATOMIC_RELEASE);
    if(!started) return 0;
    int rc=scePthreadJoin(thread,NULL);
    if(rc==0) started=0;
    return rc;
}
HIDDEN int module_start(size_t argc,const void *args) { (void)argc;(void)args;return 0; }
HIDDEN int module_stop(size_t argc,const void *args) { (void)argc;(void)args;return stop(); }
PUBLIC int32_t plugin_load(int32_t argc,const char *argv[]) {
    (void)argc;(void)argv;
    if(started) return 0;
    logline("V5: plugin_load; no game hooks\n");
    __atomic_store_n(&stopping,0u,__ATOMIC_RELEASE);
    if(scePthreadCreate(&thread,NULL,worker,NULL,"yfm_v5_preview")!=0) {
        logline("V5: worker create failed; inert\n"); return 0;
    }
    started=1;
    return 0;
}
PUBLIC int32_t plugin_unload(int32_t argc,const char *argv[]) {
    (void)argc;(void)argv;
    int rc=stop();
    logline(rc==0 ? "V5: plugin_unload\n" : "V5: join failed\n");
    return rc;
}
