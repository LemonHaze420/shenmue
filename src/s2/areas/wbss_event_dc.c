#define WBSS_NATIVE_CORE 1
#include "wbss_event_dc.h"
struct DateTime {
    signed char year, month, day;
    unsigned char week;
    signed char hour, minute, second;
    unsigned char retained;
    unsigned short flags;
};
typedef char WbssCalendarSize[(sizeof(DateTime) == 10) ? 1 : -1];

typedef union WbssTransformScratch {
    Vector3 vector;
    Vector3i angle;
} WbssTransformScratch;
typedef char WbssTransformScratchSize[(sizeof(WbssTransformScratch) == 12) ? 1 : -1];

unsigned int wbssMainScript[] = {
    0x0U,
    0x4U,
    0x0U,
    0x0U,
    0x8001000dU,
    0x5U,
    0x80010005U,
    0x5f5a4953U,
    0x80010005U,
    0x5f494153U,
    0x80010015U,
    0x5f4b4e4bU,
    0x80000004U,
    0x80020007U,
    0x24U,
    0x0U,
    0x80030006U,
    0x2e1U,
    0x2U,
    0x1U,
    0x40000001U,
    0x80030006U,
    0x47U,
    0x3U,
    0x4U,
    0x40000002U,
    0x80010001U,
    0x37545541U,
    0x80000002U,
    0x80010008U,
    0x9U,
    0x40000003U,
    0x80010001U,
    0x30545541U,
    0x80010009U,
    0xfffffffbU,
    0x8001000cU,
    0x5U,
    0x80010008U,
    0x5U,
    0x40000004U,
    0x80010001U,
    0x35545541U,
    0x80010009U,
    0xfffffffbU,
    0x8001000cU,
    0x5U,
    0x80010008U,
    0x5U,
    0x40000005U,
    0x8006001aU,
    0x5aU,
    0x5bU,
    0x6U,
    0x7U,
    0x5bU,
    0x96U,
    0x40000006U,
    0x8001000cU,
    0x4U,
    0x80010001U,
    0x31545541U,
    0x80000002U,
    0x80010008U,
    0x9U,
    0x40000009U,
    0x80050011U,
    0x5f5a4953U,
    0x0U,
    0x0U,
    0x0U,
    0x0U,
    0x80050011U,
    0x5f494153U,
    0x0U,
    0x0U,
    0x0U,
    0x0U,
    0x80010019U,
    0x44U,
    0x80020014U,
    0x38343161U,
    0x5f4f5952U,
    0x8001000eU,
    0x1U,
    0x40000007U,
    0x80010001U,
    0x32545541U,
    0x80010009U,
    0xffffff88U,
    0x8001000cU,
    0x7U,
    0x80010009U,
    0xfffffffbU,
    0x8001000cU,
    0x8U,
    0x80000002U,
    0x80010008U,
    0x8U,
    0x40000008U,
    0x8001000eU,
    0x2U,
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
};
#else
    0x400003e7U, 0x80010005U, 0x5f5a4953U, 0x80010005U, 0x5f494153U, 0x80010015U, 0x5f4b4e4bU, 0x8001000eU, 0x1U};
#endif
unsigned int wbssAutoScript[] = {0, 4, 0, 0, 0x80010001, 0x36545541, 0x80000002, 0x8001000e, 1};
unsigned int wbssWipeScript[] = {0x0U, 0x4U, 0x0U, 0x0U, 0x40000000U, 0x80020016U, 0x5f4f5952U, 0x406U, 0x8001000dU, 0x8cU, 0x8001000eU, 0x5U, 0x40000001U,
    0x80020016U, 0x5f4f5952U, 0x406U, 0x8001000dU, 0x8cU, 0x8001000eU, 0x1U, 0x40000002U, 0x80020016U, 0x5f4f5952U, 0x407U, 0x8001000dU, 0xa5U, 0x8001000eU,
    0x9U, 0x4000000aU, 0x80020016U, 0x30737573U, 0x408U, 0x8001000dU, 0x78U, 0x80020016U, 0x30737573U, 0x409U, 0x8001000eU, 0x5U, 0x4000000bU, 0x80020016U,
    0x30737573U, 0x408U, 0x8001000dU, 0x78U, 0x8001000eU, 0x1U};
unsigned int wbssCameraScript[] = {0, 4, 0, 0, 0x80020007, 37, 0, 0x80000023, 0x8001000d, 30, 0x8001000e, 1};
unsigned int wbssVoiceScript[] = {0x0U, 0x4U, 0x0U, 0x0U, 0x40000009U, 0x8001000dU, 0x1eU, 0x80010031U, (unsigned int)"0031A025", 0x80000032U, 0x8001000dU,
    0x28U, 0x80010031U, (unsigned int)"0031A026", 0x80000032U, 0x8001000dU, 0x14U, 0x8001000eU, 0x1U, 0x4000000aU, 0x8001000dU, 0x1eU, 0x80010031U,
    (unsigned int)"0031A027", 0x80000032U, 0x8001000dU, 0x28U, 0x80010031U, (unsigned int)"0031A028", 0x80000032U, 0x8001000dU, 0x14U, 0x8001000eU, 0x1U,
    0x4000000bU, 0x8001000dU, 0x1eU, 0x80010031U, (unsigned int)"0031A030", 0x80000032U, 0x8001000dU, 0x23U, 0x80010031U, (unsigned int)"0031A031", 0x80000032U,
    0x8001000dU, 0xfU, 0x80010031U, (unsigned int)"0031A032", 0x80000032U, 0x8001000dU, 0x14U, 0x8001000eU, 0x1U, 0x40000008U, 0x8001000dU, 0x1eU, 0x80010031U,
    (unsigned int)"0031A037", 0x80000032U, 0x8001000dU, 0x23U, 0x80010031U, (unsigned int)"0031A001", 0x80000032U, 0x8001000dU, 0x2dU, 0x80010031U,
    (unsigned int)"0031A002", 0x80000032U, 0x8001000dU, 0x14U, 0x8001000eU, 0x2U};
