#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/mbst_dc.h"
#include "s1/dynamic_map_dc.h"
#include "s1/motion_information_dc.h"
#include "s1/scene_memory_dc.h"
#include "s1/task/came_dc.h"
#include "s1/task/char_dc.h"
#include <mathf.h>

#if SHENMUE_IS_S1
void MOTF_DrainInvalidatedRanges(void);
void MBST_DrainInvalidatedRanges(void) {
    MOTF_DrainInvalidatedRanges();
}
#endif

Task *MBST_Init(int16_t queue) {
    int16_t level = queue;
#if MATCHING
    Task *const task = HLib_EnqueueTaskWithParameter(MBST_Callback, *(&level), 2, sizeof(MBST_t));
#else
    Task *const task = HLib_EnqueueTaskWithParameter(MBST_Callback, level, 2, sizeof(MBST_t));
#endif
    MBST_t *const work = ((MBST_t *)(HLib_GetTaskDataForTask(task)));
    work->taskToken = TASK_MTMW;
    work->capacity = 0;
    work->state = 0;
    return task;
}

void MBST_SetCapacity(Task *task, int32_t capacity) {
    MBST_t *const work = ((MBST_t *)(HLib_GetTaskDataForTask(task)));
    work->capacity = capacity;
}

void MBST_Callback(TaskData *data) {
    MBSTSelectionEntry *entries;
    int32_t count;
    MBST_t *const work = ((MBST_t *)(data));
    if (work->capacity == 0) {
        MBST_ResetMotionStorage(work);
        HLib_DelayCurrentTask(0);
        return;
    }
    entries = ((MBSTSelectionEntry *)(AllocateSceneTransient(((uint32_t)(((int32_t)(work->capacity)))) << 3)));
    count = MBST_SelectMotionCandidates(work, entries, nullptr);
    MBST_CommitMotionCandidates(work, entries, count, 0);
    ReleaseSceneTransient(entries);
}

void MBST_ResetMotionStorage(MBST_t *work) {
    CharacterIterator iterator;
    MBST_t *self = work;
    for (CHAR_BeginIterator(&iterator, 1); (&iterator)->current; CHAR_NextIterator(&iterator)) {
        MotionManagerWork *const motion = ((MotionManagerWork *)(GetHeapMemoryForMODL((&iterator)->current, SHEN_NAME_VALUE(COMPONENT_MOTM))));
        if (motion && (motion->flags & 2U) &&
#if SHENMUE_IS_S1
            motion->motion.activeNodes
#else
            motion->motion.cachedNodes
#endif
        ) {
            MOTI_TransferPrimaryNodes(&motion->motion, nullptr);
#if MATCHING
            --(*(&self))->state;
#else
            --self->state;
#endif
        }
    }
}

int32_t MBST_SelectMotionCandidates(MBST_t *work, MBSTSelectionEntry *entries, MotionManagerWork *excluded) {
    float cameraX;
    float cameraZ;
    int32_t count;
    int32_t farthest;
    float farthestDistance;
    CharacterIterator iterator;
    Vector3 position;
    CAME_GetEyePosition(&position);
    cameraX = position.x;
    cameraZ = position.z;
    farthestDistance = -1.0f;
    count = 0;

    CHAR_BeginIterator(&iterator, 0);
    while ((&iterator)->current) {
        Character *const character = (&iterator)->current;
        MotionManagerWork *const motion = ((MotionManagerWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_MOTM))));
        if (motion && (motion->flags & 2U)) {
            motion->flags &= ~4U;
            if (motion != excluded && CHAR_HasMotionFlags(character, 3)) {
                float radius;
                CHAR_GetPosition(character, &position);
                radius = CHAR_GetClipAngle(character);
                if (MT5_TestMotionClipSphere(&position, radius)) {
                    const float dx = position.x - cameraX;
                    const float dz = position.z - cameraZ;
                    const float distance = SHEN_FMA(dx, dx, dz * dz);
                    if (count < work->capacity) {
                        motion->flags |= 4U;
                        entries[count].motion = motion;
                        entries[count].distanceSquared = distance;
                        if (distance > farthestDistance) {
                            farthest = count;
                            farthestDistance = distance;
                        }
                        ++count;
                    } else if (distance < farthestDistance) {
                        int32_t index;
                        entries[farthest].motion->flags &= ~4U;
                        motion->flags |= 4U;
                        entries[farthest].motion = motion;
                        entries[farthest].distanceSquared = distance;
                        farthestDistance = entries[0].distanceSquared;
                        farthest = 0;
                        for (index = 1; index < count; ++index) {
                            if (entries[index].distanceSquared > farthestDistance) {
                                farthest = index;
                                farthestDistance = entries[index].distanceSquared;
                            }
                        }
                    }
                }
            }
        }
        CHAR_NextIterator(&iterator);
    }
    return count;
}

