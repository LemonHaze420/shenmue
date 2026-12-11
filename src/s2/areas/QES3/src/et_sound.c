#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/areas/QES3/src/qes3.h"
static void *qes3SoundHandle = 0;
static float qes3SoundIntensity;
void InitializeQes3Sound(int key) {
    qes3SoundHandle = ((void *(*)(int))FTBL.AllocateMaterialSoundEffect)(key);
    qes3SoundIntensity = 0;
    FTBL.ExecuteAicaCommand_Wrapper(qes3SoundHandle, 0xa6, 0);
}
void StopQes3Sound(void) {
    if (qes3SoundHandle) {
        FTBL.StopMaterialSoundEffect(qes3SoundHandle);
        qes3SoundHandle = 0;
    }
}
void QueueQes3SoundIntensity(int initial, int target, int frames, int delay) {
    if (qes3SoundHandle) {
        HLibTask *task = FTBL.HLib_EnqueueTaskWithParameter(Qes3SoundIntensityCallback, 6, 11, sizeof(QesSoundIntensityWork), TASK_EVNT);
        QesSoundIntensityWork *work;
        if (delay > 0)
            FTBL.HLib_SetupTimedTask(task, delay);
        work = FTBL.HLib_GetTaskParameter(task);
        work->initial = initial;
        work->target = target;
        work->frames = frames;
        if (initial == target)
            work->step = 0;
        else
            work->step = (float)(target - initial) / (float)frames;
        work->phase = 0;
    }
}
void Qes3SoundIntensityCallback(void *data) {
    QesSoundIntensityWork *work = data;
    if (work->phase == 0) {
        work->phase = 1;
        qes3SoundIntensity = (float)work->initial;
        if (work->initial == work->target)
            FTBL.HLib_DestroyCurrentTask();
    } else {
        qes3SoundIntensity += work->step;
        if (--work->frames <= 0) {
            qes3SoundIntensity = (float)work->target;
            FTBL.HLib_DestroyCurrentTask();
        }
    }
    FTBL.ExecuteAicaCommand_Wrapper(qes3SoundHandle, 0xa6, (int)qes3SoundIntensity);
}
#endif
