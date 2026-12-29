#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/face_dc.h"
#include "common/matrix_stack_dc.h"
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include <mathf.h>

static Vector3 g_faceChannelDeltas[25] = SHEN_ZERO;

#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC) && !defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void FACE_BuildChannelTransforms(int32_t frame, int32_t count, const void *basis, const FtblChannelRigRecord *rigs, const SHEN_BYTE *program, const void *channels, Vector3 *deltas);
void FACE_AccumulateVertexOffsets(Vector3 *destination, const Vector3 *source, const Vector3 *deltas, const FtblBlendHeader *blend, int32_t vertexCount);
void FACE_CompareVertexPositions(int32_t count, const Vector3 *eye, const Vector3 *rest, uint8_t *flags);

void FACE_Calc(int32_t eyeFrame, int32_t mouthFrame, FtblChannelRigRecord **rigs, const FaceCalcContext *context, const Vector3 *restPositions, Vector3 *eyePass) {
    FaceWork *const face = (FaceWork *)((SHEN_BYTE *)rigs - offsetof(FaceWork, channelRigs));
    FACE_BuildChannelTransforms(eyeFrame, context->channelCount, context->channelRigs, *rigs, context->program, context->eyeChannels, g_faceChannelDeltas);
    FACE_AccumulateVertexOffsets(eyePass, restPositions, g_faceChannelDeltas, face->blendHeader, face->vertexCount);
    FACE_CompareVertexPositions(face->vertexCount, eyePass, restPositions, face->eyeVertexFlags);
    FACE_BuildChannelTransforms(mouthFrame, context->channelCount, context->channelRigs, *rigs, context->program, context->mouthChannels, g_faceChannelDeltas);
    FACE_AccumulateVertexOffsets(face->targets, eyePass, g_faceChannelDeltas, face->blendHeader, face->vertexCount);
}
#else
static float FaceFmac(float first, float second, float accumulator) {
    return SHEN_FMA(first, second, accumulator);
}

static float DecodeKey(uint16_t raw) {
    uint32_t bits;
    int32_t signedRaw;
    if (!(raw & 0x7fffU))
        return 0.0f;
    signedRaw = ((int16_t)(raw));
    bits = ((((uint32_t)((signedRaw & 0x3fff) + 0xe000)) << 14U) - (((uint32_t)(signedRaw & 0x4000)) << 14U)) | ((((uint32_t)(signedRaw)) << 16U) & 0x80000000U);
    return u32AsFloat(bits);
}

static float FindChannelKey(int16_t keyCount, const FmotChannelKey *keys, int32_t frame) {
    float values;
    float tangents;
    int32_t previous;
    float span;
    float time;
    float squared;
    float cubed;
    float twiceCubed;
    float thriceSquared;
    int32_t upper = keyCount;
    int32_t lower = 0;
    do {
        const int32_t middle = (lower + upper) / 2;
        if (keys[middle].frame < frame)
            lower = middle;
        else
            upper = middle;
    } while (upper > lower + 1);
    if (!upper)
        return DecodeKey(keys[0].value);
    previous = upper - 1;
    if (upper == keyCount || keys[previous].frame == frame)
        return DecodeKey(keys[previous].value);
    span = ((float)(keys[upper].frame - keys[previous].frame));
    time = ((float)(frame - keys[previous].frame)) / span;
    squared = time * time;
    cubed = time * squared;
    twiceCubed = cubed * 2.0f;
    thriceSquared = squared * 3.0f;
    values = FaceFmac(DecodeKey(keys[previous].value), (twiceCubed - thriceSquared) + 1.0f, DecodeKey(keys[upper].value) * (thriceSquared - twiceCubed));
    tangents = FaceFmac(DecodeKey(keys[previous].outgoingTangent), (time - squared * 2.0f) + cubed, DecodeKey(keys[upper].incomingTangent) * (cubed - squared));
    return FaceFmac(span, tangents, values);
}

