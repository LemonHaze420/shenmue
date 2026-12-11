#include "shenmue_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/task/vf_stage_utils_dc.h"
#include "s1/task/char_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/pack_base_dc.h"
#include "s1/task/vf_collision_math_dc.h"
#include "platform/dc/sdk_dc.h"
#include <string.h>

void vfSetStageAnimationIndex(int16_t index, int8_t value) {
    const int16_t offset = ((int16_t)(index * sizeof(VFStageAnimationWork)));
    VFStageAnimationWork *work = ((VFStageAnimationWork *)(((SHEN_BYTE *)(g_vfStageAnimationWork)) + offset));
    work->index = value;
}

void vfSetupVOBJFromDYNA(int16_t index, const shen_name *name, int32_t nodeCount, const int32_t *nodeKinds, uint32_t frameRate, int32_t startFrame,
    uint32_t maximumFrame, uint32_t soundCommand) {
    const int16_t offset = ((int16_t)(index * sizeof(VFStageAnimationWork)));
    VFStageAnimationWork *work = ((VFStageAnimationWork *)(((SHEN_BYTE *)(g_vfStageAnimationWork)) + offset));
    const SHEN_BYTE *chunk;
    const SHEN_BYTE *entry;
    work->flags |= 1U;
    work->animatedNodeCount = nodeCount;
    work->animatedNodeKinds = nodeKinds;
    work->frameRate = frameRate;
    work->startFrame = startFrame;
    work->maximumFrame = maximumFrame;
    work->reactionSoundCommand = soundCommand;
    chunk = PACK_GetCurrentDYNAChunk();
    entry = MAPINFO_FindNativeChunk(name, ((SHEN_BYTE *)(chunk + 8)));
    work->keyframeData = ((const int32_t *)(entry + 8));
}

void vfAddStageObjectShape(int16_t index, uint32_t flags, const VFStageObjectShape *shape) {
    const int16_t offset = ((int16_t)(index * sizeof(VFStageAnimationWork)));
    VFStageAnimationWork *work = ((VFStageAnimationWork *)(((SHEN_BYTE *)(g_vfStageAnimationWork)) + offset));
    if (shape->type == 3U) {
        work->flags &= 0xfffffff9U;
        work->shapeCount = 0;
    } else {
        int8_t shapeOffset;
        VFStageObjectShape *destination;
        work->flags |= flags;
        shapeOffset = ((int8_t)(((int8_t)(work->shapeCount)) * sizeof(VFStageObjectShape)));
        destination = ((VFStageObjectShape *)(((SHEN_BYTE *)(work->shapes)) + shapeOffset));
        memcpy(destination, shape, sizeof(VFStageObjectShape));
        work->shapeCount = ((int32_t)(((uint32_t)(work->shapeCount)) + 1U));
    }
}

void vfSetStageObjectReaction(int16_t index, int8_t strength, int8_t type, int16_t parameter, int32_t sound) {
    const int16_t offset = ((int16_t)(index * sizeof(VFStageAnimationWork)));
    VFStageAnimationWork *work = ((VFStageAnimationWork *)(((SHEN_BYTE *)(g_vfStageAnimationWork)) + offset));
    work->hitGuardStrength = strength;
    work->hitReactionGuardType = type;
    work->hitParameter = parameter;
    work->hitReactionSoundCommand = sound;
}

void vfSetStageObjectResponse(int16_t index, int32_t sound, uint32_t flags, int32_t axisStep, int32_t rotation, float response, float groundOffset) {
    const int16_t offset = ((int16_t)(index * sizeof(VFStageAnimationWork)));
    VFStageAnimationWork *work = ((VFStageAnimationWork *)(((SHEN_BYTE *)(g_vfStageAnimationWork)) + offset));
    work->landingSoundCommand = sound;
    work->flags |= flags;
    work->axisRotateStep = axisStep;
    work->rotationAmount = rotation;
    work->launchResponse = 0.5f - response * 0.0166f < 0.01f ? 29.518071f : response;
    work->groundOffset = groundOffset;
}

