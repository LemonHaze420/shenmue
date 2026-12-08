#pragma once

#include "s2/character_dc.hpp"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

namespace shenmue { namespace s2 {

#define CHARACTER_ALPHA_MANAGER SHEN_NAME4('C', 'P', 'A', 'M')
static const std::int32_t characterAlphaHoldFrames = 45;
static const float characterAlphaFadeStep = 0.05f;
struct CharacterAlphaState {
    std::int32_t holdFrames;
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    std::uint32_t frameCount;
#endif
};
typedef char Layout_character_alpha_dc_0[(offsetof(CharacterAlphaState, holdFrames) == 0) ? 1 : -1];
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
typedef char Layout_character_alpha_dc_1[(sizeof(CharacterAlphaState) == 4) ? 1 : -1];
#else
typedef char Layout_character_alpha_dc_1[(sizeof(CharacterAlphaState) == 8) ? 1 : -1];
typedef char Layout_character_alpha_dc_2[(offsetof(CharacterAlphaState, frameCount) == 4) ? 1 : -1];
#endif
void UpdateCharacterAlpha(Character *character, void *payload);
void AttachCharacterAlphaComponent(Character *character);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
void SetCharacterDrawActivation(Character *character, std::int32_t enabled);
#endif
std::int32_t cpamSetFlag(Character *character, std::int32_t enabled);
#if SHENMUE_IS_DC && SHENMUE_IS_S2
bool shenCheckCharaHasAlphaManager(const Character *character);
#endif

} } // namespace shenmue::s2

#endif
