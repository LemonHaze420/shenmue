#include "shenmue_dc.h"
#include "s1/motion_tmnm_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/motion_dc.h"
#include "s1/task/char_dc.h"
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_EU)
#include "s1/initialization_dc.h"
#include "s1/task/ctrl_dc.h"
#endif

#if defined(SHENMUE_S1_SHC)

TimedMotionState *TMOT_Allocate(void) {
    TimedMotionState *state = (TimedMotionState *)HLib_AllocHeapMemBlock(sizeof(TimedMotionState), SHEN_NAME4('T', 'M', 'O', 'T'));
    if (state)
        state->status = TIMED_MOTION_IDLE;
    return state;
}

#include "s1/task/time_free_dc.inc"

void TMOT_BindSequence(TimedMotionState *state, Mt5Object *node, const TimedMotion *motion) {
    state->status = TIMED_MOTION_PLAYING;
    state->motion = motion;
    state->node = node;
    state->time = 0.0f;
    state->speed = motion->speed;
}

TimedMotionState *TMOT_Create(void) {
    TimedMotionState *state = TMOT_Allocate();
    return state;
}

int32_t TMOT_ApplyPose(const TimedMotion *motion, Mt5Object *node, int32_t frame, float fraction, int32_t nodeIndex) {
    TimedMotionNodeKeys *keys = motion->nodes[nodeIndex];
    nodeIndex++;
    if (keys->scale) {
        node->scale.x = keys->scale[frame].x;
        node->scale.y = keys->scale[frame].y;
        node->scale.z = keys->scale[frame].z;
        if (fraction != 0.0f) {
            node->scale.x += (keys->scale[frame + 1].x - keys->scale[frame].x) * fraction;
            node->scale.y += (keys->scale[frame + 1].y - keys->scale[frame].y) * fraction;
            node->scale.z += (keys->scale[frame + 1].z - keys->scale[frame].z) * fraction;
        }
    }
    if (keys->rotationZ) {
        node->rotation.z = keys->rotationZ[frame];
        if (fraction != 0.0f) {
            int32_t delta = (int16_t)(keys->rotationZ[frame + 1] - keys->rotationZ[frame]);
            int32_t *dst = &node->rotation.z;
            *dst = (int16_t)(int32_t)(delta * fraction) + (int16_t)*dst;
        }
    }
    if (keys->rotationY) {
        node->rotation.y = keys->rotationY[frame];
        if (fraction != 0.0f) {
            int32_t delta = (int16_t)(keys->rotationY[frame + 1] - keys->rotationY[frame]);
            int32_t *dst = &node->rotation.y;
            *dst = (int16_t)(int32_t)(delta * fraction) + (int16_t)*dst;
        }
    }
    if (keys->rotationX) {
        node->rotation.x = keys->rotationX[frame];
        if (fraction != 0.0f) {
            int32_t delta = (int16_t)(keys->rotationX[frame + 1] - keys->rotationX[frame]);
            int32_t *dst = &node->rotation.x;
            *dst = (int16_t)(int32_t)(delta * fraction) + (int16_t)*dst;
        }
    }
    if (keys->position) {
        node->position.x = keys->position[frame].x;
        node->position.y = keys->position[frame].y;
        node->position.z = keys->position[frame].z;
        if (fraction != 0.0f) {
            node->position.x += (keys->position[frame + 1].x - keys->position[frame].x) * fraction;
            node->position.y += (keys->position[frame + 1].y - keys->position[frame].y) * fraction;
            node->position.z += (keys->position[frame + 1].z - keys->position[frame].z) * fraction;
        }
    }
    if (node->child)
        nodeIndex = TMOT_ApplyPose(motion, node->child, frame, fraction, nodeIndex);
    if (node->sibling)
        nodeIndex = TMOT_ApplyPose(motion, node->sibling, frame, fraction, nodeIndex);
    return nodeIndex;
}

int32_t TMOT_Update(TimedMotionState *state) {
    float time;
    const TimedMotion *motion;
    int32_t frame;
    float fraction;
    if (state->status == TIMED_MOTION_IDLE)
        return 0;
    time = state->time;
    motion = state->motion;
    if (time < 0.0f) {
        if (motion->flags & TIMED_MOTION_LOOP) {
            time += motion->frameCount;
            if (time < 0.0f)
                time = motion->frameCount;
        } else {
            time = 0.0f;
            state->status = TIMED_MOTION_FINISHED;
        }
    } else if (time > motion->frameCount) {
        if (motion->flags & TIMED_MOTION_LOOP) {
            time -= motion->frameCount;
            if (time > motion->frameCount)
                time = 0.0f;
        } else {
            time = motion->frameCount;
            state->status = TIMED_MOTION_FINISHED;
        }
    }
    frame = (int32_t)time;
    if ((int32_t)motion->frameCount <= frame)
        fraction = 0.0f;
    else
        fraction = time - (float)frame;
    TMOT_ApplyPose(motion, state->node, frame, fraction, 0);
    time += state->speed;
    state->time = time;
    if (state->status == TIMED_MOTION_FINISHED)
        return 1;
    return 0;
}