unsigned int wbssExitScript[] = {0x0U, 0x4U, 0x0U, 0x0U, 0x40000001U, 0x80020016U, 0x5f4f5952U, 0x40cU, 0x8001000dU, 0x28U, 0x80010031U,
    (unsigned int)"0031A033", 0x80000032U, 0x8001000dU, 0x14U, 0x8001000eU, 0x1U, 0x40000002U, 0x80020016U, 0x5f4f5952U, 0x40cU, 0x8001000dU, 0x1eU,
    0x80010031U, (unsigned int)"0031A034", 0x80000032U, 0x8001000dU, 0x28U, 0x80010031U, (unsigned int)"0031A035", 0x80000032U, 0x8001000eU, 0x1U, 0x40000003U,
    0x80020016U, 0x5f4f5952U, 0x40cU, 0x8001000dU, 0x1eU, 0x80010031U, (unsigned int)"0031A036", 0x80000032U, 0x8001000dU, 0x14U, 0x8001000eU, 0x1U,
    0x40000004U, 0x40000005U, 0x40000006U, 0x40000007U, 0x40000008U, 0x8001000eU, 0x1U};
unsigned int wbssReserved[256] = {0};
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
unsigned int wbssDoorStart[] = {0x0U, 0x0U, 0x1U, 0x0U, 0x1eU, 0x2000U, 0x28U, 0x2400U, 0x3cU, 0x2500U, 0x78U, 0x2500U, 0x0U, 0x2500U, 0x0U, 0x2500U};
unsigned int wbssDoorEnd[] = {
    0x0U, 0x2500U, 0x384U, 0x2500U, 0x514U, 0x500U, 0x51eU, 0x200U, 0x528U, 0x100U, 0x532U, 0x80U, 0x53cU, 0x0U, 0x0U, 0x0U, 0x0U, 0x0U};
#else
unsigned int wbssDoorStart[] = {0x0U, 0x0U, 0x1U, 0x0U, 0x1eU, 0x2aaaU, 0x28U, 0x31c7U, 0x3cU, 0x31c7U, 0x78U, 0x31c7U, 0x0U, 0x31c7U, 0x0U, 0x31c7U};
unsigned int wbssDoorEnd[] = {
    0x0U, 0x31c7U, 0x384U, 0x31c7U, 0x514U, 0xe38U, 0x51eU, 0x71cU, 0x528U, 0x444U, 0x532U, 0x222U, 0x53cU, 0x0U, 0x0U, 0x0U, 0x0U, 0x0U};
#endif
unsigned int wbssDoorOpen[] = {0x0U, 0x0U, 0x1U, 0x0U};
WbssMotionTiming wbssMotionTimeline[] = {
    {0, 3}, {34, 1}, {46, 2}, {53, 1}, {63, 2}, {73, 1}, {81, 2}, {92, 1}, {100, 2}, {106, 1}, {112, 3}, {170, 3}, {-1, 0}};
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
unsigned int wbssRightHand[] = {0x0U, 0x2d6U, 0xf778U, 0x0U, 0xb6U, 0xff4aU, 0x0U, 0xe940U, 0xeeeU, 0x0U, 0x0U, 0xf112U, 0x0U, 0x0U, 0xf4a0U, 0x0U, 0x0U,
    0xfb06U, 0x0U, 0x222U, 0x71cU, 0x0U, 0x0U, 0xf99aU, 0x0U, 0x0U, 0xecceU, 0x0U, 0x0U, 0xfddeU, 0x0U, 0x222U, 0x71cU, 0x0U, 0x0U, 0x16cU, 0x0U, 0x0U, 0xeaacU,
    0x0U, 0x0U, 0x0U, 0x0U, 0x222U, 0x5afU, 0x0U, 0x0U, 0xf112U, 0x0U, 0x0U, 0xf334U, 0x0U, 0x0U, 0xb6U, 0x0U, 0x222U, 0x444U};

#endif
HLibTask *wbssDoorTask = 0;
signed char wbssMotionLatched = 0, wbssPreviousMotionTick = 0;
float wbssMotionFrame = 0;
signed char wbssAdmission = 0;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
Vector3 wbssPreviousCloth = {0};
#else
Vector3 wbssPreviousPlayer = {0}, wbssPreviousCloth = {0};
#endif
int wbssClothAngle0 = 0, wbssClothAngle1 = 0, wbssClothAngle2 = 0, wbssClothAngle3 = 0;
float wbssClothMotion = 0;
shen_name wbssExitCharacters[] = {SHEN_NAME4('S', 'Y', 'E', '_'), SHEN_NAME4('K', 'N', 'K', '_'), 0};
shen_name wbssExitAuthors[] = {SHEN_NAME4('G', 'I', '_', '_')};
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
int fireFrame;
#else
int fireFrame, wbssAreaIndex;
#endif
WbssWallSelection wbssSelection;
Vector3 wbssPreviousSmoke;
unsigned int wbssSmoke;
void __attribute__((section(".text.entry"))) WbssMain(unsigned int entry) {
    HLibTask *task;
    FTBL.SetPlayerControlEnabled(0);
    FTBL.FinishLoading();
    FTBL.DebugLogToFileRemoved("WBSS start\n");
    FTBL.SetCharacterMapEventRegionEnabled(WBSS_RYO, 99, 0);
    task = FTBL.HLib_EnqueueTaskWithParameter(WbssScenarioInit, 4, 11, 80, WBSS_EVNT);
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    {
        void *work = FTBL.HLib_GetTaskParameter(task);
        WbssPrepareWalls();
        EventDebugRegister(3, WbssExitToWarehouse, work, 999999);
    }
#else
    WbssPrepareWalls(1);
    FTBL.HLib_SetupTimedTask(task, 32);
#endif
}

void WbssExitToWarehouse(void *data) {
    WbssCleanup();
    FTBL.HLib_MarkCurrentTaskForCleanup();
    WbssRecordStory(0);
    FTBL.EV_scenQueueLoad(1, SHEN_NAME4('W', 'B', '0', '0'), 0);
}

void WbssPrepareCloth(void) {
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    Vector3 position = {0.15f, 0, -0.035f};
#else
    Vector3 position = {0.152f, 0, -0.013f};
#endif
    Vector3i rotation = {0, 0, 0xc000};
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(WBSS_RYO), 0, (void *)areaLoopHandPoses[12], 10);
#else
    FTBL.SetLowQualityHands(FTBL.ctrlGetCharaByName(WBSS_RYO));
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(WBSS_RYO), 1, 1, 0);
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(WBSS_RYO), 1, 0, 0);
#endif
    FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(WBSS_RYO), 1, (void *)areaLoopHandPoses[12], 10);
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(WBSS_RYO), 0, wbssRightHand, 10);
#endif
    FTBL.EV_SetCharaControllerFlags(WBSS_CLOTH, 3, 0);
    FTBL.EV_SetCharaControllerFlags(WBSS_RYO, 3, 0);
    FTBL.AttachScenarioCharacter(WBSS_CLOTH, WBSS_RYO, 14, &position, &rotation);
}

