#pragma once

#include "s2/hlib.hpp"
#include "s2/system_modules.hpp"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#if !SHENMUE_S2_GCC295
#include <array>
#endif

namespace shenmue { namespace s2 {

void EventRuntimeNullsub();
void EventSystemNullsub();
void EventSystemAlternateNullsub();

#if !SHENMUE_S2_GCC295
extern "C" void syIntEnableInt(std::uint32_t mask);
#endif

inline void SetArcadeInterruptMask(std::uint32_t level) {
#if SHENMUE_S2_GCC295
    std::uint32_t status;
#if SHENMUE_DC_HOST
    status = s2_host_get_status();
#else
    asm volatile("stc sr,%0" : "=r"(status));
#endif
    status = (status & ~0xf0U) | level;
#if SHENMUE_DC_HOST
    s2_host_set_status(status);
#else
    asm volatile("ldc %0,sr" : : "r"(status));
#endif
#else
    syIntEnableInt(level >> 4);
#endif
}

struct SystemModuleDefinition {
    HLib::TaskCallback callback;
    const char * SHENMUE_DC_PTR32 filename;
    void * SHENMUE_DC_PTR32 executionRegion;
};
typedef char SystemModuleDefinitionSizeCheck[sizeof(SystemModuleDefinition) == 0x0c ? 1 : -1];

#if SHENMUE_S2_GCC295
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
static const std::uintptr_t kModuleExecutionRegion = 0x0cf00000;
static const std::uintptr_t kExternalModuleExecutionRegion = 0x0cfc0000;
#else
static const std::uintptr_t kModuleExecutionRegion = 0x8cf00000;
static const std::uintptr_t kExternalModuleExecutionRegion = 0x8cfc0000;
#endif
extern const SystemModuleDefinition systemModuleDefinitions[SystemModule_Count];
#else
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
inline constexpr std::uintptr_t kModuleExecutionRegion = 0x0cf00000;
inline constexpr std::uintptr_t kExternalModuleExecutionRegion = 0x0cfc0000;
#else
inline constexpr std::uintptr_t kModuleExecutionRegion = 0x8cf00000;
inline constexpr std::uintptr_t kExternalModuleExecutionRegion = 0x8cfc0000;
#endif
extern const std::array<SystemModuleDefinition, static_cast<std::size_t>(SystemModule::Count)> systemModuleDefinitions;
#endif
extern HLib::Task *systemModuleTask;
extern SystemModuleTaskData systemModuleTaskData;

void InitializeShenmue();
void SetSceneFolders();
void COLB_Module(void *taskData);
void TitleModule(void *taskData);
void GameSys(void *taskData);
void GameOutRunModuleCallback(void *taskData);
void GameAfterBurnerModuleCallback(void *taskData);
void GameHangOnModuleCallback(void *taskData);
void GameSpaceHarrierModuleCallback(void *taskData);
void StaffRoll(void *taskData);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
struct DiscChangeDraw {
    std::int32_t state;
    std::int32_t textures[4];
    std::int32_t screen;
    float fade;
};
typedef char DiscChangeDrawSizeCheck[sizeof(DiscChangeDraw) == 0x1c ? 1 : -1];

void DiscChangeModule(void *taskData);
#endif

} } // namespace shenmue::s2

#endif
