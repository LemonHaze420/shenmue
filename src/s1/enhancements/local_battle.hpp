#pragma once
#include "enhancements/misc_mods.hpp"
#define SHENMUE_LOCAL_BATTLE_ENABLED \
    (SHENMUE_MODS_ENABLED && SHENMUE_IS_S1 && !SHENMUE_IS_DEMO && SHENMUE_ENHANCEMENT_MISC_MODS_LOCAL_BATTLE)
#if SHENMUE_LOCAL_BATTLE_ENABLED
#include "s1/task/padc.hpp"
namespace shenmue::s1 {
struct VFActor;
struct VFMAData;
struct VFEnemySlot;
namespace local_battle {
bool Offer(void (*begin)());
bool OnDial(const char *digits);
void OnPhoneClosed();
void Update();
bool Active();
bool Drives(const VFActor &actor);
bool RejectEnemy(const VFMAData &game, const VFEnemySlot &group);
void PrepareFormation(std::uintptr_t character, std::int8_t hpMode, std::uint8_t team, std::uint8_t style);
bool PreserveAlly(std::uint32_t name);
std::int32_t StartSlot(std::int32_t slot, std::int32_t enemies);
PadCaptureEntry *SecondPad();
}
}
#endif