int WbssWithinFacing(const Vector3 *origin, float maximumDistance, int yaw, int maximumAngle, const Vector3 *target) {
    Vector3 difference;
    int angle;
    difference.x = target->x - origin->x;
    difference.y = target->y - origin->y;
    difference.z = target->z - origin->z;
    if (FTBL.GetEuclideanDistance(target, origin) > maximumDistance)
        return 0;
    angle = (yaw - FTBL.InverseFixedAtan2(difference.x, difference.z)) & 0xffff;
    if (angle > 0x7fff)
        angle = ((~angle) + 1) & 0xffff;
    if (angle < maximumAngle)
        return 1;
    return 0;
}

void WbssScenarioInit(void *data) {
    WbssWork *work = data;
    FTBL.EV_FreeAuthorPak(1, "0031");
    FTBL.EV_LoadCutsceneFromCurrentScene("0031E020");
    FTBL.EV_LoadAudio("0031E020", 1);
    FTBL.EV_spmBeginSampleExecute(0);
    FTBL.EV_SetCharaControllerFlags(WBSS_CLOTH, 1, 0);
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM

#else
    FTBL.ToggleFlagOnFieldEntity(SHEN_NAME4('d', 'o', 'r', '2'), 1);
#endif
    {
        Vector3 position = {337, 128, 257};
        Vector3 volume = {0, 0, 0};
        Vector3 velocity, variance;
        velocity.x = 0;
        velocity.y = -0.00392156886f;
        velocity.z = 0;
        variance.x = 0;
        variance.y = 0.00392156886f;
        variance.z = 0;
        wbssSmoke = FTBL.CreateSmokeEffect(&position, &volume, 99, 0.06f, 0, 0);
        FTBL.SetSmokeEffectFadeFactor(wbssSmoke, 35);
        FTBL.SetSmokeEffectFalloff(wbssSmoke, 132);
        FTBL.SetParticleEffectVelocity(0, wbssSmoke, &velocity, &variance);
        FTBL.SetParticleEffectColour(0, wbssSmoke, 0, 50, 50, 48);
        FTBL.SetParticleEffectInitialScale(0, wbssSmoke, 0.160784319f);
        FTBL.SetParticleEffectSize(0, wbssSmoke, 1.56862748f, 1.56862748f);
        FTBL.SetParticleEffectBirthRate(0, wbssSmoke, 0);
        FTBL.ResumeParticleEffect(0, wbssSmoke);
    }
    work->line = 0;
    EventDebugCheck(3, 4);
    WbssSetPhase(work, 0);
    FTBL.HLib_SetCurrentTaskTo(WbssScenario);
    FTBL.EV_pakUtils(PAK_TASK, PAK_SET_CURRENT_NAMED, "SUS2", 0, 0);
    FTBL.HLib_EnqueueTaskWithoutParameter(WbssAnimatedCloth, 4, 11, SHEN_NAME4('z', 'o', 'u', '_'));
}

