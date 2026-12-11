#include "shenmue_dc.h"
#include "s1/osage_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "platform/dc/sdk_dc.h"
#include <mathf.h>
#if SHENMUE_IS_DEMO
#include "s1/collision_dc.h"
#include "s1/task/char_dc.h"
#include "s1/chrd_base_dc.h"
#include "s1/map_frustum_dc.h"
#include "s1/map_state_retail_dc.h"
#include "s1/player_control_dc.h"
#include "s1/motion_dc.h"
#include "s1/shadow_volume_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/scen/scen_dc.h"
#include "s1/hlib_dc.h"
#include <errno.h>
#include <string.h>
#include "s1/chrd_dc.h"
#include "common/matrix_stack_dc.h"
#include <strings.h>
#endif
#if SHENMUE_IS_S1
#include "s1/collision_dc.h"
#include "s1/task/char_dc.h"
#include "s1/chrd_base_dc.h"
#include "s1/map_frustum_dc.h"
#include "s1/map_state_retail_dc.h"
#include "s1/player_control_dc.h"
#include "s1/motion_dc.h"
#include "s1/shadow_volume_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/scen/scen_dc.h"
#include "s1/hlib_dc.h"
#include <errno.h>
#include <string.h>
#include "s1/chrd_dc.h"
#include "common/matrix_stack_dc.h"
#include <strings.h>
#endif

void OSAG_UpdateNode128(OsageSegment *segment, Mt5Object *model) {
    float motion;
    float step;
    OSAG_SetBaseRotation(segment, 2, 0);
    OSAG_UpdateLocalEndpoint(segment, model);
    motion = OSAG_GetMotionMagnitude(segment);
    step = 0.19999999f;
    OSAG_ApproachWindPhases(segment, step, step, motion * 2.0f, motion * 4.0f);
    OSAG_AdvanceAngles(segment, 10.0f, -15.0f);
    segment->oscillatedAngleX = njSin((int32_t)((segment->angleX * 8192.0f) / 45.0f) & 0xffff) * segment->windPhaseX;
    segment->oscillatedAngleZ = njSin((int32_t)((segment->angleZ * 8192.0f) / 45.0f) & 0xffff) * segment->windPhaseZ;
    segment->rotation.x = model->rotation.x + ((int32_t)((segment->oscillatedAngleX * 8192.0f) / 45.0f) & 0xffff);
    segment->rotation.y = model->rotation.y;
    segment->rotation.z = model->rotation.z + ((int32_t)((segment->oscillatedAngleZ * 8192.0f) / 45.0f) & 0xffff);
    OSAG_ApplyEulerTransform(model, segment);
}

void OSAG_UpdateNode130(OsageSegment *segment, Mt5Object *model) {
    float motion;
    Vector3 direction;
    float wind;
    float step;
    float targetX;
    float targetZ;
    OSAG_SetBaseRotation(segment, 2, 0);
    OSAG_UpdateLocalEndpoint(segment, model);
    motion = OSAG_GetMotionMagnitude(segment);
    targetX = motion * 2.0f;
    targetZ = motion * 4.0f;
    wind = OSAG_GetWindMagnitude(&direction) * 2.0f;
    targetZ += wind;
    targetX += wind;
    step = 0.19999999f;
    OSAG_ApproachWindPhases(segment, step, step, targetX, targetZ);
    OSAG_AdvanceAngles(segment, 10.0f, -15.0f);
    segment->oscillatedAngleX = njSin((int32_t)((segment->angleX * 8192.0f) / 45.0f) & 0xffff) * segment->windPhaseX;
    segment->oscillatedAngleZ = njSin((int32_t)((segment->angleZ * 8192.0f) / 45.0f) & 0xffff) * segment->windPhaseZ;
    segment->rotation.x = model->rotation.x + ((int32_t)((segment->oscillatedAngleX * 8192.0f) / 45.0f) & 0xffff);
    segment->rotation.y = model->rotation.y;
    segment->rotation.z = model->rotation.z + ((int32_t)((segment->oscillatedAngleZ * 8192.0f) / 45.0f) & 0xffff);
    OSAG_ApplyEulerTransform(model, segment);
}

