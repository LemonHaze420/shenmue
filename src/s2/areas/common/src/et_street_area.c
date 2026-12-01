#if defined(SHENMUE_EVENT_OVERLAY)

#include "s2/areas/common/et_street_watch.h"

#if SHENMUE_STREET_WATCH_AREA != STREET_WATCH_QSFB
static Vector3 firePositions[WATCH_FIRE_COUNT];
#if SHENMUE_STREET_WATCH_AREA == STREET_WATCH_QSFC
static Vector3 extraFirePositions[5];
#endif
#endif
static unsigned int fire;

void AreaMain(unsigned int startParameters) {
    CreateStreetWatchFire();
    FTBL.HLib_EnqueueTaskWithoutParameter(StreetWatchBusyCallback, 4, 11, TASK_EVNT);
    if (FTBL.EV_GetShenmueFlag(255))
        AreaCleanup(1);
    else
        AreaCleanup(0);
#if SHENMUE_STREET_WATCH_AREA == STREET_WATCH_QSFB
    FTBL.flddSetPointFlagOnGrid(SHEN_NAME4('B', 'T', 'C', '1'), 0);
#endif
    QueueStreetWatch(startParameters);
}

void AreaCleanup(int night) {
    if (night) {
#if SHENMUE_STREET_WATCH_AREA != STREET_WATCH_QTB1
        FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(STREET_FIGHT_RYO), 1);
#endif
        FTBL.EV_lightLoad(LIGHT_DEFAULT_DEFINITION);
        FTBL.PushGlobalLightingProgram();
        FTBL.CheckIsArgEquZero(1, 1);
#if SHENMUE_STREET_WATCH_AREA != STREET_WATCH_QSFA && SHENMUE_STREET_WATCH_AREA != STREET_WATCH_QSFC
        FTBL.SetObjectFlagByIndex(1, 1);
#endif
#if SHENMUE_STREET_WATCH_AREA == STREET_WATCH_QSFB
        if (FTBL.GetCurrentWeather() < 2)
#endif
            FTBL.ResumeParticleEffect(4, fire);
#if SHENMUE_STREET_WATCH_AREA == STREET_WATCH_QSFC
        FTBL.SetObjectFlagByIndex(1, 1);
#endif
#if SHENMUE_STREET_WATCH_AREA == STREET_WATCH_QTB1
        FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(STREET_FIGHT_RYO), 1);
#endif
#if SHENMUE_STREET_WATCH_AREA != STREET_WATCH_QSFA
        FTBL.SetNewNpcBatchCountOverride(1, WATCH_NIGHT_NPCS);
#endif
    } else {
        FTBL.CheckIsArgEquZero(1, 1);
        FTBL.ReinitializeLights(1);
        FTBL.SetLightFlagForIndex(0, 2);
        FTBL.SetLightEntryIndex(0, 1);
#if SHENMUE_STREET_WATCH_AREA != STREET_WATCH_QSFA && SHENMUE_STREET_WATCH_AREA != STREET_WATCH_QSFC
        FTBL.SetObjectFlagByIndex(1, 0);
#endif
        FTBL.SuspendParticleEffect(4, fire);
#if SHENMUE_STREET_WATCH_AREA == STREET_WATCH_QSFC
        FTBL.SetObjectFlagByIndex(1, 0);
#endif
#if SHENMUE_STREET_WATCH_AREA != STREET_WATCH_QSFA
        FTBL.SetNewNpcBatchCountOverride(1, WATCH_DAY_NPCS);
#endif
    }
    LoadAreaSceneSound(night);
}

void LoadAreaSceneSound(int night) {
    FTBL.EV_LoadCutsceneFromCurrentScene(WATCH_AREA);
    if (!FTBL.EV_GetPlayerFlag(11, 1015))
        FTBL.EV_LoadAudio(WATCH_AREA "_000", 0);
}

void StreetWatchBusyCallback(void *data) {
    if (FTBL.ryoNotBusy())
        StreetWatchBusyNoop();
}

void StreetWatchBusyNoop(void) {
}