void WbssScenario(void *data) {
    WbssWork *work = data;
    Vector3i rotation;
    WB01UpdateFire();
    ++work->frame;
    switch (work->state) {
    case 0:
        switch (work->phase) {
        case 0:
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
            if (FTBL.HasSavedAreaJumpLocation()) {
                FTBL.SetHelpIconState();
                WbssSetPhase(work, 5);
                break;
#else
            if (FTBL.EV_GetPlayerFlag(11, 1639)) {
                QueueWarehouseScriptLoop(wbssMainScript);
                SeekWarehouseScriptLabel(wbssMainScript, 999);
#endif
            } else {
                WbssQueueDoor(wbssDoorStart);
                QueueWarehouseScriptLoop(wbssMainScript);
                FTBL.mtwkSetRequestedRootMode(FTBL.scenFindMotionwork(WBSS_RYO), 0);
            }
            ++work->phase;
            break;
        case 1:
            switch (GetWarehouseScriptCommand(wbssMainScript)) {
            case 0:
            case 3:
                break;
            case 1:
                FTBL.SetRefBoardParamsForCharaById(WBSS_RYO, 1);
                FTBL.SetRefBoardParamsForCharaById(SHEN_NAME4('S', 'I', 'Z', '_'), 1);
                WbssSetPhase(work, 5);
                break;
            case 2:
                WbssRecordStory(1);
                FTBL.EV_SetPlayerFlag(12, 1819, 1);
                FTBL.DebugLogToFileRemoved("SetFlag:追い出される(case2)\n");
                WbssSetPhase(work, 6);
                break;
            case 4:
                WbssQueueDoor(wbssDoorEnd);
                SetWarehouseScriptCommand(wbssMainScript, 0);
                break;
            case 5:
                FTBL.DebugLogToFileRemoved("STOP author.\n");
                FTBL.EV_authSceneCtrl(-2);
                SetWarehouseScriptCommand(wbssMainScript, 0);
                break;
            case 6:
                FTBL.EV_SetCharaControllerFlags(SHEN_NAME4('S', 'I', 'Z', '_'), 2, 0);
                FTBL.EV_SetCharaControllerFlags(SHEN_NAME4('S', 'I', 'Z', '_'), 3, 0);
                SetWarehouseScriptCommand(wbssMainScript, 0);
                break;
            case 7:
                FTBL.spmFadeOut(0);
                SetWarehouseScriptCommand(wbssMainScript, 0);
                break;
            case 8:
                ((int (*)(unsigned int))FTBL.Loop3DSoundEffect)(228);
                SetWarehouseScriptCommand(wbssMainScript, 0);
                break;
            default:
                return;
            }
            break;
        }
        break;
    case 5:
        switch (work->phase) {
        case 0:
            FTBL.mtwkSetRequestedRootMode(FTBL.scenFindMotionwork(WBSS_RYO), 0);
            FTBL.SetMotionFrameTime(FTBL.scenFindMotionwork(WBSS_RYO), 0, 0);
            FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
            rotation.x = 0;
            rotation.y = 0xc000;
            rotation.z = 0;
            FTBL.EV_AT_SetAngY_0(WBSS_RYO, 0x38000000, &rotation, 0);
            FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(WBSS_RYO), 0xf002, 0);
            FTBL.camCtrlSetFovTransitionTo(1);
            FTBL.camCtrlSetState(0);
            WbssPrepareCloth();
            WbssQueueDoor(wbssDoorOpen);
            work->finished = 0;
            ++work->phase;
            break;
        case 1:
            FTBL.SetPlayerControlEnabled(1);
            FTBL.EV_EventSetUpHelpIcon_0(68, 0);
            WbssSetPhase(work, 7);
            break;
        }
        break;
    case 7:
        if (work->frame == 0)
            FTBL.EV_EventSetUpHelpIcon_0(68, 0);
        WbssBeginWipe(work);
        StartWarehouseLockonSequence();
        break;
    case 8:
        switch (work->phase) {
        case 0:
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM

#else
            FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(WBSS_RYO), 0, 0);
#endif
            FTBL.EV_stepSetFlags(37, 0);
            FTBL.SetScreenFilmFade(30, 0, 0, 0, 0, 255, 0, 0, 0);
            FTBL.HLib_SetupTaskDelay(32);
            FTBL.spmFadeOut(0);
            ++work->phase;
            break;
        case 1:
            FTBL.SetPlayerControlEnabled(0);
            WbssSetPhase(work, 19);
            break;
        }
        break;
    case 17:
        switch (work->phase) {
        case 0:
            FTBL.mtwkSetSpeed(FTBL.scenFindMotionwork(WBSS_RYO), 0, 0);
            FTBL.SetScreenFilmFade(30, 0, 0, 0, 0, 255, 0, 0, 0);
            FTBL.HLib_SetupTaskDelay(30);
            ++work->phase;
            break;
        case 1:
            FTBL.EV_authSceneCtrl(SHEN_NAME4('A', 'U', 'T', '6'));
            FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
            ++work->phase;
            break;
        case 2:
            if (!FTBL.EV_authSceneCtrl(-1)) {
                FTBL.spmFadeOut(0);
                FTBL.HLib_SetupTaskDelay(30);
                WbssSetPhase(work, 16);
            }
            break;
        }
        break;
    case 18:
        switch (work->phase) {
        case 0:
            FTBL.mtwkSetSpeed(FTBL.scenFindMotionwork(WBSS_RYO), 0, 0);
            FTBL.SetScreenFilmFade(60, 0, 0, 0, 0, 255, 0, 0, 0);
            FTBL.HLib_SetupTaskDelay(60);
            ++work->phase;
            break;
        case 1:
            FTBL.ResetScenarioCharacterAttachment(WBSS_CLOTH);
            FTBL.EV_stepSetFlags(1010, 0);
            FTBL.EV_authSceneCtrl(SHEN_NAME4('H', 'E', 'L', 'P'));
            FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
            ++work->phase;
            break;
        case 2:
            if (!FTBL.EV_authSceneCtrl(-1)) {
                FTBL.camCtrlSetFovTransitionTo(1);
                FTBL.camCtrlSetState(0);
                WbssSetPhase(work, 7);
                {
                    Vector3 position = {0, 0, 0};
                    FTBL.EV_AT_SetPos(SHEN_NAME4('S', 'I', 'Z', '_'), 0x38000000, &position);
                }
                FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
                FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(WBSS_RYO), 71, 0, 0);
                FTBL.SetMotionFrameTime(FTBL.scenFindMotionwork(WBSS_RYO), 0, 0);
                FTBL.mtwkSetRequestedRootMode(FTBL.scenFindMotionwork(WBSS_RYO), 0);
                FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(WBSS_RYO), 0xf002, 0);
#endif
                WbssPrepareCloth();
                FTBL.SetPlayerControlEnabled(1);
                FTBL.HLib_SetupTaskDelay(30);
            }
            break;
        }
        break;
    case 9:
        WbssFinishWipe(work);
        break;
    case 19:
        WbssCleanup();
        FTBL.HLib_MarkCurrentTaskForCleanup();
        FTBL.HLib_EnqueueTaskWithoutParameter(WbssSuccessFirst, 4, 11, SHEN_NAME4('s', 'a', 'p', '_'));
        break;
    case 6:
        if (work->frame == 30) {
            WbssSetPhase(work, 20);
            WbssCleanup();
            FTBL.HLib_MarkCurrentTaskForCleanup();
            FTBL.EV_scenQueueLoad(1, SHEN_NAME4('W', 'B', '0', '0'), 5);
        }
        break;
    case 16:
        WbssSetPhase(work, 20);
        WbssCleanup();
        FTBL.HLib_MarkCurrentTaskForCleanup();
        FTBL.DebugLogToFileRemoved("SetFlag:時間切れ(case3)\n");
        FTBL.EV_SetPlayerFlag(12, 1819, 1);
        WbssRecordStory(2);
        FTBL.EV_scenQueueLoad(1, SHEN_NAME4('W', 'B', '0', '0'), 5);
        break;
    }
}

