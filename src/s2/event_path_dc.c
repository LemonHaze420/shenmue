#include "s2/events/event_dc.h"
typedef struct EventPathWork {
    unsigned char count, index, turning, reserved03;
    int turnSpeed;
    shen_name character;
    float velocityX, velocityZ;
    Vector3 parameters;
    const Vector3 *points;
} EventPathWork;
void EventPathCallback(void *data);
int UpdateEventPath(EventPathWork *work, const Vector3 *target);
void ResetEventPath(EventPathWork *work);
void FaceEventPathTarget(shen_name character, const Vector3 *target);
void QueueEventPath(shen_name character, unsigned char count, unsigned char index, const Vector3 *points) {
    HLibTask *task = FTBL.HLib_EnqueueTaskWithParameter(EventPathCallback, 4, 11, sizeof(EventPathWork), TASK_EVNT);
    EventPathWork *work = (EventPathWork *)FTBL.HLib_GetTaskParameter(task);
    work->character = character;
    work->count = count;
    work->index = index;
    work->points = points;
    work->turning = 1;
    work->parameters = (Vector3){100.0f, 0.5555555820465088f, 3.0f};
    work->turnSpeed = 364;
    ResetEventPath(work);
}
void QueueSlowEventPath(shen_name character, unsigned char count, unsigned char index, const Vector3 *points) {
    HLibTask *task = FTBL.HLib_EnqueueTaskWithParameter(EventPathCallback, 4, 11, sizeof(EventPathWork), TASK_EVNT);
    EventPathWork *work = (EventPathWork *)FTBL.HLib_GetTaskParameter(task);
    work->character = character;
    work->count = count;
    work->index = index;
    work->points = points;
    work->turning = 1;
    work->parameters = (Vector3){100.0f, 0.09259258955717087f, 2.0f};
    work->turnSpeed = 364;
    ResetEventPath(work);
}
void EventPathCallback(void *data) {
    EventPathWork *work = (EventPathWork *)data;
    UpdateEventPath(work, work->points + work->index);
}
int UpdateEventPath(EventPathWork *work, const Vector3 *target) {
    Vector3 position, player;
    Vector3 delta;
    Vector3i desired;
    Vector3i rotation;
    unsigned int index;
    shen_name character = work->character;
    int angle;
    FTBL.GetCharaPosition(character, -1, &position, 0);
    FTBL.GetScenarioCharacterEulerAngles(character, &rotation, 0);
    index = work->index;
    delta.x = target->x - position.x;
    delta.z = target->z - position.z;
    if (delta.x * delta.x + delta.z * delta.z < work->parameters.z * work->parameters.z) {
        index = (unsigned char)(index + 1);
        if (index == work->count) {
            index = 0;
            work->index = index;
            ResetEventPath(work);
            work->turning = 1;
            return 1;
        }
        work->index = index;
    }
    delta.x = target->x - position.x;
    delta.z = target->z - position.z;
    desired.x = 0;
    desired.y = FTBL.InverseFixedAtan2(delta.x, delta.z) & 65535;
    desired.z = 0;
    angle = ((rotation.y & 65535) - desired.y) & 65535;
    if ((unsigned int)(angle - 546) > 64443U) {
        if (work->turning) {
            work->velocityX = -work->parameters.y * FTBL.CalculateFixedSine(desired.y);
            work->velocityZ = -work->parameters.y * FTBL.CalculateFixedCosine(desired.y);
        }
        work->turning = 0;
    } else {
        if (angle > 32768)
            desired.y = rotation.y + work->turnSpeed;
        else
            desired.y = rotation.y - work->turnSpeed;
        work->velocityX = -work->parameters.y * FTBL.CalculateFixedSine(desired.y);
        work->velocityZ = -work->parameters.y * FTBL.CalculateFixedCosine(desired.y);
        work->turning = 1;
    }
    FTBL.EV_AT_SetAngY_0(character, 0x38000000, &desired, 0);
    position.x += work->velocityX;
    position.z += work->velocityZ;
    FTBL.GetCharaPosition(SHEN_NAME4('R', 'Y', 'O', '_'), -1, &player, 0);
    if (__builtin_fabsf(position.x - player.x) + __builtin_fabsf(position.z - player.z) < work->parameters.x) {
        position.y += 1.0f;
        position.y = FTBL.shenFindIntersectionWithScene(&position);
        if (position.y <= 0.0f)
            position.y = work->points[index].y;
        FTBL.EV_EnableCharacterDisplay(character);
        FTBL.EV_EnsureCharacterDraw(character);
    } else {
        FTBL.EV_DisableCharacterDisplay(character);
        FTBL.EV_ToggleCharacterFlag(character);
    }
    FTBL.EV_AT_SetPos(character, 0x38000000, &position);
    return 0;
}
void ResetEventPath(EventPathWork *work) {
    shen_name character = work->character;
    unsigned char index = work->index;
    const Vector3 *target = work->points + index;
    FTBL.EV_AT_SetPos(character, 0x38000000, target);
    index++;
    if (index >= work->count)
        index = 0;
    work->index = index;
    target = work->points + index;
    FaceEventPathTarget(character, target);
}
void FaceEventPathTarget(shen_name character, const Vector3 *target) {
    Vector3 position;
    Vector3i rotation;
    FTBL.GetCharaPosition(character, -1, &position, 0);
    position.x = target->x - position.x;
    position.z = target->z - position.z;
    rotation.x = 0;
    rotation.y = (unsigned short)FTBL.InverseFixedAtan2(position.x, position.z);
    rotation.z = 0;
    FTBL.EV_AT_SetAngY_0(character, 0x38000000, &rotation, 0);
}