void vfSetStageObjectAttachment(int16_t index, int8_t bone, const Vector3 *position, const Vector3i *rotation) {
    const int16_t offset = ((int16_t)(index * sizeof(VFStageAnimationWork)));
    VFStageAnimationWork *work = ((VFStageAnimationWork *)(((SHEN_BYTE *)(g_vfStageAnimationWork)) + offset));
    work->boneId = bone;
    work->position = *position;
    work->rotation = *rotation;
}

void vfSetStageAnimationFlags(int16_t index, uint32_t flags) {
    const int16_t offset = ((int16_t)(index * sizeof(VFStageAnimationWork)));
    VFStageAnimationWork *work = ((VFStageAnimationWork *)(((SHEN_BYTE *)(g_vfStageAnimationWork)) + offset));
    work->flags |= flags;
}

void vfCreateStageObject(int16_t index, Character *character, int16_t animation) {
    int16_t animationOffset;
    const int16_t offset = ((int16_t)(index * sizeof(VFStageObject)));
    VFStageObject *object = ((VFStageObject *)(((SHEN_BYTE *)(g_vfStageObjectPool)) + offset));
    if (ccowHasAnyCharaFlags(character, 0x80U))
        object->savedCollisionFlags |= 0x80U;
    if (ccowHasAnyCharaFlags(character, 2U))
        object->savedCollisionFlags |= 2U;
    if (ccowHasAnyCharaFlags(character, 4U))
        object->savedCollisionFlags |= 4U;
    if (ccowHasAnyCharaFlags(character, 1U))
        object->savedCollisionFlags |= 1U;
    ccowEnableCharaFlags(character, 0x80U);
    ccowDisableCharaFlags(character, 7U);
    animationOffset = ((int16_t)(animation * sizeof(VFStageAnimationWork)));
    object->definition = ((VFStageAnimationWork *)(((SHEN_BYTE *)(g_vfStageAnimationWork)) + animationOffset));
    object->currentCharacter = character;
    object->character = character;
    CHAR_SetMotionFlags(character, 3, 1);
    CHAR_GetPosition(character, &object->position);
    CHAR_GetWorldRotation(character, ((Vector3i *)(object->u.orientation)));
    *object->previousLink = object->next;
    if (object->next)
        object->next->previousLink = object->previousLink;
    object->next = g_vfStageObjects;
    g_vfStageObjects = &(*object);
    object->previousLink = &g_vfStageObjects;
    if (object->next)
        object->next->previousLink = &object->next;
}

void vfAssignStageObjectByChara(int16_t index, Character *character, uint32_t flags) {
    const int16_t offset = ((int16_t)(index * sizeof(VFStageObject)));
    VFStageObject *object = ((VFStageObject *)(((SHEN_BYTE *)(g_vfStageObjectPool)) + offset));
    object->retained08 |= flags;
    ccowEnableCharaFlags(character, 0x80U);
    ccowDisableCharaFlags(character, 7U);
    object->secondaryCharacter = character;
    CHAR_SetMotionFlags(character, 3, 0);
}

void vfSetStageObjectPosition(int16_t index, float x, float y, float z) {
    const int16_t offset = ((int16_t)(index * sizeof(VFStageObject)));
    VFStageObject *object = ((VFStageObject *)(((SHEN_BYTE *)(g_vfStageObjectPool)) + offset));
    object->position.x = x;
    object->position.y = y;
    object->position.z = z;
    CHAR_SetWorldPosition(object->currentCharacter, &object->position);
}

void vfSetStageObjectRotation(int16_t index, uint32_t x, uint32_t y, uint32_t z) {
    const int16_t offset = ((int16_t)(index * sizeof(VFStageObject)));
    VFStageObject *object = ((VFStageObject *)(((SHEN_BYTE *)(g_vfStageObjectPool)) + offset));
    object->u.orientation[0] = x & 0xffffU;
    object->u.orientation[1] = y & 0xffffU;
    object->u.orientation[2] = z & 0xffffU;
    CHAR_SetWorldRotation(object->currentCharacter, ((Vector3i *)(object->u.orientation)));
}

void vfSetStageObjectFlags(int16_t index, uint32_t flags) {
    const int16_t offset = ((int16_t)(index * sizeof(VFStageObject)));
    VFStageObject *object = ((VFStageObject *)(((SHEN_BYTE *)(g_vfStageObjectPool)) + offset));
    object->retained08 |= flags;
}

