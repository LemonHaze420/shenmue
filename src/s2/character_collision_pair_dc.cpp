#include "s2/character_collision_task_dc.hpp"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#include "platform/dc/am2_vector.hpp"
#include <cmath>
#include "s2/field_query_dc.hpp"
#if SHENMUE_IS_DC && SHENMUE_IS_S2
#include "platform/dc/matrix.hpp"
#include "s2/character_dc.hpp"
#include "s2/event_matrix_dc.hpp"
#include "s2/motion_work_dc.hpp"
#endif

namespace shenmue {
namespace s2 {

#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
std::int32_t FindFieldSegmentOffsetInWorld(Vector3 *output, const Vector3 *destination, const Vector3 *origin);
void mtwkGetPendingRootTranslation(const MotionWork *work, Vector3 *translation);
std::int32_t Vector3_ComputeAngleBetween(const Vector3 &first, const Vector3 &second);

union PairShare {
    Vector3 value;
    Vector3T<std::uint32_t> bits;
};

static inline void CheckPairComponent(PairShare *share, unsigned i, std::uint32_t bits) {
    if (bits - 0x00800000U > 0x7effffffU && bits + 0x7f800000U > 0x7effffffU && bits != 0 && bits != 0x80000000U)
        share->value[i] = 0.0f;
}

static inline void CheckPairAdjustment(PairShare *share) {
    CheckPairComponent(share, 0, share->bits.x);
    CheckPairComponent(share, 1, share->bits.y);
    CheckPairComponent(share, 2, share->bits.z);
}
#endif

// @verified - d
std::int32_t ResolveCharacterControlPair(CharacterControlModel *first, CharacterControlModel *second) {
    Vector3 firstCenter, secondCenter, direction;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    Vector3 share;
    const unsigned immovable = CharacterControlPairImmovable;
#else
    const unsigned immovable = CharacterControlPairImmovable | CCMF_Immovable;
#endif
    am2Vector3Add(&firstCenter, &first->collisionCenter, &first->pairAdjustment);
    am2Vector3Add(&secondCenter, &second->collisionCenter, &second->pairAdjustment);
    if ((firstCenter.y - secondCenter.y < 0.0f ? -(firstCenter.y - secondCenter.y) : firstCenter.y - secondCenter.y) > 2.5f)
        return 0;
    am2Vector3Subtract(&direction, &secondCenter, &firstCenter);
    direction.y = 0.0f;
    float squared = direction.x * direction.x;
    squared += direction.y * direction.y;
    squared += direction.z * direction.z;
    const float radius = first->collisionCenterRadius + second->collisionCenterRadius;
    if (!(radius * radius > squared))
        return 0;
    float overlap = radius - std::sqrt(squared);
    if (std::fabs(squared) >= kCharacterControlEpsilon) {
        am2Vector3NormalizeInPlace(&direction);
    } else {
        direction.x = 1.0f;
        direction.y = 0.0f;
        direction.z = 0.0f;
    }
    const float sum = first->displacementSquared + second->displacementSquared;
    float firstWeight, secondWeight;
    if (std::fabs(sum) >= kCharacterControlEpsilon) {
        firstWeight = first->displacementSquared / sum;
        if (firstWeight < 0.0f)
            firstWeight = -firstWeight;
        secondWeight = second->displacementSquared / sum;
        if (secondWeight < 0.0f)
            secondWeight = -secondWeight;
    } else {
        firstWeight = 0.5f;
        secondWeight = 0.5f;
    }
    if (first->flags & immovable) {
        secondWeight = firstWeight = 0.0f;
        if (!(second->flags & immovable))
            secondWeight = 1.0f;
    } else if (second->flags & immovable) {
        secondWeight = 0.0f;
        firstWeight = 1.0f;
    }
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    am2Vector3Scale(&share, &direction, -overlap * firstWeight);
    am2Vector3AddInPlace(&first->pairAdjustment, &share);
    am2Vector3Scale(&share, &direction, overlap * secondWeight);
    am2Vector3AddInPlace(&second->pairAdjustment, &share);
#else
    PairShare firstShare, secondShare;
    Vector3 hit, otherHit;
    am2Vector3Scale(&firstShare.value, &direction, -overlap * firstWeight);
    am2Vector3Scale(&secondShare.value, &direction, overlap * secondWeight);
    const std::uint32_t flags = first->flags | second->flags;
    if ((flags & (CharacterControlUseConfiguredCapsule | CCMF_LookMode | CCMF_Immovable)) == CharacterControlUseConfiguredCapsule) {
        CharacterControlModel *fine, *other;
        PairShare *fineShare, *otherShare;
        float fineWeight, otherWeight;
        std::int32_t resolve = 0, fineRebased = 0, otherRebased = 0, blocked = 0;
        if (first->flags & CharacterControlUseConfiguredCapsule) {
            fine = first;
            other = second;
            fineWeight = firstWeight;
            otherWeight = secondWeight;
            fineShare = &firstShare;
            otherShare = &secondShare;
        } else {
            fine = second;
            other = first;
            fineWeight = secondWeight;
            otherWeight = firstWeight;
            fineShare = &secondShare;
            otherShare = &firstShare;
        }
        am2Vector3Add(&firstCenter, &fine->collisionCenter, &fineShare->value);
        am2Vector3Add(&secondCenter, &other->collisionCenter, &otherShare->value);
        firstCenter.y += 0.4f;
        secondCenter.y += 0.4f;
        Vector3 *const probeHit = &hit;
        std::int32_t fineWalled = RaycastInWorldGrid(probeHit, &firstCenter, fine->collisionRadius * 1.1f);
        std::int32_t otherWalled = RaycastInWorldGrid(&otherHit, &secondCenter, other->collisionRadius * 1.05f);
        fineShare->value.x = fineShare->value.x;
        fineShare->value.y = fineShare->value.y;
        fineShare->value.z = fineShare->value.z;
        if (fineWeight != 0.0f && fineWalled && FindFieldSegmentOffsetInWorld(probeHit, &secondCenter, &firstCenter))
            blocked = 1;
        if (blocked)
            fineWalled = otherWalled = 0;
        if (fineWeight != 0.0f && fineWalled) {
            if (fine->displacementSquared < 0.001f) {
                if (otherWalled) {
                    fineShare->value.x = 0.0f;
                    fineShare->value.y = 0.0f;
                    fineShare->value.z = 0.0f;
                    otherShare->value.x = 0.0f;
                    otherShare->value.y = 0.0f;
                    otherShare->value.z = 0.0f;
                    am2Vector3Scale(&firstShare.value, &direction, -overlap * 0.1f);
                    am2Vector3Scale(&secondShare.value, &direction, overlap * 0.1f);
                } else if (other->displacementSquared <= fine->displacementSquared) {
                    if (Vector3_ComputeAngleBetween(fine->residualMovement, fineShare->value) < -0.707f) {
                        am2Vector3Scale(&fineShare->value, &fineShare->value, 0.1f);
                        am2Vector3SubtractInPlace(&otherShare->value, &fineShare->value);
                    }
                    mtwkGetPendingRootTranslation(charFindMotionwork(fine->owner), &fineShare->value);
                    am2Vector3Scale(&fineShare->value, &fineShare->value, -1.0f);
                } else {
                    am2Vector3SubtractInPlace(&otherShare->value, &fineShare->value);
                    fineShare->value.x = 0.0f;
                    fineShare->value.y = 0.0f;
                    fineShare->value.z = 0.0f;
                }
            } else {
                if (!otherWalled && Vector3_ComputeAngleBetween(fine->residualMovement, fineShare->value) < -0.707f) {
                    am2Vector3Scale(&fineShare->value, &fineShare->value, 0.1f);
                    am2Vector3SubtractInPlace(&otherShare->value, &fineShare->value);
                }
                mtwkGetPendingRootTranslation(charFindMotionwork(fine->owner), &fineShare->value);
                am2Vector3Scale(&fineShare->value, &fineShare->value, -1.0f);
            }
        }
        am2Vector3Add(&firstCenter, &fine->collisionCenter, &fineShare->value);
        am2Vector3Add(&secondCenter, &other->collisionCenter, &otherShare->value);
        firstCenter.y += 0.4f;
        secondCenter.y += 0.4f;
        fineWalled = RaycastInWorldGrid(&hit, &firstCenter, fine->collisionRadius);
        otherWalled = RaycastInWorldGrid(&otherHit, &secondCenter, other->collisionRadius);
        if (blocked)
            fineWalled = otherWalled = 0;
        if (fineWalled) {
            if (!otherWalled) {
                fineWeight = 0.0f;
                otherWeight = 1.0f;
            }
            resolve = 1;
        } else if (otherWalled && otherWeight != 0.0f) {
            fineWeight = 0.5f;
            if (fine->displacementSquared > 0.001f)
                fineWeight = 1.0f;
            otherWeight = 0.0f;
            resolve = 1;
        }
        if (resolve) {
            am2Vector3Subtract(&direction, &secondCenter, &firstCenter);
            direction.y = 0.0f;
            squared = direction.x * direction.x;
            squared += direction.y * direction.y;
            squared += direction.z * direction.z;
            if (radius * radius > squared) {
                if (std::fabs(squared) >= kCharacterControlEpsilon) {
                    am2Vector3NormalizeInPlace(&direction);
                } else {
                    direction.x = 1.0f;
                    direction.y = 0.0f;
                    direction.z = 0.0f;
                }
                overlap = radius - std::sqrt(squared);
                am2Vector3Scale(&fineShare->value, &direction, -overlap * fineWeight);
                am2Vector3Scale(&otherShare->value, &direction, overlap * otherWeight);
                fineRebased = otherRebased = 1;
            }
        }
        am2Vector3Add(&firstCenter, &fine->collisionCenter, &fineShare->value);
        am2Vector3Add(&secondCenter, &other->collisionCenter, &otherShare->value);
        firstCenter.y += 0.4f;
        secondCenter.y += 0.4f;
        if (RaycastInWorldGrid(&hit, &firstCenter, fine->collisionRadius) && !blocked) {
            hit.y -= 0.4f;
            am2Vector3Subtract(&fineShare->value, &hit, &fine->collisionCenter);
            fineRebased = 1;
        }
        if ((std::fabs(otherShare->value.x) >= kCharacterControlEpsilon ||
                std::fabs(otherShare->value.y) >= kCharacterControlEpsilon || std::fabs(otherShare->value.z) >= kCharacterControlEpsilon) &&
            (other->flags & (CCMF_FineRaycast | CCMF_EvaluateMotion)) == (CCMF_FineRaycast | CCMF_EvaluateMotion)) {
            if (RaycastInWorldGrid(&otherHit, &secondCenter, other->collisionRadius) && !blocked) {
                otherHit.y -= 0.4f;
                am2Vector3Subtract(&otherShare->value, &otherHit, &other->collisionCenter);
                otherRebased = 1;
            }
        }
        if (fineRebased)
            am2Vector3Subtract(&fineShare->value, &fineShare->value, &fine->pairAdjustment);
        if (otherRebased)
            am2Vector3Subtract(&otherShare->value, &otherShare->value, &other->pairAdjustment);
        CheckPairAdjustment(fineShare);
        CheckPairAdjustment(otherShare);
    }
    am2Vector3AddInPlace(&first->pairAdjustment, &firstShare.value);
    am2Vector3AddInPlace(&second->pairAdjustment, &secondShare.value);
#endif
    return 1;
}

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// Sphere chain and count at offsets 0x74 and 0x78.
struct CharacterControlSphereChain {
    Vector4 *spheres;
    std::int32_t count;
};

std::int32_t ccmBuildCollisionSpheres(CharacterControlModel *ccm) {
    Vector3 position, head;
    Vector4 *sphere = reinterpret_cast<CharacterControlSphereChain *>(ccm->retainedShapeState)->spheres;
    Vector4 *middle = 0;
    std::int32_t count = 0;
    GetCharacterWorldPosition(ccm->owner, &position);
    matrix_stack::PushUnitMatrix();
    matrix_stack::LoadMatrix(mtwkGetBoneTransform(charFindMotionwork(ccm->owner), 5));
    Matrix4x4::preTranslate(0.025f, 0.0f, 0.05f);
    matrix_stack::GetTranslation(&head);
    PopCurrentMatrix(1);
    float distance = position.x - head.x;
    const float dz = position.z - head.z;
    distance = distance * distance + dz * dz;
    if (distance > 0.2f * 0.2f) {
        middle = sphere++;
        ++count;
    }
    sphere->x = position.x;
    sphere->y = position.y;
    sphere->z = position.z;
    sphere->w = 0.4f;
    ++sphere;
    ++count;
    if (middle) {
        sphere->x = head.x;
        sphere->y = head.y;
        sphere->z = head.z;
        sphere->w = 0.15f;
        ++sphere;
        ++count;
    }
    sphere->w = 0.0f;
    if (middle) {
        middle->x = (position.x + head.x) * 0.5f;
        middle->y = position.y;
        middle->z = (position.z + head.z) * 0.5f;
        middle->w = CalculateDistanceBetweenPoints(reinterpret_cast<const Vector3 *>(middle), &position) + 0.4f;
    }
    reinterpret_cast<CharacterControlSphereChain *>(ccm->retainedShapeState)->count = count;
    return count;
}
#endif

} // namespace s2
} // namespace shenmue

#endif
