#if defined(SHENMUE_EVENT_OVERLAY)

#include "s2/areas/common/et_street_watch.h"

#if SHENMUE_STREET_WATCH_AREA == STREET_WATCH_Q100
static const shen_name withAnnouncer[] = {WATCH_ANNOUNCER, WATCH_FIGHTER, WATCH_PARTNER, WATCH_SECOND_FIGHTER, WATCH_SECOND_PARTNER, STREET_FIGHT_INVALID};
static const shen_name withoutAnnouncer[] = {WATCH_FIGHTER, WATCH_PARTNER, WATCH_SECOND_FIGHTER, WATCH_SECOND_PARTNER, STREET_FIGHT_INVALID};
#else
static const shen_name withAnnouncer[] = {WATCH_ANNOUNCER, WATCH_FIGHTER, WATCH_PARTNER, STREET_FIGHT_INVALID};
static const shen_name withoutAnnouncer[] = {WATCH_FIGHTER, WATCH_PARTNER, STREET_FIGHT_INVALID};
#endif
static int streetWatchSpeechStarted;
static int streetWatchBattleCount;
static int streetWatchIconPrepared;
static int streetWatchHelp;
static unsigned char streetWatchAdvice, streetWatchMotion;
static int streetWatchAnnouncerLoaded;
static int streetWatchReserved;
static unsigned int streetWatchStartParameters;
int streetWatchInitialized;
int streetWatchParented;
StreetFightStartParameters streetWatchSelection;
int streetWatchRestart;
Vector3 streetWatchCentre = WATCH_CENTRE;
#if SHENMUE_STREET_WATCH_AREA == STREET_WATCH_Q100
Vector3 streetWatchSecondCentre = {174.4f, 100.0f, 233.5724f};
#endif
Vector3 streetWatchApproachCentre = WATCH_APPROACH_CENTRE;
Vector3 streetWatchRooftopCentre = WATCH_ROOFTOP_CENTRE;
int streetWatchBusy = 1;

HLibTask *QueueStreetWatch(unsigned int startParameters) {
    int minigame;
    HLibTask *task, *result;
    StreetWatchWork *work;
    FTBL.EV_SetPlayerFlag(12, 1292, 0);
    streetWatchStartParameters = startParameters;
    minigame = IsStreetFightBestOfThree();
    if (!minigame) {
        areaFlags |= 3;
        task = FTBL.HLib_EnqueueTaskWithParameter(StreetWatchMainCallback, 5, 11, sizeof(StreetWatchWork), TASK_EVNT);
        work = (StreetWatchWork *)FTBL.HLib_GetTaskParameter(task);
        work->task = task;
        work->state = minigame;
        work->audience = (HLibTask *)minigame;
        streetWatchSpeechStarted = minigame;
        streetWatchBattleCount = minigame;
        streetWatchInitialized = minigame;
        streetWatchParented = minigame;
        streetWatchAnnouncerLoaded = minigame;
        streetWatchReserved = minigame;
        streetWatchRestart = minigame;
        streetWatchIconPrepared = minigame;
        FTBL.EV_SetPlayerFlag(12, 1234, 0);
        FTBL.EV_SetPlayerFlag(12, 1233, 1);
        result = work->task;
    } else {
        areaFlags |= 3;
        task = FTBL.HLib_EnqueueTaskWithParameter(StreetWatchMinigameCallback, 5, 11, sizeof(StreetWatchWork), TASK_EVNT);
        work = (StreetWatchWork *)FTBL.HLib_GetTaskParameter(task);
        work->task = task;
        work->state = 0;
        streetWatchIconPrepared = 0;
        result = task;
    }
    return result;
}

void InitializeStreetWatch(void) {
    QueueStreetWatch(0);
    streetWatchInitialized = 1;
}

void KillStreetWatchFight(StreetWatchWork *work, unsigned int flags) {
    if (FTBL.IsFightActive())
        FTBL.check_dead_status(1);
}

void RestoreStreetWatchActors(StreetWatchWork *work, unsigned int flags) {
    ET_AT_KillWork(work->characters);
    if (FTBL.DoesScenarioCharacterExist(SHEN_NAME4('C', 'N', 'T', '1')))
        FTBL.SetScenarioCharacterKillMode(SHEN_NAME4('C', 'N', 'T', '1'), 1);
    if (FTBL.DoesScenarioCharacterExist(SHEN_NAME4('C', 'N', 'T', '2')))
        FTBL.SetScenarioCharacterKillMode(SHEN_NAME4('C', 'N', 'T', '2'), 1);
    FTBL.SetPlayerControlEnabled(0);
    FTBL.EV_FreeAuthorPak(0, "0100");
#if WATCH_FREE_ANNOUNCER
    FTBL.EV_FreeAuthorPak(0, "0255");
#endif
    if (!(flags & 1))
        FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, WATCH_PACKAGE, 0, 0);
    ReleaseStreetFightAudience(work->audience);
}

int SetStreetWatchBusy(int value) {
    return streetWatchBusy = value;
}

void StreetWatchMinigameCallback(void *data) {
    StreetWatchWork *work = (StreetWatchWork *)data;
    switch (work->state) {
    case 0: {
        work->state++;
        streetWatchBusy = 1;
        FTBL.ST_LoadTitleFade();
        if (!FTBL.EV_pakUtils(PAK_PACKAGE, PAK_IS_LOADED, WATCH_PACKAGE, 0, 0)) {
            FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FINISH_LOADING, 0, 0, 0);
            FTBL.DebugLogToFileRemoved("PACK LOAD START\n");
            FTBL.EV_pakUtils(PAK_PACKAGE, PAK_LOAD, FTBL.Filepath_Gen(FILEPATH_SCENE_DIRECTORY), WATCH_PACKAGE, 0);
            FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FINISH_LOADING, 0, 0, 0);
            FTBL.DebugLogToFileRemoved("PACK LOAD END\n");
        }
        SelectStreetWatchFight(g_currentMap, &streetWatchSelection);
        StartStreetWatchFight(&streetWatchSelection, &streetWatchBusy);
        break;
    }
    case 1:
        if (!streetWatchBusy) {
            FTBL.EV_HLKillOtherHierarchyTask(work->task);
            FTBL.EV_scenQueueLoad(g_actNumber, STREET_FIGHT_INVALID, 0);
        }
        break;
    }
}

