#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1) && (!defined(SHENMUE_S1_SHC) || defined(SHENMUE_TARGET_S1_DC_PASSPORT) || SHENMUE_IS_DEMO)
#include "s1/face_dc.h"

#if SHENMUE_IS_DEMO
FaceBlendState g_faceBlendStates[8] = SHEN_ZERO;
#endif

void FACE_PrecomputeBlendDeltasForVariant(FaceWork *face, FaceClipControllerState *clip, int8_t commandCount) {
#if SHENMUE_IS_S1
    float shapeWeight;
#endif
#if SHENMUE_IS_S1
    float eyeWeight;
#endif
#if SHENMUE_IS_S1
    float mouthWeight;
#endif
    int32_t index;
    FaceBlendState *blend = &(g_faceBlendStates[face->cacheIndex]);
    int16_t eyeFrames = 1;
    int16_t mouthFrames = 1;
    const bool eyeActive = face->u.u.blinkDirty == 1;
    const bool mouthActive = clip->faceMorphPending == 1;
    if (eyeActive) {
        eyeFrames = face->u.u.blinkDuration;
        blend->eyeBlendFrames = eyeFrames;
        blend->eyeBlendFrame = 0;
        face->u.u.blinkDirty = 2;
    }
    if (mouthActive) {
        mouthFrames = clip->blendDuration;
        blend->mouthBlendFrames = mouthFrames;
        blend->mouthBlendFrame = 0;
        clip->faceMorphPending = 2;
    }
    blend->vertexCount = ((int16_t)(face->vertexCount));
    blend->vertices = face->vertices;
    blend->deltas = face->deltas;
    blend->targets = face->targets;
#if SHENMUE_IS_S1
    shapeWeight = commandCount > 1 ? 1.0f / ((float)(commandCount)) : 1.0f;
    eyeWeight = shapeWeight / ((float)(eyeFrames));
    mouthWeight = 1.0f / ((float)(mouthFrames));
#endif
    for (index = 0; index < blend->vertexCount; ++index) {
        const uint8_t flag = face->eyeVertexFlags[index];
        const Vector3 *current = &(blend->vertices[index].position);
        Vector3 *delta = &(blend->deltas[index]);
        Vector3 *target = &(blend->targets[index]);
        if (!flag && mouthActive) {
            delta->x = target->x - current->x;
            delta->y = target->y - current->y;
            delta->z = target->z - current->z;
#if SHENMUE_IS_S1
            delta->x *= mouthWeight;
            delta->y *= mouthWeight;
            delta->z *= mouthWeight;
#else
            delta->x /= ((float)(mouthFrames));
            delta->y /= ((float)(mouthFrames));
            delta->z /= ((float)(mouthFrames));
#endif
        } else if (flag == 1 && eyeActive) {
            delta->x = target->x - current->x;
            delta->y = target->y - current->y;
            delta->z = target->z - current->z;
#if SHENMUE_IS_S1
            if (commandCount > 1) {
                target->x = current->x + delta->x * shapeWeight;
                target->y = current->y + delta->y * shapeWeight;
                target->z = current->z + delta->z * shapeWeight;
            }
            delta->x *= eyeWeight;
            delta->y *= eyeWeight;
            delta->z *= eyeWeight;
#else
            if (commandCount > 1) {
                delta->x /= ((float)(commandCount));
                delta->y /= ((float)(commandCount));
                delta->z /= ((float)(commandCount));
                target->x = current->x + delta->x;
                target->y = current->y + delta->y;
                target->z = current->z + delta->z;
            }
            delta->x /= ((float)(eyeFrames));
            delta->y /= ((float)(eyeFrames));
            delta->z /= ((float)(eyeFrames));
#endif
        }
    }
}

uint8_t FACE_AccumulateOrFinalizeBlends(const FaceWork *face, const FaceClipControllerState *clip, FaceBlendState *blend) {
    uint8_t result = 0;
    if (clip->faceMorphPending) {
        blend->mouthBlendFrame = ((int16_t)(((uint16_t)(blend->mouthBlendFrame)) + 1U));
        if (blend->mouthBlendFrame < blend->mouthBlendFrames) {
            int16_t index;
            for (index = 0; index < blend->vertexCount; ++index) {
                if (!face->eyeVertexFlags[index]) {
                    Vector3 *current = &(blend->vertices[index].position);
                    current->x += blend->deltas[index].x;
                    current->y += blend->deltas[index].y;
                    current->z += blend->deltas[index].z;
                }
            }
        } else {
            int16_t index;
            for (index = 0; index < blend->vertexCount; ++index) {
                if (!face->eyeVertexFlags[index])
                    blend->vertices[index].position = blend->targets[index];
            }
            result = 1;
        }
    } else {
        result = 1;
    }
    if (!face->u.u.blinkDirty || face->u.u.blinkDirty == 3)
        return result | 2U;
    blend->eyeBlendFrame = ((int16_t)(((uint16_t)(blend->eyeBlendFrame)) + 1U));
    if (blend->eyeBlendFrame < blend->eyeBlendFrames) {
        int16_t index;
        for (index = 0; index < blend->vertexCount; ++index) {
            if (face->eyeVertexFlags[index] == 1) {
                Vector3 *current = &(blend->vertices[index].position);
                current->x += blend->deltas[index].x;
                current->y += blend->deltas[index].y;
                current->z += blend->deltas[index].z;
            }
        }
    } else {
        if (((int8_t)(face->u.u.blinkMode)) <= 1) {
            int16_t index;
            for (index = 0; index < blend->vertexCount; ++index) {
                if (face->eyeVertexFlags[index] == 1)
                    blend->vertices[index].position = blend->targets[index];
            }
        }
        result |= 2U;
    }
    return result;
}

#endif
