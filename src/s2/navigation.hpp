#pragma once
#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2
#include "s2/navi.hpp"
#include "common/types.hpp"
#include "s2/legacy_sprite_types.hpp"

namespace shenmue {
namespace s2 {
struct NaviTaskData {
    const NativeNaviMapConfig * SHENMUE_DC_PTR32 config;
    std::uint32_t retained04;
    const void * SHENMUE_DC_PTR32 definition;
    std::int32_t stream;
    Vector3 position;
    std::int16_t clipColumns, clipRows;
    std::uint8_t trigger, animation;
    std::uint16_t retained22;
};
struct NaviAreaConfig {
    shen_name map;
    std::int32_t configIndex;
};
typedef char NativeNaviTaskDataSizeCheck[sizeof(NaviTaskData) == 0x24 ? 1 : -1];
typedef char NativeNaviTaskDataPositionCheck[offsetof(NaviTaskData, position) == 0x10 ? 1 : -1];
const NativeNaviFolderPage *navGetFolderPage(std::uint32_t page);
const NativeNaviFolderEntry *navGetFolderEntries(std::uint32_t page);
std::int32_t NaviFolderEntryCount(std::uint32_t page, std::uint16_t excluded);
std::uint32_t NaviFolderEntryMask(std::uint32_t page, std::uint16_t excluded);
void *LoadNaviFolderSprite(std::uint32_t page);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
static const std::int32_t kNaviIconCount = 5;
#else
static const std::int32_t kNaviIconCount = 6;
#endif
extern std::int32_t naviTextures[kNaviIconCount];
extern std::int32_t naviBackgroundTexture, naviFloorTextures[6];
extern LegacySpritePacket naviPackets[kNaviIconCount], naviOverlayPacket, naviTrailPacket;
extern std::int32_t naviPhase;
extern float naviTriggerBlend;
extern std::uint32_t naviTiltAngle;
extern std::uint8_t naviTrailStamp;
void NAVI_DummyWait_Enqueue(std::int8_t queue);
HLib::Task *NVW_CtrlNaviWindow_Enqueue(std::int8_t queue);
bool NaviIsDisplayable(bool skipMapItemRequirement);
std::int32_t navGetNumEntriesFor(shen_name map);
void InitializeNaviIcons();
void InitializeNaviInputState(NaviTaskData &task);
void SelectNaviMapMarkers();
void NAVI_DummyWait_Callback(void *data);
void NAVI_CtrlNavi_Callback(void *data);
void PrepareNaviFrame(void *data);
void navPlaceMarker(const Vector3 *position, std::int32_t type);
std::int32_t IsNaviActive();
std::int32_t navCreate(const Vector3 &position, std::int32_t type);
bool ConstructNaviMap(std::uint32_t configIndex);
std::int32_t OpenNaviWindow();
std::int32_t UpdateNaviWindow();
std::int32_t CloseNaviWindow(std::int32_t force);
} // namespace s2
} // namespace shenmue

#else

#include "s2/hlib.hpp"

#include <cstdint>

namespace shenmue::s2 {

// NAVI_DummyWait_Enqueue owns the native 0x30-byte NaviTaskData payload and
// switches from its one-frame initializer to the main loop.
HLib::Task *NAVI_DummyWait_Enqueue(std::uint8_t nextFunctionIndex);

// Native GUI_Tasks_Enqueue supplies queue 12. The owner has no HLib payload;
// its persistent 0x60-byte work block is module storage.
#if SHENMUE_S2_GCC295
HLib::Task *NVW_CtrlNaviWindow_Enqueue(std::int8_t nextFunctionIndex = 12);
#else
HLib::Task *NVW_CtrlNaviWindow_Enqueue(std::uint8_t nextFunctionIndex = 12);
#endif
std::int64_t OpenNaviWindow();
std::int64_t CloseNaviWindow(std::int32_t force);

bool NaviIsDisplayable(bool skipMapItemRequirement);
std::uint32_t NaviFolderEntryMask(std::int32_t page, std::uint16_t excludedFlags = 2);
std::int32_t NaviFolderEntryCount(std::int32_t page, std::uint16_t excludedFlags = 2);
bool IsCurrentMapNaviFolderAvailable();
const char *GetNaviFolderLabel(std::int32_t page);
const char *GetNaviFolderEntryLabel(std::int32_t page, std::int32_t entry);

void ReleaseNavigationTaskOwners();

} // namespace shenmue::s2

#endif
