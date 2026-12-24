#if !defined(__cplusplus) && !defined(SHENMUE_S1_MAP_STATE_RETAIL_DC_HPP)
#define SHENMUE_S1_MAP_STATE_RETAIL_DC_HPP

#include "shenmue_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1

SHEN_INLINE constexpr float kDefaultCharacterGroundDropLimit = 0.06999999f;
SHEN_INLINE constexpr float kMinimumMapShadowRange = 0.099999994f;
extern CharacterCollisionWork *g_characterCollisionHead;
extern float g_characterGroundDropLimit;
void InitializeCharacterGroundDropLimit();
void InitializeCharacterShadowState();
void InitializeMapModifierVolumes();
void InitializeMapShadowRange(void *chunk);

#endif

#endif
