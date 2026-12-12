#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/areas/QC01/src/qc01.h"

static int helpState;
static int initializing;

void AreaMain(unsigned int parameters) {
    initializing = 1;
    EnableQc01SearchItems(SHEN_NAME4('Q', 'C', 'A', 'C'), 0);
    EnableQc01SearchItems(SHEN_NAME4('Q', 'C', 'A', 'D'), 0);
    FTBL.SetMapControlStatusFlag(0, 0);
    if (FTBL.EV_GetShenmueFlag(255))
        AreaCleanup(1);
    else
        AreaCleanup(0);
    UpdateQc01Help(1);
    FTBL.EV_LoadCutsceneFromCurrentScene("QC01");
    QueueStreetWatch(parameters);
    FTBL.HLib_EnqueueTaskWithoutParameter(Qc01MainCallback, 4, 11, TASK_EVNT);
    initializing = 0;
}

void AreaCleanup(int night) {
    FTBL.EV_SetWeatherInstruction(12, 0);
    FTBL.EV_SetWeatherInstruction(0x780, 0);
    FTBL.EV_SetWeatherInstruction(0x1800, 0);
    FTBL.SetMapModelDataDefaultVertexShader();
    FTBL.EV_lightLoad(LIGHT_DEFAULT_DEFINITION);
    FTBL.PushGlobalLightingProgram();
    FTBL.CheckIsArgEquZero(1, 1);
    FTBL.SetAreaFogParams();
    if (!initializing)
        LoadQc01SceneSound(night);
    FTBL.SetDefaultVSByIndex(5);
    FTBL.AssignLightParams(1, 5);
}

void LoadQc01SceneSound(int night) {
    FTBL.EV_LoadCutsceneFromCurrentScene("QC01");
    FTBL.EV_LoadAudio("QC01_000", 0);
}

void Qc01MainCallback(void *data) {
    UpdateQc01Help(0);
}

void UpdateQc01Help(int force) {
    Vector3 position;
    float x0, x1, z0, z1;
    int inside, previous;
    for (;;) {
        FTBL.GetCharaPosition(STREET_FIGHT_RYO, STREET_FIGHT_INVALID, &position, 0x40000000);
        x0 = position.x - 177.0f;
        x1 = position.x - 167.0f;
        z0 = position.z - 142.0f;
        z1 = position.z - 137.0f;
        SHENMUE_EVENT_USE(x0);
        if (__builtin_fabs(x0) < 0.00000011920928955078125f)
            x0 = 0;
        SHENMUE_EVENT_USE(x0);
        SHENMUE_EVENT_USE(x1);
        if (__builtin_fabs(x1) < 0.00000011920928955078125f)
            x1 = 0;
        SHENMUE_EVENT_USE(x1);
        SHENMUE_EVENT_USE(z0);
        if (__builtin_fabs(z0) < 0.00000011920928955078125f)
            z0 = 0;
        SHENMUE_EVENT_USE(z0);
        SHENMUE_EVENT_USE(z1);
        if (__builtin_fabs(z1) < 0.00000011920928955078125f)
            z1 = 0;
        SHENMUE_EVENT_USE(z1);
        x0 *= x1;
        z0 *= z1;
        if (__builtin_fabs(x0) < 0.00000011920928955078125f)
            x0 = 0;
        SHENMUE_EVENT_USE(x0);
        if (__builtin_fabs(z0) < 0.00000011920928955078125f)
            z0 = 0;
        SHENMUE_EVENT_USE(z0);
        inside = 0;
        if ((__builtin_fabs(x0) < 0.00000011920928955078125f || x0 < 0.0f) && (__builtin_fabs(z0) < 0.00000011920928955078125f || z0 < 0.0f))
            inside = 1;
        previous = 0;
        if (helpState) {
            previous = 1;
            if (helpState != 1)
                previous = !inside;
        }
        if (FTBL.plymIsSearchBlocked()) {
            helpState = 2;
            break;
        }
        if (force || inside != previous) {
            if (inside) {
                helpState = 1;
                FTBL.EV_EventSetUpHelpIcon_0(0x39, 0);
            } else {
                helpState = 0;
                FTBL.EV_EventSetUpHelpIcon_0(0, 0);
            }
        }
        return;
    }
}

#endif
