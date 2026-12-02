#include "s2/event_cloth.hpp"
#if !defined(SHENMUE_EVENT_OVERLAY)
#include "s2/scenario_internal.hpp"

namespace shenmue::s2 {
using namespace event_runtime_detail;
#endif

// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void CreateClothControlTask(const ClothControlParamEntry *entries) {
    HLibTask *task = FTBL.HLib_EnqueueTaskWithParameter(ET_ClothControl_Callback, 5, 11, sizeof(ClothControlTaskData), TASK_EVNT);
    ClothControlTaskData *work = FTBL.HLib_GetTaskParameter(task);
    work->task = task;
    work->entries = entries;
    work->frame = 0;
    FTBL.DebugLogToFileRemoved("*** CreateClothControlTask\n");
}
#else
void CreateClothControlTask() {
    HLib::Task *const task = HLib::EnqueueTaskWithParameter(ET_ClothControl_Callback, 5, 0x0b, sizeof(ClothControlTaskData), eventTaskToken);
    ClothControlTaskData *const work = static_cast<ClothControlTaskData *>(HLib::GetTaskParameter(task));
    work->entries = EVENT_CLOTH_PARAMETERS;
    work->task = task;
    work->frame = 0;
    EV_debug_log("common\\et_cloth.c", 40, "*** CreateClothControlTask\n");
}
#endif

// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void ET_ClothControl_Callback(void *data) {
    ClothControlTaskData *work = data;
    const ClothControlParamEntry *entry = work->entries;
    for (; entry->frame == work->frame; entry++) {
        if (!FTBL.DoesScenarioCharacterExist(entry->character))
            continue;
        FTBL.SetClothFlag(FTBL.ctrlGetCharaByName(entry->character), (unsigned char)entry->flag, entry->enabled);
        FTBL.DebugLogToFileRemoved("*** SetClothFlag:%x %x %x\n", entry->character, entry->flag, entry->enabled);
    }
    work->entries = entry;
    work->frame++;
    if (entry->frame < 0 || entry->character == EVENT_CLOTH_END || work->frame > 60000)
        FTBL.HLib_DestroyTaskInternal(work->task);
}
#else
void ET_ClothControl_Callback(void *data) {
    ClothControlTaskData &work = *static_cast<ClothControlTaskData *>(data);
    const ClothControlParamEntry *entry = work.entries;
    for (; entry->frame == work.frame; ++entry) {
        if (!DoesScenarioCharacterExist(entry->character))
            continue;
        SetClothFlag(ctrlGetScenarioChara(entry->character), static_cast<std::uint8_t>(entry->flag), entry->enabled);
        EV_debug_log("common\\et_cloth.c", 59, "*** SetClothFlag:%x %x %x\n", entry->character.name, entry->flag, entry->enabled);
    }
    ++work.frame;
    work.entries = entry;
    if (entry->frame < 0 || entry->character.name == EVENT_CLOTH_END.name || work.frame > 60000)
        HLib::DestroyTaskInternal(work.task);
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
} // namespace shenmue::s2
#endif
