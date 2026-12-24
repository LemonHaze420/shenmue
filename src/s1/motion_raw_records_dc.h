#pragma once

#include "s1/motion_raw_dc.h"
#include "s1/motion_registry_dc.h"

void MOTN_ResolveRawWords(MotionRawFrameContext *context, uint32_t animation, int32_t frame, int32_t slot) {
    const MotnAnimationHeader *header;
    if ((header = MOTN_GetDataForAnimId(animation)) != nullptr) {
        const SHEN_BYTE *const records = (const SHEN_BYTE *)header + 0x0e;
        const int32_t count = header->attribute;
        const int16_t stride = (int16_t)header->block2Offset;
        if (frame >= count)
            frame = count - 1;
        context->currentWords[slot] = ((const int16_t *)(records + stride * frame)) + 3;
        if (count - 1 > frame)
            ++frame;
        context->nextWords[slot] = ((const int16_t *)(records + stride * frame)) + 3;
    } else {
        context->currentWords[slot] = nullptr;
        context->nextWords[slot] = nullptr;
    }
}

void MOTN_ResolveRawPreviousWords(MotionRawFrameContext *context, uint32_t animation, int32_t frame) {
    const MotnAnimationHeader *header;
    if ((header = MOTN_GetDataForAnimId(animation)) != nullptr) {
        const int16_t stride = (int16_t)header->block2Offset;
        const SHEN_BYTE *const records = (const SHEN_BYTE *)header + 0x0e;
        context->previousWords = (const int16_t *)(records + stride * frame) + 3;
    } else
        context->previousWords = nullptr;
}

void MOTN_ResolveRawRecords(MotionRawFrameContext *context, uint32_t animation, int32_t frame) {
    const MotnAnimationHeader *header;
    if ((header = MOTN_GetDataForAnimId(animation)) != nullptr) {
        const SHEN_BYTE *const records = (const SHEN_BYTE *)header + 0x0e;
        const int32_t count = header->attribute;
        const int16_t stride = (int16_t)header->block2Offset;
        if (frame >= count)
            frame = count - 1;
        context->currentRecord = ((const int16_t *)(records + stride * frame));
        if (count - 1 > frame)
            ++frame;
        context->nextRecord = ((const int16_t *)(records + stride * frame));
    } else {
        context->currentRecord = nullptr;
        context->nextRecord = nullptr;
    }
}

void MOTN_ResolveRawReferenceRecords(MotionRawFrameContext *context, uint32_t animation, int32_t frame) {
    const MotnAnimationHeader *header;
    if ((header = MOTN_GetDataForAnimId(animation)) != nullptr) {
        const SHEN_BYTE *const records = (const SHEN_BYTE *)header + 0x0e;
        const int32_t count = header->attribute;
        const int16_t stride = (int16_t)header->block2Offset;
        if (frame >= count)
            frame = count - 1;
        context->referenceRecord = ((const int16_t *)(records + stride * frame));
        if (count - 1 > frame)
            ++frame;
        context->referenceNextRecord = ((const int16_t *)(records + stride * frame));
    } else {
        context->referenceRecord = nullptr;
        context->referenceNextRecord = nullptr;
    }
}
