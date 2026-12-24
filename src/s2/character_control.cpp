#include "shenmue.h"
#if SHENMUE_IS_DC && SHENMUE_IS_S2
#include "s2/character_control_dc.hpp"

#include "s2/character_components_dc.hpp"
#include "s2/character_pose_dc.hpp"
#include "s2/character_control_constructor_dc.hpp"
#include "s2/character_collision_task_dc.hpp"
#include "s2/field_event_dc.hpp"
#include <cmath>
#include <cfloat>
#include <cstring>
#include "s2/character_state_flags_dc.hpp"
#include "s2/map_control_dc.hpp"
#include "s2/motion_work_dc.hpp"
#include "s2/cloth_dc.hpp"
#include "s2/event_vector_dc.hpp"
#include "platform/dc/am2_vector.hpp"
#else
#include "s2/model_component.hpp"
#include "d3t/buffer.hpp"
#include "d3t/dx11_renderer.hpp"
#include "d3t/object_store.hpp"
#include "d3t/model_cache.hpp"

#include "s2/archive_data.hpp"
#include "s2/author.hpp"
#include "s2/character.hpp"
#include "s2/camera.hpp"
#include "s2/field_collision.hpp"
#include "s2/flag.hpp"
#include "s2/hlib.hpp"
#include "s2/map_control.hpp"
#include "s2/pak.hpp"
#include "s2/motion_work.hpp"
#include "s2/motion.hpp"
#include "s2/matrix_stack.hpp"
#include "s2/math.hpp"
#include "s2/motion_pose.hpp"
#include "s2/model_clone.hpp"
#include "s2/model_image.hpp"
#include "s2/hand.hpp"
#include "s2/handcuffs.hpp"
#include "s2/face.hpp"
#include "s2/lighting.hpp"
#include "s2/mt7.hpp"
#include "s2/npc_package.hpp"
#include "s2/osage.hpp"
#include "s2/door.hpp"
#include "s2/maze.hpp"
#include "s2/navi.hpp"
#include "s2/game_runtime.hpp"
#include "s2/event_runtime.hpp"
#include "s2/weather.hpp"
#include "s2/world_render.hpp"
#include "s2/pause.hpp"
#include "s2/player.hpp"
#include "s2/string_utility.hpp"

#include <algorithm>
#include <array>
#include <bit>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <limits>
#include <memory>
#include <new>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>
#include "s2/area_names.hpp"
#include "s2/model_component_internal.hpp"
#endif

