#include "s2/face_controller_dc.hpp"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#include "s2/model_image_component_dc.hpp"
#include "s2/event_matrix_dc.hpp"
#include "common/matrix_stack.hpp"
#include "platform/dc/runtime_arithmetic.hpp"
#include "platform/dc/matrix.hpp"
#include "platform/dc/sdk.hpp"
#include "s2/motion_work_dc.hpp"
#include <cmath>
#include <cstring>

namespace shenmue {
namespace s2 {

Vector3 g_facialFocusTarget = {};

std::uint16_t g_facialFocusId = 0;

const std::int8_t clipMouthExpressions[16] = {0, 3, 2, 5, 4, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};

// @verified - d
void ColdArchiveInitializationNullsub() {
}

// @verified - d
void ScenarioSoundNullsub() {
}

// @verified - d
const char *GetCharacterFaceNameNullsub(const Character *) {
    return 0;
}

// @verified - d
std::uint32_t GetCharacterFaceIndexNullsub(const char *) {
    return 0;
}

// @verified - d
void SetCharacterFaceParametersNullsub(const char *, std::uint8_t, std::int16_t, std::int16_t) {
}

// @verified - d
void SetCharacterFaceSecondaryParametersNullsub(const void *, std::uint8_t, std::int16_t, std::uint8_t) {
}

std::uint32_t eyeControlFlags;
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
std::uint32_t facialRandomSeed;
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
void FacialModelCacheReleaseNullsub(std::uint8_t, std::int32_t) {
}

void FacialControllerNullsub() {
}

std::int32_t FacialControllerZeroNullsub() {
    return 0;
}
#endif

#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
static std::int32_t NextFacialRandom() {
    facialRandomSeed = facialRandomSeed * 1103515245U + 12345U;
    return (facialRandomSeed >> 16) & 0x7fff;
}
#endif

// @verified - d
MT7Node *FindFacialSubnode(MT7Node *node, std::int16_t id) {
    if (node->id == id)
        return node;
    if (node->child) {
        MT7Node *const found = FindFacialSubnode(node->child, id);
        if (found->id == id)
            return found;
    }
    if (node->sibling) {
        MT7Node *const found = FindFacialSubnode(node->sibling, id);
        if (found->id == id)
            return found;
    }
    return node;
}

#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
// @verified - d
void UpdateFacialTask(Character *character, void *payload) {
    FacialTaskData &task = *static_cast<FacialTaskData *>(payload);
    if (task.clip) {
        task.clipFrame = static_cast<std::int32_t>(static_cast<std::uint32_t>(task.clipFrame) + 1U);
        if (task.clipFrame > task.clipDuration) {
            if (task.clip[0] < 0) {
                task.clip = 0;
                task.blinkFrame = 0;
            } else {
                const std::int16_t code = task.clip[0];
                const std::int32_t duration = task.clip[1] / 2;
                task.clipDuration = duration;
                task.clipFrame = 1;
                std::int32_t expression = clipMouthExpressions[code & 15];
                std::int32_t transitionFrames = 2;
                if (task.clipLeadIn) {
                    task.clipLeadIn = 0;
                    task.clipDuration = duration - 2;
                } else if ((code & 0xfff0) && expression != 3 && task.clipDuration > 2) {
                    task.clipDuration = 2;
                    task.clipLeadIn = 1;
                    expression = 6;
                }
                if (transitionFrames < 4)
                    transitionFrames = 4;
                if (!task.clipLeadIn)
                    task.clip += 2;
                SetFacialMouthExpression(character, expression, transitionFrames, 1.0f);
            }
        }
    } else if (task.blinkInterval) {
        task.blinkFrame = static_cast<std::int32_t>(static_cast<std::uint32_t>(task.blinkFrame) + 1U);
        if (task.blinkFrame > task.blinkInterval) {
            StartFacialBlink(character);
            task.blinkFrame = 0;
        }
    }
    UpdateFacialMorphs(character);
    facxApplyEyeControl(character, task);
}
#else
void UpdateFacialTask(Character *character, void *payload) {
    FacialTaskData &task = *static_cast<FacialTaskData *>(payload);
    if (task.clip) {
        task.clipFrame = static_cast<std::int32_t>(static_cast<std::uint32_t>(task.clipFrame) + 1U);
        if (task.clipFrame > task.clipDuration) {
            if (task.clip[0] < 0) {
                task.clip = 0;
                task.blinkFrame = 0;
            } else {
                const std::int16_t code = task.clip[0];
                std::int32_t transitionFrames = task.clip[1] / 2;
                task.clipDuration = transitionFrames;
                task.clipFrame = 1;
                std::int32_t expression = clipMouthExpressions[code & 15];
                if (task.clipLeadIn) {
                    task.clipLeadIn = 0;
                    task.clipDuration = transitionFrames - 2;
                } else if ((code & 0xfff0) && expression != 3 && task.clipDuration > 2) {
                    task.clipDuration = 2;
                    task.clipLeadIn = 1;
                    expression = 6;
                }
                if (transitionFrames < 3)
                    transitionFrames = 3;
                else if (transitionFrames > 10)
                    transitionFrames = 10;
                if (!task.clipLeadIn)
                    task.clip += 2;
                SetFacialMouthExpression(character, expression, transitionFrames, 1.0f);
            }
        }
    }
    if (task.blinkInterval) {
        task.blinkFrame = static_cast<std::int32_t>(static_cast<std::uint32_t>(task.blinkFrame) + 1U);
        if (task.blinkFrame > task.blinkInterval) {
            StartFacialBlink(character);
            task.blinkFrame = NextFacialRandom() % 4 * 30;
        }
    }
    UpdateFacialMorphs(character);
    facxApplyEyeControl(character, task);
}
#endif

// @verified - d
void AttachFacialController(Character *character) {
    *reinterpret_cast<std::uint8_t *>(&eyeControlFlags) = 0;
    if (!HasCharacterFacialModel(character))
        return;
    FacialTaskData *const task = static_cast<FacialTaskData *>(AllocateModelComponent(character, CHARACTER_FACE, sizeof(FacialTaskData), UpdateFacialTask));
    const MT7Model *const source = GetImageModuleSource(character);
    const FacialModelData *const face = source ? reinterpret_cast<const FacialModelData *>(source->face) : 0;
    if (task && face) {
        task->clip = 0;
        task->clipFrame = 0;
        task->clipDuration = 0;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        task->blinkInterval = 270;
#else
        task->blinkInterval = 210;
#endif
        task->enabled = 1;
        task->blinkFrame = 0;
        task->retainedState = 0;
        task->clipLeadIn = 0;
        task->focusId = facialFocusNone;
        InitializeFacialEyeControl(task->eyes, character->model, *face);
    }
}

// @verified - d
std::uint8_t AssignFacialClip(Character *character, const std::int16_t *clip) {
    std::int32_t assigned = 0;
    if (character) {
        FacialTaskData *const task = static_cast<FacialTaskData *>(charFindComp(character, CHARACTER_FACE));
        if (task && clip[0] >= 0) {
            task->clip = clip;
            task->clipFrame = 1;
            task->clipDuration = 0;
            task->clipLeadIn = 0;
            assigned = 1;
        }
    }
    return assigned;
}

// @verified - d
void SetFacialBlinkDelay(Character *character, std::int32_t delay) {
    if (character) {
        FacialTaskData *const task = static_cast<FacialTaskData *>(charFindComp(character, CHARACTER_FACE));
        if (task)
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
            task->blinkInterval = delay;
#else
            task->blinkInterval = delay ? delay + 90 : 0;
#endif
    }
}

// @verified - d
void SetFaceFlagsForChara(Character *character, std::int32_t enabled) {
    if (character) {
        FacialTaskData *const task = static_cast<FacialTaskData *>(charFindComp(character, CHARACTER_FACE));
        if (task)
            task->enabled = enabled;
    }
}

// @verified - d
void SetEyeToChara(Character *character, const Vector3 *target, std::int16_t frames, std::int8_t mode) {
    if (!character)
        return;
    FacialTaskData *const task = static_cast<FacialTaskData *>(charFindComp(character, CHARACTER_FACE));
    if (!task)
        return;
    FacialEyeControl &eyes = task->eyes;
    eyes.rotationFlags = static_cast<std::uint8_t>(mode | 0x80);
    eyes.transitionFrames = frames;
    eyes.elapsedFrames = 0;
    eyes.target.x = 0.0f;
    eyes.target.y = 0.0f;
    eyes.target.z = 0.0f;
    if (mode == 0) {
        eyes.targetHeadRotation.x = 0;
        eyes.targetHeadRotation.y = 0;
        eyes.targetEyeRotation.x = 0;
        eyes.targetEyeRotation.y = 0;
    } else if (target) {
        eyes.target.x = target->x;
        eyes.target.y = target->y;
        eyes.target.z = target->z;
    }
    ResolveFacialEyeTarget(character, eyes);
}

// @verified - d
std::int32_t GetEyeLookHeadYaw(Character *character) {
    matrix_stack::Matrix4x4_Push();
    matrix_stack::LoadMatrix(mtwkGetBoneTransform(character, 5));
    Vector3 origin, shifted;
    matrix_stack::GetTranslation(&origin);
    Matrix4x4::preTranslate(100.0f, 0.0f, 0.0f);
    matrix_stack::GetTranslation(&shifted);
    PopCurrentMatrix(1);
    const float x = shifted.x - origin.x, z = shifted.z - origin.z;
    if (!(((x) * (x) + (z * z)) < 1.0f))
        return dc::sdk::ArcTan2Fixed(-z, x);
    return mtwkGetEntityYaw(charFindMotionwork(character));
}

// @verified - d
void ResolveFacialEyeTarget(Character *character, FacialEyeControl &eyes) {
    MT7Node *node;
    if (!character || !&eyes || !mtwkGetBoneTransform(character, 5) || !(node = eyes.headNode))
        return;
    if (eyes.rotationFlags & 0x7fU) {
        Vector3 difference, target, origin, shifted;
        matrix_stack::Matrix4x4_Push();
        matrix_stack::LoadMatrix(mtwkGetBoneTransform(character, 5));
        matrix_stack::GetTranslation(&origin);
        Matrix4x4::preTranslate(node->position.x, node->position.y, node->position.z);
        matrix_stack::GetTranslation(&shifted);
        PopCurrentMatrix(1);
        origin.y = shifted.y;
        const std::int16_t baseAngle = static_cast<std::int16_t>(-GetEyeLookHeadYaw(character));
        target.x = eyes.target.x;
        target.y = eyes.target.y;
        target.z = eyes.target.z;
        difference.y = origin.y - target.y;
        float x = origin.x - target.x, z = origin.z - target.z, squared = x * x + z * z;
        const float horizontal = std::sqrt(squared);
        difference.z = horizontal;
        eyes.targetHeadRotation.x = static_cast<std::int32_t>(dc::sdk::ArcTan2Fixed(difference.y, difference.z));
        if (eyes.targetHeadRotation.x & 0x8000)
            eyes.targetHeadRotation.x |= static_cast<std::int32_t>(0xffff0000U);
        eyes.targetHeadRotation.x /= 4;
        eyes.targetEyeRotation.x = eyes.targetHeadRotation.x;
        difference.x = target.x - origin.x;
        difference.z = target.z - origin.z;
        std::int16_t yaw = static_cast<std::int16_t>(dc::sdk::ArcTan2Fixed(-difference.z, difference.x));
        yaw = baseAngle + yaw;
        yaw /= 4;
        eyes.targetHeadRotation.y = static_cast<std::uint16_t>(yaw);
        eyes.targetEyeRotation.y = static_cast<std::uint16_t>(yaw);
    }
    std::int32_t duration = static_cast<std::int16_t>(eyes.transitionFrames - eyes.elapsedFrames);
    if (duration < 1)
        duration = 1;
    if (eyes.targetHeadRotation.x & 0x8000) {
        eyes.targetHeadRotation.x |= static_cast<std::int32_t>(0xffff0000U);
        eyes.targetEyeRotation.x |= static_cast<std::int32_t>(0xffff0000U);
    }
    if (eyes.targetHeadRotation.y & 0x8000)
        eyes.targetHeadRotation.y |= static_cast<std::int32_t>(0xffff0000U);
    if (eyes.targetEyeRotation.y & 0x8000)
        eyes.targetEyeRotation.y |= static_cast<std::int32_t>(0xffff0000U);
    if (eyes.targetHeadRotation.x > eyes.pitchUpper) {
        eyes.targetHeadRotation.x = eyes.pitchUpper;
        eyes.targetEyeRotation.x = eyes.pitchUpper;
    } else if (eyes.targetHeadRotation.x < eyes.pitchLower) {
        eyes.targetHeadRotation.x = eyes.pitchLower;
        eyes.targetEyeRotation.x = eyes.pitchLower;
    }
    if (eyes.targetHeadRotation.y > eyes.headYawUpper)
        eyes.targetHeadRotation.y = eyes.headYawUpper;
    else if (eyes.targetHeadRotation.y < eyes.headYawLower)
        eyes.targetHeadRotation.y = eyes.headYawLower;
    if (eyes.targetEyeRotation.y > eyes.eyeYawUpper)
        eyes.targetEyeRotation.y = eyes.eyeYawUpper;
    else if (eyes.targetEyeRotation.y < eyes.eyeYawLower)
        eyes.targetEyeRotation.y = eyes.eyeYawLower;
    const std::int32_t headPitchDifference = static_cast<std::int32_t>(static_cast<std::uint32_t>(eyes.targetHeadRotation.x) - eyes.headRotation.x);
    eyes.headRotationStep.x = headPitchDifference / duration;
    eyes.headRotationStep.y = (static_cast<std::int16_t>(eyes.targetHeadRotation.y) - static_cast<std::int16_t>(eyes.headRotation.y)) / duration;
    const std::int32_t eyePitchDifference = static_cast<std::int32_t>(static_cast<std::uint32_t>(eyes.targetEyeRotation.x) - eyes.eyeRotation.x);
    eyes.eyeRotationStep[0] = eyePitchDifference / duration;
    eyes.eyeRotationStep[1] = (static_cast<std::int16_t>(eyes.targetEyeRotation.y) - static_cast<std::int16_t>(eyes.eyeRotation.y)) / duration;
}

// @verified - d
void AdvanceFacialEyeRotation(FacialEyeControl &eyes) {
    if (++eyes.elapsedFrames <= eyes.transitionFrames) {
        eyes.headRotation.x = static_cast<std::int32_t>(static_cast<std::uint32_t>(eyes.headRotation.x) + eyes.headRotationStep.x);
        eyes.headRotation.y = static_cast<std::int32_t>(static_cast<std::uint32_t>(eyes.headRotation.y) + eyes.headRotationStep.y);
        eyes.eyeRotation.x = static_cast<std::int32_t>(static_cast<std::uint32_t>(eyes.eyeRotation.x) + eyes.eyeRotationStep[0]);
        eyes.eyeRotation.y = static_cast<std::int32_t>(static_cast<std::uint32_t>(eyes.eyeRotation.y) + eyes.eyeRotationStep[1]);
    } else {
        const std::uint8_t mode = eyes.rotationFlags & 0x7fU;
        if (mode != 2)
            eyes.rotationFlags = mode;
        eyes.elapsedFrames = eyes.transitionFrames;
        eyes.headRotation.x = eyes.targetHeadRotation.x;
        eyes.headRotation.y = eyes.targetHeadRotation.y;
        eyes.eyeRotation.x = eyes.targetEyeRotation.x;
        eyes.eyeRotation.y = eyes.targetEyeRotation.y;
    }
    if (*reinterpret_cast<const std::uint8_t *>(&eyeControlFlags) & 1U) {
        if (eyes.headRotation.x > eyes.pitchUpper) {
            eyes.headRotation.x = eyes.pitchUpper;
            eyes.eyeRotation.x = eyes.pitchUpper;
        } else if (eyes.headRotation.x < eyes.pitchLower) {
            eyes.headRotation.x = eyes.pitchLower;
            eyes.eyeRotation.x = eyes.pitchLower;
        }
        if (eyes.headRotation.y > eyes.headYawUpper)
            eyes.headRotation.y = eyes.headYawUpper;
        else if (eyes.headRotation.y < eyes.headYawLower)
            eyes.headRotation.y = eyes.headYawLower;
        if (eyes.eyeRotation.y > eyes.eyeYawUpper)
            eyes.eyeRotation.y = eyes.eyeYawUpper;
        else if (eyes.eyeRotation.y < eyes.eyeYawLower)
            eyes.eyeRotation.y = eyes.eyeYawLower;
    }
}

// @verified - d
void InitializeFacialEyeControl(FacialEyeControl &eyes, MT7Node *root, const FacialModelData &face) {
    eyes.state[0] = 0;
    eyes.state[1] = 0;
    eyes.state[2] = 0;
    eyes.state[3] = 0;
    eyes.parameters[0] = 0;
    eyes.parameters[1] = 0;
    eyes.parameters[2] = 0;
    eyes.parameters[3] = 0;
    eyes.enabled = 1;
    eyes.rotationFlags = 0;
    eyes.target.x = 0.0f;
    eyes.target.y = 0.0f;
    eyes.target.z = 0.0f;
    eyes.eyeNode = eyes.headNode = 0;
    eyes.headRotation.y = eyes.headRotation.x = 0;
    eyes.eyeRotation.y = eyes.eyeRotation.x = 0;
    eyes.targetHeadRotation.y = eyes.targetHeadRotation.x = 0;
    eyes.targetEyeRotation.y = eyes.targetEyeRotation.x = 0;
    eyes.headRotationStep.y = eyes.headRotationStep.x = 0;
    eyes.eyeRotationStep[1] = eyes.eyeRotationStep[0] = 0;
    eyes.pitchUpper = face.lookLimits[1];
    eyes.pitchLower = static_cast<std::int32_t>(0U - static_cast<std::uint32_t>(face.lookLimits[0]));
    eyes.headYawUpper = face.lookLimits[2];
    eyes.headYawLower = static_cast<std::int32_t>(0U - static_cast<std::uint32_t>(face.lookLimits[3]));
    eyes.eyeYawUpper = face.lookLimits[5];
    eyes.eyeYawLower = static_cast<std::int32_t>(0U - static_cast<std::uint32_t>(face.lookLimits[4]));
    eyes.transitionFrames = 0;
    eyes.elapsedFrames = 0;
    eyes.headNode = FindFacialSubnode(root, 0x51);
    if (eyes.headNode == root) {
        eyes.headNode = FindFacialSubnode(root, 0x4d);
        if (eyes.headNode == root)
            eyes.headNode = 0;
    }
    eyes.eyeNode = FindFacialSubnode(root, 0x52);
    if (eyes.eyeNode == root) {
        eyes.eyeNode = FindFacialSubnode(root, 0x4e);
        if (eyes.eyeNode == root)
            eyes.eyeNode = 0;
    }
}

// @verified - d
void facxApplyEyeControl(Character *character, FacialTaskData &task) {
    FacialEyeControl &eyes = task.eyes;
    switch (eyes.rotationFlags & 0x7fU) {
    case 2:
        ResolveFacialEyeTarget(character, eyes);
        break;
    case 1:
        if (static_cast<std::int16_t>(g_facialFocusId) == facialFocusNone) {
            task.focusId = facialFocusNone;
        } else if (static_cast<std::int16_t>(task.focusId) != static_cast<std::int16_t>(g_facialFocusId)) {
            task.focusId = g_facialFocusId;
            const void *const clip = charFindComp(character, CHARACTER_CLIPPER);
            if (clip) {
                if (static_cast<std::int16_t>(g_facialFocusId) != *reinterpret_cast<const std::int16_t *>(static_cast<const char *>(clip) + 0x0a))
                    SetEyeToChara(character, &g_facialFocusTarget, 8, 1);
            }
        } else {
            ResolveFacialEyeTarget(character, eyes);
        }
        break;
    }
    if (!(eyes.rotationFlags & 0x80U))
        return;
    AdvanceFacialEyeRotation(eyes);
    if (eyes.headRotation.x > 0 && eyes.pitchUpper)
        SetCharacterEyelidPitch(character, static_cast<float>(eyes.headRotation.x) / static_cast<float>(eyes.pitchUpper));
    else
        SetCharacterEyelidPitch(character, 0.0f);
    MT7Node *node = eyes.headNode;
    if (node) {
        node->rotation.x = 0;
        node->rotation.y = eyes.headRotation.x;
        node->rotation.z = eyes.headRotation.y;
    }
    node = eyes.eyeNode;
    if (node) {
        node->rotation.x = 0;
        node->rotation.y = eyes.eyeRotation.x;
        node->rotation.z = eyes.eyeRotation.y;
    }
}

} // namespace s2
} // namespace shenmue

#endif
