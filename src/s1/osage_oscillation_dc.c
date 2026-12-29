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

void OSAG_UpdateNode126(OsageSegment *segment, Mt5Object *model) {
    float motion;
    OsageSegment *parent;
    int32_t *pitch;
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
        parent = segment->parent;
        segment->angleX = parent->angleX;
        segment->angleZ = parent->angleZ;
        segment->oscillatedAngleX = njSin((int32_t)((segment->angleX * 8192.0f) / 45.0f) & 0xffff) * segment->windPhaseX;
        segment->oscillatedAngleZ = njSin((int32_t)((segment->angleZ * 8192.0f) / 45.0f) & 0xffff) * segment->windPhaseZ;
        pitch = &segment->rotation.x;
        *pitch = model->rotation.x + ((int32_t)((segment->oscillatedAngleX * 8192.0f) / 45.0f) & 0xffff);
        segment->rotation.y = model->rotation.y;
        segment->rotation.z = model->rotation.z + ((int32_t)((segment->oscillatedAngleZ * 8192.0f) / 45.0f) & 0xffff);
        OSAG_ApplyEulerTransform(model, segment);
    } else {
        const float target = SHEN_FMA(5.0f, motion, wind);
        OSAG_ApproachWindPhases(segment, step, step, target, target);
        OSAG_AdvanceAngles(segment, 20.0f, -30.0f);
        segment->oscillatedAngleX = njSin((int32_t)((segment->angleX * 8192.0f) / 45.0f) & 0xffff) * segment->windPhaseX;
        segment->oscillatedAngleZ = njSin((int32_t)((segment->angleZ * 8192.0f) / 45.0f) & 0xffff) * segment->windPhaseZ;
        pitch = &segment->rotation.x;
        *pitch = (int32_t)((segment->oscillatedAngleX * 8192.0f) / 45.0f) & 0xffff;
        segment->rotation.y = segment->baseRotation;
        segment->rotation.z = (int32_t)((segment->oscillatedAngleZ * 8192.0f) / 45.0f) & 0xffff;
        OSAG_ApplyTransform(model, segment);
    }
}

#endif