namespace shenmue {
namespace s2 {

#if SHENMUE_IS_DC && SHENMUE_IS_S2
extern const std::int32_t retainedCharacterControlCount = 14;
#endif

#if !(SHENMUE_IS_DC && SHENMUE_IS_S2)

using namespace model_component_detail;

#endif

#if !(SHENMUE_IS_DC && SHENMUE_IS_S2)
std::size_t GatherCharacterControls(std::span<CharacterControlModel *> output);
bool CheckCharacterCylinderIntersection(const Vector3 &start, const Vector3 &end);
bool ResolveCharacterCylinderOverlap(Vector3 &result, const Vector3 &position, float radius);
bool CheckCharacterSphereIntersection(const Vector3 &point, float radius);
Character *GetPointFound();
CharacterControlModel *FindCharacterControlModel(const Character *character);
void toggleCCMflagsByAmt(Character *character, std::uint32_t flags);
void ccmUpdateEntityFlag(Character *character);
float GetCharacterCollisionRadius(const Character *character);
float GetCharacterCollisionCapsuleMargin(const Character *character);
CharacterControlModel *SetCharacterCollisionCapsuleMargin(Character *character, float margin);
#endif

#if !(SHENMUE_IS_DC && SHENMUE_IS_S2)

namespace model_component_detail {

// The root's ground height follows its lower foot target. Stepping up while walking blends toward the raised foot's
// ground; PLYM's ground blend then lifts the probe height.
void ccmUpdateRootGroundHeight(CharacterControlModel &control) {
    if ((control.flags & CCMF_RootOwner) == 0)
        return;
    MotionWork *const motion = FindMotionWork(control.owner);
    if (!motion)
        return;
    Vector3 right{}, left{}, sampled{};
    mtwkGetControllerTargetPosition(motion, 6, right);
    mtwkGetControllerTargetPosition(motion, 5, left);
    SampleNativeMotionRoot(mtwkGetAnimationId(motion, MotionRegion::LowerBody), mtwkGetRigBoneId(motion), -1.0f, sampled);
    if (plymIsSearchStartRequested()) {
        right = {right.x + control.frameDisplacement.x, right.y + control.frameDisplacement.y, right.z + control.frameDisplacement.z};
        left = {left.x + control.frameDisplacement.x, left.y + control.frameDisplacement.y, left.z + control.frameDisplacement.z};
    }
    const float rightY = right.y;
    const float leftY = left.y;
    right.y += 1.5f;
    left.y += 1.5f;
    float rightGround = shenFindIntersectionWithScene(right, left.y);
    float leftGround = shenFindIntersectionWithScene(left, rightGround);
    right.y = rightGround != kNoSceneIntersection ? rightGround : rightY;
    left.y = leftGround != kNoSceneIntersection ? leftGround : leftY;
    if (rightGround == kNoSceneIntersection)
        rightGround = control.groundHeight;
    if (leftGround == kNoSceneIntersection)
        leftGround = control.groundHeight;
    float lower = std::fmin(rightGround, leftGround);
    if ((control.flags & CCMF_HeightStep) == 0)
        lower = std::fmin(lower, control.groundHeight);
    const float rise = std::fmax(rightGround, leftGround) - lower;
    float vertical{}, verticalSecond{}, blendX{}, blendZ{};
    Vector3 firstDelta{}, secondDelta{};
    plymGetControllerVerticalAxis(&vertical, &verticalSecond);
    plymGetControllerGroundBlendedXZ(&blendX, &blendZ);
    plymGetControllerDeltaXZ(&firstDelta, &secondDelta);
    control.adjustedGroundHeight = lower;
    float lift = 0.0f;
    const bool rightRaised = mtwkIsRightHandAboveShoulder(motion);
    const Vector3 &raised = rightRaised ? left : right;
    const Vector3 &other = rightRaised ? right : left;
    const Vector3 &delta = rightRaised ? firstDelta : secondDelta;
    Vector3 raisedLocal{}, otherLocal{};
    Matrix4x4_PushActiveTransform();
    Matrix4x4::RotateAroundY_Wrapper(static_cast<std::uint16_t>(-playerGetRotY()));
    const Vector3 *const search = plymUpdatePlayerSearchLocation(nullptr);
    Matrix4x4::preTranslate(-search->x, -search->y, -search->z);
    Matrix4x4::TransformPoint(raised, raisedLocal);
    Matrix4x4::TransformPoint(other, otherLocal);
    Matrix4x4::Pop(1);
    if (raised.y - other.y > 0.1f) {
        if (delta.z < 0.015f) {
            float weight = std::fmax(0.0f, std::fmax(std::fabs(otherLocal.z), 0.0f) / 0.30000001f);
            if (weight >= 1.0f)
                weight = 1.0f;
            if (plymGetSpeedZ() > 0.0f)
                lift = (1.0f - weight) * rise * 0.75f;
        }
        if (plymGetSpeedZ() > 0.0f) {
            if (plymGetInterpolationValue() >= 0.69999999f)
                lift = rise;
            float height = lift + lower;
            if (control.previousAdjustedGroundHeight > height)
                height = (height - control.previousAdjustedGroundHeight) * 0.050000001f + control.previousAdjustedGroundHeight;
            control.adjustedGroundHeight = height;
        }
    }
    if (plymIsLookAllowed(1) && blendX > 0.16874999f && blendZ > 0.16874999f)
        control.groundHeight = std::fmin(blendX, blendZ) + control.adjustedGroundHeight;
}

// Native cCharaHandleMotion: ground and step detection, gravity, ground snap, the radius probe, the root's destination
// ground probe and its segment collision. The resolved offset is written back to the character's child position and its
// horizontal part moves the motion rig.
void UpdateCharacterControlModel(Character *character, void *payload) {
    auto *const control = static_cast<CharacterControlModel *>(payload);
    if (!flddIsValid())
        control->flags &= ~(CCMF_UpdateHeight | CCMF_ApplyGravity | CCMF_EvaluateMotion);
    control->flags &= ~(CCMF_NoGround | CCMF_HeightStep);
    control->appliedMovement = {};
    control->residualMovement = {};
    if ((control->flags & CCMF_ResetMotion) != 0) {
        control->field04 = 0;
        control->verticalVelocity = 0.0f;
        control->field0c = 0;
    }
    if ((control->flags & CCMF_UpdateHeight) == 0)
        return;

    const Vector3 root = GetCharacterWorldPosition(character);
    const Vector3 pending = character->position;
    control->previousGroundHeight = control->groundHeight;
    Vector3 point{pending.x + root.x, (pending.y + root.y + 0.40000001f) + 1.0f, pending.z + root.z};
    control->groundHeight = shenFindIntersectionWithScene(point, point.y);
    point.y -= 1.0f;
    if (control->groundHeight == kNoSceneIntersection) {
        control->flags |= CCMF_NoGround;
        control->groundHeight = root.y;
        control->groundPitch = 0;
        control->groundYaw = 0;
    } else {
        Vector3s angles{control->groundPitch, control->groundYaw, 0};
        transformIntersectionResult(angles);
        control->groundPitch = angles.x;
        control->groundYaw = angles.y;
        if (control->groundHeight - control->previousGroundHeight >= 0.40000001f) {
            control->flags |= CCMF_HeightStep;
            control->groundHeight = root.y;
        }
    }
    control->previousAdjustedGroundHeight = control->adjustedGroundHeight;
    control->adjustedGroundHeight = control->groundHeight;
    ccmUpdateRootGroundHeight(*control);
    const float groundCenter = control->adjustedGroundHeight + 0.40000001f;
    if ((control->flags & CCMF_ApplyGravity) != 0) {
        control->verticalVelocity = -0.010896279f * HLib::GetScaledDeltaTick() + control->verticalVelocity;
        point.y += control->verticalVelocity;
    }

    Vector3 offset = pending;
    if ((control->flags & CCMF_EvaluateMotion) != 0) {
        Vector3 contact{};
        if ((control->flags & CCMF_SnapToGround) != 0 && groundCenter + 0.03f > point.y) {
            const float previous = point.y - control->verticalVelocity;
            contact.y = groundCenter;
            point.y = (groundCenter - previous) * 0.5f + previous;
            control->verticalVelocity = 0.0f;
        }
        if ((control->flags & CCMF_FineRaycast) != 0) {
            if ((control->flags & CCMF_FieldDataDebug) != 0)
                flddToggleFlag(32);
            if (RaycastInWorldGrid(contact, point, control->collisionRadius)) {
                point.x = (contact.x - point.x) * 0.80000001f + point.x;
                point.z = (contact.z - point.z) * 0.80000001f + point.z;
            }
        }
        offset = {point.x - root.x, (point.y - root.y) - 0.40000001f, point.z - root.z};
        control->residualMovement = {(contact.x - root.x) - pending.x, ((contact.y - root.y) - 0.40000001f) - pending.y, (contact.z - root.z) - pending.z};
        if ((control->flags & CCMF_AlternateProbe) != 0) {
            const Vector3 probe{offset.x + root.x, (offset.y + root.y) + 1.5f, offset.z + root.z};
            if (shenFindIntersectionWithScene(probe, probe.y) == kNoSceneIntersection) {
                if ((control->flags & CCMF_ApplyGravity) != 0)
                    control->verticalVelocity = 0.0f;
                offset.y = 0.0f;
                if ((control->flags & CCMF_FineCollision) != 0)
                    offset.x = offset.z = 0.0f;
            }
        }
        if ((control->flags & (CCMF_FineRaycast | CCMF_FineCollision)) == (CCMF_FineRaycast | CCMF_FineCollision)) {
            const Vector3 rayEnd{control->previousWorldPosition.x, control->previousWorldPosition.y + 0.40000001f, control->previousWorldPosition.z};
            Vector3 rayStart{offset.x + root.x, (offset.y + root.y) + 0.40000001f, offset.z + root.z};
            if (SquaredDistance(rayEnd, rayStart) < 0.090000004f) {
                flddToggleFlag(0x0468);
                Vector3 hit{};
                if (RaycastForCollision(&hit, &rayStart, &rayEnd)) {
                    const Vector3 away{hit.x - rayEnd.x, hit.y - rayEnd.y, hit.z - rayEnd.z};
                    if (std::fabs(away.x) >= kCharacterControlEpsilon || std::fabs(away.y) >= kCharacterControlEpsilon ||
                        std::fabs(away.z) >= kCharacterControlEpsilon) {
                        const float scale = -0.0099999998f / std::sqrt(away.x * away.x + away.y * away.y + away.z * away.z);
                        hit = {hit.x + away.x * scale, hit.y + away.y * scale, hit.z + away.z * scale};
                        offset = {hit.x - root.x, (hit.y - root.y) - 0.40000001f, hit.z - root.z};
                    }
                }
            }
        }
    }

    const float vertical = offset.y - pending.y;
    float moveX = offset.x - pending.x;
    float moveZ = offset.z - pending.z;
    if (vertical <= 0.0f && ctrlGetScenarioCharaName(character).name != SHEN_NAME(BCYL))
        control->verticalVelocity = vertical;
    control->collisionAdjustment.y = vertical;
    character->position = {offset.x, pending.y, offset.z};
    MotionWork *const motion = FindMotionWork(character);
    if (motion && (std::fabs(moveX) >= kCharacterControlEpsilon || std::fabs(moveZ) >= kCharacterControlEpsilon))
        mtwkApplyCollisionTranslation(motion, moveX, 0.0f, moveZ);
    if (std::fabs(moveX) < kCharacterControlEpsilon)
        moveX = 0.0f;
    if (std::fabs(moveZ) < kCharacterControlEpsilon)
        moveZ = 0.0f;
    control->appliedMovement = {moveX, 0.0f, moveZ};
    control->residualMovement.x -= moveX;
    control->residualMovement.z -= moveZ;
}

ModelComponentHeader *HeaderForPayload(void *payload) {
    return reinterpret_cast<ModelComponentHeader *>(static_cast<std::byte *>(payload) - sizeof(ModelComponentHeader));
}

CharacterControlModel *LiveCharacterControl(Character *character) {
    CharacterControlModel *const control = FindCharacterControlModel(character);
    return control && control->owner == character ? control : nullptr;
}

void ClearCharacterControlPublication(CharacterControlModel &control) {
    control.collisionCenter = {};
    control.collisionCenterRadius = 0.0f;
}

void CleanupCharacterControlModel(Character *, void *payload) {
    auto *const control = static_cast<CharacterControlModel *>(payload);
    if (!control)
        return;
    control->flags = 0;
    control->collisionAdjustment = {};
    control->pairAdjustment = {};
    ClearCharacterControlPublication(*control);
    control->owner = nullptr;
}

// Native CharCollisionSort, CCT_'s pass over every live CEWP character: retire last frame's pair share and transient bits,
// measure the frame displacement, publish the collision capsule, latch the player's search and look state, and apply the
// queued collision push.
void CharCollisionSort(Character *character, void *) {
    CharacterControlModel *const control = LiveCharacterControl(character);
    if (!control)
        return;

    control->flags &= ~kCharacterControlTransientFlags;
    control->pairAdjustment = {};
    const Vector3 translation = GetCharacterWorldPosition(character);
    control->frameDisplacement = {
        translation.x - control->previousWorldPosition.x, translation.y - control->previousWorldPosition.y, translation.z - control->previousWorldPosition.z};
    control->previousWorldPosition = {translation.x + character->position.x, translation.y + character->position.y, translation.z + character->position.z};
    if ((control->flags & CCMF_ResetMotion) != 0) {
        control->field04 = 0;
        control->verticalVelocity = 0.0f;
        control->field0c = 0;
        control->frameDisplacement = {};
        control->collisionAdjustment = {};
    }
    control->flags &= ~CCMF_ResetMotion;
    if (std::fabs(control->residualMovement.x) >= kCharacterControlEpsilon || std::fabs(control->residualMovement.z) >= kCharacterControlEpsilon)
        control->flags |= CCMF_Moving;
    control->flags &= ~CCMF_ConversationMember;
    control->displacementSquared = control->frameDisplacement.x * control->frameDisplacement.x + control->frameDisplacement.y * control->frameDisplacement.y +
        control->frameDisplacement.z * control->frameDisplacement.z;
    if (IsConversationCameraCharacter(character))
        control->flags |= CCMF_ConversationMember;

    control->collisionCenter.x = translation.x;
    control->collisionCenter.z = translation.z;
    float clusterRadius = 0.0f;
    if (const MotionWork *const motionWork = FindMotionWork(character)) {
        control->collisionCenter = motionWork->runtime.clusterCenter;
        clusterRadius = motionWork->runtime.clusterRadius;
    }
    control->collisionCenter.y = translation.y;
    const bool preserveRadius = (control->flags & CCMF_PreserveCollisionRadius) != 0;
    if (!preserveRadius)
        control->collisionCenterRadius = clusterRadius + 0.1f;
    if ((control->flags & CCMF_FineCollision) != 0) {
        control->collisionCenter = translation;
        if (!preserveRadius)
            control->collisionCenterRadius = control->collisionRadius;
        if (plymIsSearchStartRequested() && plymIsSearchBlocked())
            control->flags |= CCMF_SearchBlocked;
        if (plymIsLookAllowed(64))
            control->flags |= CCMF_LookMode;
    }
    control->flags &= ~CCMF_PreserveCollisionRadius;
    if ((control->flags & CCMF_IntersectionHit) != 0)
        control->flags = (control->flags & ~CCMF_IntersectionHit) | CCMF_SearchBlocked;
    coliPositionAdd(character, &control->collisionAdjustment);
    control->collisionAdjustment = {};
}

// Native CCM gather: every active control loses its per-frame 0x10000400 bits. One that updates height and sweeps voxels
// without the exclusion bit, from a live CCM_ block, is claimed by its character and listed. The CEWP walk already admits
// only valid entities, so native's search-blocked-or-valid-CEWP admission always passes. The walk stops at the first
// control past the list's capacity.
void GatherCharacterControl(Character *character, void *context) {
    CharacterControlGatherContext &gather = *static_cast<CharacterControlGatherContext *>(context);
    if (gather.full || (character->flags & CF_Active) == 0)
        return;

    CharacterControlModel *const control = FindCharacterControlModel(character);
    if (!control)
        return;

    const std::uint32_t flags = control->flags;
    control->flags &= ~kCharacterControlGatherClearFlags;
    if ((flags & 0x00000409U) != (CCMF_UpdateHeight | CCMF_VoxelSweep) || (HeaderForPayload(control)->flags & 1U) == 0)
        return;
    if (gather.count >= gather.controls.size()) {
        gather.full = true;
        return;
    }
    control->owner = character;
    gather.controls[gather.count++] = control;
}

// The native pair solver's world probe: the capsule centre moved by its share, raised 0.4 to the collision ray height.
Vector3 PairProbePoint(const CharacterControlModel &control, const Vector3 &share) {
    return {control.collisionCenter.x + share.x, control.collisionCenter.y + share.y + 0.40000001f, control.collisionCenter.z + share.z};
}

// Native mtwk read for the pair solver: the root's x/z travel this frame that the motion has not yet applied, with y cleared;
// without root motion only x/z are cleared.
void GetMotionResidualRootDelta(const MotionWork *work, Vector3 &delta) {
    if ((work->runtime.motnFlags & 1U) != 0) {
        delta.x = work->runtime.rootPosition.x - work->runtime.previousRootPosition.x - work->runtime.rootDelta.x;
        delta.y = 0.0f;
        delta.z = work->runtime.rootPosition.z - work->runtime.previousRootPosition.z - work->runtime.rootDelta.z;
    } else {
        delta.x = 0.0f;
        delta.z = 0.0f;
    }
}

// Native CCT_ pair solver: two gathered capsules within 2.5 vertically that overlap in XZ are pushed apart, each by its share
// of the overlap (weighted by frame displacement, zero for a stair or immovable side), accumulated in its pair adjustment.
// When a fine-collision member (the player) is involved and neither side is immovable or in look mode, both shares are
// probed against the world grid and the collision ray: a blocked ray freezes the pushes, a walled player hands its share
// back through its root travel, and a member still walled after the push is re-solved or clamped to the grid hit.
void ResolveCharacterControlPair(CharacterControlModel &first, CharacterControlModel &second) {
    const Vector3 firstCenter{
        first.collisionCenter.x + first.pairAdjustment.x, first.collisionCenter.y + first.pairAdjustment.y, first.collisionCenter.z + first.pairAdjustment.z};
    const Vector3 secondCenter{second.collisionCenter.x + second.pairAdjustment.x, second.collisionCenter.y + second.pairAdjustment.y,
        second.collisionCenter.z + second.pairAdjustment.z};
    if (std::fabs(firstCenter.y - secondCenter.y) > 2.5f)
        return;

    Vector3 direction{secondCenter.x - firstCenter.x, 0.0f, secondCenter.z - firstCenter.z};
    const float radius = second.collisionCenterRadius + first.collisionCenterRadius;
    const float distanceSquared = direction.x * direction.x + 0.0f + direction.z * direction.z;
    if (distanceSquared >= radius * radius)
        return;
    const float overlap = radius - std::sqrt(distanceSquared);
    if (std::fabs(distanceSquared) < kCharacterControlEpsilon)
        direction = {1.0f, 0.0f, 0.0f};
    else
        NormalizeVector3(&direction);

    float firstWeight = 0.5f;
    float secondWeight = 0.5f;
    const float displacementSum = first.displacementSquared + second.displacementSquared;
    if (std::fabs(displacementSum) >= kCharacterControlEpsilon) {
        firstWeight = std::fabs(first.displacementSquared / displacementSum);
        secondWeight = std::fabs(second.displacementSquared / displacementSum);
    }
    if ((first.flags & kCharacterControlPairImmovableFlags) != 0) {
        firstWeight = 0.0f;
        secondWeight = (second.flags & kCharacterControlPairImmovableFlags) != 0 ? 0.0f : 1.0f;
    } else if ((second.flags & kCharacterControlPairImmovableFlags) != 0) {
        firstWeight = 1.0f;
        secondWeight = 0.0f;
    }
    const float firstScale = -(firstWeight * overlap);
    const float secondScale = secondWeight * overlap;
    Vector3 firstShare{direction.x * firstScale, direction.y * firstScale, direction.z * firstScale};
    Vector3 secondShare{direction.x * secondScale, direction.y * secondScale, direction.z * secondScale};

    const std::uint32_t combined = first.flags | second.flags;
    if ((combined & CCMF_FineCollision) != 0 && (combined & CCMF_Immovable) == 0 && (combined & CCMF_LookMode) == 0) {
        const bool firstFine = (first.flags & CCMF_FineCollision) != 0;
        CharacterControlModel &fine = firstFine ? first : second;
        CharacterControlModel &other = firstFine ? second : first;
        Vector3 &fineShare = firstFine ? firstShare : secondShare;
        Vector3 &otherShare = firstFine ? secondShare : firstShare;
        float fineWeight = firstFine ? firstWeight : secondWeight;
        float otherWeight = firstFine ? secondWeight : firstWeight;
        bool rayBlocked = false;
        Vector3 fineHit{};
        Vector3 otherHit{};
        Vector3 fineProbe = PairProbePoint(fine, fineShare);
        Vector3 otherProbe = PairProbePoint(other, otherShare);
        std::int32_t fineWalled = RaycastInWorldGrid(fineHit, fineProbe, fine.collisionRadius * 1.1f);
        std::int32_t otherWalled = RaycastInWorldGrid(otherHit, otherProbe, other.collisionRadius * 1.05f);
        if (fineWeight != 0.0f) {
            if (fineWalled != 0 && RaycastForCollision(&fineHit, &otherProbe, &fineProbe)) {
                rayBlocked = true;
                otherWalled = 0;
                fineWalled = 0;
            }
            if (fineWalled != 0) {
                bool readRootTravel = true;
                bool testReversal = false;
                if (static_cast<double>(fine.displacementSquared) >= 0.001) {
                    testReversal = otherWalled == 0;
                } else if (otherWalled != 0) {
                    fineShare = {};
                    otherShare = {};
                    const float pushScale = overlap * -0.1f;
                    const float pullScale = overlap * 0.1f;
                    firstShare = {direction.x * pushScale, direction.y * pushScale, direction.z * pushScale};
                    secondShare = {direction.x * pullScale, direction.y * pullScale, direction.z * pullScale};
                    readRootTravel = false;
                } else if (fine.displacementSquared < other.displacementSquared) {
                    otherShare = {otherShare.x - fineShare.x, otherShare.y - fineShare.y, otherShare.z - fineShare.z};
                    fineShare = {};
                    readRootTravel = false;
                } else {
                    testReversal = true;
                }
                const bool reversed =
                    testReversal && static_cast<float>(static_cast<std::int16_t>(Vector3_ComputeAngleBetween(fine.residualMovement, fineShare))) < -0.70700002f;
                if (reversed) {
                    fineShare = {fineShare.x * 0.1f, fineShare.y * 0.1f, fineShare.z * 0.1f};
                    otherShare = {otherShare.x - fineShare.x, otherShare.y - fineShare.y, otherShare.z - fineShare.z};
                }
                if (readRootTravel) {
                    GetMotionResidualRootDelta(FindMotionWork(fine.owner), fineShare);
                    fineShare = {fineShare.x * -1.0f, fineShare.y * -1.0f, fineShare.z * -1.0f};
                }
            }
        }

        fineProbe = PairProbePoint(fine, fineShare);
        otherProbe = PairProbePoint(other, otherShare);
        fineWalled = RaycastInWorldGrid(fineHit, fineProbe, fine.collisionRadius);
        otherWalled = RaycastInWorldGrid(otherHit, otherProbe, other.collisionRadius);
        bool resolve = false;
        if (!rayBlocked) {
            if (fineWalled != 0) {
                if (otherWalled == 0) {
                    fineWeight = 0.0f;
                    otherWeight = 1.0f;
                }
                resolve = true;
            } else if (otherWalled != 0 && otherWeight != 0.0f) {
                fineWeight = static_cast<double>(fine.displacementSquared) > 0.001 ? 1.0f : 0.5f;
                otherWeight = 0.0f;
                resolve = true;
            }
        }
        bool fineRebased = false;
        if (resolve) {
            Vector3 separation{otherProbe.x - fineProbe.x, 0.0f, otherProbe.z - fineProbe.z};
            const float separationSquared = separation.x * separation.x + 0.0f + separation.z * separation.z;
            if (radius * radius > separationSquared) {
                if (std::fabs(separationSquared) < kCharacterControlEpsilon)
                    separation = {1.0f, 0.0f, 0.0f};
                else
                    NormalizeVector3(&separation);
                const float remaining = radius - std::sqrt(separationSquared);
                const float fineScale = -(fineWeight * remaining);
                const float otherScale = otherWeight * remaining;
                fineShare = {separation.x * fineScale, separation.y * fineScale, separation.z * fineScale};
                otherShare = {separation.x * otherScale, separation.y * otherScale, separation.z * otherScale};
                fineRebased = true;
            }
        }

        bool otherRebased = fineRebased;
        fineProbe = PairProbePoint(fine, fineShare);
        otherProbe = PairProbePoint(other, otherShare);
        if (RaycastInWorldGrid(fineHit, fineProbe, fine.collisionRadius) != 0 && !rayBlocked) {
            fineHit.y += -0.40000001f;
            fineShare = {fineHit.x - fine.collisionCenter.x, fineHit.y - fine.collisionCenter.y, fineHit.z - fine.collisionCenter.z};
            fineRebased = true;
        }
        if ((std::fabs(otherShare.x) >= kCharacterControlEpsilon || std::fabs(otherShare.y) >= kCharacterControlEpsilon ||
                std::fabs(otherShare.z) >= kCharacterControlEpsilon) &&
            (other.flags & (CCMF_FineRaycast | CCMF_EvaluateMotion)) == (CCMF_FineRaycast | CCMF_EvaluateMotion)) {
            if (RaycastInWorldGrid(otherHit, otherProbe, other.collisionRadius) != 0 && !rayBlocked) {
                otherHit.y += -0.40000001f;
                otherShare = {otherHit.x - other.collisionCenter.x, otherHit.y - other.collisionCenter.y, otherHit.z - other.collisionCenter.z};
                otherRebased = true;
            }
        }
        if (fineRebased)
            fineShare = {fineShare.x - fine.pairAdjustment.x, fineShare.y - fine.pairAdjustment.y, fineShare.z - fine.pairAdjustment.z};
        if (otherRebased)
            otherShare = {otherShare.x - other.pairAdjustment.x, otherShare.y - other.pairAdjustment.y, otherShare.z - other.pairAdjustment.z};
        for (std::size_t axis = 0; axis < 3; ++axis) {
            if (!std::isnormal(fineShare[axis]) && fineShare[axis] != 0.0f)
                fineShare[axis] = 0.0f;
        }
        for (std::size_t axis = 0; axis < 3; ++axis) {
            if (!std::isnormal(otherShare[axis]) && otherShare[axis] != 0.0f)
                otherShare[axis] = 0.0f;
        }
    }

    first.pairAdjustment = {first.pairAdjustment.x + firstShare.x, first.pairAdjustment.y + firstShare.y, first.pairAdjustment.z + firstShare.z};
    second.pairAdjustment = {second.pairAdjustment.x + secondShare.x, second.pairAdjustment.y + secondShare.y, second.pairAdjustment.z + secondShare.z};
}

void ApplyCharacterControlPairAdjustment(CharacterControlModel &control) {
    const Vector3 adjustment = control.pairAdjustment;
    if ((std::fabs(adjustment.x) < kCharacterControlEpsilon && std::fabs(adjustment.y) < kCharacterControlEpsilon &&
            std::fabs(adjustment.z) < kCharacterControlEpsilon) ||
        (control.flags & CCMF_VoxelSweep) == 0) {
        return;
    }

    if ((control.flags & CCMF_FineCollision) != 0) {
        Vector3 rayEnd = control.previousWorldPosition;
        rayEnd.y += 0.40000001f;
        const Vector3 rayStart{rayEnd.x + adjustment.x, rayEnd.y + adjustment.y, rayEnd.z + adjustment.z};
        Vector3 intersection{};
        if (RaycastForCollision(&intersection, &rayStart, &rayEnd))
            return;
    }

    control.previousWorldPosition.x += adjustment.x;
    control.previousWorldPosition.y += adjustment.y;
    control.previousWorldPosition.z += adjustment.z;
    control.owner->position.x += adjustment.x;
    control.owner->position.y += adjustment.y;
    control.owner->position.z += adjustment.z;
}

// Native ccCharaColiTask_Callback: sort every live character, gather the colliding controls, solve each pair once in gather
// order and move the members; a lone control has nothing to solve.
void CharacterControlModelPairTask_Callback(void *) {
    ForEachLiveCharacterInMapOrder(CharCollisionSort, nullptr);
    std::array<CharacterControlModel *, kMaximumCharacterCollisionCount> controls{};
    const std::size_t count = GatherCharacterControls(controls);
    if (count <= 1)
        return;
    for (std::size_t left = 0; left < count; ++left) {
        for (std::size_t right = left + 1; right < count; ++right)
            ResolveCharacterControlPair(*controls[left], *controls[right]);
    }
    for (std::size_t index = 0; index < count; ++index)
        ApplyCharacterControlPairAdjustment(*controls[index]);
}

void ClearLiveCharacterControlForTeardown(Character *character, void *) {
    if (CharacterControlModel *const control = LiveCharacterControl(character)) {
        CleanupCharacterControlModel(character, control);
    }
}

} // namespace model_component_detail

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

Character *ctrlGetRootNode();

struct CharacterQueryPointState {
    std::uint8_t found;
    CharacterControlModel *control;
    Character *owner;
};

CharacterQueryPointState g_characterQueryPoint;

static Character *characterControlOwners[51];

static void ClearCharacterQueryPointFound();
static void SetCharacterQueryPointFound(CharacterControlModel *control);

void *g_characterCollisionTaskData = 0;

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
std::int32_t GatherCharacterControls(CharacterControlModel **controls);
void ccCharaColiTask_Callback(void *);
void ResetCharacterControlModel(CharacterControlModel *control);
std::int32_t AllocateCCM(Character *character);
std::int32_t Queue_ccCharaColiTask(std::int32_t nextFunctionIndex);
bool CheckCharacterCylinderIntersection(const Vector3 &start, const Vector3 &end);
bool CheckCharacterSphereIntersection(const Vector3 &point, float radius);
std::int32_t CheckPointInCylinder(const Vector3 *start, const Vector3 *end);
std::int32_t TestPointInOrientedCylinder(const Vector3 *start, const Vector3 *end, const Vector3 *base, float radius, const Vector3 *top, Vector3 *output);
std::int32_t FindNearestCharacterCylinderPoint(const Vector3 *start, const Vector3 *end, Vector3 *point);
static void ClearCharacterQueryPointFound();
static void SetCharacterQueryPointFound(CharacterControlModel *control);
std::uint32_t AssignCharacterControlFlags(Character *character, std::uint32_t flags);
std::uint32_t ccmClearFlags(Character *character, std::uint32_t flags);
#if SHENMUE_IS_DC && SHENMUE_IS_S2
std::uint32_t toggleCCMflagsByAmt(Character *character, std::uint32_t flags);
#else
void toggleCCMflagsByAmt(Character *character, std::uint32_t flags);
#endif
void *mtSetupModelFigurePose(Character *character);
void ApplyCharacterTableCollisionFlags(Character *character, const CharacterTableRecord *record);
Vector3 *ccmGetAppliedMovement(Character *character, Vector3 *movement);
std::uint32_t ccmGetFlags(Character *character);
std::uint32_t ccmReplaceFlags(Character *character, std::uint32_t flags);
void ccmGetGroundAngles(Character *character, std::int16_t *angles);
std::int32_t SetCharacterCollisionEnabled(Character *character, std::int32_t enabled);
float GetCharacterCollisionRadius(const Character *character);
float GetCharacterCollisionCapsuleMargin(const Character *character);
#if SHENMUE_IS_DC && SHENMUE_IS_S2
float SetCharacterCollisionCapsuleMargin(Character *character, float margin);
#else
CharacterControlModel *SetCharacterCollisionCapsuleMargin(Character *character, float margin);
#endif
Vector3 *ccmGetFrameDisplacement(Character *character, Vector3 *displacement);
std::int32_t ccmHasFrameDisplacement(Character *character);
void ccmUpdateEntityFlag(Character *character);
Character **GatherCharacterControlOwners();
Character **GetCharacterControlOwners();
#if SHENMUE_IS_DC && SHENMUE_IS_S2
std::int32_t ResolveCharacterCylinderOverlap(Vector3 *result, const Vector3 *position, float radius);
#else
bool ResolveCharacterCylinderOverlap(Vector3 *result, const Vector3 *position, float radius);
#endif
Character *GetPointFound();
#else
namespace model_component_detail {

void ccmUpdateRootGroundHeight(CharacterControlModel &control);
void UpdateCharacterControlModel(Character *character, void *payload);
ModelComponentHeader *HeaderForPayload(void *payload);
CharacterControlModel *LiveCharacterControl(Character *character);
void ClearCharacterControlPublication(CharacterControlModel &control);
void CleanupCharacterControlModel(Character *, void *payload);
void CharCollisionSort(Character *character, void *);
void GatherCharacterControl(Character *character, void *context);
Vector3 PairProbePoint(const CharacterControlModel &control, const Vector3 &share);
void GetMotionResidualRootDelta(const MotionWork *work, Vector3 &delta);
void ResolveCharacterControlPair(CharacterControlModel &first, CharacterControlModel &second);
void ApplyCharacterControlPairAdjustment(CharacterControlModel &control);
void CharacterControlModelPairTask_Callback(void *);
void ClearLiveCharacterControlForTeardown(Character *character, void *);

} // namespace model_component_detail

std::size_t GatherCharacterControls(std::span<CharacterControlModel *> output);
bool CheckCharacterCylinderIntersection(const Vector3 &start, const Vector3 &end);
bool CheckCharacterSphereIntersection(const Vector3 &point, float radius);
void toggleCCMflagsByAmt(Character *character, std::uint32_t flags);
void ccmSetFlagsFor(Character *character, std::uint32_t flags);
float GetCharacterCollisionRadius(const Character *character);
float GetCharacterCollisionCapsuleMargin(const Character *character);
CharacterControlModel *SetCharacterCollisionCapsuleMargin(Character *character, float margin);
bool AttachCharacterControlModel(Character *character);
bool QueueCharacterControlModelPairTask(std::uint8_t nextFunctionIndex);
void DestroyCharacterControlModelPairTask();
void ccmUpdateEntityFlag(Character *character);
bool ResolveCharacterCylinderOverlap(Vector3 &result, const Vector3 &position, float radius);
Character *GetPointFound();
Character *CheckPointInCylinder_Wrapper(const Vector3 &start, const Vector3 &end);
CharacterControlModel *FindCharacterControlModel(const Character *character);
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

// @verified - d
void ResetCharacterControlModel(CharacterControlModel *control) {
    control->flags = kCharacterControlInitialFlags;
    *reinterpret_cast<float *>(&control->field04) = 0.0f;
    control->verticalVelocity = 0.0f;
    *reinterpret_cast<float *>(&control->field0c) = 0.0f;
    control->pairAdjustment.x = 0.0f;
    control->pairAdjustment.y = 0.0f;
    control->pairAdjustment.z = 0.0f;
    control->appliedMovement.x = 0.0f;
    control->appliedMovement.y = 0.0f;
    control->appliedMovement.z = 0.0f;
    control->collisionAdjustment.x = 0.0f;
    control->collisionAdjustment.y = 0.0f;
    control->collisionAdjustment.z = 0.0f;
    control->owner = 0;
    control->groundHeight = 0.0f;
    control->previousGroundHeight = 0.0f;
    control->groundPitch = 0;
    control->groundYaw = 0;
    control->maximumStepHeight = kCharacterControlDefaultDimension;
    control->collisionRadius = kCharacterControlDefaultDimension;
    control->collisionHeight = kCharacterControlDefaultDimension;
    control->frameDisplacement.x = 0.0f;
    control->frameDisplacement.y = 0.0f;
    control->frameDisplacement.z = 0.0f;
    control->collisionCenter.x = 0.0f;
    control->collisionCenter.y = 0.0f;
    control->collisionCenter.z = 0.0f;
    control->collisionCenterRadius = 0.0f;
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

// @verified - d
std::int32_t AllocateCCM(Character *character) {
    CharacterControlModel *const control =
        static_cast<CharacterControlModel *>(AllocateModelComponent(character, CHARACTER_CONTROL, sizeof(CharacterControlModel), CCM_Callback));
    if (!control)
        return -1;
    ResetCharacterControlModel(control);
    control->owner = character;
    control->flags |= 0xdfU;
    GetCharacterWorldPosition(character, &control->previousWorldPosition);
    if (character == ctrlGetRootNode())
        control->flags |= kCharacterControlPlayerFlags;
    return 0;
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

void mtwkTranslateRigInterpolated(MotionWork *work, float x, float y, float z);
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
std::int32_t FindFieldSegmentOffsetInWorld(Vector3 *output, const Vector3 *destination, const Vector3 *origin);
#endif

// @verified - d
void ccCharaColiTask_Callback(void *) {
    ForEachLiveCharacterInMapOrder(0, CharCollisionSort, 0);
    Vector3 position;
    CharacterControlModel *controls[kMaximumCharacterCollisionCount];
    if (GatherCharacterControls(controls) <= 1)
        return;
    CharacterControlModel **entry = controls;
    for (CharacterControlModel *control = *entry; control; control = *++entry) {
        CharacterControlModel *other;
        for (CharacterControlModel **second = entry + 1; (other = *second); ++second)
            ResolveCharacterControlPair(control, other);
    }
    entry = controls;
    for (CharacterControlModel *control = *entry; control; control = *++entry) {
        if (!(std::fabs(control->pairAdjustment.x) < kCharacterControlEpsilon && std::fabs(control->pairAdjustment.y) < kCharacterControlEpsilon &&
                std::fabs(control->pairAdjustment.z) < kCharacterControlEpsilon) &&
            control->flags & CCMF_VoxelSweep) {
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
            if (control->flags & 0x4000000U) {
                Vector3 from, to, hit;
                from.x = control->previousWorldPosition.x;
                from.y = control->previousWorldPosition.y + 0.40000001f;
                from.z = control->previousWorldPosition.z;
                to.x = from.x + control->pairAdjustment.x;
                to.y = from.y + control->pairAdjustment.y;
                to.z = from.z + control->pairAdjustment.z;
                am2Vector3Add(&to, &from, &control->pairAdjustment);
                if (FindFieldSegmentOffsetInWorld(&hit, &to, &from))
                    continue;
            }
#endif
            am2Vector3AddInPlace(&control->previousWorldPosition, &control->pairAdjustment);
            GetCharacterPositionDelta(control->owner, &position);
            position.x += control->pairAdjustment.x;
            position.y += control->pairAdjustment.y;
            position.z += control->pairAdjustment.z;
            SetCharacterPositionDelta(control->owner, &position);
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
            mtwkTranslateRigInterpolated(charFindMotionwork(control->owner), control->pairAdjustment.x, control->pairAdjustment.y, control->pairAdjustment.z);
#endif
        }
    }
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

// @verified - d
std::int32_t Queue_ccCharaColiTask(std::int32_t nextFunctionIndex) {
    g_characterCollisionTaskData = 0;
    HLib::Task *const task = HLib::EnqueueTaskWithParameter(ccCharaColiTask_Callback, nextFunctionIndex, 4, 4, TASK_CCT);
    if (!task)
        return -1;
    g_characterCollisionTaskData = HLib::GetTaskParameter(task);
    return 0;
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

// @verified - d
void ApplyCharacterTableCollisionFlags(Character *character, const CharacterTableRecord *record) {
    CharacterControlModel *const control = static_cast<CharacterControlModel *>(charFindComp(character, CHARACTER_CONTROL));
    if (!record->source)
        return;
    control->flags &= ~13U;
    if (record->count != 1)
        return;
    const CharacterTableArgument *argument = record->arguments;
    if (argument->type != CharacterTableArgumentType_Records)
        return;
    const std::uint32_t *cursor = argument->source + 1;
    const std::uint32_t *const end = cursor + argument->value.bits;
    while (cursor < end) {
        CharacterTableRecord child;
        std::int32_t index;
        cursor = ParseCharacterTableRecord(&child, characterCollisionTokens, cursor);
        switch (child.tokenIndex) {
        case 0:
            break;
        case 1:
            argument = child.arguments;
            for (index = 0; index < child.count; ++index, ++argument) {
                if (!CompareCharacterTableTokens(argument->value.string, "MAP"))
                    control->flags |= CCMF_EvaluateMotion;
                else if (!CompareCharacterTableTokens(argument->value.string, "CHAR"))
                    control->flags |= CCMF_VoxelSweep;
                else if (!CompareCharacterTableTokens(argument->value.string, "FLOAT"))
                    control->flags &= ~CCMF_ApplyGravity;
                else if (!CompareCharacterTableTokens(argument->value.string, "GRAVITY"))
                    control->flags |= CCMF_ApplyGravity;
                else if (!CompareCharacterTableTokens(argument->value.string, "NONE")) {
                    control->flags &= ~13U;
                    break;
                }
            }
            break;
        case 2:
            break;
        case 3:
            index = child.count ? child.arguments->value.integer : 0;
            break;
        case 4:
            break;
        }
    }
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

// @verified - d
std::int32_t GatherCharacterControls(CharacterControlModel **controls) {
    std::int32_t count = 0;
    MapCharacterIterator iterator;
    BeginMapCharacterIteration(&iterator, 0);
    Character *character;
    while ((character = iterator.character) != 0) {
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        if (IsCharacterActive(character)) {
#endif
            CharacterControlModel *const control = static_cast<CharacterControlModel *>(charFindComp(character, CHARACTER_CONTROL));
            if (control) {
                const std::uint32_t flags = control->flags;
                control->flags &= ~0x10000400U;
                if (!(flags & 0x400U) && (flags & CCMF_UpdateHeight) && (flags & CCMF_VoxelSweep) && IsModelComponentEnabled(character, CHARACTER_CONTROL) &&
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
                    HasCharacterMotionWork(character) && IsCharacterValid(character) && IsOfThisVisibilityType(character, CVM_All) &&
                    !(0.1f > GetCharacterAlpha(character))) {
#else
                    ((flags & CCMF_SearchBlocked) || IsCharacterValid(character))) {
#endif
                    if (count >= static_cast<std::int32_t>(kMaximumCharacterCollisionCount))
                        break;
                    control->owner = character;
                    controls[count++] = control;
                }
            }
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        }
#endif
        NextMapCharacter(&iterator);
    }
    controls[count] = 0;
    return count;
}

#else

std::size_t GatherCharacterControls(std::span<CharacterControlModel *> output) {
    CharacterControlGatherContext gather{output.first(std::min(output.size(), kMaximumCharacterCollisionCount))};
    ForEachLiveCharacterInMapOrder(GatherCharacterControl, &gather);
    return gather.count;
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#if SHENMUE_IS_DC && SHENMUE_IS_S2
std::int32_t ResolveCharacterCylinderOverlap(Vector3 *result, const Vector3 *position, float radius) {
    std::int32_t corrected = 0;
#else
bool ResolveCharacterCylinderOverlap(Vector3 *result, const Vector3 *position, float radius) {
    bool corrected = false;
#endif
    *result = *position;
    CharacterControlModel *controls[kMaximumCharacterCollisionCount];
    if (!GatherCharacterControls(controls))
        return false;
    CharacterControlModel **entry = controls;
    for (CharacterControlModel *control = *entry; control; control = *++entry) {
        Vector3 centre;
        GetCharacterWorldPosition(control->owner, &centre);
        Vector3 offset;
        am2Vector3Subtract(&offset, result, &centre);
        offset.y = 0.0f;
#if SHENMUE_IS_DC && SHENMUE_IS_S2
        const float distanceSquared = (0.0f + offset.x * offset.x) + offset.z * offset.z;
#else
        const float distanceSquared = offset.x * offset.x + offset.y * offset.y + offset.z * offset.z;
#endif
        const float combinedRadius = control->collisionRadius + radius;
        const float penetration = combinedRadius * combinedRadius - distanceSquared;
        if (!(penetration > 0.0f))
            continue;
        if (!(std::fabs(distanceSquared) < 0.00000011920929f)) {
            am2Vector3NormalizeInPlace(&offset);
        } else {
            offset.x = 1.0f;
            offset.y = 0.0f;
            offset.z = 0.0f;
        }
        am2Vector3Scale(&offset, &offset, penetration + 0.050000001f);
#if SHENMUE_IS_DC && SHENMUE_IS_S2
        am2Vector3Add(result, result, &offset);
#else
        am2Vector3AddInPlace(result, &offset);
#endif
        control->flags |= 0x10000000U;
        corrected = true;
    }
    return corrected;
}

#else

// @verified - p
bool ResolveCharacterCylinderOverlap(Vector3 &result, const Vector3 &position, float radius) {
    result = position;
    std::array<CharacterControlModel *, kMaximumCharacterCollisionCount> controls{};
    const std::size_t count = GatherCharacterControls(controls);
    bool corrected = false;
    for (std::size_t index = 0; index < count; ++index) {
        CharacterControlModel &control = *controls[index];
        const Vector3 centre = GetCharacterWorldPosition(control.owner);
        Vector3 offset{result.x - centre.x, 0.0f, result.z - centre.z};
        const float combinedRadius = radius + control.collisionRadius;
        const float distanceSquared = (offset.x * offset.x + 0.0f) + offset.z * offset.z;
        const float penetration = combinedRadius * combinedRadius - distanceSquared;
        if (!(penetration > 0.0f))
            continue;
        if (std::fabs(distanceSquared) < std::numeric_limits<float>::epsilon())
            offset = {1.0f, 0.0f, 0.0f};
        else
            Vector3::NormalizeInPlace(offset);
        const float scale = penetration + 0.050000001f;
        result.x += offset.x * scale;
        result.y += offset.y * scale;
        result.z += offset.z * scale;
        control.flags |= 0x10000000U;
        corrected = true;
    }
    return corrected;
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

// @verified - d
bool CheckCharacterSphereIntersection(const Vector3 &point, float radius) {
    ClearCharacterQueryPointFound();
    CharacterControlModel *controls[kMaximumCharacterCollisionCount];
    if (!GatherCharacterControls(controls))
        return false;
    CharacterControlModel **entry = controls;
    for (CharacterControlModel *control = *entry; control; control = *++entry) {
        Vector3 center;
        GetCharacterWorldPosition(control->owner, &center);
        Vector3 delta;
        am2Vector3Subtract(&delta, &point, &center);
        const float distanceSquared = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
        const float combinedRadius = control->collisionRadius + radius;
        if (!(combinedRadius * combinedRadius - distanceSquared > 0.0f))
            continue;
        control->flags |= 0x10000000U;
        SetCharacterQueryPointFound(control);
        return true;
    }
    return false;
}

#else

// @verified - p
bool CheckCharacterSphereIntersection(const Vector3 &point, float radius) {
    g_characterQueryPointFound = 0;
    g_characterQueryPointOwner = nullptr;
    std::array<CharacterControlModel *, kMaximumCharacterCollisionCount> candidates{};
    const std::size_t count = GatherCharacterControls(candidates);
    for (std::size_t index = 0; index < count; ++index) {
        CharacterControlModel &control = *candidates[index];
        const Vector3 centre = GetCharacterWorldPosition(control.owner);
        const Vector3 delta{point.x - centre.x, point.y - centre.y, point.z - centre.z};
        const float combinedRadius = radius + control.collisionRadius;
        const float distanceSquared = (delta.y * delta.y + delta.x * delta.x) + delta.z * delta.z;
        if (!(combinedRadius * combinedRadius - distanceSquared > 0.0f))
            continue;
        control.flags |= 0x10000000U;
        g_characterQueryPointFound = 1;
        g_characterQueryPointControl = &control;
        g_characterQueryPointOwner = control.owner;
        return true;
    }
    return false;
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#if SHENMUE_S2_GCC295 && !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
std::int32_t CountCharacterSphereIntersections(const Vector3 &point, float radius) {
    CharacterControlModel *controls[kMaximumCharacterCollisionCount];
    std::int32_t count = GatherCharacterControls(controls);
    if (!count)
        return 0;
    count = 0;
    CharacterControlModel **entry = controls;
    for (CharacterControlModel *control = *entry; control; control = *++entry) {
        Vector3 delta;
        am2Vector3Subtract(&delta, &point, &control->collisionCenter);
        const float distanceSquared = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
        const float combinedRadius = control->collisionCenterRadius + radius;
        if (combinedRadius * combinedRadius - distanceSquared > 0.0f)
            ++count;
    }
    return count;
}
#endif

// @verified - d
bool CheckCharacterCylinderIntersection(const Vector3 &start, const Vector3 &end) {
    ClearCharacterQueryPointFound();
    CharacterControlModel *controls[kMaximumCharacterCollisionCount];
    if (!GatherCharacterControls(controls))
        return false;
    CharacterControlModel **entry = controls;
    for (CharacterControlModel *control = *entry; control; control = *++entry) {
        Vector3 center;
        GetCharacterWorldPosition(control->owner, &center);
        center.y -= 1.25f;
        const bool hit = CheckSegmentCylinder(&start, &end, &center, control->collisionRadius, 3.25f);
        center.y += 1.25f;
        if (hit) {
            control->flags |= 0x10000000U;
            SetCharacterQueryPointFound(control);
            return true;
        }
    }
    return false;
}

#else

// @verified - p
bool CheckCharacterCylinderIntersection(const Vector3 &start, const Vector3 &end) {
    g_characterQueryPointFound = 0;
    g_characterQueryPointOwner = nullptr;
    std::array<CharacterControlModel *, kMaximumCharacterCollisionCount> candidates{};
    const std::size_t count = GatherCharacterControls(candidates);
    for (std::size_t index = 0; index < count; ++index) {
        CharacterControlModel &control = *candidates[index];
        Vector3 centre = GetCharacterWorldPosition(control.owner);
        centre.y += -1.25f;
        const bool hit = PartySegmentHitsCylinder(start, end, centre, control.collisionRadius);
        centre.y += 1.25f;
        if (!hit)
            continue;
        control.flags |= 0x10000000U;
        g_characterQueryPointFound = 1;
        g_characterQueryPointControl = &control;
        g_characterQueryPointOwner = control.owner;
        return true;
    }
    return false;
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

// @verified - d
std::int32_t CheckPointInCylinder(const Vector3 *start, const Vector3 *end) {
    ClearCharacterQueryPointFound();
    CharacterControlModel *controls[kMaximumCharacterCollisionCount];
    if (!GatherCharacterControls(controls))
        return 0;
    float nearest = FLT_MAX;
    CharacterControlModel **entry = controls;
    for (CharacterControlModel *control = *entry; control; control = *++entry) {
        Vector3 center;
#if SHENMUE_S2_GCC295 && !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        center.x = control->collisionCenter.x;
        center.y = control->collisionCenter.y;
        center.z = control->collisionCenter.z;
        center.y -= 1.25f;
        const float radius = control->collisionCenterRadius * 0.85f;
        const bool hit = CheckSegmentCylinder(start, end, &center, radius, 3.25f);
#else
        GetCharacterWorldPosition(control->owner, &center);
        center.y -= 1.25f;
        const bool hit = CheckSegmentCylinder(start, end, &center, control->collisionRadius * 0.75f, 3.25f);
#endif
        center.y += 1.25f;
        if (hit) {
            float distance = (center.x - start->x) * (center.x - start->x) + (center.z - start->z) * (center.z - start->z);
            if (distance < nearest) {
                nearest = distance;
                control->flags |= 0x10000000U;
                SetCharacterQueryPointFound(control);
            }
        }
    }
    return nearest != FLT_MAX;
}

// @verified - d
std::int32_t FindNearestCharacterCylinderPoint(const Vector3 *start, const Vector3 *end, Vector3 *point) {
    CharacterControlModel *controls[kMaximumCharacterCollisionCount];
    Vector3 base;
    Vector3 top;
    Vector3 hit;
    ClearCharacterQueryPointFound();
    if (!GatherCharacterControls(controls))
        return 0;
    float nearest = FLT_MAX;
    CharacterControlModel **entry = controls;
    CharacterControlModel *control = *entry;
    if (control) {
        do {
#if SHENMUE_S2_GCC295 && !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
            base.x = control->collisionCenter.x;
            base.y = control->collisionCenter.y;
            base.z = control->collisionCenter.z;
#else
            GetCharacterWorldPosition(control->owner, &base);
#endif
            top.x = base.x;
            top.y = base.y + 2.0f;
            top.z = base.z;
#if SHENMUE_S2_GCC295 && !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
            if (TestPointInOrientedCylinder(start, end, &base, control->collisionCenterRadius * 0.85f, &top, &hit)) {
#else
            if (TestPointInOrientedCylinder(start, end, &base, 0.75f * control->collisionRadius, &top, &hit)) {
#endif
                float distance = (hit.x - start->x) * (hit.x - start->x) + (hit.z - start->z) * (hit.z - start->z);
                const bool nearer = distance < nearest;
                if (nearer) {
                    nearest = distance;
                    point->x = hit.x;
                    point->y = hit.y;
                    point->z = hit.z;
                    control->flags |= 0x10000000U;
                    SetCharacterQueryPointFound(control);
                }
            }
            control = *++entry;
        } while (control);
    }
    return nearest != FLT_MAX;
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

// @verified - d
static void ClearCharacterQueryPointFound() {
    g_characterQueryPoint.found = 0;
    g_characterQueryPoint.owner = 0;
}

// @verified - d
static void SetCharacterQueryPointFound(CharacterControlModel *control) {
    g_characterQueryPoint.found = 1;
    g_characterQueryPoint.control = control;
    g_characterQueryPoint.owner = control->owner;
}

// @verified - d
std::uint32_t AssignCharacterControlFlags(Character *character, std::uint32_t flags) {
    CharacterControlModel *const control = static_cast<CharacterControlModel *>(charFindComp(character, CHARACTER_CONTROL));
    if (!control)
        return 0;
    const std::uint32_t previous = control->flags;
    if (flags & 0x100000U) {
        flags = (flags & ~0x100000U) | 0x400000dfU;
        if (character == ctrlGetRootNode())
            flags |= 0x04400200U;
    }
    control->flags = flags;
    return previous;
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
std::uint32_t ccmGetFlags(Character *character) {
    const CharacterControlModel *const control = reinterpret_cast<const CharacterControlModel *>(charFindComp(character, CHARACTER_CONTROL));
    if (!control)
        return 0;
    return control->flags;
}
#endif

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
std::uint32_t ccmReplaceFlags(Character *character, std::uint32_t flags) {
    CharacterControlModel *const control = static_cast<CharacterControlModel *>(charFindComp(character, CHARACTER_CONTROL));
    if (!control)
        return 0;
    const std::uint32_t previous = control->flags;
    if (flags & 0x100000U) {
        flags = (flags & ~0x100000U) | 0x400000dfU;
        if (character == ctrlGetRootNode())
            flags |= 0x04400200U;
    }
    control->flags = flags;
    return previous;
}
#endif

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
std::uint32_t ccmClearFlags(Character *character, std::uint32_t flags) {
    std::uint32_t previous = 0;
    CharacterControlModel *const control = static_cast<CharacterControlModel *>(charFindComp(character, CHARACTER_CONTROL));
    if (control) {
        previous = control->flags;
        control->flags = ~flags & previous;
    }
    return previous;
}
#endif

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#if SHENMUE_IS_DC && SHENMUE_IS_S2
std::uint32_t toggleCCMflagsByAmt(Character *character, std::uint32_t flags) {
    __typeof__(static_cast<CharacterControlModel *>(charFindComp(character, CHARACTER_CONTROL))) const control =
        static_cast<CharacterControlModel *>(charFindComp(character, CHARACTER_CONTROL));
    if (!control)
        return 0;
    const std::uint32_t previous = control->flags;
    if (flags & 0x100000U) {
        flags = (flags & ~0x100000U) | 0x400000dfU;
        if (character == ctrlGetRootNode())
            flags |= 0x04400200U;
    }
    control->flags |= flags;
    return previous;
}
#endif

#else

// Native toggleCCMflagsByAmt: sets control flags; 0x100000 requests the full ground and collision set, plus the root
// extras for CTRL's root character.
// @verified - p
void toggleCCMflagsByAmt(Character *character, std::uint32_t flags) {
    CharacterControlModel *const control = FindCharacterControlModel(character);
    if (!control)
        return;
    if (flags & 0x100000U) {
        flags = (flags & ~0x401000dfU) | 0x400000dfU;
        if (character == ctrlGetRootNode())
            flags |= 0x04400200U;
    }
    control->flags |= flags;
}

#endif

#if !(SHENMUE_IS_DC && SHENMUE_IS_S2)

// Native ccmSetFlagsFor: clears control flags.
// @verified - p
void ccmSetFlagsFor(Character *character, std::uint32_t flags) {
    if (CharacterControlModel *const control = FindCharacterControlModel(character))
        control->flags &= ~flags;
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
Vector3 *ccmGetAppliedMovement(Character *character, Vector3 *movement) {
    CharacterControlModel *const control = static_cast<CharacterControlModel *>(charFindComp(character, CHARACTER_CONTROL));
    if (!control)
        return 0;
    if (movement) {
        movement->x = control->appliedMovement.x;
        movement->y = control->appliedMovement.y;
        movement->z = control->appliedMovement.z;
    }
    return &control->appliedMovement;
}
#endif

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

// @verified - d
void ccmGetGroundAngles(Character *character, std::int16_t *angles) {
    if (!angles)
        return;
    angles[0] = 0;
    angles[1] = 0;
    CharacterControlModel *const control = static_cast<CharacterControlModel *>(charFindComp(character, CHARACTER_CONTROL));
    if (!control)
        return;
    angles[0] = control->groundPitch;
    angles[1] = control->groundYaw;
}

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
std::int32_t SetCharacterCollisionEnabled(Character *character, std::int32_t enabled) {
    return SetFlagForToken(character, CHARACTER_CONTROL, enabled);
}

std::int32_t HasCharacterControlModel(Character *character) {
    if (charFindComp(character, CHARACTER_CONTROL))
        return 1;
    return 0;
}

std::int32_t SetCharacterCollisionDimensions(Character *character, float radius, float height) {
    CharacterControlModel *const control = static_cast<CharacterControlModel *>(charFindComp(character, CHARACTER_CONTROL));
    if (!control)
        return -1;
    if (0.0f > radius)
        radius = kCharacterControlDefaultDimension;
    if (0.0f > height)
        height = kCharacterControlDefaultDimension;
    control->collisionRadius = radius;
    control->collisionHeight = height;
    return 0;
}
#endif

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

// @verified - d
float GetCharacterCollisionRadius(const Character *character) {
    const CharacterControlModel *const control = static_cast<CharacterControlModel *>(charFindComp(character, CHARACTER_CONTROL));
    return control ? control->collisionRadius : 0.0f;
}

#else

float GetCharacterCollisionRadius(const Character *character) {
    const CharacterControlModel *const control = FindCharacterControlModel(character);
    return control ? control->collisionRadius : 0.0f;
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

// @verified - d
float GetCharacterCollisionCapsuleMargin(const Character *character) {
    const CharacterControlModel *const control = static_cast<CharacterControlModel *>(charFindComp(character, CHARACTER_CONTROL));
    return control ? control->collisionCenterRadius : 0.0f;
}

#else

float GetCharacterCollisionCapsuleMargin(const Character *character) {
    const CharacterControlModel *const control = FindCharacterControlModel(character);
    return control ? control->collisionCenterRadius : 0.0f;
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#if SHENMUE_IS_DC && SHENMUE_IS_S2
float SetCharacterCollisionCapsuleMargin(Character *character, float margin) {
    CharacterControlModel *const control = static_cast<CharacterControlModel *>(charFindComp(character, SHEN_NAME(CCM_)));
    float previous = 0.0f;
    if (control) {
        previous = control->collisionCenterRadius;
        control->collisionCenterRadius = margin;
        control->flags |= 0x2000000U;
    }
    return previous;
}
#else
// @verified - d
CharacterControlModel *SetCharacterCollisionCapsuleMargin(Character *character, float margin) {
    CharacterControlModel *const control = static_cast<CharacterControlModel *>(charFindComp(character, SHEN_NAME(CCM_)));
    if (control) {
        control->flags |= 0x2000000U;
        control->collisionCenterRadius = margin;
    }
    return control;
}
#endif

#else

CharacterControlModel *SetCharacterCollisionCapsuleMargin(Character *character, float margin) {
    CharacterControlModel *const control = FindCharacterControlModel(character);
    if (control) {
        control->flags |= CCMF_PreserveCollisionRadius;
        control->collisionCenterRadius = margin;
    }
    return control;
}

#endif

#if !(SHENMUE_IS_DC && SHENMUE_IS_S2)

bool AttachCharacterControlModel(Character *character) {
    if (!character)
        return false;

    auto *const control = static_cast<CharacterControlModel *>(
        AllocateModelComponent(character, kCharacterControlToken, sizeof(CharacterControlModel), UpdateCharacterControlModel));
    if (!control)
        return false;

    control->flags = kCharacterControlInitialFlags;
    control->owner = character;
    control->maximumStepHeight = 0.40000001f;
    control->collisionRadius = 0.40000001f;
    control->collisionHeight = 0.40000001f;
    control->previousWorldPosition = GetCharacterWorldPosition(character);
    if (character == ctrlGetRootNode())
        control->flags |= kCharacterControlRootFlags;
    return true;
}

#endif

#if !(SHENMUE_IS_DC && SHENMUE_IS_S2)

bool QueueCharacterControlModelPairTask(std::uint8_t nextFunctionIndex) {
    characterControlPairTask =
        HLib::EnqueueTaskWithParameter(CharacterControlModelPairTask_Callback, nextFunctionIndex, 4, sizeof(std::uint32_t), SHEN_NAME(CCT_));
    return characterControlPairTask != nullptr;
}

#endif

#if !(SHENMUE_IS_DC && SHENMUE_IS_S2)

void DestroyCharacterControlModelPairTask() {
    HLib::Task *const task = characterControlPairTask;
    characterControlPairTask = nullptr;
    if (task)
        HLib::DestroyTask(task);
    ForEachLiveCharacterInMapOrder(ClearLiveCharacterControlForTeardown, nullptr);
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

// @verified - d
Vector3 *ccmGetFrameDisplacement(Character *character, Vector3 *displacement) {
    CharacterControlModel *const control = static_cast<CharacterControlModel *>(charFindComp(character, CHARACTER_CONTROL));
    if (!control) {
        if (displacement)
            displacement->x = displacement->y = displacement->z = 0.0f;
        return 0;
    }
    if (displacement) {
        displacement->x = control->frameDisplacement.x;
        displacement->y = control->frameDisplacement.y;
        displacement->z = control->frameDisplacement.z;
    }
    return &control->frameDisplacement;
}

// @verified - d
std::int32_t ccmHasFrameDisplacement(Character *character) {
    Vector3 displacement;
    if (!ccmGetFrameDisplacement(character, &displacement))
        return 0;
    if (0.0001f > am2Vector3LengthSquared(&displacement))
        return 0;
    return 1;
}

// @verified - d
void ccmUpdateEntityFlag(Character *character) {
    toggleCCMflagsByAmt(character, 0x400U);
}

// @verified - d
Character **GatherCharacterControlOwners() {
    CharacterControlModel *controls[129];
    if (!GatherCharacterControls(controls))
        return 0;
    Character **owner = characterControlOwners;
    for (CharacterControlModel **entry = controls; *entry; ++entry)
        *owner++ = (*entry)->owner;
    *owner = 0;
    return characterControlOwners;
}

// @verified - d
Character **GetCharacterControlOwners() {
    return GatherCharacterControlOwners();
}

#else

// Native ccmUpdateEntityFlag: marks the owner so the cylinder probe skips it.
// @verified - p
void ccmUpdateEntityFlag(Character *character) {
    if (CharacterControlModel *const control = FindCharacterControlModel(character))
        control->flags |= 0x400U;
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

// @verified - d
Character *GetPointFound() {
    return g_characterQueryPoint.found ? g_characterQueryPoint.control->owner : 0;
}

void CharacterControlUnusedNullsub() {
}

#else

// @verified - p
Character *GetPointFound() {
    return g_characterQueryPointFound ? g_characterQueryPointControl->owner : nullptr;
}

#endif

#if !(SHENMUE_IS_DC && SHENMUE_IS_S2)

// @verified - p
Character *CheckPointInCylinder_Wrapper(const Vector3 &start, const Vector3 &end) {
    g_characterQueryPointFound = 0;
    g_characterQueryPointOwner = nullptr;
    std::array<CharacterControlModel *, kMaximumCharacterCollisionCount> candidates{};
    const std::size_t count = GatherCharacterControls(candidates);
    float nearest = (std::numeric_limits<float>::max)();
    Character *result = nullptr;
    for (std::size_t index = 0; index < count; ++index) {
        CharacterControlModel &control = *candidates[index];
        const Vector3 center{control.collisionCenter.x, control.collisionCenter.y - 1.25f, control.collisionCenter.z};
        if (!PartySegmentHitsCylinder(start, end, center, control.collisionCenterRadius * 0.85000002f))
            continue;
        const float distance = PartyHorizontalDistanceSquared(center, start);
        if (distance < nearest) {
            control.flags |= 0x10000000U;
            nearest = distance;
            result = control.owner;
            g_characterQueryPointFound = 1;
            g_characterQueryPointControl = &control;
            g_characterQueryPointOwner = control.owner;
        }
    }
    return result;
}

#endif

#if !(SHENMUE_IS_DC && SHENMUE_IS_S2)

CharacterControlModel *FindCharacterControlModel(const Character *character) {
    return static_cast<CharacterControlModel *>(FindModelComponent(character, kCharacterControlToken));
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2

// @verified - d
void *mtSetupModelFigurePose(Character *character) {
    return AllocateModelComponent(character, MODEL_FIGURE_POSE, figurePoseDataSize, 0);
}

#endif

} // namespace s2
} // namespace shenmue