void CreateStreetWatchFire(void) {
    int index;
#if SHENMUE_STREET_WATCH_AREA == STREET_WATCH_QSFB
    Vector3 firePositions[WATCH_FIRE_COUNT];
#endif
#if SHENMUE_STREET_WATCH_AREA == STREET_WATCH_QSFA
    firePositions[0].x = 164.3f;
    firePositions[0].z = 225.74001f;
    firePositions[1].x = 182.67f;
    firePositions[1].z = 233.96001f;
    firePositions[2].x = 174.91f;
    firePositions[2].z = 243.83f;
    firePositions[3].x = 164.64f;
    firePositions[3].z = 243.99001f;
    firePositions[0].y = firePositions[1].y = firePositions[2].y = firePositions[3].y = 101.0f;
#elif SHENMUE_STREET_WATCH_AREA == STREET_WATCH_QTB1
    firePositions[0].x = 206.87f;
    firePositions[0].z = 240.25f;
    firePositions[1].x = 208.14f;
    firePositions[1].z = 250.74001f;
    firePositions[0].y = firePositions[1].y = 101.0f;
#elif SHENMUE_STREET_WATCH_AREA == STREET_WATCH_QSFB
    firePositions[0].x = 329.54999f;
    firePositions[0].z = 88.050003f;
    firePositions[1].x = 333.29998779296875f;
    firePositions[1].z = 88.04000091552734f;
    firePositions[2].x = 339.20001220703125f;
    firePositions[2].z = 79.91000366210938f;
    firePositions[3].x = 335.25f;
    firePositions[3].z = 77.0f;
    firePositions[0].y = firePositions[1].y = firePositions[2].y = firePositions[3].y = 85.69999694824219f;
    firePositions[4].x = 332.20001220703125f;
    firePositions[4].y = 86.0f;
    firePositions[4].z = 76.9000015258789f;
#elif SHENMUE_STREET_WATCH_AREA == STREET_WATCH_QSFC
    firePositions[0].x = firePositions[1].x = firePositions[2].x = 267.0899963378906f;
    firePositions[0].y = firePositions[1].y = firePositions[2].y = 97.08000183105469f;
    firePositions[0].z = 59.279999f;
    firePositions[1].z = 63.84f;
    firePositions[2].z = 68.449997f;
    extraFirePositions[0].x = 270.9599914550781f;
    extraFirePositions[0].y = 96.5999984741211f;
    extraFirePositions[0].z = 50.86000061035156f;
    extraFirePositions[1].x = 260.04998779296875f;
    extraFirePositions[1].y = 96.41999816894531f;
    extraFirePositions[1].z = 44.38999938964844f;
    extraFirePositions[2].x = 265.510009765625f;
    extraFirePositions[2].y = 95.94999694824219f;
    extraFirePositions[2].z = 32.599998474121094f;
    extraFirePositions[3].x = 271.55999755859375f;
    extraFirePositions[3].y = 96.19999694824219f;
    extraFirePositions[3].z = 33.70000076293945f;
    extraFirePositions[4].x = 276.78f;
    extraFirePositions[4].y = 96.269997f;
    extraFirePositions[4].z = 39.369999f;
#elif SHENMUE_STREET_WATCH_AREA == STREET_WATCH_QSFD
    firePositions[0].x = 130.97999572753906f;
    firePositions[0].z = 116.84f;
    firePositions[1].x = 131.2100067138672f;
    firePositions[1].z = 110.35f;
    firePositions[2].x = 133.59f;
    firePositions[2].z = 105.12999725341797f;
    firePositions[3].x = 142.1300048828125f;
    firePositions[3].z = 105.23999786376953f;
    firePositions[0].y = firePositions[1].y = firePositions[2].y = firePositions[3].y = 101.0f;
#endif
    fire = FTBL.CreateFireEffect(&firePositions[0], WATCH_FIRE_WIDTH, WATCH_FIRE_HEIGHT, 0, 4);
    FTBL.SetFireFalloffScalar(fire, -0.15f);
#if SHENMUE_STREET_WATCH_AREA == STREET_WATCH_QSFC
    FTBL.SetFirePosition(fire, 0, &firePositions[1]);
    FTBL.SetFirePosition(fire, 1, &firePositions[2]);
    for (index = 0; index < 5; ++index) {
        FTBL.SetFirePosition(fire, index + 3, &extraFirePositions[index]);
        FTBL.SetFireInstanceSize(fire, index + 3, 0.9f, 0.9f);
    }
#else
    for (index = 1; index < WATCH_FIRE_COUNT; ++index)
        FTBL.SetFirePosition(fire, index, &firePositions[index]);
#endif
}

#endif
