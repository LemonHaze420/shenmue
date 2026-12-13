#include "shenmue_dc.h"
#include "s1/motion_tmnm_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/motion_dc.h"
#include "s1/task/char_dc.h"

void TMNM_BindSequence(TmnmWork *work, Mt5Object *model, const TmnmSequenceHeader *sequence) {
    work->state = 1;
    work->sequence = sequence;
    work->model = model;
    work->frame = 0.0f;
    work->startFrame = 0.0f;
    work->endFrame = ((float)(sequence->frameCount));
    work->frameStep = F16ToF32(sequence->defaultFrameStep);
    work->flags = 0;
}

int32_t TMNM_ApplyPose(float fraction, const TmnmSequenceHeader *sequence, Mt5Object *node, int32_t frame, int32_t recordIndex) {
    const TmnmNodeRecord *const record = &(((const TmnmNodeRecord *)(sequence + 1))[recordIndex]);
    if (recordIndex >= sequence->nodeCount)
        return recordIndex;
    ++recordIndex;
    if (record->scaleOffset) {
        const int16_t *scale = ((const int16_t *)(((const SHEN_BYTE *)(sequence)) + record->scaleOffset)) + frame * 3;
        node->scale.x = F16ToF32(scale[0]);
        node->scale.y = F16ToF32(scale[1]);
        node->scale.z = F16ToF32(scale[2]);
        if (fraction != 0.0f) {
            scale += 3;
            node->scale.x = node->scale.x + (F16ToF32(scale[0]) - node->scale.x) * fraction;
            node->scale.y = node->scale.y + (F16ToF32(scale[1]) - node->scale.y) * fraction;
            node->scale.z = node->scale.z + (F16ToF32(scale[2]) - node->scale.z) * fraction;
        }
    } else {
        node->scale.x = F16ToF32(record->scale[0]);
        node->scale.y = F16ToF32(record->scale[1]);
        node->scale.z = F16ToF32(record->scale[2]);
    }
    if (record->rotation[0].offset) {
        const int16_t *const values = ((const int16_t *)(((const SHEN_BYTE *)(sequence)) + record->rotation[0].offset));
        node->rotation.x = values[frame];
        if (fraction != 0.0f)
            node->rotation.x = ((int16_t)(node->rotation.x)) + ((int16_t)(((int32_t)(((float)(((int16_t)(values[frame + 1] - values[frame])))) * fraction))));
    } else {
        node->rotation.x = record->rotation[0].value;
    }
    if (record->rotation[1].offset) {
        const int16_t *const values = ((const int16_t *)(((const SHEN_BYTE *)(sequence)) + record->rotation[1].offset));
        node->rotation.y = values[frame];
        if (fraction != 0.0f)
            node->rotation.y = ((int16_t)(node->rotation.y)) + ((int16_t)(((int32_t)(((float)(((int16_t)(values[frame + 1] - values[frame])))) * fraction))));
    } else {
        node->rotation.y = record->rotation[1].value;
    }
    if (record->rotation[2].offset) {
        const int16_t *const values = ((const int16_t *)(((const SHEN_BYTE *)(sequence)) + record->rotation[2].offset));
        node->rotation.z = values[frame];
        if (fraction != 0.0f)
            node->rotation.z = ((int16_t)(node->rotation.z)) + ((int16_t)(((int32_t)(((float)(((int16_t)(values[frame + 1] - values[frame])))) * fraction))));
    } else {
        node->rotation.z = record->rotation[2].value;
    }
    if (record->position[0].offset) {
        const int16_t *const values = ((const int16_t *)(((const SHEN_BYTE *)(sequence)) + record->position[0].offset));
        node->position.x = F16ToF32(values[frame]);
        if (fraction != 0.0f)
            node->position.x = node->position.x + (F16ToF32(values[frame + 1]) - node->position.x) * fraction;
    } else {
        node->position.x = F16ToF32(record->position[0].value);
    }
    if (record->position[1].offset) {
        const int16_t *const values = ((const int16_t *)(((const SHEN_BYTE *)(sequence)) + record->position[1].offset));
        node->position.y = F16ToF32(values[frame]);
        if (fraction != 0.0f)
            node->position.y = node->position.y + (F16ToF32(values[frame + 1]) - node->position.y) * fraction;
    } else {
        node->position.y = F16ToF32(record->position[1].value);
    }
    if (record->position[2].offset) {
        const int16_t *const values = ((const int16_t *)(((const SHEN_BYTE *)(sequence)) + record->position[2].offset));
        node->position.z = F16ToF32(values[frame]);
        if (fraction != 0.0f)
            node->position.z = node->position.z + (F16ToF32(values[frame + 1]) - node->position.z) * fraction;
    } else {
        node->position.z = F16ToF32(record->position[2].value);
    }
    if (node->child)
        recordIndex = TMNM_ApplyPose(fraction, sequence, node->child, frame, recordIndex);
    if (node->sibling)
        recordIndex = TMNM_ApplyPose(fraction, sequence, node->sibling, frame, recordIndex);
    return recordIndex;
}