void OSAG_UpdateNode124(OsageSegment *segment, Mt5Object *model) {
    int16_t index;
    OsageWork *const owner = segment->owner;
    OSAG_SetBaseRotation(segment, 0, 0);
    OSAG_UpdateLocalEndpoint(segment, model);
    for (index = 8; index > 0; --index) {
        ((Vector2 *)(&segment->oscillatedAngleX))[index].x = ((Vector2 *)(&segment->oscillatedAngleX))[index - 1].x;
        ((Vector2 *)(&segment->oscillatedAngleX))[index].y = ((Vector2 *)(&segment->oscillatedAngleX))[index - 1].y;
    }
    if (!(segment->linkFlags & 0x1fU)) {
        float step;
        Vector3 direction;
        float wind;
        float targetX;
        float targetZ;
        targetX = targetZ = OSAG_GetMotionMagnitude(segment);
        wind = OSAG_GetWindMagnitude(&direction);
        if (owner->imageName == SHEN_NAME4('R', 'E', 'N', '\0')) {
            if (wind < 1.5f)
                wind = 1.5f;
            targetX = (targetX + wind) * 0.8f;
            targetZ = (targetZ + wind) * 1.19999995f;
        } else {
            targetX += wind;
            targetZ += wind;
        }
        step = 0.19999999f;
        OSAG_ApproachWindPhases(segment, step, step, targetX, targetZ);
        OSAG_AdvanceAngles(segment, 10.0f, -15.0f);
        segment->oscillatedAngleX = njSin((int32_t)((segment->angleX * 8192.0f) / 45.0f) & 0xffff) * segment->windPhaseX;
        segment->oscillatedAngleZ = njSin((int32_t)((segment->angleZ * 8192.0f) / 45.0f) & 0xffff) * segment->windPhaseZ;
    } else {
        segment->oscillatedAngleX = segment->parent->u.history[10];
        segment->oscillatedAngleZ = segment->parent->u.history[11];
        if (owner->imageName == SHEN_NAME4('R', 'E', 'N', '\0')) {
            segment->oscillatedAngleX *= 1.19999995f;
            segment->oscillatedAngleZ *= 1.19999995f;
        }
    }
    segment->rotation.x = model->rotation.x + ((int32_t)((segment->oscillatedAngleX * 8192.0f) / 45.0f) & 0xffff);
    segment->rotation.y = model->rotation.y;
    segment->rotation.z = model->rotation.z + ((int32_t)((segment->oscillatedAngleZ * 8192.0f) / 45.0f) & 0xffff);
    OSAG_ApplyEulerTransform(model, segment);
}

void OSAG_UpdateNode126(OsageSegment *segment, Mt5Object *model) {
    float motion;
    Vector3 direction;
    float wind;
    float step;
    OSAG_SetBaseRotation(segment, 0, 0);
    OSAG_UpdateLocalEndpoint(segment, model);
    motion = OSAG_GetMotionMagnitude(segment);

    wind = OSAG_GetWindMagnitude(&direction) * 2.0f;
    step = 0.19999999f;
    if (segment->linkFlags & 0x1fU) {
        const float target = SHEN_FMA(12.0f, motion, wind);
        OSAG_ApproachWindPhases(segment, step, step, target, target);
        segment->angleX = segment->parent->angleX;
        segment->angleZ = segment->parent->angleZ;
        segment->oscillatedAngleX = njSin((int32_t)((segment->angleX * 8192.0f) / 45.0f) & 0xffff) * segment->windPhaseX;
        segment->oscillatedAngleZ = njSin((int32_t)((segment->angleZ * 8192.0f) / 45.0f) & 0xffff) * segment->windPhaseZ;
        segment->rotation.x = model->rotation.x + ((int32_t)((segment->oscillatedAngleX * 8192.0f) / 45.0f) & 0xffff);
        segment->rotation.y = model->rotation.y;
        segment->rotation.z = model->rotation.z + ((int32_t)((segment->oscillatedAngleZ * 8192.0f) / 45.0f) & 0xffff);
        OSAG_ApplyEulerTransform(model, segment);
    } else {
        const float target = SHEN_FMA(5.0f, motion, wind);
        OSAG_ApproachWindPhases(segment, step, step, target, target);
        OSAG_AdvanceAngles(segment, 20.0f, -30.0f);
        segment->oscillatedAngleX = njSin((int32_t)((segment->angleX * 8192.0f) / 45.0f) & 0xffff) * segment->windPhaseX;
        segment->oscillatedAngleZ = njSin((int32_t)((segment->angleZ * 8192.0f) / 45.0f) & 0xffff) * segment->windPhaseZ;
        segment->rotation.x = (int32_t)((segment->oscillatedAngleX * 8192.0f) / 45.0f) & 0xffff;
        segment->rotation.y = segment->baseRotation;
        segment->rotation.z = (int32_t)((segment->oscillatedAngleZ * 8192.0f) / 45.0f) & 0xffff;
        OSAG_ApplyTransform(model, segment);
    }
}

#endif
