#include "shenmue_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "platform/dc/sdk_dc.h"
#include "s1/hlib_dc.h"

int32_t RegisterDirectory(const char * unused, int32_t unused1) {
    return 0;
}

void UnregisterDirectory(const char * unused) {
}

void HLib_InertTaskCallback(TaskData * unused) {
}

void NullTaskCallback(TaskData * unused) {
}

void HLib_SetCurrentTaskToNULL(TaskData * unused) {
    njSetBackColor(0xff00af00, 0xffaf0000, 0xff0000af);
    HLib_SetCurrentTaskMainCallback(NullTaskCallback);
}

void HangOnCreate(TaskData * unused) {
}

#endif
