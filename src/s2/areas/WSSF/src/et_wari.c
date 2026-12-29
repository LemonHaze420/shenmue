#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/areas/WSSF/src/wssf.h"
#define SOS SHEN_NAME4('S', 'O', 'S', '_')
#define DUMMY SHEN_NAME4('D', 'U', 'M', 'Y')
#define DUMMY2 SHEN_NAME4('D', 'U', 'M', '2')
#define STONE SHEN_NAME4('a', '0', '4', '1')
#define FRAGMENTS SHEN_NAME4('I', 'S', 'I', 'D')

static const Vector3i rightRotation = {0, 0, 0};
static const Vector3i leftRotation = {61307, 62342, 449};
static const int rightHand[] = {0, 0, 62988, 0, 0, 0, 0, 61896, 2366, 0, 0, 62078, 0, 0, 64444, 0, 0, 64080, 0, 0, 0, 0, 0, 64262, 0, 0, 62806, 0, 0, 64444, 0,
    0, 0, 0, 0, 63716, 0, 0, 63898, 0, 0, 64080, 0, 0, 0, 0, 0, 61896, 0, 0, 63898, 0, 0, 63534, 0, 0, 0};
static const int leftHand[] = {0, 682, 63534, 0, 0, 64859, 0, 63209, 3822, 0, 0, 60258, 0, 0, 61168, 0, 0, 64080, 0, 546, 1820, 0, 0, 59747, 0, 0, 59922, 0, 0,
    64664, 0, 546, 1681, 0, 0, 60261, 0, 0, 61832, 0, 0, 65, 0, 546, 1584, 0, 0, 62293, 0, 0, 64813, 0, 0, 64183, 0, 635, 1812};
static int powerThresholds[3] = {84, 75, 67};
static char fragmentNames[3][8] = {"ISIS", "ISIM", "ISIL"};
static int fragmentFrames[3] = {120, 100, 130};
static shen_name loadNames[] = {SOS, SHEN_NAME4('Y', '0', '1', '_'), SHEN_NAME4('Y', '0', '2', '_'), SHEN_NAME4('Y', '0', '5', '_'),
    SHEN_NAME4('S', 'H', 'I', '_'), SHEN_NAME4('S', 'Y', 'O', '_'), SHEN_NAME4('M', '0', '1', '_'), SHEN_NAME4('T', 'A', 'O', '_'), 0xffffffffU};
static int debugPower = 0;
static Vector3 attachmentPosition = {.126300007f, .0136f, .0408f};
static Vector3i attachmentRotation = {10922, 0, 0};
static Vector3 restorePosition = {
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    150.300003f, 102.150002f, 106
#else
    138, 102.150002f, 114
#endif
};
static Vector3i restoreRotation = {0,
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    0,
#else
    57344,
#endif
    0};
static unsigned char dustFade = 170, dustFalloff = 192, dustScale = 96, dustSizeMaximum = 16, dustSizeMinimum = 16, dustBirthRate = 10, dustSpreadMinimum = 2,
                     dustSpreadMaximum = 2, dustRadialMinimum = 2, dustRadialMaximum = 2;
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
static int maxPower;
#endif
static HLibTask *mainTask;
static int heldPower;
static int entry;
static char savedBgm[16];
static char savedSbt[16];
static int savedScene;
static int hitGate;
static int cameraIndex;
static int battleInput;
static int helpOverlay;

void WssfMain(unsigned int argument) __attribute__((section(".text.entry")));
void WssfMain(unsigned int argument) {
    InitializeWssfScene(argument);
    Queue_EVT_UTL_LoadNPCChara_3(loadNames, CreateWssfMainTask());
    EventDebugRegister(3, WssfRetireCallback, 0, 108000);
}

void InitializeWssfScene(unsigned int argument) {
    const char *name;
    int index;
    int *scene;
    FTBL.SetPlayerControlEnabled(0);
    FTBL.SetPlayerGameFlags(4, 0);
    FTBL.FinishLoading();
    FTBL.EV_EventSetUpHelpIcon_0(73, 0);
    FTBL.SetScreenFilmFade(0, 255, 0, 0, 0, 255, 0, 0, 0);
    if (g_currentMap == WSSF_WESM)
        entry = argument;
    else
        entry = g_entryPoint;
    FTBL.EV_pakUtils(PAK_TASK, PAK_SET_CURRENT_NAMED, "ISIWARI", 0, 0);
    FTBL.SetLowQualityHands(FTBL.ctrlGetCharaByName(WSSF_RYO));
    scene = &savedScene;
    *scene = FTBL.GetSelectedSoundSceneIndex();
    name = FTBL.GetCurrentBgm();
    for (index = 0; index < 16; ++index)
        savedBgm[index] = name[index];
    name = FTBL.shenGetCurrentSbt();
    for (index = 0; index < 16; ++index)
        savedSbt[index] = name[index];
    FTBL.EV_LoadCutsceneFromCurrentScene("0028A000");
    EVT_UTL_SaveDateTime();
    battleInput = 0;
    helpOverlay = 0;
}

void SetupGrip(void) {
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(WSSF_RYO), 1, 0, 0);
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(WSSF_RYO), 1, 1, 0);
    FTBL.imgmSetHandPos(FTBL.ctrlGetCharaByName(WSSF_RYO), 0, 21, &rightRotation);
    FTBL.imgmSetHandPos(FTBL.ctrlGetCharaByName(WSSF_RYO), 1, 21, &leftRotation);
    FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(WSSF_RYO), 0, rightHand, 0);
    FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(WSSF_RYO), 1, leftHand, 0);
}

HLibTask *CreateWssfMainTask(void) {
    WssfMainWork *work;
    mainTask = FTBL.HLib_EnqueueTaskWithParameter(WssfMainCallback, 4, 11, sizeof(WssfMainWork), WSSF_TASK);
    work = (WssfMainWork *)FTBL.HLib_GetTaskParameter(mainTask);
    work->self = work;
    work->task = mainTask;
    work->player = 0;
    work->partner = 0;
    work->stone = 0;
    work->phase = 1;
    work->step = 0;
    work->result = 0;
    work->reserved03 = 0;
    work->tier = entry;
    work->attempts = 0;
    work->timer = 0;
    work->reserved2c = 0;
    work->reserved30 = 0;
    work->reserved34 = 0;
    work->scale = 1;
    work->difficulty = 0;
    work->power = 0;
    return mainTask;
}

void WssfMainCallback(void *data) {
    WssfMainWork *work = (WssfMainWork *)data;
    if (work->timer > 0)
        --work->timer;
    if (battleInput)
        FTBL.GetBattleDataConfig(0, SHEN_NAME4('B', 'T', 'B', 'A'));
    if (helpOverlay)
        FTBL.CheckHelpIcon(1, 0, 3);
    switch (work->phase) {
    case 1:
        InitializeChildren(work);
        break;
    case 2:
        ShowWssfPrompt(work);
        break;
    case 3:
        Opening(work);
        break;
    case 4:
        Challenge(work);
        break;
    case 5:
        ResetChallenge(work);
        break;
    case 6:
        FinishChallenge(work);
        break;
    case 7:
        Finish(work);
        break;
    default:
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        FTBL.EventAssertNullsub("./src/et_wari.c", 532);
#else
        FTBL.EventAssertNullsub("./src/et_wari.c", 533);
#endif
        return;
    }
}

void InitializeChildren(WssfMainWork *work) {
    HLibTask *task;
    switch (work->step) {
    case 0:
        EventDebugCheck(3, 4);
        FTBL.EV_FreeAuthorPak(1, "0028");
        task = FTBL.HLib_EnqueueTaskWithParameter(WssfPlayerCallback, 4, 11, sizeof(WssfChildWork), WSSF_TASK);
        InitializeWssfChild(work->task, task, 1);
        work->player = task;
        task = FTBL.HLib_EnqueueTaskWithParameter(WssfPartnerCallback, 4, 11, sizeof(WssfChildWork), WSSF_TASK);
        InitializeWssfChild(work->task, task, 1);
        work->partner = task;
        task = FTBL.HLib_EnqueueTaskWithParameter(WssfStoneCallback, 4, 11, sizeof(WssfChildWork), WSSF_TASK);
        InitializeWssfChild(work->task, task, 1);
        work->stone = task;
        task = FTBL.HLib_EnqueueTaskWithParameter(WssfSpectatorCallback, 4, 11, sizeof(WssfChildWork), WSSF_TASK);
        InitializeWssfChild(work->task, task, 1);
        work->spectators = task;
        SetupOrigins();
        FTBL.SetRenderClockAndCompassTo(1);
        FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(WSSF_RYO), 13, 0);
        FTBL.mtwkSetRequestedRootMode(FTBL.scenFindMotionwork(WSSF_RYO), 0);
        FTBL.mtwkSetRequestedRootMode(FTBL.scenFindMotionwork(SHEN_NAME4('S', 'O', 'S', '_')), 0);
        ++work->step;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
#endif
        break;
    case 1:
        work->phase = 3;
        work->step = 0;
        break;
    default:
        FTBL.EventAssertNullsub("./src/et_wari.c", 587);
        break;
    }
}