void QueueStreetWatchLostSyunen(void) {
#if SHENMUE_STREET_WATCH_AREA == STREET_WATCH_QLBT
    HLibTask *task = FTBL.HLib_EnqueueTaskWithParameter(LostSyunenCallback, 5, 11, sizeof(StreetWatchWork), TASK_EVNT);
    StreetWatchWork *work = (StreetWatchWork *)FTBL.HLib_GetTaskParameter(task);
    work->task = task;
    work->state = 0;
    work->audience = 0;
    FTBL.DebugLogToFileRemoved("LOST_SYUNEN\n");
#endif
}

void RestartStreetWatch(void) {
    FTBL.EV_SetPlayerFlag(12, 1233, 1);
    streetWatchRestart = 1;
}

void StreetWatchMainCallback(void *payload) {
    StreetWatchWork *work = (StreetWatchWork *)payload;
    switch (work->state) {
    case 0: {
        const shen_name *characters;
        FTBL.EV_SetPlayerFlag(12, 1233, 1);
        FTBL.EV_NPC_NewLoadSw_0(0);
        FTBL.EV_ResetFreeTalkFlags();
        if (g_currentMap != SHEN_NAME4('Q', 'K', 'B', 'T'))
            work->audience = QueueStreetFightAudience(30, 0);
        AddStreetFightAudienceFighter(work->audience, WATCH_FIGHTER);
        AddStreetFightAudienceFighter(work->audience, WATCH_PARTNER);
        SetStreetFightAudienceCentre(work->audience, &streetWatchCentre);
        if (!FTBL.EV_pakUtils(PAK_PACKAGE, PAK_IS_LOADED, WATCH_PACKAGE, 0, 0)) {
            FTBL.EV_pakUtils(PAK_PACKAGE, PAK_LOAD, FTBL.Filepath_Gen(FILEPATH_SCENE_DIRECTORY), WATCH_PACKAGE, 0);
            FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FINISH_LOADING, 0, 0, 0);
        }
        FTBL.EV_FreeAuthorPak(1, "0100");
#if WATCH_FREE_ANNOUNCER
        FTBL.EV_FreeAuthorPak(1, "0255");
#endif
        if (CanPerformForAreaFlags(g_currentMap) == 1)
            work->characters = Queue_EVT_AT_ReadChr(work->task, withAnnouncer);
        else
            work->characters = Queue_EVT_AT_ReadChr(work->task, withoutAnnouncer);
        work->state = 1;
        break;
    }
    case 1: {
        if (CanPerformForAreaFlags(g_currentMap) == 1) {
            PlaceStreetFightCharacterForArea(g_currentMap, WATCH_ANNOUNCER);
            EVT_AT_SetMot(WATCH_ANNOUNCER, 0x25c3, 0.0f, 1.0f, 0, 0);
            SetStreetFightCharacterVisible(WATCH_ANNOUNCER, 1);
        } else if (FTBL.DoesScenarioCharacterExist(WATCH_ANNOUNCER)) {
            SetStreetFightCharacterVisible(WATCH_ANNOUNCER, 0);
        }
        SetStreetFightCharacterVisible(WATCH_FIGHTER, 1);
        SetStreetFightCharacterVisible(WATCH_PARTNER, 1);
        EVT_AT_SetPos(WATCH_FIGHTER, STREET_FIGHT_INVALID, streetWatchCentre.x - 1.0f, streetWatchCentre.y + 0.5f, streetWatchCentre.z, 0);
        EVT_AT_SetPos(WATCH_PARTNER, STREET_FIGHT_INVALID, streetWatchCentre.x + 1.0f, streetWatchCentre.y + 0.5f, streetWatchCentre.z, 0);
#if SHENMUE_STREET_WATCH_AREA == STREET_WATCH_Q100
        SetStreetFightCharacterVisible(WATCH_SECOND_FIGHTER, 1);
        SetStreetFightCharacterVisible(WATCH_SECOND_PARTNER, 1);
        EVT_AT_SetPos(WATCH_SECOND_FIGHTER, STREET_FIGHT_INVALID, streetWatchSecondCentre.x - 1.0f, streetWatchSecondCentre.y + 0.5f, streetWatchSecondCentre.z, 0);
        EVT_AT_SetPos(WATCH_SECOND_PARTNER, STREET_FIGHT_INVALID, streetWatchSecondCentre.x + 1.0f, streetWatchSecondCentre.y + 0.5f, streetWatchSecondCentre.z, 0);
#endif
        if (g_currentMap == SHEN_NAME4('Q', 'L', 'B', 'T')) {
            FTBL.SetScenarioCharacterType(WATCH_FIGHTER, 0);
            FTBL.SetScenarioCharacterType(WATCH_PARTNER, 0);
        } else {
            FTBL.SetScenarioCharacterType(WATCH_FIGHTER, 4);
            FTBL.SetScenarioCharacterType(WATCH_PARTNER, 4);
        }
        FTBL.SetScenarioCharacterDrawControl(STREET_FIGHT_RYO, 2, 1, 0.0f);
        FTBL.SetScenarioCharacterDrawControl(WATCH_FIGHTER, 2, 1, 0.0f);
        FTBL.SetScenarioCharacterDrawControl(WATCH_PARTNER, 2, 1, 0.0f);
        FTBL.EV_SetCharacterAlphaEnabled(STREET_FIGHT_RYO, 1);
        FTBL.EV_SetCharacterAlphaEnabled(WATCH_FIGHTER, 0);
        FTBL.EV_SetCharacterAlphaEnabled(WATCH_PARTNER, 0);
#if SHENMUE_STREET_WATCH_AREA == STREET_WATCH_Q100
        FTBL.SetScenarioCharacterType(WATCH_SECOND_FIGHTER, 4);
        FTBL.SetScenarioCharacterType(WATCH_SECOND_PARTNER, 4);
        FTBL.SetScenarioCharacterDrawControl(WATCH_SECOND_FIGHTER, 2, 1, 0.0f);
        FTBL.SetScenarioCharacterDrawControl(WATCH_SECOND_PARTNER, 2, 1, 0.0f);
        FTBL.EV_SetCharacterAlphaEnabled(WATCH_SECOND_FIGHTER, 0);
        FTBL.EV_SetCharacterAlphaEnabled(WATCH_SECOND_PARTNER, 0);
#endif
        switch (g_currentMap) {
        case SHEN_NAME4('Q', '1', '0', '0'):
            if (!FTBL.DoesScenarioCharacterExist(SHEN_NAME4('C', 'N', 'T', '2')))
                FTBL.CreateEventCharacter(3, 0, SHEN_NAME4('C', 'N', 'T', '2'));
        case SHEN_NAME4('A', 'B', '0', '0'):
        case SHEN_NAME4('Q', 'C', '0', '1'):
        case SHEN_NAME4('Q', 'D', '0', '1'):
            if (!FTBL.DoesScenarioCharacterExist(SHEN_NAME4('C', 'N', 'T', '1')))
                FTBL.CreateEventCharacter(3, 0, SHEN_NAME4('C', 'N', 'T', '1'));
            streetWatchParented = 1;
            work->state = 2;
            break;
        default:
            streetWatchParented = 0;
            work->state = 3;
            break;
        }
        break;
    }
    case 2:
        switch (g_currentMap) {
        case SHEN_NAME4('A', 'B', '0', '0'):
#if SHENMUE_STREET_WATCH_AREA == STREET_WATCH_AB00
            EVT_AT_SetPos(SHEN_NAME4('C', 'N', 'T', '1'), STREET_FIGHT_INVALID, 266.22f, 97.35f, 526.8f, 0);
            EVT_AT_SetAngY(SHEN_NAME4('C', 'N', 'T', '1'), STREET_FIGHT_INVALID, 90.0f, 0);
            EVT_AT_SetPos(WATCH_FIGHTER, SHEN_NAME4('C', 'N', 'T', '1'), 0.0f, 0.0f, 0.45f, 0);
            EVT_AT_SetPos(WATCH_PARTNER, SHEN_NAME4('C', 'N', 'T', '1'), 0.0f, 0.0f, -0.45f, 0);
            EVT_AT_SetAngY(WATCH_FIGHTER, SHEN_NAME4('C', 'N', 'T', '1'), 0.0f, 0);
            EVT_AT_SetAngY(WATCH_PARTNER, SHEN_NAME4('C', 'N', 'T', '1'), 0.0f, 0);
            EVT_AT_SetMot(WATCH_FIGHTER, 0x2843, 0.0f, 1.0f, 0x40000000, 0);
            EVT_AT_SetMot(WATCH_PARTNER, 0x2844, 0.0f, 1.0f, 0x40000000, 0);
#endif
            break;
        case SHEN_NAME4('Q', '1', '0', '0'):
#if SHENMUE_STREET_WATCH_AREA != STREET_WATCH_Q100
            break;
#endif
#if SHENMUE_STREET_WATCH_AREA == STREET_WATCH_QSFF
        case SHEN_NAME4('Q', 'C', '0', '1'):
        case SHEN_NAME4('Q', 'D', '0', '1'):
#endif
#if SHENMUE_STREET_WATCH_AREA == STREET_WATCH_Q100 || SHENMUE_STREET_WATCH_AREA == STREET_WATCH_QSFF
            EVT_AT_SetPos(SHEN_NAME4('C', 'N', 'T', '1'), STREET_FIGHT_INVALID, 197.0f, 100.5f, 129.0f, 0);
            EVT_AT_SetAngY(SHEN_NAME4('C', 'N', 'T', '1'), STREET_FIGHT_INVALID, 0.0f, 0);
            EVT_AT_SetPos(WATCH_FIGHTER, SHEN_NAME4('C', 'N', 'T', '1'), 0.0f, 0.0f, -0.29f, 0);
            EVT_AT_SetPos(WATCH_PARTNER, SHEN_NAME4('C', 'N', 'T', '1'), 0.0465f, 0.0f, -1.13264f, 0);
            EVT_AT_SetAngY(WATCH_FIGHTER, SHEN_NAME4('C', 'N', 'T', '1'), 0.0f, 0);
            EVT_AT_SetAngY(WATCH_PARTNER, SHEN_NAME4('C', 'N', 'T', '1'), 0.0f, 0);
            EVT_AT_SetMot(WATCH_FIGHTER, 0x1acd, 0.0f, 1.0f, 0x40000000, 0);
            EVT_AT_SetMot(WATCH_PARTNER, 0x1ac9, 0.0f, 1.0f, 0x40000000, 0);
#if SHENMUE_STREET_WATCH_AREA == STREET_WATCH_Q100
            EVT_AT_SetPos(SHEN_NAME4('C', 'N', 'T', '2'), STREET_FIGHT_INVALID, 174.4f, 100.5f, 233.5724f, 0);
            EVT_AT_SetAngY(SHEN_NAME4('C', 'N', 'T', '2'), STREET_FIGHT_INVALID, 0.0f, 0);
            EVT_AT_SetPos(WATCH_SECOND_FIGHTER, SHEN_NAME4('C', 'N', 'T', '2'), 0.0046f, 0.0f, -1.415f, 0);
            EVT_AT_SetPos(WATCH_SECOND_PARTNER, SHEN_NAME4('C', 'N', 'T', '2'), -0.4633f, 0.0f, -1.202f, 0);
            EVT_AT_SetAngY(WATCH_SECOND_FIGHTER, SHEN_NAME4('C', 'N', 'T', '2'), 0.0f, 0);
            EVT_AT_SetAngY(WATCH_SECOND_PARTNER, SHEN_NAME4('C', 'N', 'T', '2'), 0.0f, 0);
            EVT_AT_SetMot(WATCH_SECOND_FIGHTER, 0x1acc, 0.0f, 1.0f, 0x40000000, 0);
            EVT_AT_SetMot(WATCH_SECOND_PARTNER, 0x1ac8, 0.0f, 1.0f, 0x40000000, 0);
#endif
            break;
#endif
#if SHENMUE_STREET_WATCH_AREA != STREET_WATCH_QSFF
        case SHEN_NAME4('Q', 'C', '0', '1'):
            break;
        case SHEN_NAME4('Q', 'D', '0', '1'):
            break;
#endif
        default:
            break;
        }
        work->state = 4;
        break;
    case 3:
        FTBL.shenStartFGST(10, 10, 0, 0);
        switch (g_currentMap) {
        case SHEN_NAME4('Q', 'L', 'B', 'T'):
            FTBL.SetRefBoardParamsForCharaById(WATCH_FIGHTER, 0);
            FTBL.SetRefBoardParamsForCharaById(WATCH_PARTNER, 0);
            FTBL.EV_vfBattleUtil(3, 0x200, 1);
            FTBL.EV_vfBattleUtil(3, 0x40, 1);
            break;
        case SHEN_NAME4('Q', 'J', 'B', 'T'):
        case SHEN_NAME4('Q', 'K', 'B', 'T'):
            FTBL.EV_vfBattleUtil(3, 0x40, 1);
            break;
        default:
            break;
        }
        FTBL.EV_vfBattleUtil(3, 4, 1);
        FTBL.EV_vfBattleUtil(3, 2, 1);
        FTBL.vfmDispatchControl(2, 0, WATCH_PACKAGE, 1);
        FTBL.shenInitFightData(FTBL.ctrlGetCharaByName(WATCH_FIGHTER), 0, 1, 0, 500, WATCH_FIGHTER_STYLE);
        if (1)
            FTBL.shenInitFightData(FTBL.ctrlGetCharaByName(WATCH_PARTNER), 0, 1, 1, 500, WATCH_PARTNER_STYLE);
        if (WATCH_FORMATION_ASSIGNMENTS == 2)
            FTBL.j_vfUpdateFlagsFor(FTBL.ctrlGetCharaByName(WATCH_FIGHTER), 0, 0x8000000, 2);
        if (WATCH_FORMATION_ASSIGNMENTS)
            FTBL.j_vfUpdateFlagsFor(FTBL.ctrlGetCharaByName(WATCH_FIGHTER), 0, 0x8000000, 1);
        FTBL.SelectCharacterFacialNode(FTBL.ctrlGetCharaByName(STREET_FIGHT_RYO), 0);
        FTBL.SelectCharacterFacialNode(FTBL.ctrlGetCharaByName(WATCH_FIGHTER), 0);
        FTBL.SelectCharacterFacialNode(FTBL.ctrlGetCharaByName(WATCH_PARTNER), 0);
        FTBL.j_vfUpdateFlagsFor(FTBL.ctrlGetCharaByName(WATCH_FIGHTER), 0, 0x10000, 0);
        FTBL.j_vfUpdateFlagsFor(FTBL.ctrlGetCharaByName(WATCH_PARTNER), 0, 0x10000, 0);
        FTBL.vfCopyPosFromEntity(0, 0, streetWatchCentre.x, streetWatchCentre.z, 2.75f);
#if SHENMUE_STREET_WATCH_AREA == STREET_WATCH_Q100
        FTBL.shenInitFightData(FTBL.ctrlGetCharaByName(WATCH_SECOND_FIGHTER), 0, 1, 0, 500, 27);
        FTBL.shenInitFightData(FTBL.ctrlGetCharaByName(WATCH_SECOND_PARTNER), 0, 1, 1, 500, 2);
        FTBL.j_vfUpdateFlagsFor(FTBL.ctrlGetCharaByName(WATCH_SECOND_FIGHTER), 0, 0x10000, 0);
        FTBL.j_vfUpdateFlagsFor(FTBL.ctrlGetCharaByName(WATCH_SECOND_PARTNER), 0, 0x10000, 0);
        FTBL.EV_vfBattleUtil(3, 0x400, 1);
        FTBL.vfCopyPosFromEntity(0, 0, 174.4f, 233.5724f, 2.75f);
        FTBL.EV_vfBattleUtil(3, 0x800, 1);
        FTBL.vfmQueueFightStart(4, 99, 1.0f, 0, -1);
#else
        FTBL.EV_vfBattleUtil(3, 0x800, 1);
        FTBL.vfmQueueFightStart(2, 99, 1.0f, 0, -1);
#endif
        work->state = 4;
        break;
    case 4:
        if (!(FTBL.GetFightModeFlags() & 4)) {
            FTBL.EV_NPC_NewLoadSw_0(1);
            if ((FTBL.GetFightModeFlags() & 8) && streetWatchInitialized)
                QueueStreetFightNpcWait(0x10);
        }
        FTBL.EV_SetPlayerFlag(12, 1292, 1);
        work->state = 5;
        break;
    case 5:
        if (!streetWatchInitialized) {
#if SHENMUE_STREET_WATCH_AREA == STREET_WATCH_AB00
            if (g_currentMap == SHEN_NAME4('A', 'B', '0', '0') && g_entryPoint == 95 && !streetWatchStartParameters) {
                areaFlags |= 1;
                QueueInitialSleep(8);
                FTBL.SetFightModeFlags((unsigned short)(FTBL.GetFightModeFlags() | 1U));
            }
#endif
            if (!(FTBL.GetFightModeFlags() & 2)) {
                FTBL.QueueImmediateNextFadeTask(work->task);
            } else {
#if defined(SHENMUE_EVENT_SIZE_OPTIMIZED)
                if (g_currentMap != SHEN_NAME4('Q', 'K', 'B', 'T'))
                    FTBL.shenSetTimeSimulationTo(1);
                FTBL.EV_setHoldStatesFlags(1);
                FTBL.ST_LoadTitleFade();
#elif SHENMUE_STREET_WATCH_LIBRARY >= 2
                if (g_currentMap != SHEN_NAME4('Q', 'K', 'B', 'T')) {
                    FTBL.shenSetTimeSimulationTo(1);
                    FTBL.ST_LoadTitleFade();
                }
                FTBL.EV_setHoldStatesFlags(1);
#else
                FTBL.shenSetTimeSimulationTo(1);
                FTBL.EV_setHoldStatesFlags(1);
                FTBL.ST_LoadTitleFade();
#endif
            }
        } else {
            if (!(FTBL.GetFightModeFlags() & 2)) {
                FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
                FTBL.EV_spmBeginSampleExecute(0);
            }
        }
        FTBL.SetPlayerGameFlags(22, 0);
        work->state = 6;
        break;
    case 6:
#if SHENMUE_STREET_WATCH_LIBRARY >= 2 && SHENMUE_STREET_WATCH_AREA != STREET_WATCH_AB00
        if (areaHeldItemRestorePending)
            FTBL.EV_setHoldStatesFlags(0);
#endif
        if (!(FTBL.GetFightModeFlags() & 1))
            FTBL.SetPlayerControlEnabled(1);
        FTBL.SetFightModeFlags(128);
        FTBL.EV_SetPlayerFlag(12, 1233, 0);
#if defined(SHENMUE_EVENT_SIZE_OPTIMIZED)
        {
            int *initialized = &streetWatchInitialized;
            SHENMUE_EVENT_OPAQUE(initialized);
            *initialized = 1;
        }
#else
        streetWatchInitialized = 1;
#endif
        work->state = 7;
        break;
    case 7: {
        int admitted, facing, signedDifference;
        Vector3 position;
        Vector3i rotation;
        float distance;
        float degrees;
        if (FTBL.EV_GetPlayerFlag(11, 1234)) {
            FTBL.SetPlayerControlEnabled(0);
            work->state = 27;
            return;
        }
        if (!FTBL.ryoNotBusy())
            return;
        admitted = 0;
        streetWatchHelp = 0;
        streetWatchAdvice = 0;
        streetWatchMotion = 0;
        switch (g_currentMap) {
        case SHEN_NAME4('A', 'B', '0', '0'):
            admitted = 1;
            {
                int *help = &streetWatchHelp;
                *help = GetHelpIconForArea(g_currentMap);
            }
            streetWatchAdvice = 11;
            streetWatchMotion = 0;
            break;
        case SHEN_NAME4('Q', '1', '0', '0'):
            admitted = 1;
            {
                int *help = &streetWatchHelp;
                *help = GetHelpIconForArea(g_currentMap);
            }
            streetWatchAdvice = 2;
            streetWatchMotion = 2;
            break;
        case SHEN_NAME4('Q', 'T', 'B', '1'):
            admitted = 1;
            {
                int *help = &streetWatchHelp;
                *help = GetHelpIconForArea(g_currentMap);
            }
            streetWatchAdvice = 1;
            streetWatchMotion = 11;
            break;
        case SHEN_NAME4('Q', 'S', 'F', 'A'):
            admitted = 1;
            {
                int *help = &streetWatchHelp;
                *help = GetHelpIconForArea(g_currentMap);
            }
            streetWatchAdvice = 4;
            streetWatchMotion = 5;
            break;
        case SHEN_NAME4('Q', 'S', 'F', 'B'):
            admitted = 1;
            {
                int *help = &streetWatchHelp;
                *help = GetHelpIconForArea(g_currentMap);
            }
            if (FTBL.EV_vfBattleUtil(7, 0x40000004, -1))
                streetWatchAdvice = 5;
            else
                streetWatchAdvice = 20;
            streetWatchMotion = 7;
            break;
        case SHEN_NAME4('Q', 'S', 'F', 'C'):
            admitted = 1;
            {
                int *help = &streetWatchHelp;
                *help = GetHelpIconForArea(g_currentMap);
            }
            streetWatchAdvice = 8;
            streetWatchMotion = 3;
            break;
        case SHEN_NAME4('Q', 'S', 'F', 'D'):
            admitted = 1;
            {
                int *help = &streetWatchHelp;
                *help = GetHelpIconForArea(g_currentMap);
            }
            streetWatchAdvice = 3;
            streetWatchMotion = 10;
            break;
        case SHEN_NAME4('Q', 'G', 'B', 'T'):
            admitted = FTBL.EV_GetShenmueFlag(294);
            {
                int *help = &streetWatchHelp;
                *help = GetHelpIconForArea(g_currentMap);
            }
            streetWatchAdvice = 7;
            streetWatchMotion = 12;
            break;
        case SHEN_NAME4('Q', 'J', 'B', 'T'):
            if (FTBL.GetQronNextStream() != -3 || !FTBL.EV_GetShenmueFlag(295))
                break;
            admitted = 1;
            {
                int *help = &streetWatchHelp;
                *help = GetHelpIconForArea(g_currentMap);
            }
            streetWatchAdvice = 6;
            streetWatchMotion = 1;
            break;
        case SHEN_NAME4('Q', 'K', 'B', 'T'):
            admitted = 1;
            {
                int *help = &streetWatchHelp;
                *help = GetHelpIconForArea(g_currentMap);
            }
            streetWatchAdvice = 10;
            streetWatchMotion = 4;
            break;
        case SHEN_NAME4('Q', 'L', 'B', 'T'): {
            FTBL.GetCharaPosition(STREET_FIGHT_RYO, STREET_FIGHT_INVALID, &position, 0);
            if (position.y > 125.5f && position.y < 130.0f) {
                admitted = FTBL.EV_GetShenmueFlag(296);
                {
                    int *help = &streetWatchHelp;
                    *help = GetHelpIconForArea(g_currentMap);
                }
                streetWatchAdvice = 9;
                streetWatchMotion = 8;
            }
            break;
        }
        default:
            break;
        }
        FTBL.GetCharaPosition(STREET_FIGHT_RYO, STREET_FIGHT_INVALID, &position, 0x40000000);
        FTBL.GetScenarioCharacterEulerAngles(STREET_FIGHT_RYO, &rotation, 0x40000000);
        if (g_currentMap == SHEN_NAME4('Q', 'K', 'B', 'T')) {
            if (FTBL.GetSquaredDistanceXZ(&streetWatchRooftopCentre, &position) < 4.0f && position.y > 83.5f && position.y < 84.5f) {
                if (!streetWatchIconPrepared)
                    FTBL.EV_EventSetUpHelpIcon_0((unsigned char)streetWatchHelp, 0);
                streetWatchIconPrepared = 1;
                work->state = 20;
            }
            return;
        }
        if (!admitted)
            return;
        facing = StreetWatchDirectionAngle(position.x, position.z, streetWatchCentre.x, streetWatchCentre.z);
        signedDifference = StreetWatchAngleDifference(facing, rotation.y);
        if (g_currentMap == SHEN_NAME4('Q', 'L', 'B', 'T'))
            distance = FTBL.GetSquaredDistanceXZ(&streetWatchApproachCentre, &position);
        else
            distance = FTBL.GetSquaredDistanceXZ(&streetWatchCentre, &position);
        if (distance < WATCH_RADIUS_SQUARED && (float)signedDifference / 182.04445f > -90.0f && (float)signedDifference / 182.04445f < 90.0f) {
            if (!streetWatchIconPrepared)
                FTBL.EV_EventSetUpHelpIcon_0((unsigned char)streetWatchHelp, 0);
            streetWatchIconPrepared = 1;
            if (!FTBL.vfmDispatchControl(14, (unsigned int)streetWatchMotion | 0x40U, 0, -1) &&
                FTBL.vfmDispatchControl(14, (unsigned int)streetWatchMotion | 0x80U, 0, -1) && ((int (*)(void))FTBL.EventFunction878)()) {
                if (FTBL.GetBattleDataConfig(2, SHEN_NAME4('B', 'T', 'A', 'D')))
                    FTBL.QueueFightAdviceControl(streetWatchAdvice);
                else
                    FTBL.GetBattleDataConfig(0, SHEN_NAME4('B', 'T', 'A', 'D'));
            }
            if (!FTBL.vfmDispatchControl(21, 0, 0, -1) && ((int (*)(void))FTBL.EventFunction878)()) {
                if (FTBL.GetBattleDataConfig(2, SHEN_NAME4('B', 'T', 'B', 'T'))) {
                    if (!streetWatchSpeechStarted) {
                        const int performance = CanPerformForAreaFlags(g_currentMap);
                        if (performance == 1) {
                            work->state = 13;
                            return;
                        }
                        if (performance == -1) {
                            work->state = 17;
                            return;
                        }
#if defined(SHENMUE_EVENT_SIZE_OPTIMIZED)
                        work->state = 20;
                    } else {
                        work->state = 20;
                    }
#else
                    }
                    work->state = 20;
#endif
                } else
                    FTBL.GetBattleDataConfig(0, SHEN_NAME4('B', 'T', 'B', 'T'));
                if (FTBL.GetBattleDataConfig(2, SHEN_NAME4('B', 'T', 'M', 'M')))
                    FTBL.vfmDispatchControl(21, 0, 0, 1);
                else
                    FTBL.GetBattleDataConfig(0, SHEN_NAME4('B', 'T', 'M', 'M'));
            }
            return;
        }
        if (streetWatchIconPrepared)
            FTBL.EV_EventSetUpHelpIcon_0(0, 0);
        streetWatchIconPrepared = 0;
        return;
    }
    case 13:
        FTBL.SetPlayerControlEnabled(0);
        FTBL.shenToggleAreaFlags(1);
        streetWatchSpeechStarted = 1;
        EVT_AT_SetMot(WATCH_ANNOUNCER, 0x25c3, 0.0f, 1.0f, 0, 0);
        EVT_AT_SetVoice("0255A001", 90);
        FTBL.EV_pakUtils(PAK_TASK, PAK_SET_CURRENT_NAMED, WATCH_PACKAGE, 0, 0);
        work->state = 14;
        FTBL.HLib_SetupTaskDelay(30);
        return;
    case 14: {
        Vector3 position;
        FTBL.vfmDispatchControl(11, 0, 0, 1);
        FTBL.GetCharaPosition(WATCH_ANNOUNCER, 5, &position, 0x40000000);
        FTBL.vfmDispatchControl(12, 0, &position, 1);
        FTBL.vfmDispatchControl(13, WATCH_ANNOUNCER, 0, 1);
        work->state = 15;
        FTBL.HLib_SetupTaskDelay(36);
        return;
    }
    case 15:
        if (FTBL.vfmDispatchControl(6, 0, 0, -1) != 6) {
            Vector3 player, announcer;
            FTBL.GetCharaPosition(STREET_FIGHT_RYO, STREET_FIGHT_INVALID, &player, 0x40000000);
            FTBL.GetCharaPosition(WATCH_ANNOUNCER, STREET_FIGHT_INVALID, &announcer, 0x40000000);
            EVT_AT_SetAngY(
                STREET_FIGHT_RYO, STREET_FIGHT_INVALID, (float)StreetWatchDirectionAngle(player.x, player.z, announcer.x, announcer.z) / 182.04445f, 0);
            work->state = 16;
            FTBL.HLib_SetupTaskDelay(1);
        }
        return;
    case 16:
        work->state = 20;
        FTBL.HLib_SetupTaskDelay(10);
        return;
    case 17: {
        FTBL.SetPlayerControlEnabled(0);
        streetWatchSpeechStarted = 1;
        PrepareStreetWatchPlayerAngle();
        EVT_AT_SetMot(STREET_FIGHT_RYO, 0x25c4, 0.0f, 1.0f, 0, 0);
        FTBL.EV_pakUtils(PAK_TASK, PAK_SET_CURRENT_NAMED, WATCH_PACKAGE, 0, 0);
        EVT_AT_SetCam(0x26ac, STREET_FIGHT_RYO, STREET_FIGHT_RYO, 0, 0, 0);
        EVT_AT_SetVoice("0255A002", 180);
        work->state = 18;
        FTBL.HLib_SetupTaskDelay(60);
        return;
    }
    case 18: {
        Vector3 centre, first, second, position, target;
        FTBL.GetCharaPosition(STREET_FIGHT_RYO, 5, &position, 0x40000000);
        target.x = streetWatchCentre.x;
        target.y = streetWatchCentre.y;
        target.z = streetWatchCentre.z;
        ComputeStreetWatchCameraPoints(&position, 3.5f, &target, &centre, &first, &second);
        FTBL.vfmDispatchControl(11, 0, 0, 1);
        FTBL.vfmDispatchControl(12, 0, &centre, 1);
        FTBL.vfmDispatchControl(12, 0, &first, 1);
        FTBL.vfmDispatchControl(12, 0, &second, 1);
        FTBL.vfmDispatchControl(12, 0, &centre, 1);
        FTBL.vfmDispatchControl(13, 0, 0, 1);
        work->state = 19;
        do {
            FTBL.HLib_SetupTaskDelay(270);
        } while (0);
        return;
    }
    case 19:
        FTBL.SetPlayerControlEnabled(1);
        work->state = 7;
        break;
    case 20:
        FTBL.SetPlayerControlEnabled(0);
        FTBL.shenToggleAreaFlags(1);
        FTBL.SetScreenFilmFade(30, 0, 0, 0, 0, 255, 0, 0, 0);
        FTBL.spmFadeOut(0);
        work->state = 21;
        break;
    case 21:
        if (FTBL.filmCheckFadeTrackColour())
            return;
        if (FTBL.IsFightActive())
            FTBL.check_dead_status(1);
        if (streetWatchAnnouncerLoaded) {
            FTBL.npcFree(WATCH_ANNOUNCER);
            FTBL.npcLockUnlock(WATCH_ANNOUNCER);
            streetWatchAnnouncerLoaded = 0;
        }
        FTBL.HLib_SetupTaskDelay(30);
        work->state = 22;
        break;
    case 22:
        KillStreetWatchFight(work, 1);
        work->state = 23;
        break;
    case 23:
        if (FTBL.IsFightActive())
            return;
        RestoreStreetWatchActors(work, 1);
        work->state = 24;
        break;
    case 24:
        FTBL.EV_SetPlayerFlag(12, 1234, 0);
        FTBL.EV_SetPlayerFlag(12, 1233, 0);
        work->state = 25;
        break;
    case 25:
        ++streetWatchBattleCount;
        streetWatchBusy = 1;
        SelectStreetWatchFight(g_currentMap, &streetWatchSelection);
        StartStreetWatchFight(&streetWatchSelection, &streetWatchBusy);
        work->state = 26;
        break;
    case 26:
        if (streetWatchBusy)
            return;
        FTBL.DebugLogToFileRemoved("sfio:%d\n", streetWatchSelection.reserved10);
        if (g_currentMap == SHEN_NAME4('Q', 'L', 'B', 'T') && streetWatchSelection.reserved10 == 99) {
            FTBL.EV_SetPlayerFlag(12, 1233, 1);
            QueueStreetWatchLostSyunen();
            streetWatchIconPrepared = 0;
            FTBL.SetFightModeFlags(128);
            work->state = 31;
        } else
            work->state = 30;
        break;
    case 27:
        KillStreetWatchFight(work, 1);
        work->state = 28;
        break;
    case 28:
        if (FTBL.IsFightActive())
            return;
        RestoreStreetWatchActors(work, 1);
        work->state = 29;
        break;
    case 29:
        FTBL.EV_SetPlayerFlag(12, 1234, 0);
        FTBL.EV_SetPlayerFlag(12, 1233, 0);
        work->state = 30;
        break;
    case 30:
        if (streetWatchRestart) {
            streetWatchRestart = 0;
            FTBL.EV_SetPlayerFlag(12, 1233, 1);
            QueueStreetWatchLostSyunen();
            FTBL.SetFightModeFlags((unsigned short)(FTBL.GetFightModeFlags() | 1U));
            FTBL.SetFightModeFlags((unsigned short)(FTBL.GetFightModeFlags() | 2U));
            FTBL.SetFightModeFlags((unsigned short)(FTBL.GetFightModeFlags() | 4U));
            work->state = 31;
        } else if (FTBL.EV_GetPlayerFlag(11, 1233)) {
            FTBL.DebugLogToFileRemoved("Restart Watch\n");
            work->state = 0;
        }
        return;
    case 31:
        if (FTBL.EV_GetPlayerFlag(11, 1233))
            return;
        if (!(FTBL.GetFightModeFlags() & 4))
            FTBL.EV_NPC_NewLoadSw_0(1);
        if (!(FTBL.GetFightModeFlags() & 2)) {
            FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
            FTBL.EV_spmBeginSampleExecute(0);
        }
        if (!(FTBL.GetFightModeFlags() & 1))
            FTBL.SetPlayerControlEnabled(1);
        work->state = 30;
        break;
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    default:
        return;
    }
}