void WbssBeginWipe(WbssWork *work) {
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    int wbssAreaIndex;
    Vector3 projected, player;
#else
    Vector3 projected, player;
#endif
    DateTime time;
    Vector3 wall;
    WbssTransformScratch offset, wallRotation;
    Vector3i playerRotation;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    int kind;
    FTBL.GetCharaPosition(WBSS_RYO, 0xffffffff, &projected, 0);
#else
    int kind, yaw;
    FTBL.GetCharaPosition(WBSS_RYO, 0xffffffff, &player, 0);
    projected.x = (player.x - wbssPreviousPlayer.x) * 5.0f + player.x;
    projected.y = player.y;
    projected.z = (player.z - wbssPreviousPlayer.z) * 5.0f + player.z;
    wbssPreviousPlayer = player;
#endif
    FTBL.GetCurrentDateTime(&time);
    if (time.hour >= 20) {
        if (FTBL.ryoNotBusy()) {
            FTBL.SetPlayerControlEnabled(0);
            WbssSetPhase(work, 17);
        }
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        if (FTBL.srchHasActiveLockonTarget())
            FTBL.srchRequestLockonExit();
#endif
    }
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    if (time.hour >= 19 && FTBL.ryoNotBusy() && FTBL.EV_GetShenmueFlag(0x3f2)) {
        FTBL.SetPlayerControlEnabled(0);
        WbssSetPhase(work, 18);
#else
    if (time.hour >= 19 && FTBL.EV_GetShenmueFlag(0x3f2)) {
        if (FTBL.ryoNotBusy()) {
            FTBL.SetPlayerControlEnabled(0);
            WbssSetPhase(work, 18);
        }
        if (FTBL.srchHasActiveLockonTarget())
            FTBL.srchRequestLockonExit();
#endif
    }
    player.y = projected.y;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    wbssAreaIndex = WbssFindWall();
#else
    FTBL.SetPlayerGameFlags(9, 1);
    if (!wbssAdmission)
        wbssAreaIndex = WbssFindWall(&projected);
#endif
    if (wbssAreaIndex != -1) {
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        register Vector3 *adjustment __asm__("r10");
#else
        register Vector3 *adjustment __asm__("r9");
#endif
        offset.vector.x = 0;
        offset.vector.y = 0.1f;
        offset.vector.z = 0;
        adjustment = &offset.vector;
        FTBL.GetCharaPosition(wbssWalls[wbssAreaIndex].character, 0xffffffff, &wall, 0);
        FTBL.GetScenarioCharacterEulerAngles(wbssWalls[wbssAreaIndex].character, &wallRotation.angle, 0);
        FTBL.ApplyScenarioTranslationAndRotation(&wall, &wallRotation.angle, adjustment);
        FTBL.GetBattleDataConfig(0, SHEN_NAME4('B', 'T', 'B', 'A'));
    }
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    if (FTBL.GetBattleDataConfig(2, SHEN_NAME4('B', 'T', 'B', 'A')) && wbssAreaIndex != -1 && FTBL.ryoNotBusy())
        wbssAdmission = 1;
    else
        return;
#else
    if (FTBL.GetBattleDataConfig(2, SHEN_NAME4('B', 'T', 'B', 'A')) && wbssAreaIndex != -1 && FTBL.ryoNotBusy()) {
        wbssAdmission = 1;
        FTBL.SetPlayerControlEnabled(0);
        FTBL.SetPlayerGameFlags(31, 0);
    }
    if (wbssAdmission == 1 && FTBL.SetPlayerGameFlags(32, 0)) {
        FTBL.SetPlayerGameFlags(30, 0);
        wbssAdmission = 2;
    }
    if (wbssAdmission != 2)
        return;
    wbssAdmission = 0;
#endif
    kind = wbssWalls[wbssAreaIndex].kind;
    FTBL.SetPlayerControlEnabled(0);
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    {
        int yaw = 0;
#else
    yaw = 0;
#endif
        FTBL.DebugLogToFileRemoved("X:%6.3f  ", projected.x);
        FTBL.DebugLogToFileRemoved("Y:%6.3f\n", projected.z);
        player.x = projected.x;
        player.z = projected.z;
        {
            int column = (int)((projected.x - 323.0f) / 0.9f);
            int row = (int)((projected.z - 237.6f) / 0.9f);
            projected.x = (float)column * 0.9f + 0.45f + 323.0f;
            projected.z = (float)row * 0.9f + 0.45f + 237.6f;
        }
        projected.x = 0;
        projected.y = 0.5f;
        projected.z = 0;
        FTBL.GetCharaPosition(wbssWalls[wbssAreaIndex].character, 0xffffffff, &wall, 0);
        FTBL.GetScenarioCharacterEulerAngles(wbssWalls[wbssAreaIndex].character, &offset.angle, 0);
        FTBL.ApplyScenarioTranslationAndRotation(&wall, &offset.angle, &projected);
        FTBL.GetCharaPosition(WBSS_RYO, 0xffffffff, &wall, 0);
        projected.y = wall.y;
        work->area = wbssAreaIndex;
        wbssSelectedArea = wbssAreaIndex;
        wbssSelectedKind = wbssWalls[wbssAreaIndex].kind;
        wbssPreviouslyWiped = FTBL.EV_GetPlayerFlag(11, wbssWalls[wbssAreaIndex].flag);
        FTBL.EV_SetPlayerFlag(12, wbssWalls[wbssAreaIndex].flag, 1);
        FTBL.DebugLogToFileRemoved("wall:%d\n", wbssSelectedArea);
        switch (kind) {
        case 4:
        case 10:
            yaw = 0x4000;
            projected.x = 329.98f;
            projected.z += 0.18f;
            break;
        case 6:
            projected.z = 260.22f;
            yaw = 0x8000;
            break;
        case 5:
        case 11:
            yaw = 0xc000;
            projected.x = 343.45f;
            projected.z -= 0.2f;
            break;
        case 8:
            yaw = 0;
            projected.z = 237.79f;
            projected.x = 333.86f;
            break;
        case 9:
            yaw = 0;
            projected.z = 237.79f;
            projected.x = 339.02f;
            break;
        case -11:
            yaw = 0xc000;
            projected.x = 343.45f;
            projected.z = 253.29f;
            break;
        case -10:
            yaw = 0x4000;
            projected.x = 329.98f;
            projected.z = 253.36f;
            break;
        }
        FTBL.GetCharaPosition(WBSS_RYO, 0xffffffff, &wallRotation.vector, 0);
        FTBL.GetScenarioCharacterEulerAngles(WBSS_RYO, &playerRotation, 0);
        work->step.x = work->step.y = work->step.z = 0;
        work->yawStep = (short)(yaw - playerRotation.y) / 30;
        playerRotation.y = yaw;
        FTBL.EV_AT_SetAngY_0(SHEN_NAME4('s', 'u', 's', '0'), 0x38000000, &playerRotation, 0);
        FTBL.EV_AT_SetPos(SHEN_NAME4('s', 'u', 's', '0'), 0x38000000, &projected);
        FTBL.mtwkSetRequestedRootMode(FTBL.scenFindMotionwork(WBSS_RYO), 1);
        FTBL.SetMotionFrameTime(FTBL.scenFindMotionwork(WBSS_RYO), 18, 0);
        FTBL.mtwkSetSpeed(FTBL.scenFindMotionwork(WBSS_RYO), 1.0f, 0);
        FTBL.CopyMotionTransition(FTBL.scenFindMotionwork(WBSS_RYO), &projected, yaw, 0, 0);
        FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(WBSS_RYO), 69, 0, 0);
        FTBL.SetMotionTimeRelated(FTBL.scenFindMotionwork(WBSS_RYO), 1, 5, 5136);
        FTBL.mtwkSetRegionEvalTime(FTBL.scenFindMotionwork(WBSS_RYO), 17.0f, 0);
        if (kind == 8)
            work->finished = 1;
        work->kind = kind;
        FTBL.EVS_LoopCamera(2034, SHEN_NAME4('s', 'u', 's', '0'), SHEN_NAME4('s', 'u', 's', '0'));
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        WbssSetPhase(work, 9);
    }
#else
    WbssSetPhase(work, 9);
#endif
}

