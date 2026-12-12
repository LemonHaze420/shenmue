#include "ksht_event_dc.h"

void StartKsht(int state) {
    DateTime date;
    FTBL.GetCurrentDateTime(&date);
    switch (state) {
    case -1:
        StartKshtSubtitles();
        break;
    case 5282:
        FTBL.PTYCUtils(KSHT_SIN, 3, 1);
        FTBL.SetRenderClockAndCompassTo(1);
        scene.author = 18;
        FTBL.EV_EnableCharacterDisplay(SHEN_NAME4('a', '3', '4', '9'));
        FTBL.EV_ResetFreeTalkFlags();
        FTBL.EV_NPC_NewLoadSw_0(0);
        FTBL.EV_authSceneCtrl(-11);
        QueueKshtAuthor(&scene.author);
        scene.task = FTBL.HLib_EnqueueTaskWithoutParameter(KshtWaitReturnCallback, 4, 11, KSHT_TASK);
        break;
    case 5120:
    case 5121:
        FTBL.SetRenderClockAndCompassTo(1);
        FTBL.SetLoadingBusy();
        scene.author = state - 5112;
        FTBL.EV_ResetFreeTalkFlags();
        FTBL.EV_NPC_NewLoadSw_0(0);
        QueueKshtAuthor(&scene.author);
        scene.task = FTBL.HLib_EnqueueTaskWithoutParameter(KshtWaitDrawingCallback, 4, 11, KSHT_TASK);
        break;
    case 5450:
        FTBL.DebugLogToFileRemoved("%d:%d\n", date.hour, date.minute);
        if (date.hour == 18 && date.minute >= 30) {
            kshtRabbitDropCount = 0;
            FTBL.EV_EnsureCharacterDraw(SHEN_NAME4('u', 's', 'a', 'g'));
            FTBL.EV_EnableCharacterDisplay(SHEN_NAME4('u', 's', 'a', 'g'));
            FTBL.DebugLogToFileRemoved("Rabitt 0\n");
        }
    case 5451:
        FTBL.SetRenderClockAndCompassTo(1);
        if (kshtRabbitDropCount >= 0 && state == 5451) {
            ++kshtRabbitDropCount;
            FTBL.DebugLogToFileRemoved("Rabitt %d\n", kshtRabbitDropCount);
            if (kshtRabbitDropCount >= 2) {
                Vector3 p = {143.85851f, 100.8371f, 215.11729f};
                Vector3i r = {0, 0, 46785};
                FTBL.EV_AT_SetPos(SHEN_NAME4('u', 's', 'a', 'g'), 0x38000000, &p);
                FTBL.EV_AT_SetAngY_0(SHEN_NAME4('u', 's', 'a', 'g'), 0x38000000, &r, 0);
                FTBL.ConfigureScenarioNodeMotion(SHEN_NAME4('u', 's', 'a', 'g'), 40964, 0, 32767, 0, 1, 0);
                FTBL.ConfigureScenarioNodeMotion(SHEN_NAME4('u', 's', 'a', 'g'), 0, -1, -1, -1, 32767, 4);
            }
        }
        scene.author = state - 5427;
        FTBL.EV_ResetFreeTalkFlags();
        FTBL.EV_NPC_NewLoadSw_0(0);
        FTBL.EV_authSceneCtrl(-11);
        QueueKshtAuthor(&scene.author);
        scene.task = FTBL.HLib_EnqueueTaskWithoutParameter(KshtWaitAuthorCallback, 4, 11, KSHT_TASK);
        break;
    case 5280:
    case 5281:
        FTBL.SetRenderClockAndCompassTo(1);
        scene.author = state - 5264;
        scene.selection = state;
        FTBL.EV_ResetFreeTalkFlags();
        FTBL.EV_NPC_NewLoadSw_0(0);
        FTBL.EV_authSceneCtrl(-11);
        QueueKshtAuthor(&scene.author);
        scene.task = FTBL.HLib_EnqueueTaskWithoutParameter(KshtWaitAuthorCallback, 4, 11, KSHT_TASK);
        break;
    case 5100:
    case 5101:
    case 5102:
    case 5103:
    case 5104:
    case 5105:
    case 5106:
    case 5107:
        FTBL.SetLoadingBusy();
        FTBL.PTYCUtils(KSHT_SIN, 3, 1);
        FTBL.GetCurrentDateTime(&date);
        date.hour = 17;
        date.minute = 12;
        FTBL.Shenmue_SetCurrentDateTimeTo(&date);
        FTBL.SetRenderClockAndCompassTo(1);
        scene.selection = state;
        talk.selection = state - 5100;
        talk.phase = 7;
        FTBL.npcLockUnlock(SHEN_NAME4('M', '0', '1', '_'));
        QueueKshtAuthor(&talk.selection);
        scene.task = FTBL.HLib_EnqueueTaskWithoutParameter(KshtFreeTalkCallback, 4, 11, KSHT_TASK);
        break;
    case 5370:
    case 5371:
        FTBL.SetRenderClockAndCompassTo(1);
        FTBL.SetLoadingBusy();
        FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('u', 's', 'a', 'g'));
        FTBL.EV_ToggleCharacterFlag(SHEN_NAME4('u', 's', 'a', 'g'));
        scene.author = state - 5351;
        scene.selection = state;
        FTBL.EV_ResetFreeTalkFlags();
        FTBL.EV_NPC_NewLoadSw_0(0);
        QueueKshtAuthor(&scene.author);
        kshtAuthorMapLighting[0] = 1;
        kshtAuthorMapLighting[1] = 1;
        FTBL.ExecuteCurrAreaMainFunc_Wrapper(1, kshtAuthorMapLighting);
        break;
    case 5212:
        if (!FTBL.EV_GetPlayerFlag(11, 936)) {
            FTBL.EV_EnsureCharacterDraw(SHEN_NAME4('u', 's', 'a', 'g'));
            FTBL.EV_EnableCharacterDisplay(SHEN_NAME4('u', 's', 'a', 'g'));
        }
    case 5210:
    case 5211:
    case 5213:
    case 5214:
    case 5215:
        FTBL.SetRenderClockAndCompassTo(1);
        scene.author = state - 5200;
        scene.selection = state;
        FTBL.srchSetLookMode();
        FTBL.SetPlayerControlEnabled(0);
        FTBL.EV_ResetFreeTalkFlags();
        FTBL.EV_NPC_NewLoadSw_0(0);
        FTBL.EV_authSceneCtrl(-11);
        QueueKshtAuthor(&scene.author);
        scene.task = FTBL.HLib_EnqueueTaskWithoutParameter(KshtWaitAuthorCallback, 4, 11, KSHT_TASK);
        break;
    default:
        FTBL.SetRenderClockAndCompassTo(1);
        FTBL.SetPlayerControlEnabled(0);
        scene.selection = state;
        FTBL.EV_FreeAuthorPak(1, kshtTalkBank);
        scene.task = FTBL.HLib_EnqueueTaskWithoutParameter(KshtStartTalk, 4, 11, KSHT_TASK);
        FTBL.HLib_SetupTimedTask(scene.task, 0);
        Queue_EVT_UTL_LoadNPCChara_3(kshtTalkActors, scene.task);
    }
}
const char kshtTalkBank[] = "0521";
KshtScene scene;
int kshtAuthorMapLighting[2];
int kshtReserved[3];