void ShowWssfPrompt(WssfMainWork *work) {
    unsigned int input;
    switch (work->step) {
    case 0:
        EventDebugPrintf(13, 13, "PRESS A BUTTON (exit:B)");
        input = FTBL.GetCurrentControlInput(1);
        if ((input >> 10) & 1) {
            work->phase = 3;
            work->step = 0;
        } else if ((input >> 9) & 1) {
            work->phase = 7;
            work->result = 3;
            work->step = 0;
        }
        break;
    default:
        FTBL.EventAssertNullsub("./src/et_wari.c", 614);
        break;
    }
}

void Opening(WssfMainWork *work) {
    switch (work->step) {
    case 0:
        PrepareCharacters();
        FTBL.AT_SetLocalBaseChara(WSSF_RYO, 0xffffffffU);
        FTBL.AT_SetLocalBaseChara(SHEN_NAME4('S', 'O', 'S', '_'), 0xffffffffU);
        FTBL.AT_SetLocalBaseChara(SHEN_NAME4('Y', '0', '1', '_'), 0xffffffffU);
        FTBL.AT_SetLocalBaseChara(SHEN_NAME4('Y', '0', '2', '_'), 0xffffffffU);
        FTBL.AT_SetLocalBaseChara(SHEN_NAME4('Y', '0', '5', '_'), 0xffffffffU);
        FTBL.AT_SetLocalBaseChara(SHEN_NAME4('S', 'H', 'I', '_'), 0xffffffffU);
        FTBL.AT_SetLocalBaseChara(SHEN_NAME4('S', 'Y', 'O', '_'), 0xffffffffU);
        FTBL.AT_SetLocalBaseChara(SHEN_NAME4('M', '0', '1', '_'), 0xffffffffU);
        FTBL.AT_SetLocalBaseChara(SHEN_NAME4('T', 'A', 'O', '_'), 0xffffffffU);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        FTBL.AT_SetLocalBaseChara(SHEN_NAME4('a', '0', '4', '2'), 0xffffffffU);
#endif
        FTBL.AT_SetLocalBaseChara(SHEN_NAME4('a', '0', '4', '1'), 0xffffffffU);
        FTBL.AT_SetLocalBaseChara(SHEN_NAME4('a', '0', '4', '0'), 0xffffffffU);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        FTBL.AT_SetLocalBaseChara(SHEN_NAME4('a', '0', '0', '7'), 0xffffffffU);
#endif
        FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('Y', '0', '2', '_'));
        FTBL.EV_ToggleCharacterFlag(SHEN_NAME4('Y', '0', '2', '_'));
        FTBL.EV_authSceneCtrl(-7);
        if (work->tier == 1) {
            FTBL.EV_authSceneCtrl(SHEN_NAME4('O', 'P', 'E', 'N'));
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
#endif
        } else {
            FTBL.EV_authSceneCtrl(-16);
            FTBL.EV_authSceneCtrl(SHEN_NAME4('O', 'P', 'N', '2'));
        }
        ++work->step;
        break;
    case 1:
        if (!FTBL.EV_authSceneCtrl(-1)) {
            FTBL.SetScreenFilmFade(0, 255, 0, 0, 0, 255, 0, 0, 0);
            FTBL.SetMapModelDataDefaultVertexShader();
            FTBL.EV_lightLoad(SHEN_NAME4('0', '0', '0', '0'));
            FTBL.PushGlobalLightingProgram();
            FTBL.EV_EnableCharacterDisplay(SHEN_NAME4('Y', '0', '2', '_'));
            FTBL.EV_EnsureCharacterDraw(SHEN_NAME4('Y', '0', '2', '_'));
            work->phase = 4;
            work->step = 0;
        }
        break;
    default:
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        FTBL.EventAssertNullsub("./src/et_wari.c", 667);
#else
        FTBL.EventAssertNullsub("./src/et_wari.c", 668);
#endif
        break;
    }
}

void Challenge(WssfMainWork *work) {
    WssfChildWork *player = (WssfChildWork *)FTBL.HLib_GetTaskParameter(work->player);
    switch (work->step) {
    case 0:
        ResetChildren(work);
        FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        FTBL.EV_LoadAudio("0028A000", 0);
        FTBL.EV_spmBeginSampleExecute(0);
#endif
        ++work->step;
        break;
    case 1:
        FTBL.LoadGauge();
        FTBL.SetFightGaugeVisible(1);
        player->phase = 3;
        player->step = 0;
        ++work->step;
        break;
    case 2:
        if (player->phase == 7) {
            switch (g_entryPoint) {
            case 0:
                work->phase = 5;
                break;
            default:
                work->phase = 7;
                break;
            }
            work->step = 0;
        }
        break;
    default:
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        FTBL.EventAssertNullsub("./src/et_wari.c", 705);
#else
        FTBL.EventAssertNullsub("./src/et_wari.c", 708);
#endif
        break;
    }
}

void ResetChildren(WssfMainWork *work) {
    WssfChildWork *child;
    child = (WssfChildWork *)FTBL.HLib_GetTaskParameter(work->player);
    child->phase = 1;
    child->step = 0;
    child = (WssfChildWork *)FTBL.HLib_GetTaskParameter(work->stone);
    child->phase = 1;
    child->step = 0;
    child = (WssfChildWork *)FTBL.HLib_GetTaskParameter(work->partner);
    child->phase = 1;
    child->step = 0;
    child = (WssfChildWork *)FTBL.HLib_GetTaskParameter(work->spectators);
    child->phase = 1;
    child->step = 0;
    SetupOrigins();
}

void ResetChallenge(WssfMainWork *work) {
    ResetChildren(work);
    work->attempts = 0;
    work->phase = 3;
    work->step = 0;
    work->tier = 2;
    ++work->difficulty;
    if (work->difficulty > 2)
        work->difficulty = 2;
}

void FinishChallenge(WssfMainWork *work) {
    if (work->timer <= 0) {
        helpOverlay = 0;
        ResetChallenge(work);
        EVT_UTL_RestoreDateTime();
        FTBL.ST_LoadTitleFade();
        FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
    }
}

void Finish(WssfMainWork *work) {
    if (work->result == 3) {
        switch (work->tier) {
        case 0:
        case 1:
            FTBL.EV_stepSetFlags(54, 0);
            break;
        case 2:
            FTBL.EV_stepSetFlags(29, 0);
            break;
        case 3:
            FTBL.EV_stepSetFlags(30, 0);
            break;
        default:
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            FTBL.EventAssertNullsub("./src/et_wari.c", 794);
#else
            FTBL.EventAssertNullsub("./src/et_wari.c", 797);
#endif
            goto RestoreScene;
        }
    RestoreScene:
        FTBL.SetRenderClockAndCompassTo(0);
        FTBL.SetFightGaugeVisible(0);
        FTBL.CloseMoveLearning();
        FTBL.EV_EventSetUpHelpIcon_0(0, 0);
        EventDebugUnregister(3);
        RestoreWssfScene(work);
    } else {
        switch (work->tier) {
        case 0:
        case 1:
            FTBL.EV_stepSetFlags(54, 1);
            break;
        case 2:
            FTBL.EV_stepSetFlags(29, 1);
            break;
        case 3:
            FTBL.EV_stepSetFlags(30, 1);
            break;
        default:
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            FTBL.EventAssertNullsub("./src/et_wari.c", 809);
#else
            FTBL.EventAssertNullsub("./src/et_wari.c", 812);
#endif
            goto LoadTitle;
        }
    LoadTitle:
        work->phase = 6;
        work->timer = 120;
        helpOverlay = 1;
        FTBL.Queue_ST_LoadTitleFadeIn(SHEN_NAME4('R', 'T', 'R', '1'));
    }
}

void WssfPlayerCallback(void *data) {
    WssfChildWork *work = (WssfChildWork *)data;
    if (work->timer > 0)
        --work->timer;
    switch (work->phase) {
    case 1:
        PlayerInit(work);
        break;
    case 2:
        PlayerIdle(work);
        break;
    case 3:
        Power(work);
        break;
    case 4:
        CheckHit(work);
        break;
    case 5:
        FailedAgain(work);
        break;
    case 6:
        Complete(work);
        break;
    case 7:
        PlayerFinished(work);
        break;
    default:
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        FTBL.EventAssertNullsub("./src/et_wari.c", 864);
#else
        FTBL.EventAssertNullsub("./src/et_wari.c", 867);
#endif
        break;
    }
}

