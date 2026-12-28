#pragma once

#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#include <cstdint>
#include <cstddef>
#include "s2/hlib.hpp"

namespace shenmue { namespace s2 {

struct EasyOptionState {
    std::int8_t selectedRow, previousValue;
    std::uint8_t mode, reserved03;
    std::int8_t active;
    std::uint8_t showsOptions;
    std::uint16_t savedHelpVisible;
    std::uint8_t savedHelpPresent;
};
typedef char EasyOptionStateSizeCheck[sizeof(EasyOptionState) == 10 ? 1 : -1];
typedef char EasyOptionModeOffsetCheck[offsetof(EasyOptionState, mode) == 2 ? 1 : -1];
typedef char EasyOptionActiveOffsetCheck[offsetof(EasyOptionState, active) == 4 ? 1 : -1];
extern EasyOptionState g_easyOptionState;
std::int32_t IsEasyOptionActive();
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
std::int32_t AbortEasyOptionState(std::int32_t requested);
#endif
#if SHENMUE_IS_DC && SHENMUE_IS_S2
struct PosePreviewRecord {
    void * SHENMUE_DC_PTR32 source, * SHENMUE_DC_PTR32 model;
    char characterName[16];
    std::uint16_t state, retained1a;
};
typedef char NativePosePreviewRecordSizeCheck[sizeof(PosePreviewRecord) == 0x1c ? 1 : -1];
extern PosePreviewRecord posePreviewRecords[8];
void EnqueueESOP();
void SetNewEasyOptionState(std::int32_t mode);
#endif

} } // namespace shenmue::s2

#endif