void vfSetStageObjectControlFlags(int16_t index, uint32_t flags) {
    const int16_t offset = ((int16_t)(index * sizeof(VFStageObject)));
    VFStageObject *object = ((VFStageObject *)(((SHEN_BYTE *)(g_vfStageObjectPool)) + offset));
    object->retained08 |= flags;
}

void vfUpdateAdvanceAllStageObjects() {
    VFStageObject *object;
    for (object = g_vfStageObjects; object; object = object->next)
        vfAdvanceStageObject(object);
}

uint32_t vfStageObjectHasCharacterContact(int16_t index, Character *character) {
    uint32_t slot;
    const int16_t offset = ((int16_t)(index * sizeof(VFStageObject)));
    const VFStageObject *object = ((const VFStageObject *)(((const SHEN_BYTE *)(g_vfStageObjectPool)) + offset));
    for (slot = 0; slot < 4; ++slot) {
        if ((object->retained10 & (1U << slot)) && g_vfStageCollisionGame->actors[slot]->character == character)
            return 1;
    }
    return 0;
}

uint32_t vfStageObjectHasSlotContact(int16_t index, int32_t slot) {
    uint8_t team;
    const int16_t offset = ((int16_t)(index * sizeof(VFStageObject)));
    const VFStageObject *object = ((const VFStageObject *)(((const SHEN_BYTE *)(g_vfStageObjectPool)) + offset));
    uint32_t contactIndex;
    if (slot >= 0 && slot < 4)
        return object->retained10 & (1U << slot);
    team = slot == -2 ? 0 : 1;
    for (contactIndex = 0; contactIndex < 4; ++contactIndex) {
        if ((object->retained10 & (1U << contactIndex)) && g_vfStageCollisionGame->slotTeamId[contactIndex] == team)
            return 1;
    }
    return 0;
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "platform/dc/matrix_dc.h"
#include "s1/task/vf_stage_utils_dc.h"
#include "s1/task/char_dc.h"
#include "s1/task/pack_base_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/motion_dc.h"
#include "s1/matrix_stack_dc.h"
#include <mathf.h>
#include <string.h>
VFStageAnimationWork *g_vfStageAnimationSlots[8] = SHEN_ZERO;
VFStageObject *g_vfStageObjectsByIndex[20] = SHEN_ZERO;
VFStageObject *g_vfStageObjects = nullptr;
float g_vfStageObjectMaximumDistanceSquared = 16.0f;

void vfFreeStageObjects() {
    VFStageObject *object;
    int32_t index;
    for (object = g_vfStageObjects; object; object = object->next) {
        if (!object->u1.state) {
            if (!(object->savedCollisionFlags & 0x80U))
                ccowDisableCharaFlags(object->otherCharacter2, 0x80U);
            if (object->savedCollisionFlags & 2U)
                ccowEnableCharaFlags(object->otherCharacter2, 2U);
            if (object->savedCollisionFlags & 4U)
                ccowEnableCharaFlags(object->otherCharacter2, 4U);
            if (object->savedCollisionFlags & 1U)
                ccowEnableCharaFlags(object->otherCharacter2, 1U);
        }
    }
    for (index = 0; index < 8; ++index) {
        if (g_vfStageAnimationSlots[index]) {
            HLib_FreeTaskDataDefault(((TaskData *)(g_vfStageAnimationSlots[index])));
            g_vfStageAnimationSlots[index] = nullptr;
        }
    }
    for (index = 0; index < 20; ++index) {
        if (g_vfStageObjectsByIndex[index]) {
            if (g_vfStageObjectsByIndex[index]->keyframeCursors)
                HLib_FreeTaskDataDefault(((TaskData *)(g_vfStageObjectsByIndex[index]->keyframeCursors)));
            HLib_FreeTaskDataDefault(((TaskData *)(g_vfStageObjectsByIndex[index])));
            g_vfStageObjectsByIndex[index] = nullptr;
        }
    }
    g_vfStageObjects = nullptr;
}

void vfSetStageAnimationIndex(VFStageIndex index, int8_t value) {
    VFStageAnimationWork *const work = ((VFStageAnimationWork *)(HLib_AllocHeapMemBlock(sizeof(VFStageAnimationWork), SHEN_NAME4('V', 'O', 'B', 'J'))));
    if (work) {
        memset(work, 0, sizeof(*work));
        g_vfStageAnimationSlots[index] = work;
        work->u.index = ((uint8_t)(value));
    }
}

void vfSetupVOBJFromDYNA(VFStageIndex index, const shen_name *name, int32_t nodeCount, const int16_t *nodeKinds, uint32_t frameRate, int32_t startFrame,
    uint32_t maximumFrame, uint32_t soundCommand) {
    VFStageAnimationWork *work = &(*g_vfStageAnimationSlots[index]);
    const SHEN_BYTE *dyna;
    const SHEN_BYTE *entry;
    work->u1.flags |= 1U;
    work->animatedNodeCount = nodeCount;
    work->animatedNodeKinds = nodeKinds;
    work->frameRate = frameRate;
    work->startFrame = startFrame;
    work->maximumFrame = maximumFrame;
    work->reactionSoundCommand = soundCommand;
    dyna = PACK_GetCurrentDYNAChunk();
    entry = MAPINFO_FindNativeChunk(name, ((SHEN_BYTE *)(dyna + 8)));
    entry += 8;
    work->keyframeData = ((const int32_t *)(entry));
}

void vfAddStageObjectShape(VFStageIndex index, uint32_t flags, const VFStageObjectShape *shape) {
    VFStageAnimationWork *work = g_vfStageAnimationSlots[index];
    if (shape->type == 3) {
        work->u1.flags &= ~6U;
        work->u2.shapeCount = 0;
    } else {
        work->u1.flags |= flags;
        *((VFStageObjectShape *)(((SHEN_BYTE *)(work->u3.shapes)) + ((int8_t)(work->u2.shapeCount * sizeof(VFStageObjectShape))))) = *shape;
        work->u2.shapeCount = ((int32_t)(((uint32_t)(work->u2.shapeCount)) + 1U));
        switch (shape->type) {
        case 1: {
            const float extent = shape->values[3] + shape->values[3] + 1.0f;
            const float squared = extent * extent;
            if (squared > g_vfStageObjectMaximumDistanceSquared)
                g_vfStageObjectMaximumDistanceSquared = squared;
            break;
        }
        case 2: {
            const float x = ((const float *)(shape))[3] + ((const float *)(shape))[5];
            const float z = ((const float *)(shape))[4] + ((const float *)(shape))[6];
            const float squared = SHEN_FMA(x, x, z * z);
            if (squared > g_vfStageObjectMaximumDistanceSquared)
                g_vfStageObjectMaximumDistanceSquared = squared;
            break;
        }
        }
    }
}

void vfSetStageObjectReaction(VFStageIndex index, int8_t strength, int8_t type, int16_t parameter, int32_t sound) {
    VFStageAnimationWork *work = &(*g_vfStageAnimationSlots[index]);
    work->hitGuardStrength = ((uint8_t)(strength));
    work->hitReactionGuardType = ((uint8_t)(type));
    work->hitParameter = parameter;
    work->hitReactionSoundCommand = ((uint32_t)(sound));
}

void vfSetStageObjectResponse(
    VFStageIndex index, int32_t sound, uint32_t axisStep, int32_t flags, int32_t timeScale, uint32_t rotation, float response, float groundOffset) {
    VFStageAnimationWork *work = &(*g_vfStageAnimationSlots[index]);
    work->landingSoundCommand = sound;
    work->soundCommand = axisStep;
    work->u1.flags |= ((uint32_t)(flags));
    work->axisRotateStep = timeScale;
    work->rotationAmount = rotation;
    if (0.5f - response * 0.0166f < 0.01f)
        work->timeScale = 29.518071f;
    else
        work->timeScale = response;
    work->groundOffset = groundOffset;
}

void vfSetStageObjectAttachment(VFStageIndex index, int8_t bone, const Vector3 *position, const Vector3i *rotation) {
    VFStageAnimationWork *work = &(*g_vfStageAnimationSlots[index]);
    work->boneId = ((uint8_t)(bone));
    work->position = *position;
    work->rotation.x = rotation->x;
    work->rotation.y = rotation->y;
    work->rotation.z = rotation->z;
}

void vfSetStageAnimationFlags(VFStageIndex index, uint32_t flags) {
    g_vfStageAnimationSlots[index]->u1.flags |= flags;
}

#endif
