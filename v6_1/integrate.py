#!/usr/bin/env python3
"""Integrate the V6 menu model into the pinned upstream PS4 draw-list consumer.
Build verification only; no hardware compatibility claim or release packaging.
"""
from pathlib import Path
import shutil
import sys

root=Path(sys.argv[1]).resolve()
here=Path(__file__).resolve().parents[1]
def replace_once(s,old,new):
    if s.count(old)!=1:
        raise ValueError("Pinned source mismatch: "+old[:100])
    return s.replace(old,new,1)
def rewrite(path,fn):
    p=root/path
    p.write_text(fn(p.read_text(encoding="utf-8")),encoding="utf-8")
def span(s,start,end,new):
    a=s.index(start)
    b=s.index(end,a+len(start))
    return s[:a]+new+s[b:]
dest=root/"src/module/ps4/yfm"
for folder,names in {"v4":("menu.h","menu.c"),"v5_1":("controls.h","controls.c"),"v6":("overlay.h","overlay.c")}.items():
    (dest/folder).mkdir(parents=True,exist_ok=True)
    for name in names:
        shutil.copyfile(here/folder/name,dest/folder/name)
(root/"src/module/ps4/yfm_overlay.c").write_text(
    '#include "yfm/v4/menu.c"\n#include "yfm/v5_1/controls.c"\n#include "yfm/v6/overlay.c"\n',
    encoding="utf-8")
def game(s):
    s=replace_once(s,'#include <string.h>','#include <string.h>\nextern "C" {\n#include "yfm/v6/overlay.h"\n}\nstatic YfmControls g_yfm;')
    s=replace_once(s,'  gtav_ps4_menu_init();','  yfm_controls_init(&g_yfm);')
    s=replace_once(s,'static uint32_t g_shutdown_started;\nstatic uint32_t g_features_reset;\n','')
    s=replace_once(s,'  g_shutdown_started = 0;\n  g_features_reset = 0;\n','')
    s=span(s,'static uint32_t sample_touch_command(int visible)', 'static void mirror_draw_counts(void)', '')
    s=span(s,'static void draw_frame(void)', '// No menu pass ran a feature yet:', r'''static void yfm_draw_frame(void) {
  YfmFrame frame;
  GtavMenuDrawList* list = gtav_menu_draw_list_begin(gtav_ps4_control.game_frames);
  if (!list) return;
  int rc = 0;
  if (yfm_overlay_frame(&g_yfm, &frame)) {
    for (size_t i = 0; i < frame.count; ++i) {
      const YfmDraw& d = frame.item[i];
      const int r = (d.rgba >> 24) & 255, g = (d.rgba >> 16) & 255;
      const int b = (d.rgba >> 8) & 255, a = d.rgba & 255;
      if (d.kind == YFM_RECT) {
        rc |= gtav_menu_draw_list_add_rect(list, d.x + d.w * .5f,
                                         d.y + d.h * .5f, d.w, d.h, r, g, b, a);
      } else if (d.kind == YFM_TEXT) {
        const float scale = d.h * 8.f;
        rc |= gtav_menu_draw_list_add_text(list, d.text, d.rtl ? d.x+d.w : d.x,
                  d.y, scale, scale, 0, r, g, b, a, 0, d.x, d.x+d.w,
                  d.rtl ? 2 : 1, 0, 0);
      } else { rc = -1; }
    }
  } else { rc = -1; }
  if (rc) list->flags |= GTAV_MENU_DRAW_LIST_OVERFLOW;
  if (gtav_menu_draw_list_publish(list) != 0) return;
  (void)gtav_native_bridge_phase_tick(gtav_ps4_control.game_frames, g_yfm.open != 0);
  mirror_draw_counts();
}

''')
    s=span(s,'static void game_frame(void) {','void gtav_ps4_frame_hook(void* native_context)',r'''static void game_frame(void) {
  gtav_ps4_control.game_frames++;
  if (host_flags() & GTAV_PS4_HOST_SHUTDOWN_REQUEST) {
    yfm_controls_init(&g_yfm);
    acknowledge_stop();
    return;
  }
  if ((gtav_ps4_control.native_ready & GTAV_PS4_NATIVE_GETTERS) == 0) {
    validate_getters();
    return;
  }
  if (text_flags_ready())
    __atomic_or_fetch(&gtav_ps4_control.native_ready, GTAV_PS4_NATIVE_TEXT, __ATOMIC_ACQ_REL);
  if ((host_flags() & GTAV_PS4_HOST_UI_ALLOWED) == 0 ||
      gtav_ps4_control.native_ready != GTAV_PS4_NATIVE_ALL) return;
  const YfmEvent event = yfm_controls_sample(&g_yfm, sample_pad_buttons(), 1);
  if (event != YFM_NO_CHANGE) gtav_ps4_control.pad_commands++;
  gtav_ps4_control.selection = (uint32_t)g_yfm.menu.selected;
  gtav_ps4_control.current_menu = (uint32_t)g_yfm.menu.page;
  __atomic_store_n(&gtav_ps4_control.visible, (uint32_t)g_yfm.open, __ATOMIC_RELEASE);
  yfm_draw_frame();
}

''')
    return s
rewrite("src/module/ps4/game.cpp",game)
rewrite("make/ps4-plugin.mk",lambda s:replace_once(s,"PS4_PLATFORM_C := control worker memory format math platform storage_probe stdio_fs pad_hook", "PS4_PLATFORM_C := control worker memory format math platform storage_probe stdio_fs pad_hook yfm_overlay"))
def entry(s):
    s=replace_once(s,"  grow_boot_pools();","  if (false) grow_boot_pools();  // V6.1: no boot-time pool operations")
    s=replace_once(s,"  if (gtav_ps4_plugin_runtime_grant_storage(&g_runtime)) {","  if (false && gtav_ps4_plugin_runtime_grant_storage(&g_runtime)) {")
    return s
rewrite("src/module/ps4/plugin_entry.cpp",entry)
print("V6.1: patched pinned draw-list integration; no feature dispatch or profile import in the new frame path")