void WbssConfigureWipeSmoke(WbssWork *work) {
    Vector3 velocity = {0, 0, 0};
    Vector3 variance = {0, 0, 0};
    FTBL.SetParticleEffectSize(0, work->smoke, 0.8f, 0.8f);
    FTBL.SetParticleEffectSize(0, work->smoke, 1.29411769f, 1.37254906f);
    FTBL.SetParticleEffectBirthRate(0, work->smoke, 0.0498039201f);
    velocity.x = 0;
    velocity.y = -0.004f;
    velocity.z = 0;
    variance.x = 0;
    variance.y = 0;
    variance.z = 0;
    FTBL.SetParticleEffectVelocity(0, work->smoke, &velocity, &variance);
    FTBL.SetParticleEffectColour(0, work->smoke, 0, 40, 40, 40);
    FTBL.SetSmokeEffectFadeFactor(work->smoke, 128);
    FTBL.SetParticleEffectInitialScale(0, work->smoke, 0.01f);
    FTBL.SetSmokeEffectFalloff(work->smoke, 80);
    FTBL.ResumeParticleEffect(0, work->smoke);
}

#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
int WbssFindWall(void) {
#else
int WbssFindWall(const Vector3 *position) {
#endif
    int result = -1;
    float minimum = 9.89999962f;
    int index;
    Vector3i yaw;
    Vector3 wall, player;
    Vector3i rotation;
    Vector3 point = {0, 0, 0.5f};
    FTBL.SetDebugScreenTextPosition(0, 17);
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    FTBL.GetCharaPosition(WBSS_RYO, 0xffffffff, &player, 0);
#else
    player = *position;
#endif
    FTBL.GetScenarioCharacterEulerAngles(WBSS_RYO, &yaw, 0);
    FTBL.ApplyScenarioTranslationAndRotation(&player, &yaw, &point);
    for (index = 0; wbssWalls[index].column; index++) {
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM

#else
        float floor = wbssWalls[index].row < 13 ? 127.88f : 126.98f;
#endif
        FTBL.GetCharaPosition(wbssWalls[index].character, 0xffffffff, &wall, 0);
        FTBL.GetScenarioCharacterEulerAngles(wbssWalls[index].character, &rotation, 0);
        wall.y = point.y;
        if (WbssWithinFacing(&point, 1.8f, yaw.y, 0x3ddd, &wall)) {
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
            if (FTBL.ryoNotBusy()) {
#else
            if (FTBL.ryoNotBusy() && floor - 0.05f < player.y && player.y < floor + 0.05f) {
#endif
                float distance = FTBL.GetEuclideanDistance(&point, &wall);
                if (distance < minimum) {
                    minimum = distance;
                    result = index;
                }
            }
        }
    }
    return result;
}

void WbssFinishWipe(WbssWork *work) {
    FTBL.SetSmokeEffectFadeFactor(wbssSmoke, 31);
    switch (work->phase) {
    case 0:
        if (FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(WBSS_RYO), 58, 1))
            return;
        work->phase++;
        return;
    case 1: {
        Vector3 position;
        Vector3i rotation;
        FTBL.camCtrlSetFovTransitionTo(0);
        if (work->area >= 0) {
            if (!wbssPreviouslyWiped) {
                FTBL.SetScenarioCharacterTransparency(wbssWalls[work->area].character, 0.0f);
                FTBL.EV_EnableCharacterDisplay(wbssWalls[work->area].character);
            }
            FTBL.GetCharaPosition(wbssWalls[work->area].character, 0xffffffff, &position, 0);
            FTBL.GetScenarioCharacterEulerAngles(wbssWalls[work->area].character, &rotation, 0);
        }
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        WbssStartWipeScript(work);
        work->phase++;
#else
        WbssStartWipeScript(work);
#endif
        work->frame = 0;
        wbssWallAlpha = 0;
        wbssMotionIndex = 0;
        wbssMotionTicks = work->frame;
        wbssMotionFrame = (float)wbssMotionTicks;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        return;
#else
        work->phase++;
        return;
#endif
    }
    case 2: {
        Vector3 position = {0, 0, 0};
        Vector3 variance = {0, 0, 0};
        Vector3 velocity = {0, 0, 0};
        Vector3 velocityVariance = {0, 0, 0};
        FTBL.GetCharaPosition(WBSS_RYO, 14, &position, 0);
        position.y += 0.1f;
        FTBL.SetParticleEffectPosition(0, wbssSmoke, &position, &variance);
        velocity.x = (position.x - wbssPreviousSmoke.x) / 9.0f;
        velocity.y = (position.y - wbssPreviousSmoke.y) / 9.0f;
        velocity.z = (position.z - wbssPreviousSmoke.z) / 9.0f;
        FTBL.SetParticleEffectVelocity(0, wbssSmoke, &velocity, &velocityVariance);
        wbssPreviousSmoke.x = position.x;
        wbssPreviousSmoke.y = position.y;
        wbssPreviousSmoke.z = position.z;
        if (work->frame == 1) {
            if (wbssPreviouslyWiped)
                FTBL.SetParticleEffectBirthRate(0, wbssSmoke, 0.000784313714f);
            else
                FTBL.SetParticleEffectBirthRate(0, wbssSmoke, 0.00313725485f);
        }
        if (work->frame == 86)
            FTBL.SetParticleEffectBirthRate(0, wbssSmoke, 0.0f);
        if (GetWarehouseScriptCommand(wbssWipeScript)) {
            FTBL.SetParticleEffectBirthRate(0, wbssSmoke, 0.0f);
            work->phase++;
        }
        if (work->frame != 71)
            return;
        if (wbssPreviouslyWiped)
            return;
        FTBL.HLib_EnqueueTaskWithoutParameter(WbssAddWallAlpha, 4, 11, SHEN_NAME4('z', 'o', 'u', '_'));
        return;
    }
    case 3: {
        Vector3 target;
        if (work->kind >= 8 && !wbssPreviouslyWiped) {
            FTBL.GetCharaPosition(wbssWalls[work->area].character, 0xffffffff, &target, 0);
            FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(WBSS_RYO), &target, 1);
            {
                unsigned int *script = wbssVoiceScript;
                SHENMUE_EVENT_OPAQUE(script);
                QueueWarehouseScriptLoop(script);
                SeekWarehouseScriptLabel(script, work->kind);
                {
                    work->phase++;
                    return;
                }
            }
        } else {
            work->phase = 6;
            return;
        }
    }
    case 4:
        if (!GetWarehouseScriptCommand(wbssVoiceScript))
            return;
        if (work->finished) {
            WbssSetPhase(work, 8);
            return;
        }
        QueueWarehouseScriptLoop(wbssExitScript);
        SeekWarehouseScriptLabel(wbssExitScript, (unsigned short)++work->line);
        work->phase++;
        return;
    case 5:
        if (!GetWarehouseScriptCommand(wbssExitScript))
            return;
        FTBL.SetHighModelAndFaceFlagsForChara(FTBL.ctrlGetCharaByName(WBSS_RYO), 0, 10, 0.6f);
        FTBL.DebugLogToFileRemoved("FACE CHANGE\n");
        FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(WBSS_RYO), 0, 0);
        work->phase++;
        return;
    case 6:
        if (work->finished) {
            WbssSetPhase(work, 8);
            return;
        } else {
            FTBL.camCtrlSetState(0);
            if (work->kind < 8 || wbssPreviouslyWiped) {
                FTBL.EV_EnableCharacterDisplay(wbssWalls[work->area].character);
                FTBL.camCtrlSetFovTransitionTo(0);
                FTBL.camCtrlUtil(10, 0);
                {
                    float parameter = 0.07f;
                    FTBL.camCtrlUtil(11, (int)&parameter);
                }
            } else
                FTBL.camCtrlSetFovTransitionTo(1);
            FTBL.SetPlayerControlEnabled(1);
            FTBL.EV_EventSetUpHelpIcon_0(0x44, 0);
            WbssSetPhase(work, 7);
            return;
        }
    default:
        return;
    }
}

