#include "common/types_dc.h"
#include "shenmue_dc.h"
#include "s1/task/vf_fighting_style_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/scen/retail_dc.h"
#include "s1/task/char_retail_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/motion_dc.h"
#include "s1/fight_pose_dc.h"
#include "s1/motion_keyframes_dc.h"
#include "s1/motion_manager_dc.h"
#include "platform/dc/matrix_dc.h"
#include "s1/task/scnt_dc.h"
#include "s1/task/sond_dc.h"
#include "s1/input_dc.h"
#include "s1/task/came_dc.h"
#include "s1/debug_print_dc.h"
#include "platform/dc/sdk_dc.h"
#include "common/math_dc.h"
#include <string.h>

extern const float kFightingStyleSetupCoordinates[31];
extern int32_t g_vfBattleForceEndRequested;
int8_t CanResolveFightAnimation(uint32_t id);
uint32_t DefaultFightDamageAnimation(uint32_t unused);
uint32_t GetFightAnimation(uint32_t id);
float GetFightAnimationMetric(uint32_t id);
void SetFightPoseDimensions(uint32_t id, uint32_t columns, uint32_t rows);
void SetFightPoseMode(uint32_t id, uint32_t mode);
void RestoreFightAnimationRotation(uint32_t id);
void RequestFightAnimation(uint32_t id, uint32_t animation);
void SetFightForcedFrameTime(uint32_t id, float frame);
void SetFightScriptEndFrame(uint32_t id, float frame);
void ApplyRelativeFightTransform(uint32_t target, uint32_t reference, const float *offset, int32_t yawOffset);
void SetFightMotionActive(uint32_t id, int8_t active);
void GetFightRotation(uint32_t id, Vector3i *rotation);
void SetFightRotation(uint32_t id, const Vector3i *rotation);
void GetFightPosition(uint32_t id, Vector3 *position);
void SetFightPosition(uint32_t id, const Vector3 *position);
int32_t TurnFightCharacterToward(uint32_t id, const Vector3 *target, int32_t limit);
uint32_t FightAnimationEnded(uint32_t id);
int32_t SeparateFightCharacters(uint32_t first, uint32_t second);
int32_t PushFightCharacterAway(uint32_t first, uint32_t second);
void SetFightBasePose(uint32_t id, int32_t pose);
void FightCommandSucceeded(const FightCommandMatcher *unused);
void FightCommandFailed(const FightCommandMatcher *matcher);
void GetFightAccumulatedRotation(uint32_t id, Vector3i *rotation);
void GetFightAnimationRoot(uint32_t id, int16_t animation, Vector3 *root);
int32_t ResolveFightCommandAnimations(FightCommandMatcher *ryo, FightCommandMatcher *opponent);



void LookupFightComboWindow();
int8_t SelectFightingStyleCommand();
uint32_t FightReactionEnabled(uint32_t unused);
uint8_t ClassifyRecentFightInput(FightCommandMatcher *matcher, FightingStyleResult *result);

void ApplyRelativeFightTransform(uint32_t target, uint32_t reference, const float *offset, int32_t yawOffset) {
    float sine;
    Vector3 position;
    Vector3 referencePosition;
    Vector3i rotation;
    GetFightPosition(reference, &referencePosition);
    GetFightRotation(reference, &rotation);
    rotation.y = ((uint16_t)(rotation.y + yawOffset));
    SetFightRotation(target, &rotation);
    sine = njSin(rotation.y);
    position.x = sine * offset[2] + offset[0] * njCos(rotation.y);
    position.z = offset[2] * njCos(rotation.y) - offset[0] * njSin(rotation.y);
    position.x += referencePosition.x;
    position.y = referencePosition.y;
    position.z += referencePosition.z;
    SetFightPosition(target, &position);
}

void ApplyRelativeFightTransformSelf(uint32_t id, const float *offset, int32_t yawOffset) {
    ApplyRelativeFightTransform(id, id, offset, yawOffset);
}

void RestoreFightAnimationRotation(uint32_t id) {
    Vector3i rotation;
    const uint32_t requested = id == g_fightingStyleWork.ryoCharacterId ? g_fightingStyleWork.ryoRequestedAnimation : g_fightingStyleWork.opponentRequestedAnimation;
    rotation.x = 0;
    rotation.z = 0;
    if (requested == 1177 || requested == 1178) {
        rotation.y = ((uint16_t)(((int16_t)(g_fightingStyleWork.ryoRequestYaw)) + 0xa000));
    } else if (requested == 1213 || requested == 1214) {
        rotation.y = ((uint16_t)(g_fightingStyleWork.ryoRequestYaw));
    } else if (requested == 1539) {
        rotation.y = ((uint16_t)(((int16_t)(g_fightingStyleWork.ryoRequestYaw)) + 0x8000));
    } else {
        if (id == g_fightingStyleWork.ryoCharacterId) {
            if (!g_fightingStyleWork.ryoRotationPending)
                return;
            g_fightingStyleWork.ryoRotationPending = 0;
            GetFightAccumulatedRotation(id, &rotation);
            SetFightRotation(id, &rotation);
        } else {
            if (!g_fightingStyleWork.opponentRotationPending)
                return;
            g_fightingStyleWork.opponentRotationPending = 0;
            GetFightAccumulatedRotation(id, &rotation);
            SetFightRotation(id, &rotation);
        }
        return;
    }
    SetFightRotation(id, &rotation);
}

#endif