void PlayerInit(WssfChildWork *work) {
    Vector3 position;
    Vector3i rotation;
    if (work->step == 0) {
        FTBL.AT_SetLocalBaseChara(WSSF_RYO, SHEN_NAME4('D', 'U', 'M', 'Y'));
        position.x = 0;
        position.y = 0;
        position.z = 0;
        FTBL.EV_AT_SetPos(WSSF_RYO, 0x38000000, &position);
        rotation.x = 0;
        rotation.y = 0;
        rotation.z = 0;
        FTBL.EV_AT_SetAngY_0(WSSF_RYO, 0x38000000, &rotation, 0);
        FTBL.GetCharacterFaceCacheIndex(FTBL.ctrlGetCharaByName(WSSF_RYO));
        FTBL.SetCharacterFaceParameters(FTBL.ctrlGetCharaByName(WSSF_RYO), 1, 0, 0);
        EVT_AT_SetMot(WSSF_RYO, 0xf003, 0, 1, 0x10000000, 0);
        FTBL.EVS_LoopCamera(1, SHEN_NAME4('D', 'U', 'M', 'Y'), SHEN_NAME4('D', 'U', 'M', 'Y'));
        work->phase = 2;
        work->step = 0;
        work->timer = 0;
    } else
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        FTBL.EventAssertNullsub("./src/et_wari.c", 900);
#else
        FTBL.EventAssertNullsub("./src/et_wari.c", 903);
#endif
}

void PlayerIdle(WssfChildWork *work) {
    work->phase = 2;
}

void Power(WssfChildWork *work) {
    WssfMainWork *main = (WssfMainWork *)FTBL.HLib_GetTaskParameter(work->parent);
    WssfChildWork *stone = (WssfChildWork *)FTBL.HLib_GetTaskParameter(main->stone);
    WssfChildWork *partner;
    Vector3 position;
    float frame, speed;
    MotionWork *motion;
    FTBL.HLib_GetTaskParameter(main->spectators);
    partner = (WssfChildWork *)FTBL.HLib_GetTaskParameter(main->partner);
    switch (work->step) {
    case 0:
        helpOverlay = 1;
        SetupGrip();
        FTBL.UpdateDualFightGauge(0.0f, 0.0f);
        EVT_AT_SetMot(WSSF_RYO, 4377, 0, 1, 0, 0);
        FTBL.SetHighModelAndFaceFlagsForChara(FTBL.ctrlGetCharaByName(WSSF_RYO), 0, 0, 1.0f);
        FTBL.SetFacialMouthExpression(FTBL.ctrlGetCharaByName(WSSF_RYO), 0, 0, 1.0f);
        stone->phase = 3;
        stone->step = 0;
        partner->phase = 1;
        partner->step = 0;
        ++work->step;
        ++main->attempts;
        main->power = 0;
        PartnerInit(partner);
        FTBL.EVS_LoopCamera(2, DUMMY2, DUMMY2);
        break;
    case 1:
        if (FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(WSSF_RYO), 65, 1, 0))
            ++work->step;
        break;
    case 2:
        battleInput = 1;
        helpOverlay = 1;
        FTBL.GetCharaPosition(STONE, 0xffffffffU, &position, 0x40000000);
        FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(WSSF_RYO), &position, 0);
        FTBL.EVS_LoopCamera(10, DUMMY2, DUMMY2);
        EVT_AT_SetMot(WSSF_RYO, 4369, 0, 1, 0, 0);
        FTBL.EV_EnableCharacterDisplay(SHEN_NAME4('M', '0', '1', '_'));
        ++partner->step;
        ++work->step;
        work->timer = 60;
        break;
    case 3:
        FTBL.GetParentBoneWrapper(FTBL.scenFindMotionwork(WSSF_RYO), 17);
        if (work->timer == 26)
            FTBL.Loop3DSoundEffect(0x3a4);
        if (FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(WSSF_RYO), 65, 1, 0))
            work->timer = 60;
        if (!FTBL.camCtrlCheckIsEventCam())
            FTBL.EVS_LoopCamera(10, DUMMY2, DUMMY2);
        if ((FTBL.GetCurrentControlInput(1) >> 10) & 1) {
            battleInput = 0;
            ++work->step;
            ++partner->step;
            work->timer = 30;
            main->latchedPower = main->power;
            {
                float pressFrame = FTBL.GetMotionFrame(FTBL.scenFindMotionwork(WSSF_RYO), 0);
                if (pressFrame > 34)
                    hitGate = 0;
                else
                    hitGate = 1;
            }

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            FTBL.Loop3DSoundEffect(0xe00ab);
#else
            FTBL.Loop3DSoundEffect(0x3fc);
#endif
            FTBL.scenCvsCtrlFree(0);
        } else {
            main->endFrame = FTBL.GetMotionEndFrame(FTBL.scenFindMotionwork(WSSF_RYO), 0);
            main->power = ComputePower(FTBL.GetMotionFrame(FTBL.scenFindMotionwork(WSSF_RYO), 0), main->endFrame);
            heldPower = main->power;
            FTBL.UpdateDualFightGauge((float)main->power, 0.0f);
        }
        break;
    case 4: {
        float currentFrame;
        currentFrame = FTBL.GetMotionFrame(FTBL.scenFindMotionwork(WSSF_RYO), 0);
        if (currentFrame < 30)
            hitGate = 1;
        if (!hitGate)
            return;
        if (currentFrame > 30) {
            battleInput = 1;
            helpOverlay = 1;
            EVT_AT_SetMot(WSSF_RYO, 4376, 30 - (float)main->difficulty * 5, 1, 0, 0);

            FTBL.mtwkSetLayerEndFrame(FTBL.scenFindMotionwork(WSSF_RYO), 50, 0);
            FTBL.EVS_LoopCamera(3, DUMMY2, DUMMY2);
            EVT_AT_SetSound(0x32, 0);
            EVT_AT_SetSound(0xa8, 3);
            FTBL.figpSetFlagsBlendForBlur(WSSF_RYO, 5, 1);
            FTBL.figpAssignModeFor(WSSF_RYO, 4);
            ++work->step;
        }
        break;
    }
    case 5:
        if ((FTBL.GetCurrentControlInput(1) >> 10) & 1) {

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            FTBL.Loop3DSoundEffect(0xe00ab);
#else
            FTBL.Loop3DSoundEffect(0x3fc);
#endif
            work->frame = FTBL.GetMotionFrame(FTBL.scenFindMotionwork(WSSF_RYO), 0);
            ++work->step;
        } else {
            if (FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(WSSF_RYO), 65, 1, 0)) {
                main->power = 0;
                ++work->step;
            } else
                main->power = ComputeStrikePower(FTBL.GetMotionFrame(FTBL.scenFindMotionwork(WSSF_RYO), 0), main->difficulty);
            if (main->power > heldPower)
                main->power = heldPower;
            FTBL.UpdateDualFightGauge((float)heldPower, (float)main->power);
        }
        break;
    case 6:
        if (FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(WSSF_RYO), 65, 1, 0)) {
            FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(WSSF_RYO), 0, 0);
            FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(SOS), 0, 0);
            FTBL.figpAssignModeFor(WSSF_RYO, 0);
            work->phase = 4;
            work->step = 0;
            ++stone->step;
        }
        break;
    case 7:
        FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(WSSF_RYO), 0, 0);
        FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(SOS), 0, 0);
        FTBL.figpAssignModeFor(WSSF_RYO, 0);
        work->phase = 4;
        work->step = 0;
        ++stone->step;
        break;
    case 10:
        FTBL.mtwkSetRegionEvalTime(FTBL.scenFindMotionwork(WSSF_RYO),
            FTBL.GetMotionFrame(FTBL.scenFindMotionwork(WSSF_RYO), 0) -
                ((float (*)(const MotionWork *, unsigned int))FTBL.GetMotionSpeed)(FTBL.scenFindMotionwork(WSSF_RYO), 0),
            0);
        break;
    case -1:
        switch (FTBL.GetCurrentControlInput(2)) {
        case 0x8000:
            ++debugPower;
            break;
        case 0x4000:
            --debugPower;
            break;
        }
        EventDebugPrintf(10, 10, "%d", debugPower);
        FTBL.UpdateDualFightGauge((float)debugPower, 0.0f);
        break;

    default:
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        FTBL.EventAssertNullsub("./src/et_wari.c", 1114);
#else
        FTBL.EventAssertNullsub("./src/et_wari.c", 1117);
#endif
        break;
    }
}

