/* V5.1: bounded controller/notification preview. No hooks or game memory changes. */
#include <stddef.h>
#include <stdint.h>
#include <orbis/libkernel.h>
#include <orbis/Pad.h>
#include <orbis/UserService.h>
#include "controls.h"
#define PUBLIC __attribute__((used, visibility("default")))
#define HIDDEN __attribute__((visibility("hidden")))

PUBLIC const char *g_pluginName="YousefMenu_V51_Preview";
PUBLIC const char *g_pluginDesc="Read-only controller and Arabic notification preview";
PUBLIC const char *g_pluginAuth="YousefMenu";
PUBLIC uint32_t g_pluginVersion=0x00000501;

static OrbisPthread thread;
static unsigned stopping, started;
static size_t length(const char *s) { size_t n=0; while(s[n]) ++n; return n; }
static void logline(const char *s) {
    int fd=sceKernelOpen("/data/YousefMenu-V5.1-preview.log",0x0001|0x0008|0x0200,0666);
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
    if(!append(r.message,sizeof(r.message),&n,"YousefMenu V5.1 | ")) return;
    if(ev==YFM_NO_CHANGE) {
        if(!append(r.message,sizeof(r.message),&n,"التحكم جاهز | L3 + R3 / L1 + RIGHT")) return;
    } else if(ev==YFM_CLOSED) {
        if(!append(r.message,sizeof(r.message),&n,"تم إغلاق المعاينة")) return;
    } else {
        const char *label=yfm_label(&c->menu,c->menu.selected);
        if(!label || !append(r.message,sizeof(r.message),&n,yfm_title(&c->menu)) ||
           !append(r.message,sizeof(r.message),&n," | ") ||
           !append(r.message,sizeof(r.message),&n,label)) return;
        if(ev==YFM_ITEM_PREVIEW && !append(r.message,sizeof(r.message),&n," (معاينة فقط)")) return;
    }
    int rc=sceKernelSendNotificationRequest(0,&r,sizeof(r),0);
    logline(rc>=0 ? "V5.1: notification accepted\n" : "V5.1: notification failed\n");
}
static void *worker(void *arg) {
    (void)arg;
    YfmControls c; yfm_controls_init(&c);
    /* Allow startup time; borrow only an already-open standard controller.
       Do not initialize, open, close, remap or intercept controller input. */
    for(unsigned i=0;i<100 && !__atomic_load_n(&stopping,__ATOMIC_ACQUIRE);++i)
        (void)sceKernelUsleep(100000);
    unsigned cooldown=0, seen=0, tick=0, trace_count=0;
    uint32_t last_mask=0;
    int32_t handle=-1;
    YfmEvent pending=YFM_NO_CHANGE;
    while(!__atomic_load_n(&stopping,__ATOMIC_ACQUIRE)) {
        if(handle<0 && tick%40==0) {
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
        if(valid && !seen) {
            logline("V5.1: existing controller read OK; ready\n");
            seen=1;
            notify(&c,YFM_NO_CHANGE);
            cooldown=32;
        }
        YfmEvent ev=yfm_controls_sample(&c,data.buttons,valid);
        /* Record only changes to the opening buttons, not unrelated input.
           Limit log writes for the whole session. */
        const uint32_t mask=valid ? data.buttons & (YFM_BTN_L3|YFM_BTN_R3|YFM_BTN_L1|YFM_BTN_RIGHT) : 0;
        if(mask!=last_mask && trace_count<64) {
            char line[]="V5.1: opening-button mask 0x00000000\n";
            static const char hex[]="0123456789ABCDEF";
            for(unsigned k=0;k<8;++k) line[sizeof(line)-3-k]=hex[(mask>>(k*4))&15u];
            logline(line); ++trace_count;
        }
        last_mask=mask;
        if(ev!=YFM_NO_CHANGE) {
            if(trace_count<64) {
                logline(ev==YFM_OPENED ? "V5.1: menu opened\n" : ev==YFM_CLOSED ? "V5.1: menu closed\n" : "V5.1: navigation event\n");
                ++trace_count;
            }
            pending=ev;
        }
        if(cooldown) --cooldown;
        if(pending!=YFM_NO_CHANGE && !cooldown) {
            notify(&c,pending); pending=YFM_NO_CHANGE; cooldown=32;
        }
        ++tick;
        (void)sceKernelUsleep(25000);
    }
    logline(seen ? "V5.1: worker ended\n" : "V5.1: no existing controller handle; worker ended\n");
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
    logline("V5.1: plugin_load; no game hooks\n");
    __atomic_store_n(&stopping,0u,__ATOMIC_RELEASE);
    if(scePthreadCreate(&thread,NULL,worker,NULL,"yfm_v51_preview")!=0) {
        logline("V5.1: worker create failed; inert\n"); return 0;
    }
    started=1;
    return 0;
}
PUBLIC int32_t plugin_unload(int32_t argc,const char *argv[]) {
    (void)argc;(void)argv;
    int rc=stop();
    logline(rc==0 ? "V5.1: plugin_unload\n" : "V5.1: join failed\n");
    return rc;
}
