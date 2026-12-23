#include "s2/system_modules_dc.hpp"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#include "s2/frame_dc.hpp"
#include "s2/pause.hpp"
#include "s2/scene_data.hpp"

namespace shenmue {
namespace s2 {

#if defined(SHENMUE_TARGET_S2_DC_EU)
void ResetPalPresentationOverride();
void ReleasePalPresentationOverride();
#endif

HLib::Task *systemModuleTask;
SystemModuleTaskData systemModuleTaskData;
std::byte systemModuleWorkStorage[0x100];

// @verified - d
bool ExecuteSystemModule(SystemModule module, std::int32_t entry) {
    bool result;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    if (static_cast<std::uint32_t>(module) >= (sizeof(systemModuleDefinitions) / sizeof(systemModuleDefinitions[0]))) {
        result = false;
    } else {
#else
    if (static_cast<std::uint32_t>(module) < (sizeof(systemModuleDefinitions) / sizeof(systemModuleDefinitions[0])) && systemModuleDefinitions[module].callback) {
#endif
        systemModuleTask = HLib::EnqueueTaskWithoutParameter(systemModuleDefinitions[module].callback, 0, 2, static_cast<std::int32_t>(TASK_MODU));
        systemModuleTaskData.work = systemModuleWorkStorage;
        HLib::AssignTaskDataToTask(systemModuleTask, &systemModuleTaskData);
        systemModuleTaskData.currentModule = module;
        systemModuleTaskData.currentEntry = entry;
        result = true;
    }
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    else {
        result = false;
    }
#endif
    return result;
}

namespace {
// @verified - d
void ChangeModuleTask_Callback(void *taskData) {
    HLib::FreeUnusedHeapMem();
    ClearSTCH();
    const SystemModuleTaskData *const module = static_cast<SystemModuleTaskData *>(taskData);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    if (systemModuleDefinitions[static_cast<std::size_t>(module->currentModule)].callback)
#endif
    HLib::SetCurrentTaskTo(systemModuleDefinitions[static_cast<std::size_t>(module->currentModule)].callback);
}
} // namespace

// @verified - d
bool ChangeSystemModule(SystemModule module, std::int32_t entry) {
    bool result;
    if (static_cast<std::uint32_t>(module) >= (sizeof(systemModuleDefinitions) / sizeof(systemModuleDefinitions[0]))) {
        result = false;
    } else {
#if defined(SHENMUE_TARGET_S2_DC_EU)
        ResetPalPresentationOverride();
        ReleasePalPresentationOverride();
#endif
        HLib::UnpauseTaskEnqueue();
        HLib::AssignCallbackForTask(systemModuleTask, ChangeModuleTask_Callback);
#if SHENMUE_S2_GCC295 && defined(SHENMUE_TARGET_S2_DC_EU)
        HLib::SetupTimedTask(systemModuleTask, 3);
#else
        HLib::SetupTimedTask(systemModuleTask, 1);
#endif
        g_frameRateVblankInterval = g_savedFrameRateVblankInterval;
        SystemModuleTaskData *const data = static_cast<SystemModuleTaskData *>(HLib::GetTaskParameter(systemModuleTask));
        data->previousModule = data->currentModule;
        data->previousEntry = data->currentEntry;
        data->currentModule = module;
        data->currentEntry = entry;
        HLib::DestroyTasksFromIndex(1);
        g_loadingFlag = 0;
        result = true;
    }
    return result;
}

} // namespace s2
} // namespace shenmue

#endif