static void ApplyRigTransform(const FtblChannelRigRecord *rig) {
    const float pi = 3.1415925f;
    njUnitMatrix(nullptr);
    njTranslate(nullptr, rig->targetPosition.x, rig->targetPosition.y, rig->targetPosition.z);
    njRotateZ(nullptr, ((int32_t)((rig->euler.z * 32768.0f) / pi)));
    njRotateY(nullptr, ((int32_t)((rig->euler.y * 32768.0f) / pi)));
    njRotateX(nullptr, ((int32_t)((rig->euler.x * 32768.0f) / pi)));
}

static float AimAt(const Matrix4x4 *basis, const Vector3 *target) {
    float z;
    float horizontal;
    float sineZ;
    float cosineZ;
    float distance;
    float sineY;
    float cosineY;
    Vector3 delta;
    float x;
    float y;
    delta.x = target->x - basis->rows[3].x;
    delta.y = target->y - basis->rows[3].y;
    delta.z = target->z - basis->rows[3].z;
    x = FaceFmac(delta.z, basis->rows[0].z, FaceFmac(delta.x, basis->rows[0].x, basis->rows[0].y * delta.y));
    y = FaceFmac(delta.z, basis->rows[1].z, FaceFmac(delta.x, basis->rows[1].x, basis->rows[1].y * delta.y));
    z = FaceFmac(delta.z, basis->rows[2].z, FaceFmac(delta.x, basis->rows[2].x, basis->rows[2].y * delta.y));
    horizontal = SHEN_SQRT(FaceFmac(x, x, y * y));
    sineZ = horizontal > 0.0f ? y / horizontal : 0.0f;
    cosineZ = horizontal > 0.0f ? x / horizontal : 1.0f;
    distance = SHEN_SQRT(FaceFmac(horizontal, horizontal, z * z));
    sineY = distance > 0.0f ? -z / distance : 0.0f;
    cosineY = distance > 0.0f ? horizontal / distance : 1.0f;
    RotateZSinCos(sineZ, cosineZ);
    RotateYSinCos(sineY, cosineY);
    return distance;
}

static void SolveSingleSegment(const Matrix4x4 *basis, Vector3 *target, const FtblChannelRigRecord *rig) {
    AimAt(basis, target);
    njTranslate(nullptr, rig->firstSegmentLength, 0.0f, 0.0f);
    njGetTranslation(nullptr, target);
}

static void SolveTwoSegments(const Matrix4x4 *basis, Vector3 *target, const FtblChannelRigRecord *lengths, const FtblChannelRigRecord *rig) {
    float sine;
    const float distance = AimAt(basis, target);
    const float upper = lengths->firstSegmentLength;
    const float lower = lengths->secondSegmentLength;
    const float distanceSquared = distance * distance;
    const float upperSquared = upper * upper;
    const float lowerSquared = lower * lower;
    float cosine = ((distanceSquared + upperSquared) - lowerSquared) / ((distance * upper) * 2.0f);
    if (cosine > 1.0f)
        cosine = 1.0f;
    else if (cosine < -1.0f)
        cosine = -1.0f;
    sine = -SHEN_SQRT(1.0f - cosine * cosine);
    RotateZSinCos(sine, cosine);
    njTranslate(nullptr, rig->firstSegmentLength, 0.0f, 0.0f);
    cosine = ((upperSquared + lowerSquared) - distanceSquared) / ((upper * lower) * 2.0f);
    if (cosine > 1.0f)
        cosine = 1.0f;
    else if (cosine < -1.0f)
        cosine = -1.0f;
    cosine = -(cosine * 1.0f);
    RotateZSinCos(SHEN_SQRT(1.0f - cosine * cosine), cosine);
    njTranslate(nullptr, rig->secondSegmentLength, 0.0f, 0.0f);
    njGetTranslation(nullptr, target);
}