#if defined(SHENMUE_EVENT_SIZE_OPTIMIZED)
#define SHENMUE_EVENT_FLOAT_AFTER(value, input) __asm__ ("" : "+f" (value) : "f" (input))
#endif

#define WATCH_SQRT(value)                                                                                                                                      \
    ({                                                                                                                                                         \
        float root = (value);                                                                                                                                  \
        root = __builtin_sqrtf(root);                                                                                                                          \
        root;                                                                                                                                                  \
    })

#if defined(SHENMUE_EVENT_SIZE_OPTIMIZED)
void ComputeStreetWatchCameraPoints(const Vector3 *player, float distance, const Vector3 *centre, Vector3 *middle, Vector3 *firstPoint, Vector3 *second) {
    Vector3 difference, scaled, rotated;
    float length;
    register float numerator __asm__("fr1");
    register Vector3 *destination __asm__("r9");
    Vector3 *first;
    difference.x = centre->x - player->x;
    difference.z = centre->z - player->z;
    length = difference.x * difference.x + difference.z * difference.z;
    numerator = difference.x * distance;
    SHENMUE_EVENT_FLOAT_AFTER(length, numerator);
    length = WATCH_SQRT(length);
    scaled.x = numerator / length;
    destination = firstPoint;
    scaled.z = difference.z * distance / length;
    rotated.x = scaled.x * FTBL.CalculateFixedCosine(0xc000) - scaled.z * FTBL.CalculateFixedSine(0xc000);
    first = destination;
    rotated.z = scaled.x * FTBL.CalculateFixedSine(0xc000) + scaled.z * FTBL.CalculateFixedCosine(0xc000);
#else
void ComputeStreetWatchCameraPoints(const Vector3 *player, float distance, const Vector3 *centre, Vector3 *middle, Vector3 *first, Vector3 *second) {
    Vector3 difference, scaled, rotated;
    float length;
    difference.x = centre->x - player->x;
    difference.z = centre->z - player->z;
    length = WATCH_SQRT(difference.x * difference.x + difference.z * difference.z);
    scaled.x = difference.x * distance / length;
    scaled.z = distance * difference.z / length;
    rotated.x = FTBL.CalculateFixedCosine(0xc000) * scaled.x - FTBL.CalculateFixedSine(0xc000) * scaled.z;
    rotated.z = FTBL.CalculateFixedSine(0xc000) * scaled.x + FTBL.CalculateFixedCosine(0xc000) * scaled.z;
#endif
    first->x = centre->x + rotated.x;
    first->z = centre->z + rotated.z;
    first->y = centre->y + 1.2f;
#if defined(SHENMUE_EVENT_SIZE_OPTIMIZED)
    rotated.x = scaled.x * FTBL.CalculateFixedCosine(0x4000) - scaled.z * FTBL.CalculateFixedSine(0x4000);
    rotated.z = scaled.x * FTBL.CalculateFixedSine(0x4000) + scaled.z * FTBL.CalculateFixedCosine(0x4000);
#else
    rotated.x = FTBL.CalculateFixedCosine(0x4000) * scaled.x - FTBL.CalculateFixedSine(0x4000) * scaled.z;
    rotated.z = FTBL.CalculateFixedSine(0x4000) * scaled.x + FTBL.CalculateFixedCosine(0x4000) * scaled.z;
#endif
    second->x = centre->x + rotated.x;
    second->z = centre->z + rotated.z;
    second->y = centre->y + 1.2f;
    middle->x = centre->x;
    middle->z = centre->z;
    middle->y = centre->y + 1.2f;
}

void PrepareStreetWatchPlayerAngle(void) {
    Vector3 position;
    float x, z, length;
    FTBL.GetCharaPosition(STREET_FIGHT_RYO, STREET_FIGHT_INVALID, &position, 0x40000000);
    x = WATCH_CENTRE_X - position.x;
    z = WATCH_CENTRE_Z - position.z;
    length = WATCH_SQRT(x * x + z * z);
    EVT_AT_SetAngY(STREET_FIGHT_RYO, STREET_FIGHT_INVALID, (float)FTBL.InverseFixedAtan2(x / length, z / length) / 182.04445f - 20.0f, 0);
}

int StreetWatchDirectionAngle(float x1, float z1, float x2, float z2) {
    register float z __asm__("fr5") = z2 - z1;
    float x = x2 - x1;
    return FTBL.InverseFixedAtan2(x, z);
}

int StreetWatchAngleDifference(int first, int second) {
#if defined(SHENMUE_EVENT_SIZE_OPTIMIZED)
    int difference = first - second;
    register int reverse __asm__("r0") = second - first;
    int forward = difference & 0xffff;
    reverse &= 0xffff;
    if (forward < reverse) {
        if (first > second)
            return -difference;
        return -forward;
    }
    return reverse;
#else
    int reverse = second - first;
    int difference = first - second;
    if ((difference & 0xffff) < (reverse & 0xffff)) {
        if (first > second)
            difference = -difference;
        else
            difference = -(difference & 0xffff);
    } else {
        if (first > second)
            difference = reverse & 0xffff;
        else
            difference = reverse & 0xffff;
    }
    return difference;
#endif
}

#endif