void WbssAddWallAlpha(void *data) {
    FTBL.SetDebugScreenTextPosition(20, 10);
    FTBL.SetScenarioCharacterTransparency(wbssWalls[wbssSelectedArea].character, wbssWallAlpha);
    if (wbssWallAlpha > 0.5f)
        FTBL.HLib_DestroyCurrentTask();
    wbssWallAlpha += 0.0299999993f;
}

void WbssStartWipeScript(WbssWork *work) {
    int special = 0;
    switch (work->kind) {
    case 8:
    case 9:
    case 10:
    case 11:
        special = 1;
        break;
    case 4:
    case 5:
    case 6:
        QueueWarehouseScriptLoop(wbssWipeScript);
        SeekWarehouseScriptLabel(wbssWipeScript, 11);
        break;
    }
    if (special) {
        QueueWarehouseScriptLoop(wbssWipeScript);
        SeekWarehouseScriptLabel(wbssWipeScript, 10);
        FTBL.HLib_SetupTimedTask(FTBL.HLib_EnqueueTaskWithoutParameter(WbssFace, 4, 11, SHEN_NAME4('z', 'o', 'u', '_')), 120);
        FTBL.EV_SetPlayerFlag(12, 0x49f, 1);
    }
}

void WbssSetPhase(WbssWork *work, int state) {
    work->state = state;
    work->phase = 0;
    work->frame = 0;
}

void WbssCleanup(void) {
    FTBL.EV_FreeAuthorPak(0, "0031");
    EventDebugUnregister(3);
}

void WbssQueueDoor(unsigned int *timeline) {
    if (wbssDoorTask)
        FTBL.HLib_DestroyTaskInternal(wbssDoorTask);
    wbssDoorTicks = 0;
    wbssDoorYaw = 0;
    wbssDoorYawStep = 0;
    wbssDoorIndex = 0;
    wbssDoorTimeline = timeline;
    wbssDoorYaw = timeline[1];
    wbssDoorIndex = 1;
    wbssDoorTask = FTBL.HLib_EnqueueTaskWithoutParameter(WbssDoor, 4, 11, WBSS_EVNT);
}

void WbssDoor(void *data) {
    int *timeline = (int *)wbssDoorTimeline;
    FTBL.SetDebugScreenTextPosition(2, 20);
    ++wbssDoorTicks;
    wbssDoorYaw += wbssDoorYawStep;
    {
        Vector3i rotation;
        rotation.z = 0;
        rotation.x = 0;
        rotation.y = wbssDoorYaw;
        FTBL.EV_AT_SetAngY_0(SHEN_NAME4('2', 'D', 'L', 'G'), 0x38000000, &rotation, 0);
        rotation.y = 0;
        FTBL.EV_AT_SetAngY_0(SHEN_NAME4('2', 'D', 'R', 'G'), 0x38000000, &rotation, 0);
    }
    if (wbssDoorTicks >= timeline[wbssDoorIndex * 2]) {
        if (timeline[wbssDoorIndex * 2 + 2] == 0) {
            wbssDoorTask = 0;
            FTBL.HLib_DestroyCurrentTask();
        }
        {
            int index = wbssDoorIndex;
            float frames = (float)(timeline[index * 2 + 2] - timeline[index * 2]);
            wbssDoorYawStep = (int)(((float)timeline[index * 2 + 3] - (float)wbssDoorYaw) / frames);
            wbssDoorIndex = index + 1;
        }
    }
}

void WbssSetWipeMode(int mode) {
    register WbssModeState *work __asm__("r0") = &wbssMode;
    SHENMUE_EVENT_USE(work);
    work->mode = mode;
    work->ticks = 0;
}

int WbssAdvanceWipeMotion(void) {
    unsigned int buttons = FTBL.EVT_GetControllerInput(0, 0);
    if (wbssMotionTicks >= wbssMotionTimeline[wbssMotionIndex + 1].frame) {
        wbssMotionIndex++;
        wbssMotionLatched = 0;
        if (wbssMotionTimeline[wbssMotionIndex + 1].frame == -1) {
            return 1;
        }
    }
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    if (buttons & 0x200)
        return 2;
    if (!wbssAdmission)
        wbssMotionLatched = 0;
#endif
    if (wbssMotionTimeline[wbssMotionIndex].direction == 3 || wbssMotionLatched == 1) {
        wbssMotionTicks++;
    } else {
        int direction = wbssMotionTimeline[wbssMotionIndex].direction;
        if (direction > 0) {
            int choice = -1, step;
            if (direction == 1)
                choice = 1;
            step = choice;
            if (buttons & 0x4000) {
                wbssMotionTicks += step;
                if (step > 0)
                    wbssMotionLatched = 1;
            }
            if (buttons & 0x8000) {
                wbssMotionTicks -= step;
                if (step < 0)
                    wbssMotionLatched = 1;
            }
            if (wbssMotionTimeline[wbssMotionIndex].frame >= wbssMotionTicks)
                wbssMotionTicks = wbssMotionTimeline[wbssMotionIndex].frame;
        }
    }
    FTBL.mtwkSetSpeed(FTBL.scenFindMotionwork(WBSS_RYO), 0.0f, 0);
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(WBSS_RYO), 14, 2);
    wbssMotionFrame = wbssMotionFrame * 0.7f + wbssMotionTicks * 0.3f;
    FTBL.mtwkSetRegionEvalTime(FTBL.scenFindMotionwork(WBSS_RYO), wbssMotionFrame, 0);
    if (wbssPreviousMotionTick == wbssMotionTicks || wbssMotionTimeline[wbssMotionIndex].direction == 3 || wbssMotionIndex > 8)
        FTBL.SetParticleEffectBirthRate(0, wbssSmoke, 0.0f);
    else
        FTBL.SetParticleEffectBirthRate(0, wbssSmoke, 0.00235294132f);
    wbssPreviousMotionTick = wbssMotionTicks;
    if (wbssMotionIndex == 10)
        return 10;
    return 0;
}