void CheckHit(WssfChildWork *work) {
    WssfMainWork *main = (WssfMainWork *)FTBL.HLib_GetTaskParameter(work->parent);
    WssfChildWork *stone = (WssfChildWork *)FTBL.HLib_GetTaskParameter(main->stone);
    WssfChildWork *partner;
    int phase, step;
    FTBL.HLib_GetTaskParameter(main->spectators);
    partner = (WssfChildWork *)FTBL.HLib_GetTaskParameter(main->partner);
    step = work->step;
    if (step == 0) {
        battleInput = step;
        if (partner->counter > 4)
            main->result = step;
        else if ((unsigned short)(main->power - 1) > 99) {
            main->result = 2;
            FTBL.DebugLogToFileRemoved("LATE\n");
        } else if (main->power >= powerThresholds[0]) {
            main->result = 3;
            if (main->power > 91) {
                stone->variant = 1;
                if (main->power > 99)
                    stone->variant = 2;
            } else
                stone->variant = 0;
            FTBL.DebugLogToFileRemoved("SUCCESS (%d%)\n", (int)main->power);
        } else {
            main->result = 1;
            FTBL.DebugLogToFileRemoved("EARLY\n");
        }
        if (main->result == 3) {
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            EVT_AT_SetSound(0xa7, 0);
#endif
            stone->phase = 4;
            stone->step = 0;
            work->phase = 6;
            work->step = 0;
        } else if (main->result == 0) {
            work->phase = 6;
            work->step = 0;
            stone->phase = 4;
            stone->step = 10;
        } else {
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            EVT_AT_SetSound(0xa3, 0);
            stone->phase = 4;
            stone->step = 10;
            if (main->attempts > 2)
                work->phase = 6;
            else
                work->phase = 5;
#else
            stone->phase = 4;
            stone->step = 10;
            if (main->attempts > 2)
                work->phase = 6;
            else {
                EVT_AT_SetSound(0xa3, 0);
                work->phase = 5;
            }
#endif

            work->step = 0;
        }
    } else
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        FTBL.EventAssertNullsub("./src/et_wari.c", 1189);
#else
        FTBL.EventAssertNullsub("./src/et_wari.c", 1192);
#endif
}

void FailedAgain(WssfChildWork *work) {
    WssfMainWork *main = (WssfMainWork *)FTBL.HLib_GetTaskParameter(work->parent);
    WssfChildWork *stone = (WssfChildWork *)FTBL.HLib_GetTaskParameter(main->stone);
    WssfChildWork *partner = (WssfChildWork *)FTBL.HLib_GetTaskParameter(main->partner);
    Vector3 position;
    Vector3i rotation;
    switch (work->step) {
    case 0:
        FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('M', '0', '1', '_'));
        EVT_AT_SetMot(WSSF_RYO, 4364, 0, 1, 0, 0);
        FTBL.EVS_LoopCamera(5, DUMMY2, DUMMY2);
        FTBL.camCtrlSetRotationXYZ(.05f, .05f, .9f);
        FTBL.SetHighModelAndFaceFlagsForChara(FTBL.ctrlGetCharaByName(WSSF_RYO), 6, 0, 1.0f);
        FailureSounds(main);
        work->timer = 120;
        ++work->step;
        cameraIndex = 6;
        break;
    case 1:
        if (work->timer <= 0) {
            partner->phase = 3;
            partner->step = 0;
            partner->timer = 0;
            work->timer = 330;
            ++work->step;
        }
        if (!FTBL.camCtrlCheckIsEventCam()) {
            FTBL.EVS_LoopCamera(cameraIndex, DUMMY2, DUMMY2);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            if (cameraIndex == 7) {
                FTBL.SetHighModelAndFaceFlagsForChara(FTBL.ctrlGetCharaByName(WSSF_RYO), 0, 0, 1.0f);
                FTBL.SetFacialMouthExpression(FTBL.ctrlGetCharaByName(WSSF_RYO), 0, 0, 1.0f);
            }
#endif
            ++cameraIndex;
        }
        break;
    case 2:
        if (!FTBL.camCtrlCheckIsEventCam() && cameraIndex < 9) {
            FTBL.SetHighModelAndFaceFlagsForChara(FTBL.ctrlGetCharaByName(WSSF_RYO), 0, 0, 1.0f);
            FTBL.SetFacialMouthExpression(FTBL.ctrlGetCharaByName(WSSF_RYO), 0, 0, 1.0f);
            FTBL.EVS_LoopCamera(cameraIndex, DUMMY2, DUMMY2);
            ++cameraIndex;
        }
        if (work->timer > 0)
            return;
        position.x = 0;
        position.y = 0;
        position.z = 0;
        FTBL.EV_AT_SetPos(WSSF_RYO, 0x38000000, &position);
        rotation.x = 0;
        rotation.y = 0;
        rotation.z = 0;
        FTBL.EV_AT_SetAngY_0(WSSF_RYO, 0x38000000, &rotation, 0);
        FTBL.EVS_LoopCamera(2, DUMMY2, DUMMY2);
        EVT_AT_SetMot(WSSF_RYO, 0xf003, 0, 1, 0x10000000, 0);
        work->phase = 3;
        work->step = 0;
        stone->phase = 1;
        stone->step = 0;
        break;
    default:
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        FTBL.EventAssertNullsub("./src/et_wari.c", 1263);
#else
        FTBL.EventAssertNullsub("./src/et_wari.c", 1271);
#endif
        break;
    }
}

void Complete(WssfChildWork *work) {
    WssfMainWork *main = (WssfMainWork *)FTBL.HLib_GetTaskParameter(work->parent);
    WssfChildWork *stone = (WssfChildWork *)FTBL.HLib_GetTaskParameter(main->stone);
    switch (work->step) {
    case 0:
        FTBL.CheckHelpIcon(0, 0, 0);
        FTBL.SetFightGaugeVisible(0);
        FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(WSSF_RYO), 0, 0);
        FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(SOS), 0, 0);
        FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(SHEN_NAME4('Y', '0', '1', '_')), 0, 0);
        FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(SHEN_NAME4('Y', '0', '2', '_')), 0, 0);
        FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(SHEN_NAME4('Y', '0', '5', '_')), 0, 0);
        FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(SHEN_NAME4('S', 'H', 'I', '_')), 0, 0);
        FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(SHEN_NAME4('S', 'Y', 'O', '_')), 0, 0);
        FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(SHEN_NAME4('M', '0', '1', '_')), 0, 0);
        FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(SHEN_NAME4('T', 'A', 'O', '_')), 0, 0);
        FTBL.AT_SetLocalBaseChara(WSSF_RYO, 0xffffffffU);
        FTBL.AT_SetLocalBaseChara(SOS, 0xffffffffU);
        FTBL.AT_SetLocalBaseChara(SHEN_NAME4('Y', '0', '1', '_'), 0xffffffffU);
        FTBL.AT_SetLocalBaseChara(SHEN_NAME4('Y', '0', '2', '_'), 0xffffffffU);
        FTBL.AT_SetLocalBaseChara(SHEN_NAME4('Y', '0', '5', '_'), 0xffffffffU);
        FTBL.AT_SetLocalBaseChara(SHEN_NAME4('S', 'H', 'I', '_'), 0xffffffffU);
        FTBL.AT_SetLocalBaseChara(SHEN_NAME4('S', 'Y', 'O', '_'), 0xffffffffU);
        FTBL.AT_SetLocalBaseChara(SHEN_NAME4('M', '0', '1', '_'), 0xffffffffU);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        FTBL.AT_SetLocalBaseChara(SHEN_NAME4('a', '0', '4', '2'), 0xffffffffU);
#endif
        FTBL.AT_SetLocalBaseChara(SHEN_NAME4('a', '0', '4', '1'), 0xffffffffU);
        FTBL.AT_SetLocalBaseChara(SHEN_NAME4('a', '0', '4', '0'), 0xffffffffU);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        FTBL.AT_SetLocalBaseChara(SHEN_NAME4('a', '0', '0', '7'), 0xffffffffU);
#endif
        ++work->step;
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        maxPower = 0;
#endif
        FTBL.EV_authSceneCtrl(-8);
        if (main->result == 3) {
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            if (main->tier < 3)
                work->step = 3;
            else
                work->step = 1;
            stone->reserved18 = CreateStoneDust();
#endif
            FTBL.EV_authSceneCtrl(0x53454353);
            EVT_AT_SetSound(0xbb, 90);
            EVT_AT_SetSound(0xa5, 90);
            EVT_AT_SetSound(0xa4, 120);
            EVT_AT_SetSound(0xa6, 150);
        } else {
            int animation;
            int (*author)(int);
            if (main->result == 0) {
                author = FTBL.EV_authSceneCtrl;
                animation = 0x4c534e43;
            } else {
                author = FTBL.EV_authSceneCtrl;
                animation = 0x4c494146;
            }
            author(animation);
            EVT_AT_SetSound(0xbc, 0);
            EVT_AT_SetSound(0xb8, 60);
            EVT_AT_SetSound(0xb9, 120);
            EVT_AT_SetSound(0xba, 180);
        }
        break;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    case 1:
        if (FTBL.EV_authSceneCtrl(-1))
            goto sceneActive;
        work->timer = 30;
        SHENMUE_EVENT_USE(work->timer);
        SHENMUE_EVENT_USE(&work->step);
        ++work->step;
        break;
    case 2:
        if (work->timer > 0)
            return;
        if (g_entryPoint == 0)
            FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
        work->phase = 7;
        work->step = 0;
        stone->phase = 1;
        stone->step = 0;
        break;
    case 3:
        if (!FTBL.EV_authSceneCtrl(-1)) {
            PrepareCharacters();
            HideSpectators();
            FTBL.EV_DisableCharacterDisplay(STONE);
            FTBL.EV_ToggleCharacterFlag(STONE);
            stone->reserved18 = 0;
            FTBL.EV_authSceneCtrl(-7);
            FTBL.EV_authSceneCtrl(0x5254454c);
            work->step = 1;
        }
        break;