void MBST_CommitMotionCandidates(MBST_t *work, const MBSTSelectionEntry *entries, int32_t count, int32_t releaseUnselected) {
    int32_t reusableCount;
    CharacterIterator iterator;
    int32_t consumed;
    int32_t index;
    MotionManagerWork **const reusable = ((MotionManagerWork **)(AllocateSceneTransient(((uint32_t)(((int32_t)(work->state)))) << 2)));
    reusableCount = 0;

    CHAR_BeginIterator(&iterator, 1);
    while ((&iterator)->current) {
        MotionManagerWork *const motion = ((MotionManagerWork *)(GetHeapMemoryForMODL((&iterator)->current, SHEN_NAME_VALUE(COMPONENT_MOTM))));
        if (motion && (motion->flags & 2U) && !(motion->flags & 4U) &&
#if SHENMUE_IS_S1
            motion->motion.activeNodes
#else
            motion->motion.cachedNodes
#endif
        )
            reusable[reusableCount++] = motion;
        CHAR_NextIterator(&iterator);
    }
    consumed = 0;
    for (index = 0; index < count; ++index) {
#if SHENMUE_IS_S1
        MotionInformationWork *const target = &entries[index].motion->motion;
        if (!target->activeNodes) {
            if (consumed < reusableCount) {
                MOTI_TransferPrimaryNodes(&reusable[consumed]->motion, target);
                ++consumed;
            } else {
                MOTI_TransferPrimaryNodes(nullptr, target);
                work->state = ((int16_t)(((uint16_t)(work->state)) + 1U));
            }
        }
#else
        MotionManagerWork *const motion = entries[index].motion;
        if (!motion->motion.cachedNodes) {
            if (consumed < reusableCount) {
                MOTI_TransferPrimaryNodes(&reusable[consumed]->motion, &motion->motion);
                ++consumed;
            } else {
                MOTI_TransferPrimaryNodes(nullptr, &motion->motion);
                work->state = ((int16_t)(((uint16_t)(work->state)) + 1U));
            }
        }
#endif
    }
    if (releaseUnselected) {
        for (; consumed < reusableCount; ++consumed) {
            MOTI_TransferPrimaryNodes(&reusable[consumed]->motion, nullptr);
            work->state = ((int16_t)(((uint16_t)(work->state)) - 1U));
        }
    }
    ReleaseSceneTransient(reusable);
}

void MBST_RebalanceMotionStorage(Task *task) {
    MBSTSelectionEntry *entries;
    int32_t count;
    MBST_t *const work = ((MBST_t *)(HLib_GetTaskDataForTask(task)));
    if (work->capacity == 0) {
        MBST_ResetMotionStorage(work);
        return;
    }
    entries = ((MBSTSelectionEntry *)(AllocateSceneTransient(((uint32_t)(((int32_t)(work->capacity)))) << 3)));
    count = MBST_SelectMotionCandidates(work, entries, nullptr);
    MBST_CommitMotionCandidates(work, entries, count, 1);
    ReleaseSceneTransient(entries);
}

void MBST_PrepareMotionManagerCleanup(Task *task, MotionManagerWork *excluded) {
    MBSTSelectionEntry *entries;
    int32_t count;
    MBST_t *const work = ((MBST_t *)(HLib_GetTaskDataForTask(task)));
    entries = ((MBSTSelectionEntry *)(AllocateSceneTransient(((uint32_t)(((int32_t)(work->capacity)))) << 3)));
    count = MBST_SelectMotionCandidates(work, entries, excluded);
    MBST_CommitMotionCandidates(work, entries, count, 1);
    ReleaseSceneTransient(entries);
#if SHENMUE_IS_S1
    MOTI_Release(&(excluded->motion));
#else
    MOTI_Cleanup(&excluded->motion);
#endif
}

#endif