void TMOT_ApplyIntegerPose(const TimedMotion *motion, Mt5Object *node, float frame) {
    int32_t index = (int32_t)frame;
    float fraction = 0.0f;
    TMOT_ApplyPose(motion, node, index, fraction, 0);
}

TmnmWork *TMNM_AllocateSequenceWork(void) {
    TmnmWork *work = (TmnmWork *)HLib_AllocHeapMemBlock(sizeof(TmnmWork), SHEN_NAME4('B', 'T', 'M', 'T'));
    if (work)
        work->state = 0;
    return work;
}
#endif

#if defined(SHENMUE_S1_SHC) || SHENMUE_IS_S1
uint32_t TMNM_FreeTaskDataDefault(TaskData *taskData) {
    return HLib_FreeTaskDataDefault(taskData);
}
#endif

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

#if defined(SHENMUE_S1_SHC)
TmnmWork *TMNM_CreateSequenceWork(void) {
    TmnmWork *work = TMNM_AllocateSequenceWork();
    return work;
}
#endif

#if defined(SHENMUE_S1_SHC)
#define TMNM_BLEND_STEP(axis, value, fraction) do { \
    float next = F16ToF32(value); \
    float *dst = &(axis); \
    next -= *dst; \
    next *= (fraction); \
    *dst += next; \
} while (0)

#if defined(SHENMUE_TARGET_S1_DC_EU)
#define TMNM_ROT_STEP(axis, values, frame, fraction) do { \
    int16_t delta = (int16_t)((values)[(frame) + 1] - (values)[frame]); \
    if ((delta < 0 ? -delta : delta) < 910) { \
        int32_t *dst = &(axis); \
        *dst = (int16_t)(int32_t)((float)delta * (fraction)) + (int16_t)*dst; \
    } \
} while (0)
#else
#define TMNM_ROT_STEP(axis, values, frame, fraction) do { \
    int16_t delta = (int16_t)((values)[(frame) + 1] - (values)[frame]); \
    int32_t *dst = &(axis); \
    *dst = (int16_t)(int32_t)((float)delta * (fraction)) + (int16_t)*dst; \
} while (0)
#endif
#else
#define TMNM_BLEND_STEP(axis, value, fraction) (axis) = (axis) + (F16ToF32(value) - (axis)) * (fraction)
#define TMNM_ROT_STEP(axis, values, frame, fraction) \
    (axis) = (int16_t)(axis) + (int16_t)(int32_t)((float)(int16_t)((values)[(frame) + 1] - (values)[frame]) * (fraction))
#endif

