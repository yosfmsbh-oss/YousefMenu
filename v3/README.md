# YousefMenu V3 — stage A (loader diagnostic)
هدف هذه المرحلة عزل تحميل الإضافة عن تشغيل قائمة GTA V. يعتمد الملف على CRT الرسمي من GoldHEN SDK، ويستخدم LLVM 18 وOpenOrbis v0.5.4. لا يحتوي على قائمة أو تعريب معروض أو Hook أو تغيير في ذاكرة اللعبة. ملفات ترجمة V1/V2 محفوظة في المستودع.

The official GoldHEN template uses plugin_load and uint32_t g_pluginVersion. V3 follows that ABI; using plugin_load alone is not evidence of the original crash. This build records the loader callback in /data/YousefMenu-V3-loader.log, when filesystem access is available. A missing log is inconclusive.

Target context: PS4 firmware 12.52, GoldHEN v2.4b18.10, GTA V CUSA00411 01.57. Hardware compatibility is NOT verified. Because earlier versions shut down the console, do not install or activate this diagnostic on the affected device until a safe hardware validation plan is available. Continue using the previously working original plugin.

References:
- https://github.com/GoldHEN/GoldHEN_Plugins_SDK
- https://github.com/GoldHEN/GoldHEN_Plugins_Repository/tree/main/plugin_src/plugin_template
- https://github.com/InsulinEngine/InsulinGTAV/blob/main/CMakeLists.txt

The older V2 workflow remains available manually, but no longer builds automatically on every main push.