#else
    case 1:
        FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(SOS), 1);
        FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(SHEN_NAME4('Y', '0', '1', '_')), 1);
        FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(SHEN_NAME4('Y', '0', '2', '_')), 1);
        FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(SHEN_NAME4('Y', '0', '5', '_')), 1);
        FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(SHEN_NAME4('S', 'H', 'I', '_')), 1);
        FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(SHEN_NAME4('S', 'Y', 'O', '_')), 1);
        FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(SHEN_NAME4('M', '0', '1', '_')), 1);
        FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(SHEN_NAME4('T', 'A', 'O', '_')), 1);
        if (main->result == 3 && main->tier < 3)
            work->step = 2;
        else
            work->step = 3;
        break;
    case 2:
        if (!FTBL.EV_authSceneCtrl(-1)) {
            PrepareCharacters();
            HideSpectators();
            FTBL.EV_DisableCharacterDisplay(STONE);
            FTBL.EV_ToggleCharacterFlag(STONE);
            stone->reserved18 = 0;
            FTBL.EV_authSceneCtrl(-7);
            FTBL.EV_authSceneCtrl(0x5254454c);
            ++work->step;
            maxPower = 35;
        }
        break;
    case 3:
        if (!FTBL.EV_authSceneCtrl(-1)) {
            if (maxPower)
                FTBL.AddInventoryItem(maxPower, 1, 1);
            work->timer = 30;
            ++work->step;
        }
        break;
    case 4:
        if (work->timer > 0)
            return;
        if (g_entryPoint == 0)
            FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
        work->phase = 7;
        work->step = 0;
        stone->phase = 1;
        stone->step = 0;
        break;
#endif
    default:
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        FTBL.EventAssertNullsub("./src/et_wari.c", 1364);
    sceneActive:
        SHENMUE_EVENT_USE(work);
#else
        FTBL.EventAssertNullsub("./src/et_wari.c", 1387);
#endif
        break;
    }
}

void PlayerFinished(WssfChildWork *work) {
    work->phase = 7;
}

int ComputePower(float frame, float end) {
    float value;
    int result;
    if (frame < 30) {
        if (frame > 28)
            frame = 28;
        value = (frame - 28) * .035714287f + 1;
    } else {
        if (frame < 34)
            frame = 34;
        value = (34 - frame) * (1 / (end - 34)) + 1;
    }
    result = (int)(value * 100);
    if (result > 100)
        result = 100;
    return result;
}

int ComputeStrikePower(float frame, int difficulty) {
    float start;
    int result;
    if (frame > 40)
        frame = 40 - (frame - 40) / 3;
    start = 30 - (float)difficulty * 5;
    result = (int)(((frame - start) / (40 - start)) * 100);
    if (result > 100)
        result = 100;
    return result;
}

void WssfPartnerCallback(void *data) {
    WssfChildWork *work = (WssfChildWork *)data;
    if (work->timer > 0)
        --work->timer;
    switch (work->phase) {
    case 1:
        PartnerInit(work);
        break;
    case 2:
        PartnerWait(work);
        break;
    case 3:
        PartnerTalk(work);
        break;
    default:
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        FTBL.EventAssertNullsub("./src/et_wari.c", 1434);
#else
        FTBL.EventAssertNullsub("./src/et_wari.c", 1457);
#endif
        break;
    }
}

void PartnerInit(WssfChildWork *work) {
    Vector3 position;
    Vector3i rotation;
    if (work->step == 0) {
        FTBL.AT_SetLocalBaseChara(SOS, DUMMY);
        position.x = 1;
        position.y = 0;
        position.z = -.5f;
        FTBL.EV_AT_SetPos(SOS, 0x38000000, &position);
        rotation.x = 0;
        rotation.y = 14563;
        rotation.z = 0;
        FTBL.EV_AT_SetAngY_0(SOS, 0x38000000, &rotation, 0);
        EVT_AT_SetMot(SOS, 4384, 0, 1, 0x10000000, 0);
        work->phase = 2;
        work->step = 0;
    } else
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        FTBL.EventAssertNullsub("./src/et_wari.c", 1463);
#else
        FTBL.EventAssertNullsub("./src/et_wari.c", 1486);
#endif
}

void PartnerWarning(WssfMainWork *work) {
    WssfChildWork *player = (WssfChildWork *)FTBL.HLib_GetTaskParameter(work->player);
    WssfChildWork *partner = (WssfChildWork *)FTBL.HLib_GetTaskParameter(work->partner);
    EVT_AT_SetAngY(SOS, DUMMY, 112.5f, 0);
    EVT_AT_SetMot(SOS, 4380, 0, 1, 0x10000000, 0);
    FTBL.EVS_LoopCamera(4, DUMMY2, DUMMY2);
    FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(SOS), 0, 0);
    switch (partner->counter) {
    case 1:
        EVT_AT_SetVoice("0028C028", 0);
        break;
    case 2:
        EVT_AT_SetVoice("0028C029", 0);
        break;
    default:
        EVT_AT_SetVoice("0028C030", 0);
        break;
    }
    player->step = 10;
}

void PartnerWait(WssfChildWork *work) {
    WssfMainWork *main = (WssfMainWork *)FTBL.HLib_GetTaskParameter(work->parent);
    WssfChildWork *player = (WssfChildWork *)FTBL.HLib_GetTaskParameter(main->player);
    short *zero;
    Vector3 position;
    Vector3i rotation;
    switch (work->step) {
    case 0:
        work->phase = 2;
        zero = &work->counter;
        goto Clear;
    case 1:
        work->timer = 600;
        if (++work->counter < 4)
            work->step = 2;
        else
            work->step = 4;
        rotation.x = 0;
        rotation.y = 14563;
        rotation.z = 0;
        FTBL.EV_AT_SetAngY_0(SOS, 0x38000000, &rotation, 0);
        FTBL.GetCharaPosition(STONE, 0xffffffffU, &position, 0x40000000);
        FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(SOS), &position, 1);
        break;
    case 2:
        if (work->timer <= 0) {
            PartnerWarning((WssfMainWork *)FTBL.HLib_GetTaskParameter(work->parent));
            work->step = 10;
            work->timer = 120;
        }
        break;
    case 4:
        if (work->timer <= 0) {
            work->step = 11;
            ++work->counter;
        }
        break;
    case 3:
    case 5:
        zero = &work->timer;
    Clear:
        *zero = 0;
        break;
    case 10:
        if (!FTBL.camCtrlCheckIsEventCam())
            FTBL.EVS_LoopCamera(20, DUMMY2, DUMMY2);
        if (work->timer <= 0) {
            EVT_AT_SetAngY(SOS, 0, 80, 0);
            EVT_AT_SetMot(SOS, 4384, 0, 1, 0x10000000, 0);
            FTBL.EVS_LoopCamera(10, DUMMY2, DUMMY2);
            player->step = 3;
            work->step = 1;
        }
        break;
    case 11:
        FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(SOS), 0, 0);
        player->step = 7;
        work->step = 3;
        break;
    default:
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        FTBL.EventAssertNullsub("./src/et_wari.c", 1566);
#else
        FTBL.EventAssertNullsub("./src/et_wari.c", 1589);
#endif
        break;
    }
}

void PartnerDialogue(WssfMainWork *work) {
    if (work->attempts == 1) {
        EVT_AT_SetVoice("0028C031", 0);
        EVT_AT_SetVoice("0028C058", 80);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        EVT_AT_SetVoice("0028C059", 150);
#else
        EVT_AT_SetVoice("0028C059", 155);
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        EVT_AT_SetVoice("0028A038", 250);
#else
        EVT_AT_SetVoice("0028A038", 260);
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        EVT_AT_SetVoice("0028C060", 270);
#else
        EVT_AT_SetVoice("0028C060", 280);
#endif

    } else {
        EVT_AT_SetVoice("0028C033", 0);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        EVT_AT_SetVoice("0028C059", 120);
#else
        EVT_AT_SetVoice("0028C059", 115);
#endif
        EVT_AT_SetVoice("0028A038", 220);
        EVT_AT_SetVoice("0028C034", 240);
    }
}

void FailureSounds(WssfMainWork *work) {
    EVT_AT_SetSound(0xbc, 60);
    if (work->attempts == 1) {
        EVT_AT_SetSound(0xb0, 180);
        EVT_AT_SetSound(0xb1, 240);
        EVT_AT_SetSound(0xb2, 300);
        EVT_AT_SetSound(0xb3, 360);
    } else {
        EVT_AT_SetSound(0xb4, 180);
        EVT_AT_SetSound(0xb5, 240);
        EVT_AT_SetSound(0xb6, 300);
        EVT_AT_SetSound(0xb7, 360);
    }
}