int WbssFindWallCell(int column, int row) {
    int i = 0;
    while (wbssWalls[i].column) {
        if (wbssWalls[i].column == column && wbssWalls[i].row == row)
            return i;
        i++;
    }
    return -1;
}

void WbssApplyPlayerStep(WbssWork *work) {
    Vector3 position;
    Vector3i rotation;
    FTBL.GetCharaPosition(WBSS_RYO, 0xffffffff, &position, 0);
    FTBL.GetScenarioCharacterEulerAngles(WBSS_RYO, &rotation, 0);
    position.x += work->step.x;
    position.y += work->step.y;
    position.z += work->step.z;
    rotation.y += work->yawStep;
    FTBL.EV_AT_SetPos(WBSS_RYO, 0x38000000, &position);
    FTBL.EV_AT_SetAngY_0(WBSS_RYO, 0x38000000, &rotation, 0);
}

void WbssRecordStory(int value) {
    if (FTBL.EV_GetShenmueFlag(71))
        FTBL.EV_stepSetFlags(71, value);
    else if (FTBL.EV_GetShenmueFlag(37))
        FTBL.EV_stepSetFlags(37, value);
    else
        FTBL.EV_stepSetFlags(737, value);
}

void WbssAnimatedCloth(void *data) {
    Vector3 position = {0, 0, 0};
    Vector3i rotation;
    float movement;
    FTBL.GetCharaPosition(WBSS_CLOTH, 0xffffffff, &position, 0x40000000);
    wbssPreviousCloth.x -= position.x;
    wbssPreviousCloth.y -= position.y;
    wbssPreviousCloth.z -= position.z;
    movement = (__builtin_fabs(wbssPreviousCloth.x) + __builtin_fabs(wbssPreviousCloth.y)) + __builtin_fabs(wbssPreviousCloth.z);
    if (movement > 0.1f)
        movement = 0.1f;
    wbssPreviousCloth = position;
    wbssClothMotion *= 0.98f;
    if (wbssClothMotion < movement)
        wbssClothMotion = movement;
    wbssClothAngle0 = (int)((float)wbssClothAngle0 + (wbssClothMotion * 20000.0f + 3000.0f));
    wbssClothAngle1 = (int)((float)wbssClothAngle1 + (wbssClothMotion * 27000.0f + 3200.0f));
    wbssClothAngle2 = (int)((float)wbssClothAngle2 + (wbssClothMotion * 25000.0f + 3400.0f));
    wbssClothAngle3 = (int)((float)wbssClothAngle3 + (wbssClothMotion * 23000.0f + 3700.0f));
    FTBL.scenApplyPosOrRotToChildId(WBSS_CLOTH, 0x98, &position, &rotation, 2);
    rotation.x = (unsigned int)(FTBL.CalculateFixedSine(wbssClothAngle0) * (wbssClothMotion * 30000.0f + 200.0f));
    FTBL.scenApplyPosOrRotToChildId(WBSS_CLOTH, 0x98, &position, &rotation, 0);
    FTBL.scenApplyPosOrRotToChildId(WBSS_CLOTH, 0x99, &position, &rotation, 2);
    rotation.x = (unsigned int)(FTBL.CalculateFixedSine(wbssClothAngle1) * (wbssClothMotion * 30000.0f + 200.0f));
    FTBL.scenApplyPosOrRotToChildId(WBSS_CLOTH, 0x99, &position, &rotation, 0);
    FTBL.scenApplyPosOrRotToChildId(WBSS_CLOTH, 0x9a, &position, &rotation, 2);
    rotation.x = (unsigned int)(FTBL.CalculateFixedSine(wbssClothAngle2) * (wbssClothMotion * 30000.0f + 200.0f));
    FTBL.scenApplyPosOrRotToChildId(WBSS_CLOTH, 0x9a, &position, &rotation, 0);
    FTBL.scenApplyPosOrRotToChildId(WBSS_CLOTH, 0x9b, &position, &rotation, 2);
    rotation.x = (unsigned int)(FTBL.CalculateFixedSine(wbssClothAngle3) * (wbssClothMotion * 30000.0f + 200.0f));
    FTBL.scenApplyPosOrRotToChildId(WBSS_CLOTH, 0x9b, &position, &rotation, 0);
}

void WbssFace(void *data) {
    FTBL.DebugLogToFileRemoved("FACE CHANGE\n");
    FTBL.SetHighModelAndFaceFlagsForChara(FTBL.ctrlGetCharaByName(WBSS_RYO), 1, 10, 0.6f);
    FTBL.HLib_DestroyCurrentTask();
}

void WbssSuccessFirst(void *data) {
    FTBL.QueueExtraTelop("義", 99);
    FTBL.QueueExtraTelop("義", 1);
    FTBL.HLib_SetCurrentTaskTo(WbssSuccessSecond);
    FTBL.HLib_SetupTaskDelay(2);
}

void WbssSuccessSecond(void *data) {
    FTBL.EV_LoadCutsceneFromCurrentScene("0031A050");
    FTBL.EV_LoadAudio("0031A050", 0);
    FTBL.DebugLogToFileRemoved("packload..\n");
    InitializeSapAuthorEvent("0031", "SUS3", wbssExitCharacters, WbssStartExitAuthor);
}

void WbssStartExitAuthor(void *data) {
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    FTBL.EV_lightLoad(LIGHT_DEFAULT_DEFINITION);
#else
    FTBL.SetPlayerGameFlags(30, 0);
#endif
    FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    FTBL.EV_authSceneCtrl(-7);
    SelectSapAuthor(wbssExitAuthors, 1, WbssReturnToWarehouse, 0x180);
#else
    SelectSapAuthor(wbssExitAuthors, 1, WbssReturnToWarehouse, 0x1c0);
#endif
}

void WbssReturnToWarehouse(void *data) {
    WbssRecordStory(0);
    ReleaseSapAuthorEvent();
    WbssCleanup();
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, "SUS2", 0, 0);
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    FTBL.EV_scenQueueLoad(1, SHEN_NAME4('W', 'B', '0', '0'), 0);
#else
    FTBL.EV_scenQueueLoad(1, SHEN_NAME4('W', 'B', '0', '0'), 3);
#endif
}
