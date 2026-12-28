#if defined(SHENMUE_EVENT_OVERLAY)

#include "s2/areas/common/et_street_watch.h"

#define Q100_BIKE SHEN_NAME4('b', 'i', 'k', 'e')
#define Q109_AREA SHEN_NAME4('Q', '1', '0', '9')

static int initializing;
void SpringCallback(void *data);
void UpdateBike(void);
void InitPati(void);
void SetGamble(void);
void areaClearAreaEntities(void);

void AreaMain(unsigned int parameters) {
    initializing = 1;
    if (FTBL.EV_GetShenmueFlag(255))
        AreaCleanup(1);
    else
        AreaCleanup(0);
    FTBL.HLib_EnqueueTaskWithoutParameter(SpringCallback, 3, 2, SHEN_NAME4('f', 'n', 't', 'n'));
    InitPati();
    if (g_currentMap != Q109_AREA) {
        QueueStreetWatch(parameters);
        SetGamble();
        areaClearAreaEntities();
    }
    initializing = 0;
}

void AreaCleanup(int night) {
    if (night) {
        FTBL.EV_lightLoad(LIGHT_DEFAULT_DEFINITION);
        FTBL.PushGlobalLightingProgram();
        FTBL.CheckIsArgEquZero(1, 1);
        FTBL.SetObjectFlagByIndex(5, 1);
    } else {
        FTBL.CheckIsArgEquZero(1, 1);
        FTBL.ReinitializeLights(1);
        FTBL.SetLightFlagForIndex(0, 2);
        FTBL.SetLightEntryIndex(0, 1);
        FTBL.SetObjectFlagByIndex(5, 0);
    }
    if (!initializing)
        LoadAreaSceneSound(night);
    if (g_currentMap != Q109_AREA)
        UpdateBike();
}

void LoadAreaSceneSound(int night) {
    FTBL.EV_LoadCutsceneFromCurrentScene("Q100");
    if (night) {
        if (!FTBL.EV_GetPlayerFlag(11, 1015))
            FTBL.EV_LoadAudio("Q100_000", 1);
    } else {
        if (!FTBL.EV_GetPlayerFlag(11, 1015))
            FTBL.EV_LoadAudio("Q100_000", 0);
    }
}

void SpringCallback(void *data) {
    FTBL.nlSetTexanimUV(0.0f, 0.055f);
    FTBL.RecursiveApplyTexAnimUVs(FTBL.GetMapModelRoot(4));
}

void UpdateBike(void) {
    if (FTBL.EV_GetShenmueFlag(961)) {
        if (FTBL.DoesScenarioCharacterExist(Q100_BIKE)) {
            FTBL.EV_EnsureCharacterDraw(Q100_BIKE);
            FTBL.EV_EnableCharacterDisplay(Q100_BIKE);
            FTBL.ToggleFlagOnFieldEntity(Q100_BIKE, 1);
        }
    } else if (FTBL.DoesScenarioCharacterExist(Q100_BIKE)) {
        FTBL.EV_DisableCharacterDisplay(Q100_BIKE);
        FTBL.EV_ToggleCharacterFlag(Q100_BIKE);
        FTBL.ToggleFlagOnFieldEntity(Q100_BIKE, 0);
    }
}

#endif