static void BuildChannelTransforms(int32_t frame, const FaceCalcContext *context, const FtblChannelRigRecord *rigs, const FmotChannelDescriptor *channels) {
    int32_t channel;
    const FtblChannelRigRecord *const basisRigs = ((const FtblChannelRigRecord *)(context->channelRigs));
    Matrix4x4_Push(nullptr);
    for (channel = 0; channel < context->channelCount; ++channel) {
        const FmotChannelDescriptor *descriptor = &(channels[channel]);
        if (!descriptor->keyCountX) {
            g_faceChannelDeltas[channel].x = g_faceChannelDeltas[channel].y = g_faceChannelDeltas[channel].z = 0.0f;
        } else {
            Matrix4x4 basis;
            const Vector3 *rest;
            Vector3 target;
            target.x = FindChannelKey(descriptor->keyCountX, ((const FmotChannelKey *)(context->program + descriptor->keyIndexX * 16)), frame);
            target.y = FindChannelKey(descriptor->keyCountY, ((const FmotChannelKey *)(context->program + descriptor->keyIndexY * 16)), frame);
            target.z = FindChannelKey(descriptor->keyCountZ, ((const FmotChannelKey *)(context->program + descriptor->keyIndexZ * 16)), frame);
            ApplyRigTransform(&basisRigs[channel]);

            njGetMatrix(&basis);
            ApplyRigTransform(&rigs[channel]);
            if (basisRigs[channel].solverKind == 1)
                SolveSingleSegment(&basis, &target, &rigs[channel]);
            else
                SolveTwoSegments(&basis, &target, &basisRigs[channel], &rigs[channel]);
            rest = &(rigs[channel].restPosition);
            g_faceChannelDeltas[channel].x = target.x - rest->x;
            g_faceChannelDeltas[channel].y = target.y - rest->y;
            g_faceChannelDeltas[channel].z = target.z - rest->z;
        }
    }
    Matrix4x4_Pop(1);
}

static void AccumulateVertexOffsets(Vector3 *destination, const Vector3 *source, const FtblBlendHeader *blend, int32_t vertexCount) {
    const int32_t *counts = blend->counts;
    const int32_t *indices = blend->indices;
    const float *weights = blend->weights;
    do {
        float x = 0.0f;
        float y = 0.0f;
        float z = 0.0f;
        int32_t count = *counts++;
        while (count) {
            const Vector3 *delta = &(g_faceChannelDeltas[*indices++]);
            const float weight = *weights++;
            x = FaceFmac(weight, delta->x, x);
            y = FaceFmac(weight, delta->y, y);
            z = FaceFmac(weight, delta->z, z);
            --count;
        }
        destination->x = x + source->x;
        destination->y = y + source->y;
        destination->z = z + source->z;
        ++destination;
        ++source;
    } while (--vertexCount);
}

void FACE_Calc(int32_t eyeFrame, int32_t mouthFrame, FaceWork *face, const FaceCalcContext *context, const Vector3 *restPositions) {
    int16_t index;
    BuildChannelTransforms(eyeFrame, context, face->channelRigs, ((const FmotChannelDescriptor *)(context->eyeChannels)));
    AccumulateVertexOffsets(g_faceEyePassPositions, restPositions, face->blendHeader, face->vertexCount);
    for (index = 0; index < face->vertexCount; ++index) {
        const Vector3 *eye = &(g_faceEyePassPositions[index]);
        const Vector3 *rest = &(restPositions[index]);
        face->eyeVertexFlags[index] = eye->x != rest->x || eye->y != rest->y || eye->z != rest->z;
    }
    BuildChannelTransforms(mouthFrame, context, face->channelRigs, ((const FmotChannelDescriptor *)(context->mouthChannels)));
    AccumulateVertexOffsets(face->targets, g_faceEyePassPositions, face->blendHeader, face->vertexCount);
}

#endif
#endif
