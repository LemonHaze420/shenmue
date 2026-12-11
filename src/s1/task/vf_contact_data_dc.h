#pragma once
#include "s1/task/vf_collision_dc.h"
#if SHENMUE_IS_DC && SHENMUE_IS_DEMO

struct VfContactResponse {
    uint32_t firstMask;
    uint32_t secondMask;
    float slide;
    float stick;
};
extern const VfContactResponse kVfContactResponses[7];
extern const uint32_t kVfContactSelectionMasks[3];
extern const uint32_t kVfActorMoveCategories[44];
extern const uint32_t kVfHitImpulseParameters[40];
extern const uint16_t kVfSpecialReactionAnimations[3];
extern const uint16_t kVfReactionVariants[72];
extern const uint16_t kVfAlternateReactionVariants[72];
extern const uint16_t kVfReactionAnimations[1852];
extern const uint16_t kVfDefaultReactionAnimations[80];
extern const uint16_t *const kVfReactionAnimationBanks[36];

#endif