void TMNM_ClampFrame(TmnmWork *work, const TmnmSequenceHeader *sequence) {
    float frame = work->frame;
    float start = work->startFrame;
    const float count = ((float)(sequence->frameCount));
    float end = work->endFrame;
    if (start < 0.0f)
        start = 0.0f;
    if (start > count)
        start = count;
    if (end < 0.0f)
        end = 0.0f;
    if (end > count)
        end = count;
    if (start > frame) {
        if (work->flags & 4U) {
            frame = (frame - start) + end;
            if (start > frame)
                frame = start;
        } else {
            frame = start;
            work->state = 2;
        }
    } else if (frame > end) {
        if (work->flags & 4U) {
            frame = (frame + start) - end;
            if (frame > end)
                frame = end;
        } else {
            frame = end;
            work->state = 2;
        }
    }
    work->frame = frame;
    work->startFrame = start;
    work->endFrame = end;
}

int32_t TMNM_Update(TmnmWork *work) {
#if SHENMUE_IS_S1
    const TmnmSequenceHeader *sequence;
    int32_t frame;
    if (work->state) {
        sequence = work->sequence;
        if (((int16_t)(sequence->marker)) == -1 && !(sequence->formatFlags & ~0x24) && sequence->nodeCount > 0 && sequence->nodeCount < 128) {
            TMNM_ClampFrame(work, sequence);
            frame = ((int32_t)(work->frame));
            if (sequence->frameCount > frame)
                SHEN_DEBUG_NOP();
            TMNM_ApplyPose(0.0f, sequence, work->model, frame, 0);
            if (work->flags & 0x20U)
                work->frame -= work->frameStep;
            else
                work->frame += work->frameStep;
            if (work->state == 2)
                return 1;
        }
    }
    return 0;
#else
    if (!work->state)
        return 0;
    TMNM_ClampFrame(work, work->sequence);
    TMNM_ApplyPose(0.0f, work->sequence, work->model, ((int32_t)(work->frame)), 0);
    if (work->flags & 0x20U)
        work->frame -= work->frameStep;
    else
        work->frame += work->frameStep;
    return work->state == 2 ? 1 : 0;
#endif
}

void TMNM_ApplyIntegerPose(float frame, const void *data, Mt5Object *node) {
    int32_t index;
#if SHENMUE_IS_S1
    float fraction;
    volatile float retained;
    if (((const int16_t *)(data))[1] != -1)
        data = ((const int16_t *)(data)) + 2;
    index = ((int32_t)(frame));
    if (index > *((const int16_t *)(data)))
        return;
    fraction = 0.0f;
    retained = fraction;
    TMNM_ApplyPose(fraction, ((const TmnmSequenceHeader *)(data)), node, index, 0);
#else
    const int16_t *header = ((const int16_t *)(data));
    if (header[1] != -1)
        header += 2;
    index = ((int32_t)(frame));
    if (index > *header)
        return;
    TMNM_ApplyPose(0.0f, ((const TmnmSequenceHeader *)(header)), node, index, 0);
#endif
}

void TMNM_Callback(Character *character, void *payload) {
#if SHENMUE_IS_S1
    TmnmWork *work = ((TmnmWork *)(payload));
    if (character && work && work->state)
        TMNM_Update(work);
#else
    TmnmWork *work;
    work = ((TmnmWork *)(payload));
    if (work->state)
        TMNM_Update(work);
#endif
}

#if SHENMUE_IS_S1
uint32_t TMNM_FreeTaskDataDefault(TaskData *taskData) {
    return HLib_FreeTaskDataDefault(taskData);
}
#endif

#endif