int32_t TMNM_ApplyPose(float fraction, const TmnmSequenceHeader *sequence, Mt5Object *node, int32_t frame, int32_t recordIndex) {
    const TmnmNodeRecord *const record = &(((const TmnmNodeRecord *)(sequence + 1))[recordIndex]);
    if (recordIndex >= sequence->nodeCount)
        return recordIndex;
    ++recordIndex;
    if (record->scaleOffset) {
        const int16_t *scale = (const int16_t *)((const SHEN_BYTE *)sequence + record->scaleOffset + frame * (int32_t)sizeof(record->scale));
        node->scale.x = F16ToF32(scale[0]);
        node->scale.y = F16ToF32(scale[1]);
        node->scale.z = F16ToF32(scale[2]);
        if (fraction != 0.0f) {
            scale += 3;
            TMNM_BLEND_STEP(node->scale.x, scale[0], fraction);
            TMNM_BLEND_STEP(node->scale.y, scale[1], fraction);
            TMNM_BLEND_STEP(node->scale.z, scale[2], fraction);
        }
    } else {
        node->scale.x = F16ToF32(record->scale[0]);
        node->scale.y = F16ToF32(record->scale[1]);
        node->scale.z = F16ToF32(record->scale[2]);
    }
    if (record->rotation[0].offset) {
        const int16_t *const values = (const int16_t *)(record->rotation[0].offset + (const SHEN_BYTE *)sequence);
        node->rotation.x = values[frame];
        if (fraction != 0.0f)
            TMNM_ROT_STEP(node->rotation.x, values, frame, fraction);
    } else {
        node->rotation.x = record->rotation[0].value;
    }
    if (record->rotation[1].offset) {
        const int16_t *const values = (const int16_t *)(record->rotation[1].offset + (const SHEN_BYTE *)sequence);
        node->rotation.y = values[frame];
        if (fraction != 0.0f)
            TMNM_ROT_STEP(node->rotation.y, values, frame, fraction);
    } else {
        node->rotation.y = record->rotation[1].value;
    }
    if (record->rotation[2].offset) {
        const int16_t *const values = (const int16_t *)(record->rotation[2].offset + (const SHEN_BYTE *)sequence);
        node->rotation.z = values[frame];
        if (fraction != 0.0f)
            TMNM_ROT_STEP(node->rotation.z, values, frame, fraction);
    } else {
        node->rotation.z = record->rotation[2].value;
    }
    if (record->position[0].offset) {
        const int16_t *const values = (const int16_t *)(record->position[0].offset + (const SHEN_BYTE *)sequence);
        node->position.x = F16ToF32(values[frame]);
        if (fraction != 0.0f)
            TMNM_BLEND_STEP(node->position.x, values[frame + 1], fraction);
    } else {
        node->position.x = F16ToF32(record->position[0].value);
    }
    if (record->position[1].offset) {
        const int16_t *const values = (const int16_t *)(record->position[1].offset + (const SHEN_BYTE *)sequence);
        node->position.y = F16ToF32(values[frame]);
        if (fraction != 0.0f)
            TMNM_BLEND_STEP(node->position.y, values[frame + 1], fraction);
    } else {
        node->position.y = F16ToF32(record->position[1].value);
    }
    if (record->position[2].offset) {
        const int16_t *const values = (const int16_t *)(record->position[2].offset + (const SHEN_BYTE *)sequence);
        node->position.z = F16ToF32(values[frame]);
        if (fraction != 0.0f)
            TMNM_BLEND_STEP(node->position.z, values[frame + 1], fraction);
    } else {
        node->position.z = F16ToF32(record->position[2].value);
    }
    if (node->child)
        recordIndex = TMNM_ApplyPose(fraction, sequence, node->child, frame, recordIndex);
    if (node->sibling)
        recordIndex = TMNM_ApplyPose(fraction, sequence, node->sibling, frame, recordIndex);
    return recordIndex;
}

#undef TMNM_BLEND_STEP
#undef TMNM_ROT_STEP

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
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_EU)
    float fraction;
    float step;
#endif
    if (work->state) {
        sequence = work->sequence;
        if (((int16_t)(sequence->marker)) == -1 && !(sequence->formatFlags & ~0x24) && sequence->nodeCount > 0 && sequence->nodeCount < 128) {
            TMNM_ClampFrame(work, sequence);
            frame = ((int32_t)(work->frame));
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_EU)
            if (sequence->frameCount <= frame)
                fraction = 0.0f;
            else
                fraction = work->frame - (float)frame;
            TMNM_ApplyPose(g_areaId == SHEN_NAME4('J', 'H', 'D', '0') ? fraction : 0.0f, sequence, work->model, frame, 0);
            if (!g_framePresentationPermission)
                step = 0.0f;
            else if (g_framePresentationPermission < 0)
                step = work->frameStep;
            else
                step = work->frameStep * 1.19999993f;
            if (work->flags & 0x20U)
                work->frame -= step;
            else
                work->frame += step;
#else
            if (sequence->frameCount > frame)
                SHEN_DEBUG_NOP();
            TMNM_ApplyPose(0.0f, sequence, work->model, frame, 0);
            if (work->flags & 0x20U)
                work->frame -= work->frameStep;
            else
                work->frame += work->frameStep;
#endif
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
#if !defined(SHENMUE_S1_SHC) || !defined(SHENMUE_TARGET_S1_DC_EU)
    volatile float retained;
#endif
    if (((const int16_t *)(data))[1] != -1)
        data = ((const int16_t *)(data)) + 2;
    index = ((int32_t)(frame));
    if (index > *((const int16_t *)(data)))
        return;
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_EU)
    switch (g_areaId) {
    case SHEN_NAME4('J', 'H', 'D', '0'):
        fraction = frame - (float)index;
        break;
    default:
        fraction = 0.0f;
        break;
    }
#else
    fraction = 0.0f;
    retained = fraction;
#endif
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

#endif