void PartnerTalk(WssfChildWork *work) {
    WssfMainWork *main = (WssfMainWork *)FTBL.HLib_GetTaskParameter(work->parent);
    Vector3 position;
    Vector3i rotation;
    switch (work->step) {
    case 0:
        position.x = .4f;
        position.y = 0;
        position.z = .5f;
        rotation.x = 0;
        rotation.y = 4551;
        rotation.z = 0;
        FTBL.EV_AT_SetPos(SOS, 0x38000000, &position);
        FTBL.EV_AT_SetAngY_0(SOS, 0x38000000, &rotation, 0);
        EVT_AT_SetMot(SOS, 4388, 0, 1, 0x10000000, 0);
        ++work->step;
        break;
    case 1:
        PartnerDialogue(main);
        ++work->step;
        break;
    case 2:
    case 3:
        return;
    default:
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        FTBL.EventAssertNullsub("./src/et_wari.c", 1659);
#else
        FTBL.EventAssertNullsub("./src/et_wari.c", 1682);
#endif
        return;
    }
}

void WssfSpectatorCallback(void *data) {
    WssfChildWork *work = (WssfChildWork *)data;
    if (work->timer > 0)
        --work->timer;
    switch (work->phase) {
    case 1:
        SpectatorInit(work);
        break;
    case 2:
        SpectatorIdle(work);
        break;
    default:
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        FTBL.EventAssertNullsub("./src/et_wari.c", 1674);
#else
        FTBL.EventAssertNullsub("./src/et_wari.c", 1697);
#endif
        break;
    }
}

void SpectatorInit(WssfChildWork *work) {
    Vector3 position;
    Vector3i rotation;
    if (work->step == 0) {
        rotation.x = 0;
        rotation.z = 0;
        FTBL.AT_SetLocalBaseChara(SHEN_NAME4('Y', '0', '5', '_'), DUMMY);
        position.x = 1.7f;
        position.y = .022f;
        position.z = .1f;
        rotation.y = 12724;
        FTBL.EV_AT_SetPos(SHEN_NAME4('Y', '0', '5', '_'), 0x38000000, &position);
        FTBL.EV_AT_SetAngY_0(SHEN_NAME4('Y', '0', '5', '_'), 0x38000000, &rotation, 0);
        FTBL.AT_SetLocalBaseChara(SHEN_NAME4('S', 'Y', 'O', '_'), DUMMY);
        position.x = -.5f;
        position.y = .022f;
        position.z = .9f;
        rotation.y = 60529;
        FTBL.EV_AT_SetPos(SHEN_NAME4('S', 'Y', 'O', '_'), 0x38000000, &position);
        FTBL.EV_AT_SetAngY_0(SHEN_NAME4('S', 'Y', 'O', '_'), 0x38000000, &rotation, 0);
        FTBL.EV_EnableCharacterDisplay(SHEN_NAME4('S', 'Y', 'O', '_'));
        FTBL.EV_EnsureCharacterDraw(SHEN_NAME4('S', 'Y', 'O', '_'));
        FTBL.AT_SetLocalBaseChara(SHEN_NAME4('T', 'A', 'O', '_'), DUMMY);
        position.x = .8f;
        position.y = .022f;
        position.z = .9f;
        FTBL.EV_AT_SetPos(SHEN_NAME4('T', 'A', 'O', '_'), 0x38000000, &position);
        rotation.y = 6826;
        FTBL.EV_AT_SetAngY_0(SHEN_NAME4('T', 'A', 'O', '_'), 0x38000000, &rotation, 0);
        FTBL.EV_EnableCharacterDisplay(SHEN_NAME4('T', 'A', 'O', '_'));
        FTBL.EV_EnsureCharacterDraw(SHEN_NAME4('T', 'A', 'O', '_'));
        EVT_AT_SetMot(SHEN_NAME4('Y', '0', '1', '_'), 4373, 0, 1, 0x10000000, 0);
        EVT_AT_SetMot(SHEN_NAME4('Y', '0', '2', '_'), 4363, 0, 1, 0x10000000, 0);
        EVT_AT_SetMot(SHEN_NAME4('Y', '0', '5', '_'), 4387, 0, 1, 0x10000000, 0);
        EVT_AT_SetMot(SHEN_NAME4('S', 'H', 'I', '_'), 4373, 0, 1, 0x10000000, 0);
        EVT_AT_SetMot(SHEN_NAME4('S', 'Y', 'O', '_'), 4386, 1, 1, 0x10000000, 0);
        EVT_AT_SetMot(SHEN_NAME4('M', '0', '1', '_'), 4363, 0, 1, 0x10000000, 0);
        EVT_AT_SetMot(SHEN_NAME4('T', 'A', 'O', '_'), 4385, 0, 1, 0x10000000, 0);
        work->phase = 2;
        work->step = 0;
    } else
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        FTBL.EventAssertNullsub("./src/et_wari.c", 1751);
#else
        FTBL.EventAssertNullsub("./src/et_wari.c", 1774);
#endif
}

void SpectatorIdle(WssfChildWork *work) {
    work->phase = 2;
}

void WssfStoneCallback(void *data) {
    WssfChildWork *work = (WssfChildWork *)data;
    if (work->timer > 0)
        --work->timer;
    switch (work->phase) {
    case 1:
        StoneInit(work);
        break;
    case 2:
        StoneIdle(work);
        break;
    case 3:
        StoneAttach(work);
        break;
    case 4:
        StoneBreak(work);
        break;
    default:
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        FTBL.EventAssertNullsub("./src/et_wari.c", 1787);
#else
        FTBL.EventAssertNullsub("./src/et_wari.c", 1810);
#endif
        break;
    }
}

void StoneInit(WssfChildWork *work) {
    Vector3 position;
    Vector3i rotation;
    if (work->step == 0) {
        FTBL.AT_SetLocalBaseChara(STONE, DUMMY);
        position.x = .050713f;
        position.y = .77f;
        position.z = -.546707f;
        FTBL.EV_AT_SetPos(STONE, 0x38000000, &position);
        rotation.x = 31517;
        rotation.y = 7879;
        rotation.z = 64951;
        FTBL.EV_AT_SetAngY_0(STONE, 0x38000000, &rotation, 0);
        work->phase = 2;
        work->step = 0;
    } else
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        FTBL.EventAssertNullsub("./src/et_wari.c", 1815);
#else
        FTBL.EventAssertNullsub("./src/et_wari.c", 1838);
#endif
}

void StoneIdle(WssfChildWork *work) {
    if (work->step)
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        FTBL.EventAssertNullsub("./src/et_wari.c", 1830);
#else
        FTBL.EventAssertNullsub("./src/et_wari.c", 1853);
#endif
}

void AttachStone(void) {
    FTBL.AttachScenarioCharacter(SHEN_NAME4('a', '0', '4', '1'), WSSF_RYO, 21, &attachmentPosition, &attachmentRotation);
}

void StoneAttach(WssfChildWork *work) {
    WssfMainWork *main;
    switch (work->step) {
    case 0:
        main = (WssfMainWork *)FTBL.HLib_GetTaskParameter(work->parent);
        if (main->tier == 1 && main->attempts == 1)
            AttachStone();
        work->timer = 65;
        ++work->step;
        break;
    case 1:
        if (work->timer <= 0)
            ++work->step;
        break;
    case 2:
        AttachStone();
        EVT_AT_SetSound(0xa2, 0);
        ++work->step;
        break;
    case 3:
    case 5:
        return;
    case 4:
        FTBL.ResetScenarioCharacterAttachment(STONE);
        ++work->step;
        break;
    default:
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        FTBL.EventAssertNullsub("./src/et_wari.c", 1879);
#else
        FTBL.EventAssertNullsub("./src/et_wari.c", 1902);
#endif
        return;
    }
}

void StoneFailure(int attempts) {
    Vector3 position;
    Vector3i rotation;
    FTBL.ResetScenarioCharacterAttachment(STONE);
    FTBL.GetCharaPosition(STONE, 0xffffffffU, &position, 0);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    if (attempts < 3) {
        position.x += .05f;
        rotation.x = 33678;
        rotation.y = 0;
    } else {
        position.x += .02f;
        position.y += .015f;
        position.z += .15f;
        rotation.x = 38229;
        rotation.y = 60074;
    }
    position.y -= .035f;
    rotation.z = 0;
#else
    if (attempts < 3) {
        position.x += .05f;
        position.y -= .035f;
        rotation.x = 33678;
        rotation.y = 0;
        rotation.z = 0;
        EVT_AT_SetSound(0x5a8, 0);
    } else {
        position.x = 138.6047f;
        position.y = 102.9586f;
        position.z = 115.2021f;
        rotation.x = 38229;
        rotation.y = 60074;
        rotation.z = 0;
    }
#endif
    FTBL.EV_AT_SetPos(STONE, 0x38000000, &position);
    FTBL.EV_AT_SetAngY_0(STONE, 0x38000000, &rotation, 0);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    EVT_AT_SetSound(0x5a8, 0);
#endif
}

