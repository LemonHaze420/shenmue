#include "shenmue_dc.h"
#include "s1/boot_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/scene_memory_dc.h"
#include "s1/file_loader_dc.h"

void InitColBar(TaskData *);
void Shenmue_Init(TaskData *);
void SetToDisplayModule(TaskData *);
void Audio_Module(TaskData *);
void DISP_Module(TaskData *);
void HLib_SetCurrentTaskToNULL(TaskData *);
void HLib_InertTaskCallback(TaskData *);
void MapControlTask_Init(TaskData *);
void SpriteTestModule(TaskData *);
#if SHENMUE_IS_S1
void NullModule2(TaskData *);
#endif
void HarrierModule(TaskData *);
void Module_STAF(TaskData *);
void HangOnCreate(TaskData *);
void TrialTitle_Module(TaskData *);
void HLib_mainModule(TaskData *);

#define BOOT_MODULE(name) name
#define BOOT_MODULE_INIT SystemModule_Init

enum { kModuleReservedData = 0x0cf00000, kUnusedModuleReservedData = 0x0cfc0000 };
static ModuleTaskData g_rootTaskData;
static ModuleData g_rootModuleData;

SHEN_ARRAY(SystemModuleEntry, kSystemModuleCount, SystemModules) = {SHEN_ARRAY_BEGIN{InitColBar, 0, kModuleReservedData},
    {Shenmue_Init, 0, kModuleReservedData}, {SetToDisplayModule, 0, kModuleReservedData}, {Audio_Module, 0, kModuleReservedData},
    {DISP_Module, 0, kModuleReservedData}, {HLib_SetCurrentTaskToNULL, 0, kModuleReservedData}, {HLib_InertTaskCallback, 0, kModuleReservedData},
    {MapControlTask_Init, 0, kModuleReservedData},
#if SHENMUE_IS_DEMO
    {SpriteTestModule, 0, kModuleReservedData},
#else
    {NullModule2, 0, kModuleReservedData},
#endif
    {HarrierModule, 0, kModuleReservedData}, {Module_STAF, 0, kModuleReservedData}, {HangOnCreate, 0, kModuleReservedData},
#if SHENMUE_IS_DEMO
    {TrialTitle_Module, 0, kModuleReservedData},
#endif
    {((TaskCallback)(kUnusedModuleReservedData)), 0, kUnusedModuleReservedData}, {((TaskCallback)(kUnusedModuleReservedData)), 0, kUnusedModuleReservedData},
    {((TaskCallback)(kUnusedModuleReservedData)), 0, kUnusedModuleReservedData}, {((TaskCallback)(kUnusedModuleReservedData)), 0, kUnusedModuleReservedData},
    {((TaskCallback)(kUnusedModuleReservedData)), 0, kUnusedModuleReservedData}, {((TaskCallback)(kUnusedModuleReservedData)), 0, kUnusedModuleReservedData},
    {((TaskCallback)(kUnusedModuleReservedData)), 0, kUnusedModuleReservedData}, {((TaskCallback)(kUnusedModuleReservedData)), 0, kUnusedModuleReservedData},
    {((TaskCallback)(kUnusedModuleReservedData)), 0, kUnusedModuleReservedData},
    {((TaskCallback)(kUnusedModuleReservedData)), 0, kUnusedModuleReservedData} SHEN_ARRAY_END};

Task *g_pModuleTask = nullptr;
int32_t Shenmue_nPauseState = 0;
uint32_t g_defaultVblankInterval = 0;
uint32_t g_frameVblankInterval = 0;

void ResetDiscFileSystem();
#if SHENMUE_IS_S1
void ResetSceneTransientMemory();
#endif

void InitMemory_callback(TaskData *taskData) {
#if SHENMUE_IS_DEMO
    SystemModuleEntry *entry;
#endif
    ModuleTaskData *const module = ((ModuleTaskData *)(taskData));
#if SHENMUE_IS_DEMO
    if (module->currentModule == BOOT_MODULE(Audio)) {
        HLib_Init();
        ResetDiscFileSystem();
    } else {
        HLib_FreeUseSpaces();
    }
    InitializeSceneTransientMemory();
    entry = &(SystemModules[((size_t)(module->currentModule))]);
    if (entry->reserved)
        shenLoadFile(nullptr, ((const char *)(entry->reserved)), ((void *)(entry->reservedData)), -1);
    HLib_SetCurrentTaskMainCallback(entry->callback);
#else
    HLib_FreeUseSpaces();
    ResetSceneTransientMemory();
    HLib_SetCurrentTaskMainCallback(SystemModules[((size_t)(module->currentModule))].callback);
#endif
}

bool InitializeModule(SystemModule module, uint32_t parameter) {
    if (((uint32_t)(module)) < kSystemModuleCount) {
        g_pModuleTask = HLib_EnqueueTaskWithoutParameter(SystemModules[((uint32_t)(module))].callback, 0, 2);
        g_rootTaskData.data = &g_rootModuleData;
        HLib_SetTaskData(g_pModuleTask, ((TaskData *)(&g_rootTaskData)));
        g_rootTaskData.currentModule = module;
        g_rootTaskData.nextModule = ((SystemModule)(parameter));
        return true;
    }
    return false;
}

int32_t HLib_UpdateTaskQueue(SystemModule module, uint32_t parameter) {
    ModuleTaskData *data;
    if (((uint32_t)(module)) < kSystemModuleCount) {
        HLib_UnpauseTaskEnqueue();
        HLib_SetTaskMainCallback(g_pModuleTask, InitMemory_callback);
        HLib_DelayTask(g_pModuleTask, 1);
        g_frameVblankInterval = g_defaultVblankInterval;
        data = ((ModuleTaskData *)(HLib_GetTaskDataForTask(g_pModuleTask)));
        data->previousModule = data->currentModule;
        data->previousNextModule = ((uint32_t)(data->nextModule));
        data->currentModule = module;
        data->nextModule = ((SystemModule)(parameter));
        HLib_DestroyTasksFromQueue(1);
        Shenmue_nPauseState = 0;
        return 1;
    }
    return 0;
}

void ROOT_Callback(TaskData *taskData) {
    (void)taskData;
    InitializeModule(BOOT_MODULE_INIT, 0);
    HLib_SetCurrentTaskMainCallback(HLib_mainModule);
}

#endif