void StoneBreak(WssfChildWork *work) {
    WssfMainWork *main = (WssfMainWork *)FTBL.HLib_GetTaskParameter(work->parent);
    Vector3 position;
    Vector3i rotation;
    int part;
    switch (work->step) {
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    case 0:
        position.x = .05f;
        position.y = -.142f;
        position.z = -.45f;
        FTBL.EV_AT_SetPos(FRAGMENTS, 0x38000000, &position);
        rotation.x = 0;
        rotation.y = 0;
        rotation.z = 0;
        FTBL.EV_AT_SetAngY_0(FRAGMENTS, 0x38000000, &rotation, 0);
        ++work->step;
        work->timer = 4;
        work->frame = 2;
        return;
    case 1:
        FTBL.EV_EnableCharacterDisplay(FRAGMENTS);
        FTBL.EV_EnsureCharacterDraw(FRAGMENTS);
        FTBL.EV_DisableCharacterDisplay(STONE);
        FTBL.EV_ToggleCharacterFlag(STONE);
        if (work->timer)
            return;
        work->timer = 50;
        ++work->step;
        break;
#else
    case 0:
        position.z = 0;
        position.x = 0;
        position.y = .5f;
        FTBL.EV_AT_SetPos(FRAGMENTS, 0x38000000, &position);
        FTBL.ApplyCharacterGeometryLighting(FTBL.ctrlGetCharaByName(FRAGMENTS), 0);
        switch (work->variant) {
        case 0:
            position.x = .037f;
            position.y = -.142f;
            position.z = -.423f;
            rotation.x = 0;
            rotation.y = 63715;
            rotation.z = 0;
            work->frame = 4;
            break;
        case 1:
            position.x = -.08f;
            position.y = -.134f;
            position.z = -.429f;
            rotation.x = 0;
            rotation.y = 1820;
            rotation.z = 63715;
            work->frame = 12;
            break;
        case 2:
            position.x = .055f;
            position.y = -.142f;
            position.z = -.434f;
            rotation.x = 0;
            rotation.y = 0;
            rotation.z = 0;
            work->frame = 4;
            break;
        }
        FTBL.EV_AT_SetPos(FRAGMENTS, 0x38000000, &position);
        FTBL.EV_AT_SetAngY_0(FRAGMENTS, 0x38000000, &rotation, 0);
        FTBL.EV_DisableCharacterDisplay(FRAGMENTS);
        for (part = 152; part < 171; ++part) {
            FTBL.dynaReadEvaluate(part - 152, 2, &position, &rotation, fragmentNames[work->variant]);
            position.x *= 10.0f;
            position.y *= 10.0f;
            position.z *= 10.0f;
            FTBL.scenApplyPosOrRotToChildId(FRAGMENTS, part, &position, &rotation, 0);
        }
        work->timer = 5;
        ++work->step;
        break;
    case 1:
        if (work->timer == 4) {
            FTBL.EV_EnableCharacterDisplay(FRAGMENTS);
            FTBL.EV_EnsureCharacterDraw(FRAGMENTS);
            FTBL.EV_DisableCharacterDisplay(STONE);
            FTBL.EV_ToggleCharacterFlag(STONE);
        }
        if (work->timer == 0)
            ++work->step;
        break;
#endif
    case 2:
        for (part = 152; part < 171; ++part) {
            FTBL.dynaReadEvaluate(part - 152, (int)work->frame, &position, &rotation, fragmentNames[work->variant]);
            position.x *= 10.0f;
            position.y *= 10.0f;
            position.z *= 10.0f;
            FTBL.scenApplyPosOrRotToChildId(FRAGMENTS, part, &position, &rotation, 0);
        }
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        if (work->timer == 45)
            FTBL.SetParticleEffectBirthRate(0, work->reserved18, 0.0f);
        if (work->timer == 1)
            FTBL.FreeParticleEffect(0, work->reserved18);
#endif
        work->frame += 1;
        if (work->frame > (float)fragmentFrames[work->variant])
            ++work->step;
        break;
    case 3:
    case 12:
        return;
    case 10:
        if (main->attempts != 3) {
            AttachStone();
            work->timer = 53;
        } else
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            work->timer = 1;
#else
            work->timer = 2;
#endif
        ++work->step;
        break;
    case 11:
        if (work->timer > 0)
            return;
        StoneFailure(main->attempts);
        ++work->step;
        break;
    default:
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        FTBL.EventAssertNullsub("./src/et_wari.c", 1992);
#else
        FTBL.EventAssertNullsub("./src/et_wari.c", 2035);
#endif
        return;
    }
}

void SetupOrigins(void) {
    Vector3 position = {138.1272f, 102.15f, 115.2038f};
    Vector3i rotation = {0, 49152, 0};
    FTBL.EV_AT_SetPos(SHEN_NAME4('D', 'U', 'M', 'Y'), 0x38000000, &position);
    FTBL.EV_AT_SetAngY_0(SHEN_NAME4('D', 'U', 'M', 'Y'), 0x38000000, &rotation, 0);
    position.y -= .2f;
    FTBL.EV_AT_SetPos(SHEN_NAME4('D', 'U', 'M', '2'), 0x38000000, &position);
    FTBL.EV_AT_SetAngY_0(SHEN_NAME4('D', 'U', 'M', '2'), 0x38000000, &rotation, 0);
    FTBL.EV_EnableCharacterDisplay(SHEN_NAME4('a', '0', '4', '1'));
    FTBL.EV_EnsureCharacterDraw(SHEN_NAME4('a', '0', '4', '1'));
    FTBL.AT_SetLocalBaseChara(SHEN_NAME4('a', '0', '4', '0'), SHEN_NAME4('D', 'U', 'M', 'Y'));
    position.x = .16f;
    position.y = .767f;
    position.z = -.6f;
    FTBL.EV_AT_SetPos(SHEN_NAME4('a', '0', '4', '0'), 0x38000000, &position);
    rotation.x = 0;
    rotation.y = 5461;
    rotation.z = 0;
    FTBL.EV_AT_SetAngY_0(SHEN_NAME4('a', '0', '4', '0'), 0x38000000, &rotation, 0);
    FTBL.AT_SetLocalBaseChara(SHEN_NAME4('I', 'S', 'I', 'D'), SHEN_NAME4('D', 'U', 'M', 'Y'));
    FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('I', 'S', 'I', 'D'));
    FTBL.EV_ToggleCharacterFlag(SHEN_NAME4('I', 'S', 'I', 'D'));
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.AT_SetLocalBaseChara(SHEN_NAME4('a', '0', '4', '2'), DUMMY);
    position.x = 0;
    position.y = 0;
    position.z = -.5f;
    FTBL.EV_AT_SetPos(SHEN_NAME4('a', '0', '4', '2'), 0x38000000, &position);
    rotation.x = 0;
    rotation.y = 0;
    rotation.z = 0;
    FTBL.EV_AT_SetAngY_0(SHEN_NAME4('a', '0', '4', '2'), 0x38000000, &rotation, 0);
    position.x = 1.2f;
    position.y = 1;
    position.z = 1.2f;
    FTBL.mtwkSetMotionworkScale3(SHEN_NAME4('a', '0', '4', '2'), &position);
    FTBL.AT_SetLocalBaseChara(SHEN_NAME4('a', '0', '0', '7'), DUMMY);
    position.x = .1f;
    position.y = .02f;
    position.z = -1.1f;
    FTBL.EV_AT_SetPos(SHEN_NAME4('a', '0', '0', '7'), 0x38000000, &position);
    rotation.x = 0;
    rotation.y = 16384;
    rotation.z = 0;
    FTBL.EV_AT_SetAngY_0(SHEN_NAME4('a', '0', '0', '7'), 0x38000000, &rotation, 0);
#endif
}

void InitializeWssfChild(HLibTask *parent, HLibTask *task, int phase) {
    WssfChildWork *work = (WssfChildWork *)FTBL.HLib_GetTaskParameter(task);
    work->self = work;
    work->task = task;
    work->parent = parent;
    work->timer = 0;
    work->phase = phase;
    work->step = 0;
    work->variant = 0;
    work->reserved18 = 0;
}

void RestoreWssfScene(WssfMainWork *work) {
    int i;
    FTBL.AT_SetLocalBaseChara(WSSF_RYO, 0xffffffffU);
    FTBL.HLib_DestroyTask(work->player);
    FTBL.HLib_DestroyTask(work->stone);
    FTBL.HLib_DestroyTask(work->partner);
    FTBL.HLib_DestroyTask(work->spectators);
    RestoreCharacters();
    FTBL.EV_FreeAuthorPak(0, "0028");
    FTBL.EV_LoadCutsceneFromCurrentScene(savedBgm);
    FTBL.EV_LoadAudio(savedSbt, savedScene);
    FTBL.EV_spmBeginSampleExecute(0);
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, "ISIWARI", 0, 0);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(WSSF_RYO), 0, 0, 0);
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(WSSF_RYO), 0, 1, 0);
    FTBL.hndlSetFlags(FTBL.ctrlGetCharaByName(WSSF_RYO));
#endif
    for (i = 0; loadNames[i] != 0xffffffffU; ++i) {
        FTBL.npcLockUnlock(loadNames[i]);
        FTBL.npcFree(loadNames[i]);
    }
    FTBL.EV_NPC_NewLoadSw_0(1);
    if (g_currentMap == WSSF_WESM) {
        FTBL.HLib_DestroyTask(work->task);
        FTBL.EV_AT_SetPos(WSSF_RYO, 0x38000000, &restorePosition);
        FTBL.EV_AT_SetAngY_0(WSSF_RYO, 0x38000000, &restoreRotation, 0);
        FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
    } else {
        FTBL.HLib_DestroyTask(work->task);
        FTBL.scenSetTaskFlags(6);
        FTBL.EV_scenQueueLoad(1, WSSF_WESM, 50);
    }
    RestoreProp(WSSF_RYO);
    FTBL.SetPlayerControlEnabled(1);
    FTBL.camCtrlSetFovTransitionTo(1);
    FTBL.camCtrlSetState(0);
}

void PrepareCharacters(void) {
    PreparePerson(WSSF_RYO);
    PreparePerson(SHEN_NAME4('S', 'O', 'S', '_'));
    PreparePerson(SHEN_NAME4('Y', '0', '1', '_'));
    PreparePerson(SHEN_NAME4('Y', '0', '2', '_'));
    PreparePerson(SHEN_NAME4('Y', '0', '5', '_'));
    PreparePerson(SHEN_NAME4('S', 'H', 'I', '_'));
    PreparePerson(SHEN_NAME4('S', 'Y', 'O', '_'));
    PreparePerson(SHEN_NAME4('M', '0', '1', '_'));
    PreparePerson(SHEN_NAME4('T', 'A', 'O', '_'));
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    PrepareProp(SHEN_NAME4('a', '0', '0', '7'));
#else
    PrepareProp(SHEN_NAME4('a', 'a', '1', '8'));
#endif
    PrepareProp(SHEN_NAME4('a', '0', '4', '0'));
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    PrepareProp(SHEN_NAME4('a', '0', '4', '2'));
#endif
}

void RestoreCharacters(void) {
    RestorePerson(WSSF_RYO);
    RestorePerson(SHEN_NAME4('S', 'O', 'S', '_'));
    RestorePerson(SHEN_NAME4('Y', '0', '1', '_'));
    RestorePerson(SHEN_NAME4('Y', '0', '2', '_'));
    RestorePerson(SHEN_NAME4('Y', '0', '5', '_'));
    RestorePerson(SHEN_NAME4('S', 'H', 'I', '_'));
    RestorePerson(SHEN_NAME4('S', 'Y', 'O', '_'));
    RestorePerson(SHEN_NAME4('M', '0', '1', '_'));
    RestorePerson(SHEN_NAME4('T', 'A', 'O', '_'));
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    RestoreProp(SHEN_NAME4('a', '0', '0', '7'));
#else
    RestoreProp(SHEN_NAME4('a', 'a', '1', '8'));
#endif
    RestoreProp(SHEN_NAME4('a', '0', '4', '0'));
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    RestoreProp(SHEN_NAME4('a', '0', '4', '2'));
#endif
}

void HideSpectators(void) {
    FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('Y', '0', '1', '_'));
    FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('Y', '0', '2', '_'));
    FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('Y', '0', '5', '_'));
    FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('S', 'H', 'I', '_'));
    FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('S', 'Y', 'O', '_'));
    FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('M', '0', '1', '_'));
    FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('T', 'A', 'O', '_'));
    FTBL.EV_ToggleCharacterFlag(SHEN_NAME4('Y', '0', '1', '_'));
    FTBL.EV_ToggleCharacterFlag(SHEN_NAME4('Y', '0', '2', '_'));
    FTBL.EV_ToggleCharacterFlag(SHEN_NAME4('Y', '0', '5', '_'));
    FTBL.EV_ToggleCharacterFlag(SHEN_NAME4('S', 'H', 'I', '_'));
    FTBL.EV_ToggleCharacterFlag(SHEN_NAME4('S', 'Y', 'O', '_'));
    FTBL.EV_ToggleCharacterFlag(SHEN_NAME4('M', '0', '1', '_'));
    FTBL.EV_ToggleCharacterFlag(SHEN_NAME4('T', 'A', 'O', '_'));
}

void PreparePerson(shen_name name) {
    float reflector[4] = {1, .3f, .3f, .3f};
    FTBL.EV_EnableCharacterDisplay(name);
    FTBL.EV_EnsureCharacterDraw(name);
    FTBL.EV_SetCharaControllerFlags(name, 1, 0);
    FTBL.EV_mtwkSetEnabled(FTBL.scenFindMotionwork(name), 1);
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(name), 0, 0);
    do {
        FTBL.EV_SetCharaControllerFlags(name, 2, 0);
        FTBL.EV_SetCharaControllerFlags(name, 3, 0);
    } while (0);
    FTBL.EV_SetCharacterAlphaEnabled(name, 0);
    FTBL.SetScenarioReflectorBoardValues(name, reflector);
    FTBL.SetRefBoardParamsForCharaById(name, 1);
    FTBL.hmdlSetFlagsFor(FTBL.ctrlGetCharaByName(name), 0, 8, 16);
    FTBL.hmdlSetFlagsFor(FTBL.ctrlGetCharaByName(name), 1, 8, 16);
}

void RestorePerson(shen_name name) {
    FTBL.EV_EnableCharacterDisplay(name);
    FTBL.EV_SetCharaControllerFlags(name, 1, 1);
    FTBL.EV_SetCharaControllerFlags(name, 2, 1);
    FTBL.EV_SetCharaControllerFlags(name, 3, 1);
    SHENMUE_EVENT_BOUNDARY();
    FTBL.EV_SetCharacterAlphaEnabled(name, 1);
}

void PrepareProp(shen_name name) {
    FTBL.EV_EnableCharacterDisplay(name);
    FTBL.EV_SetCharaControllerFlags(name, 1, 0);
    FTBL.EV_SetCharaControllerFlags(name, 3, 0);
    FTBL.EV_SetCharacterAlphaEnabled(name, 0);
}

void RestoreProp(shen_name name) {
    FTBL.EV_EnableCharacterDisplay(name);
    FTBL.EV_SetCharaControllerFlags(name, 1, 1);
    FTBL.EV_SetCharaControllerFlags(name, 2, 1);
    FTBL.EV_SetCharaControllerFlags(name, 3, 1);
    SHENMUE_EVENT_BOUNDARY();
    FTBL.EV_SetCharacterAlphaEnabled(name, 1);
}

unsigned int CreateStoneDust(void) {
    Vector3 variance = {.00039215686f, 0, .00039215686f};
    Vector3 position = {138.1772f, 102.9f, 114.7538f};
    Vector3 spawn = {.005f, 0, .005f};
    Vector3 velocity = {.0007843137f, .00039215686f, .0007843137f};
    unsigned int effect = FTBL.CreateSmokeEffect(&position, &spawn, 70, .08f, 1, 3);
    FTBL.SetSmokeEffectFadeFactor(effect, dustFade);
    FTBL.SetSmokeEffectFalloff(effect, dustFalloff);
    FTBL.SetParticleEffectColour(0, effect, 0, 169, 169, 164);
    FTBL.SetParticleEffectInitialScale(0, effect, (float)dustScale * .5f / 255.0f);
    FTBL.SetParticleEffectSize(0, effect, (float)dustSizeMinimum * 10.0f / 255.0f, (float)dustSizeMaximum * 10.0f / 255.0f);
    FTBL.SetParticleEffectBirthRate(0, effect, (float)dustBirthRate * .1f / 255.0f);
    FTBL.SetParticleEffectVelocity(0, effect, &velocity, &variance);
    FTBL.SetSmokeEffectSpread(effect, ((float)dustSpreadMinimum * 3.0f - 3.0f) / 13.888889f + 1.0f, (float)dustSpreadMaximum * 10.0f / 255.0f);
    FTBL.SetSmokeEffectRadialMotion(effect, (float)dustRadialMinimum / 255.0f, (float)dustRadialMaximum / 255.0f);
    FTBL.ResumeParticleEffect(0, effect);
    return effect;
}

void WssfRetireCallback(void *data) {
    WssfMainWork *work = (WssfMainWork *)FTBL.HLib_GetTaskParameter(mainTask);
    work->result = 3;
    work->phase = 7;
}
#endif
