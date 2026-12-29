#include "s2/areas/area_kach.hpp"
#if defined(SHENMUE_EVENT_OVERLAY)
#if SHENMUE_KACH_PART == 0
#include "s2/areas/kach_tables.hpp"

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
#define KachContinueInvitation() KachChooseCashContinuation()
#else
#define KachContinueInvitation()                                                                                                                               \
    if (KachChooseCashContinuation())                                                                                                                          \
        KachWaitVoices(kachMainTask, 8, 0, 0);                                                                                                                 \
    else                                                                                                                                                       \
        KachWaitVoices(kachMainTask, 8, 0x20000000U, 0)
#endif

#define KachInviteAgain(won)                                                                                                                                   \
    {                                                                                                                                                          \
        switch ((int)FTBL.shenGetRandomInt32(3)) {                                                                                                             \
        case 0:                                                                                                                                                \
            KachAppendVoice(1, "035");                                                                                                                         \
            break;                                                                                                                                             \
        case 1:                                                                                                                                                \
            KachAppendVoice(1, "036");                                                                                                                         \
            break;                                                                                                                                             \
        case 2:                                                                                                                                                \
            KachAppendVoice(1, "037");                                                                                                                         \
            break;                                                                                                                                             \
        }                                                                                                                                                      \
        if ((int)FTBL.GetPlayerStat(2) > kachStartingCash) {                                                                                                   \
            if (FTBL.shenGetRandomInt32(2))                                                                                                                    \
                KachAppendVoice(1, won ? "038" : "042");                                                                                                       \
            else                                                                                                                                               \
                KachAppendVoice(1, won ? "039" : "043");                                                                                                       \
        }                                                                                                                                                      \
        if ((int)FTBL.GetPlayerStat(2) < kachStartingCash) {                                                                                                   \
            if (FTBL.shenGetRandomInt32(2))                                                                                                                    \
                KachAppendVoice(1, won ? "040" : "044");                                                                                                       \
            else                                                                                                                                               \
                KachAppendVoice(1, won ? "041" : "045");                                                                                                       \
        }                                                                                                                                                      \
        KachContinueInvitation();                                                                                                                              \
    }

Vector3 kachChoicePositions[4] = {{0.07f, 0.8f, 0.54f}, {0.08f, 0.8f, 0.77f}, {-0.04f, 0.8f, 0.67f}, {0.17f, 0.8f, 0.67f}};
KachNativeDealerEntry kachDealerEntries[5] = {{SHEN_NAME4('E', 'Y', 'R', '_'), 1384}, {SHEN_NAME4('K', 'D', '5', '_'), 1385},
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    {SHEN_NAME4('K', 'D', '3', '_'), 0}, {SHEN_NAME4('K', 'D', '4', '_'), 0}, {SHEN_NAME4('T', 'S', 'Y', '_'), 1376}};
#else
    {SHEN_NAME4('K', 'D', '3', '_'), 1449}, {SHEN_NAME4('K', 'D', '4', '_'), 1450}, {SHEN_NAME4('T', 'S', 'Y', '_'), 1376}};
#endif
shen_name kachAuthorCharacters[3] = {KACH_RYO, SHEN_NAME4('E', 'Y', 'R', '_'), 0xffffffffU};
unsigned int kachLastSelectionInput = 0;
int kachSelectionTimer = 0;

int kachMotionStyle __attribute__((section(".bss")));

int kachStartingCash;
int kachReserved;
HLibTask *kachMainTask;
KachNativeRuntime kachMachine;
EventReadCharactersWork *kachReadCharacters;

#else
int kachQueuedVoiceCount = 0;
char kachVoicePrefixes[4][16] __attribute__((section(".bss")));
char kachVoiceQueue[16][12] __attribute__((section(".bss")));
#endif
#else
#include "s2/areas/kach_tables.hpp"
#include "s2/areas/area_gambling.hpp"
#include "s2/area_event.hpp"
#include "s2/author.hpp"
#include "s2/blur_figure_pose.hpp"
#include "s2/camera.hpp"
#include "s2/character.hpp"
#include "s2/conversation.hpp"
#include "s2/event_characters.hpp"
#include "s2/event_gameplay_queued.hpp"
#include "s2/event_queued.hpp"
#include "s2/event_runtime.hpp"
#include "s2/game_runtime.hpp"
#include "s2/pak.hpp"
#include "s2/face.hpp"
#include "s2/hand.hpp"
#include "s2/help.hpp"
#include "s2/input.hpp"
#include "s2/load_title.hpp"
#include "s2/map_control.hpp"
#include "s2/motion_work.hpp"
#include "s2/motion.hpp"
#include "s2/npc.hpp"
#include "s2/npc_package.hpp"
#include "s2/player.hpp"
#include "s2/pause.hpp"
#include "s2/save.hpp"
#include "s2/scene_data.hpp"
#include "s2/screen_film.hpp"
#include "s2/sk_event.hpp"
#include "s2/sound_program.hpp"
#include "s2/ui.hpp"
#include <cmath>
#include <cstring>
namespace shenmue::s2 {
namespace {
constexpr shen_name taskName{SHEN_NAME(kach)}, eventName{SHEN_NAME(EVNT)}, ryo{SHEN_NAME(RYO_)}, base{SHEN_NAME(base)}, hand{SHEN_NAME(rhnd)},
    ball{SHEN_NAME(BALL)}, money{SHEN_NAME(KANE)}, dummy{SHEN_NAME(dumy)}, area{SHEN_NAME(area)};
KachRuntime machine;
HLib::Task *mainTask;
EventReadCharactersWork *readCharacters;
shen_name authorCharacters[]{ryo, SHEN_NAME(EYR_), shen_name{0xffffffffU}};
std::int32_t boardIndex, motionStyle, startingCash, selectionTimer, queuedVoiceCount;
char voicePrefixes[4][16], voiceQueue[16][12];
void ResetState() {
    machine.state = 0;
    machine.result = 0;
    machine.timer = 0;
}
void Next(HLib::TaskCallback callback) {
    HLib::SetCurrentTaskTo(callback);
}
void Camera(std::int32_t id, shen_name eye = base, shen_name target = base) {
    EventSetCamera request;
    request.cleanup = 0;
    request.camera = id;
    request.eye = eye;
    request.target = target;
    request.context = 0;
    request.angle = 0;
    request.delay = 0;
    EVT_AT_SetCam_Callback(&request);
    camCtrlDisableFilmBars();
}
void Place(shen_name character, shen_name parent, const Vector3 &position) {
    EventSetPosition request{0, character, parent, position, 0};
    EVT_AT_SetPosRot(&request);
}
void Turn(shen_name character, shen_name parent, float angle) {
    EventSetAngle request{0, character, parent, angle, 0};
    EVT_AT_SetAngY_Callback(&request);
}
void Rotate(shen_name character, shen_name parent, const Vector3i &angles) {
    EventSetRawAngle request{0, character, parent, angles, 0};
    EVT_AT_SetAng_Callback(&request);
}
void Motion(shen_name character, std::uint32_t animation, float speed = 1, std::uint32_t flags = 0x40000000U) {
    EventSetMotion request{0, character, animation, 0, speed, flags, 0};
    EVT_AT_SetMot_Callback(&request);
    (void)GetMotionFrameCount(static_cast<std::uint16_t>(animation));
}
void Face(FacialExpressionId expression) {
    SetHighModelAndFaceFlagsForChara(ctrlGetCharaByName(machine.dealer), expression, 16, 1);
}
void Pose(shen_name character, std::int32_t *commands, std::int16_t ticks) {
    ApplyCharacterHandPoseCommand(ctrlGetCharaByName(character), 0, reinterpret_cast<std::byte *>(commands), ticks);
}
void Help(std::uint32_t visible) {
    CheckHelpIcon(visible, 0, CheckHelpIconOp::Set);
}
void Append(std::int32_t speaker, const char *suffix) {
    char *const destination = voiceQueue[queuedVoiceCount];
    std::strcpy(destination, voicePrefixes[speaker]);
    std::strcat(destination, suffix);
    ++queuedVoiceCount;
}
void Immediate(const char *suffix) {
    char voice[64];
    std::strcpy(voice, voicePrefixes[1]);
    std::strcat(voice, suffix);
    EVT_AT_SetVoice(voice, 1, 0);
}
void WaitVoices(std::uint32_t flags) {
    HLib::Task *const task = HLib::EnqueueTaskWithParameter(KachVoiceWaitCallback, 6, 0x0b, sizeof(KachVoiceWaitWork), eventName);
    auto *const work = static_cast<KachVoiceWaitWork *>(HLib::GetTaskParameter(task));
    work->parent = mainTask;
    work->delay = 8;
    work->index = 0;
    work->flags = flags;
    voiceQueue[queuedVoiceCount][0] = 0;
    queuedVoiceCount = 0;
    if (work->parent)
        HLib::SetupTimedTask(work->parent, 0);
}
// @verified - p
std::uint32_t ChooseCashContinuation() {
    if (static_cast<std::int32_t>(GetPlayerStat(PlayerStatsId::Cash)) >= machine.minimumBet) {
        Next(KachSelectRuleCallback);
        return 0;
    }
    Next(KachNoMoneyCallback);
    return 1;
}
void ResetBall() {
    machine.ballPosition.y = 0.86300004f;
    machine.bowlOrigin.y = 0.75f;
    machine.bowlOrigin.x = 0;
    if (motionStyle == 2) {
        machine.ballPosition.x = -0.090000004f;
        machine.bowlOrigin.z = -0.1f;
        machine.ballPosition.z = -0.2f;
    } else {
        machine.ballPosition.x = -0.12f;
        machine.ballPosition.z = 0;
        machine.bowlOrigin.z = 0;
    }
    machine.ballVelocity.x = 0.1f;
    const float random = GetRandomNumberInRange(0.2f);
    machine.soundFlags = 0;
    machine.ballVelocity.z = -0.60000002f - random;
    machine.ballVelocity.y = (-0.60000002f - random) / -3;
    Vector3i rotation;
    GetScenarioCharacterEulerAngles(base, &rotation, EventTransformFlags::Local);
    (void)UpdateKachBall(&machine.ballPosition, &machine.ballVelocity, &machine.bowlOrigin, static_cast<std::uint16_t>(rotation.y));
    EV_AT_SetPos(ball, EventTransformFlags::AllAxes, {});
}
void InviteAgain(bool won) {
    const std::int32_t choice = shenGetRandomInt32(3);
    Append(1, choice == 0 ? "035" : choice == 1 ? "036" : "037");
    if (static_cast<std::int32_t>(GetPlayerStat(PlayerStatsId::Cash)) > startingCash)
        Append(1, shenGetRandomInt32(2) == 0 ? (won ? "039" : "043") : (won ? "038" : "042"));
    if (static_cast<std::int32_t>(GetPlayerStat(PlayerStatsId::Cash)) < startingCash)
        Append(1, shenGetRandomInt32(2) == 0 ? (won ? "041" : "045") : (won ? "040" : "044"));
    const std::uint32_t flags = ChooseCashContinuation() ? 0 : 0x20000000U;
    WaitVoices(flags);
}
} // namespace
#endif
// @verified - p
#if !defined(SHENMUE_EVENT_OVERLAY)
void InitKach() {
    motionStyle = 0;
    std::memset(&machine, 0, sizeof(machine));
    readCharacters = nullptr;
    std::memset(voicePrefixes, 0, sizeof(voicePrefixes));
    mainTask = nullptr;
    startingCash = 0;
    selectionTimer = 0;
    queuedVoiceCount = 0;
    std::memset(voiceQueue, 0, sizeof(voiceQueue));
}
#endif
// @verified - p
#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_KACH_PART == 0
#if defined(SHENMUE_EVENT_OVERLAY)
void QueueKach(int index) {
    HLibTask *task;
    FTBL.SetPlayerControlEnabled(0);
    FTBL.DebugLogToFileRemoved("==== KaChou-Fuu-GeTu ====\n");
    task = FTBL.HLib_EnqueueTaskWithoutParameter(KachInitializeCallback, 4, 13, SHEN_NAME4('k', 'a', 'c', 'h'));
    kachMainTask = task;
    kachMachine.state = 0;
    kachMachine.boardIndex = index;
    kachMachine.dealer = kachDealerEntries[index].character;
    kachAuthorCharacters[1] = kachMachine.dealer;
    kachReadCharacters = Queue_EVT_AT_ReadChr(task, kachAuthorCharacters);
    kachStartingCash = FTBL.GetPlayerStat(2);
    kachMachine.maximumBet = kowloonBS[kachMachine.boardIndex].secondDigits;
    kachMachine.minimumBet = kowloonBS[kachMachine.boardIndex].firstDigits;
    EventDebugRegister(3, KachExitCallback, 0, 999999);
}
#else
void QueueKach(std::uintptr_t argument) {
    SetPlayerControlEnabled(0);
    mainTask = HLib::EnqueueTaskWithoutParameter(KachInitializeCallback, 4, 0x0d, taskName.name);
    boardIndex = static_cast<std::int32_t>(argument);
    machine.state = 0;
    machine.dealer = kachDealers[boardIndex].character;
    authorCharacters[1] = machine.dealer;
    readCharacters = Queue_EVT_AT_ReadChr(mainTask, authorCharacters);
    startingCash = static_cast<std::int32_t>(GetPlayerStat(PlayerStatsId::Cash));
    machine.maximumBet = kowloonBS[boardIndex].secondDigits;
    machine.minimumBet = kowloonBS[boardIndex].firstDigits;
}
#endif
#endif
// @verified - p
#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_KACH_PART == 1
#if defined(SHENMUE_EVENT_OVERLAY)
void KachVoiceWaitCallback(void *data) {
    KachNativeVoiceWork *work = data;
    if (!FTBL.cvsHasValidConverseData(0)) {
        if (kachVoiceQueue[work->index][0]) {
            EVT_AT_SetVoice(kachVoiceQueue[work->index], work->delay);
            if (work->delay > 0)
                FTBL.HLib_SetupTaskDelay(work->delay);
            ++work->index;
            work->voiceFrames = 0;
            if (kachVoiceQueue[work->index][0] || !(work->flags & 0x20000000U))
                return;
        }
        if (work->parent)
            FTBL.HLib_ResolveDeferredCallback(work->parent);
        FTBL.HLib_DestroyCurrentTask();
    } else {
        if (work->voiceFrames++ > 600)
            FTBL.scenCvsCtrlFree(0);
        if ((work->flags & 0x40000000U) && FTBL.CheckMediatedDoublePress())
            FTBL.scenCvsCtrlFree(0);
    }
}
#else
void KachVoiceWaitCallback(void *parameter) {
    auto &work = *static_cast<KachVoiceWaitWork *>(parameter);
    if (cvsHasValidConverseData(nullptr)) {
        if (work.voiceFrames++ > 600)
            scenCvsCtrlFree(nullptr);
        if (((work.flags & 0x40000000U) && CheckMediatedDoublePress()) || HasPressedCancel())
            scenCvsCtrlFree(nullptr);
    } else {
        const char *const voice = voiceQueue[work.index];
        if (voice[0]) {
            EVT_AT_SetVoice(voice, 1, work.delay);
            if (work.delay > 0)
                HLib::SetupTaskDelay(static_cast<std::uint16_t>(work.delay));
            ++work.index;
            work.voiceFrames = 0;
            if (voiceQueue[work.index][0] || !(work.flags & 0x20000000U))
                return;
        }
        if (work.parent)
            HLib::ResolveDeferredCallback(work.parent);
        HLib::DestroyCurrentTask();
    }
}
#endif
#endif
// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY) && SHENMUE_KACH_PART == 1
void KachWaitVoices(HLibTask *parent, int delay, unsigned int flags, int taskDelay) {
    HLibTask *task = FTBL.HLib_EnqueueTaskWithParameter(KachVoiceWaitCallback, 6, 11, sizeof(KachNativeVoiceWork), SHEN_NAME4('E', 'V', 'N', 'T'));
    KachNativeVoiceWork *work;
    if (taskDelay > 0)
        FTBL.HLib_SetupTimedTask(task, taskDelay);
    work = FTBL.HLib_GetTaskParameter(task);
    work->delay = delay;
    work->flags = flags;
    work->parent = parent;
    work->index = 0;
    work->retained0c = 0;
    work->voiceFrames = 0;
    kachVoiceQueue[kachQueuedVoiceCount][0] = 0;
    kachQueuedVoiceCount = 0;
    if (work->parent)
        FTBL.HLib_SetupTimedTask(work->parent, 0);
}
void KachSetVoicePrefix(int speaker, const char *prefix) {
    strcpy(kachVoicePrefixes[speaker], prefix);
}
void KachAppendVoice(int speaker, const char *suffix) {
    strcpy(kachVoiceQueue[kachQueuedVoiceCount], kachVoicePrefixes[speaker]);
    strcat(kachVoiceQueue[kachQueuedVoiceCount], suffix);
    ++kachQueuedVoiceCount;
}
void KachPlayVoiceNow(int speaker, const char *suffix, int delay) {
    char voice[64];
    strcpy(voice, kachVoicePrefixes[speaker]);
    strcat(voice, suffix);
    EVT_AT_SetVoice(voice, delay);
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_KACH_PART == 0
#if defined(SHENMUE_EVENT_OVERLAY)
void KachInitializeCallback(void *data) {
    FTBL.EV_pakUtils(PAK_TASK, PAK_SET_CURRENT_NAMED, "KACH", 0, 0);
    FTBL.EV_pakUtils(PAK_TASK, PAK_LOAD_NAMED, "KACH", 0, 0);
    FTBL.EV_EventSetUpHelpIcon_0(118, 0);
    FTBL.CheckHelpIcon(1, 0, 0);
    FTBL.EV_SetNewSceneIndex();
    FTBL.EV_LoadCutsceneFromCurrentScene("0292E000");
    FTBL.EV_LoadAudio("0292E000", 0);
    FTBL.EV_spmBeginSampleExecute(0);
    FTBL.EV_FreeAuthorPak(1, "0292");
    EVT_AT_SetPos(KACH_BASE, 0xffffffffU, kowloonBS[kachMachine.boardIndex].position.x, kowloonBS[kachMachine.boardIndex].position.y,
        kowloonBS[kachMachine.boardIndex].position.z, 0);
    EVT_AT_SetAngY(KACH_BASE, 0xffffffffU, kowloonBS[kachMachine.boardIndex].angleY, 0);
    FTBL.npcSetAreaName(KACH_AREA, &kowloonBS[kachMachine.boardIndex].position, 2.0f, 1);
    {
        Vector3 scale = {0.5f, 0.5f, 0.5f};
        FTBL.mtwkSetMotionworkScale3(KACH_BALL, &scale);
    }
    FTBL.SetCharacterAlpha(FTBL.ctrlGetCharaByName(KACH_HAND), 0.4f);
    FTBL.AT_SetLocalBaseChara(KACH_BALL, KACH_BASE);
    FTBL.AT_SetLocalBaseChara(KACH_HAND, KACH_BASE);
    FTBL.SetScenarioCharacterDrawControl(KACH_BALL, 2, 0, 0.0f);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    EVT_AT_CharaDisp(KACH_BALL, 0, 1);
#endif
    EVT_AT_SetPos(KACH_DUMMY, KACH_BASE, 0, 0, 0.85f, 0);
    EVT_AT_SetAngY(KACH_DUMMY, KACH_BASE, 0, 0);
    EVT_AT_SetPos(KACH_HAND, KACH_BASE, 0.31f, 0.85f, 0.3f, 0);
    EVT_AT_SetAng(KACH_HAND, KACH_BASE, 180, 180, 247.5f, 0);
    if (FTBL.GetMotionRigBoneId(FTBL.scenFindMotionwork(kachMachine.dealer)) == 6)
        kachMotionStyle = 0;
    else if (FTBL.GetMotionRigBoneId(FTBL.scenFindMotionwork(kachMachine.dealer)) == 5)
        kachMotionStyle = 2;
    else
        kachMotionStyle = 1;
    FTBL.GetCharacterFaceCacheIndex(FTBL.ctrlGetCharaByName(kachMachine.dealer));
    FTBL.SelectCharacterFacialNode(FTBL.ctrlGetCharaByName(kachMachine.dealer), 1);
    FTBL.LoadBlurModelForCharacter_0(kachMachine.dealer, 0, 0.3f);
    FTBL.SetLowQualityHands(FTBL.ctrlGetCharaByName(KACH_HAND));
    FTBL.SetLowQualityHands(FTBL.ctrlGetCharaByName(kachMachine.dealer));
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(KACH_HAND), 1, 0, 0);
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(kachMachine.dealer), 1, 0, 0);
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(kachMachine.dealer), 1, 1, 0);
    KachResetBall();
    FTBL.EV_NPC_NewLoadSw_0(1);
    KachSetVoicePrefix(0, "0292A");
    switch (kachMachine.dealer) {
    case SHEN_NAME4('T', 'S', 'Y', '_'):
        KachSetVoicePrefix(1, "0292B");
        break;
    case SHEN_NAME4('E', 'Y', 'R', '_'):
        KachSetVoicePrefix(1, "0292C");
        break;
    case SHEN_NAME4('K', 'D', '3', '_'):
        KachSetVoicePrefix(1, "0292D");
        break;
    case SHEN_NAME4('K', 'D', '4', '_'):
        KachSetVoicePrefix(1, "0292E");
        break;
    case SHEN_NAME4('K', 'D', '5', '_'):
        KachSetVoicePrefix(1, "0292F");
        break;
    }
    KachNextCallback(KachGreetingCallback);
    QueueSkNpcWait(kachMainTask);
}
#else
void KachInitializeCallback(void *) {
    SetLoadingDrawFlags(3);
    EV_pakUtils(PakCategory::Task, PakTaskOp::SetCurrentNamed, reinterpret_cast<std::uintptr_t>("KACH"), 0);
    EV_pakUtils(PakCategory::Task, PakTaskOp::LoadNamed, reinterpret_cast<std::uintptr_t>("KACH"), 0);
    EV_EventSetUpHelpIcon_0(0x76, 0);
    Help(1);
    EV_SetNewSceneIndex();
    EV_LoadCutsceneFromCurrentScene("0292E000");
    EV_LoadAudio("0292E000", 0);
    EV_spmBeginSampleExecute();
    EV_FreeAuthorPak(1, "0292");
    Place(base, shen_name{0xffffffffU}, kowloonBS[boardIndex].position);
    Turn(base, shen_name{0xffffffffU}, kowloonBS[boardIndex].angleY);
    npcSetAreaName(area, &kowloonBS[boardIndex].position, 2, 1);
    const Vector3 scale{0.5f, 0.5f, 0.5f};
    mtwkSetMotionworkScale3(ball, &scale);
    modelSetCharaAlpha(ctrlGetCharaByName(hand), 0.40000001f);
    AT_SetLocalBaseChara(ball, base);
    AT_SetLocalBaseChara(hand, base);
    SetScenarioCharacterDrawControl(ball, 2, 0);
    EV_DisableCharacterDisplay(ball);
    Place(dummy, base, {0, 0, 0.85000002f});
    Turn(dummy, base, 0);
    Place(hand, base, {0.31f, 0.85000002f, 0.30000001f});
    Rotate(hand, base, {32768, 32768, 45056});
    if (mtwkGetRigBoneId(scenFindMotionwork(machine.dealer)) == 6)
        motionStyle = 0;
    else
        motionStyle = (mtwkGetRigBoneId(scenFindMotionwork(machine.dealer)) == 5) + 1;
    (void)FindMotionWork(ctrlGetCharaByName(machine.dealer));
    SetFaceFlagsForChara_0(ctrlGetCharaByName(machine.dealer), FacialNodeReplacement);
    LoadBlurModelForCharacter(machine.dealer, nullptr, 0);
    SetLowQualityHands(ctrlGetCharaByName(hand));
    SetLowQualityHands(ctrlGetCharaByName(machine.dealer));
    SetHighModelXYZ(ctrlGetCharaByName(hand), 1, 0, 0);
    SetHighModelXYZ(ctrlGetCharaByName(machine.dealer), 1, 0, 0);
    SetHighModelXYZ(ctrlGetCharaByName(machine.dealer), 1, 1, 0);
    ResetBall();
    EV_NPC_NewLoadSw(1);
    std::strcpy(voicePrefixes[0], "0292A");
    switch (machine.dealer.name) {
    case SHEN_NAME(KD3_):
        std::strcpy(voicePrefixes[1], "0292D");
        break;
    case SHEN_NAME(KD4_):
        std::strcpy(voicePrefixes[1], "0292E");
        break;
    case SHEN_NAME(KD5_):
        std::strcpy(voicePrefixes[1], "0292F");
        break;
    case SHEN_NAME(EYR_):
        std::strcpy(voicePrefixes[1], "0292C");
        break;
    case SHEN_NAME(TSY_):
        std::strcpy(voicePrefixes[1], "0292B");
        break;
    default:
        break;
    }
    ResetState();
    Next(KachPostLoadCallback);
    QueueSkNpcWait(mainTask);
}
#endif
#endif
// @verified - p
#if !defined(SHENMUE_EVENT_OVERLAY)
void KachPostLoadCallback(void *) {
    ResetState();
    Next(KachGreetingCallback);
    RetireLoadingDraw();
}
#endif
// @verified - p
#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_KACH_PART == 0
#if defined(SHENMUE_EVENT_OVERLAY)
void KachGreetingCallback(void *data) {
    FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
    EVT_AT_SetPos(KACH_RYO, KACH_BASE, 0, 0, 1.9f, 0);
    EVT_AT_SetAngY(KACH_RYO, KACH_BASE, 0, 0);
    EVT_AT_SetPos(kachMachine.dealer, KACH_BASE, 0, 0, -0.7f, 0);
    EVT_AT_SetAngY(kachMachine.dealer, KACH_BASE, 180, 0);
    EVT_AT_SetMot(KACH_RYO, 0xf002, 0, 1.0f, 0x40000000U, 0);
    EVT_AT_SetMot(kachMachine.dealer, kachIdleMotions[kachMotionStyle], 0, 1.0f, 0x50000000U, 0);
    EVT_AT_SetPoint(kachMachine.dealer, KACH_RYO, 5, 2, 0, 2, 0, 0x20000000U);
    EVT_AT_SetCam(1001, kachMachine.dealer, kachMachine.dealer, 0, 0, 1);
    switch ((int)FTBL.shenGetRandomInt32(3)) {
    case 0:
        KachAppendVoice(1, "001");
        break;
    case 1:
        KachAppendVoice(1, "002");
        break;
    case 2:
        KachAppendVoice(1, "003");
        break;
    }
    KachChooseCashContinuation();
    KachWaitVoices(kachMainTask, 8, 0, 0);
}
#else
void KachGreetingCallback(void *) {
    SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
    Place(ryo, base, {0, 0, 1.9f});
    Turn(ryo, base, 0);
    Place(machine.dealer, base, {0, 0, -0.69999999f});
    Turn(machine.dealer, base, 180);
    Motion(ryo, 0xf002);
    Motion(machine.dealer, kachIdleMotions[motionStyle], 1, 0x50000000);
    HLib::Task *const task = HLib::EnqueueTaskWithParameter(EVT_AT_SetPoint_Callback, 6, 0x0b, sizeof(EventSetPoint), eventName);
    RegisterEventTask(task);
    auto *const point = static_cast<EventSetPoint *>(HLib::GetTaskParameter(task));
    point->character = machine.dealer;
    point->target = ryo;
    point->targetBone = 5;
    point->trackingMode = 2;
    point->positionMode = 0;
    point->duration = 0;
    point->flags = 0x20000000;
    point->frame = 0;
    point->cleanup = 1;
    point->delay = 2;
    HLib::Task *const cameraTask = HLib::EnqueueTaskWithParameter(EVT_AT_SetCam_Callback, 6, 0x0b, sizeof(EventSetCamera), eventName);
    RegisterEventTask(cameraTask);
    auto *const camera = static_cast<EventSetCamera *>(HLib::GetTaskParameter(cameraTask));
    camera->cleanup = 1;
    camera->camera = 1001;
    camera->eye = machine.dealer;
    camera->target = machine.dealer;
    camera->context = 0;
    std::memset(camera->reserved11, 0, sizeof(camera->reserved11));
    camera->delay = 1;
    const std::int32_t choice = shenGetRandomInt32(3);
    Append(1, choice == 0 ? "001" : choice == 1 ? "002" : "003");
    (void)ChooseCashContinuation();
    WaitVoices(0);
}
#endif
#endif
// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY) && SHENMUE_KACH_PART == 0
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
void KachChooseCashContinuation(void) {
    if ((int)FTBL.GetPlayerStat(2) < kachMachine.minimumBet)
        FTBL.HLib_SetCurrentTaskTo(KachQuitCallback);
    else
        FTBL.HLib_SetCurrentTaskTo(KachSelectRuleCallback);
}
#else
int KachChooseCashContinuation(void) {
    if ((int)FTBL.GetPlayerStat(2) >= kachMachine.minimumBet) {
        FTBL.HLib_SetCurrentTaskTo(KachSelectRuleCallback);
        return 0;
    }
    FTBL.HLib_SetCurrentTaskTo(KachNoMoneyCallback);
    return 1;
}
#endif
int KachCheckSleep(void) {
    int result = 0;
    if (!FTBL.shenGetMinutesUntilNextFrameMinute()) {
        FTBL.HLib_SetCurrentTaskTo(KachSleepCallback);
        result = 1;
    }
    return result;
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_KACH_PART == 0
#if defined(SHENMUE_EVENT_OVERLAY)
void KachSelectRuleCallback(void *data) {
    switch (kachMachine.state) {
    case 0:
        EVT_AT_SetCam(1102, KACH_BASE, KACH_BASE, 0, 0, 0);
        EVT_AT_SetPosAng(KACH_RYO, KACH_BASE, 0, 1.2f, 0, 0);
        EVT_AT_SetPos(kachMachine.dealer, KACH_BASE, 0, 0, -0.7f, 0);
        EVT_AT_SetAngY(kachMachine.dealer, KACH_BASE, 180, 0);
        EVT_AT_SetMot(KACH_RYO, 0xf002, 0, 1.0f, 0x40000000U, 0);
        EVT_AT_SetMot(kachMachine.dealer, kachIdleMotions[kachMotionStyle], 0, 1.0f, 0x50000000U, 0);
        EVT_AT_SetFaceLooks(kachMachine.dealer, 0, 16, 1.0f, 0);
        EVT_AT_SetPoint(KACH_RYO, kachMachine.dealer, 5, 3, 0, 0, 0, 0x20000000U);
        EVT_AT_SetPoint(kachMachine.dealer, KACH_RYO, 5, 3, 0, 0, 0, 0x20000000U);
        QueueSkChoiceWait(kachMainTask, 65535, 36, 369, KACH_CANCEL_ICON, 154, 32767, 0);
        ++kachMachine.state;
        break;
    case 1: {
        int choice = FTBL.shenGetCtrlSpeakIconFlag();
        if (choice == 36)
            KachNextCallback(KachAcceptRulesCallback);
        else if (choice == 369)
            KachNextCallback(KachExplainRulesCallback);
        else
            KachNextCallback(KachQuitCallback);
        kachMachine.state = 0;
    } break;
    }
}
#else
void KachSelectRuleCallback(void *) {
    if (!machine.state) {
        Camera(1102);
        EventSetPositionAngle request{0, ryo, base, {0, 0, 1.2f}, 0, 0};
        EVT_AT_SetPosAng_Callback(&request);
        Place(machine.dealer, base, {0, 0, -0.69999999f});
        Turn(machine.dealer, base, 180);
        Motion(ryo, 0xf002);
        Motion(machine.dealer, kachIdleMotions[motionStyle], 1, 0x50000000);
        Face(Normal);
        EVT_AT_SetPoint(ryo, machine.dealer, 5, 3, 0, 0, 0, 0x20000000);
        EVT_AT_SetPoint(machine.dealer, ryo, 5, 3, 0, 0, 0, 0x20000000);
        HLib::Task *const task = HLib::EnqueueTaskWithParameter(SkChoiceWaitCallback, 6, 0x0b, sizeof(SkChoiceWaitWork), eventName);
        auto *const work = static_cast<SkChoiceWaitWork *>(HLib::GetTaskParameter(task));
        EV_SetAuthorActiveTo(0);
        work->self = task;
        work->parent = mainTask;
        work->choices[0] = -1;
        work->choices[1] = 36;
        work->choices[2] = 369;
        work->choices[3] = 34;
        work->timeout = 0x7fff;
        work->reserved1a = 0;
        work->defaultChoice = 154;
        work->phase = 0;
        HLib::SetupTimedTask(mainTask, 0);
        ++machine.state;
    } else if (machine.state == 1) {
        const auto choice = shenGetCtrlSpeakIconFlag();
        ResetState();
        Next(choice == 36 ? KachAcceptRulesCallback : choice == 369 ? KachExplainRulesCallback : KachQuitCallback);
        machine.state = 0;
    }
}
#endif
#endif
// @verified - p
#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_KACH_PART == 0
#if defined(SHENMUE_EVENT_OVERLAY)
void KachAcceptRulesCallback(void *data) {
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.EV_SetPlayerFlag(12, kachDealerEntries[kachMachine.boardIndex].playedFlag, 1);
#endif
    EVT_AT_SetCam(1103, KACH_RYO, KACH_RYO, 0, 0, 0);
    if (FTBL.shenGetRandomInt32(2))
        KachAppendVoice(0, "001");
    else
        KachAppendVoice(0, "002");
    KachAppendVoice(1, "004");
    KachAppendVoice(1, "005");
    KachNextCallback(KachBetCallback);
    KachWaitVoices(kachMainTask, 8, 0, 0);
}
#else
void KachAcceptRulesCallback(void *) {
    Camera(1103, ryo, ryo);
    Append(0, shenGetRandomInt32(2) == 0 ? "002" : "001");
    Append(1, "004");
    Append(1, "005");
    ResetState();
    Next(KachBetCallback);
    WaitVoices(0);
}
#endif
#endif
// @verified - p
#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_KACH_PART == 0
#if defined(SHENMUE_EVENT_OVERLAY)
void KachQuitCallback(void *data) {
    EVT_AT_SetCam(1103, KACH_RYO, KACH_RYO, 0, 0, 0);
    EVT_AT_SetFaceLooks(kachMachine.dealer, 0, 16, 1.0f, 0);
    if (FTBL.shenGetRandomInt32(2))
        KachAppendVoice(0, "010");
    else
        KachAppendVoice(0, "011");
    KachAppendVoice(1, "046");
    KachNextCallback(KachExitCallback);
    KachWaitVoices(kachMainTask, 8, 0, 0);
}
#else
void KachQuitCallback(void *) {
    Camera(1103, ryo, ryo);
    Face(Normal);
    Append(0, shenGetRandomInt32(2) == 0 ? "011" : "010");
    Append(1, "046");
    ResetState();
    Next(KachExitCallback);
    WaitVoices(0);
}
#endif
#endif
// @verified - p
#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_KACH_PART == 0
#if defined(SHENMUE_EVENT_OVERLAY)
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
void KachNoMoneyCallback(void *data) {
    EVT_AT_SetCam(1103, KACH_RYO, KACH_RYO, 0, 0, 0);
    EVT_AT_SetFaceLooks(kachMachine.dealer, 0, 16, 1.0f, 0);
    KachAppendVoice(0, "004");
    KachAppendVoice(1, "010");
    KachNextCallback(KachExitCallback);
    KachWaitVoices(kachMainTask, 8, 0, 0);
}
#endif
#else
void KachNoMoneyCallback(void *) {
    Camera(1103, ryo, ryo);
    Face(Normal);
    Append(0, "004");
    Append(1, "010");
    ResetState();
    Next(KachExitCallback);
    WaitVoices(0);
}
#endif
#endif
// @verified - p
#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_KACH_PART == 0
#if defined(SHENMUE_EVENT_OVERLAY)
void KachExplainRulesCallback(void *data) {
    switch (kachMachine.state) {
    case 0:
        EVT_AT_SetCam(1103, KACH_RYO, KACH_RYO, 0, 0, 0);
        KachAppendVoice(0, "003");
        ++kachMachine.state;
        KachWaitVoices(kachMainTask, 8, 0, 0);
        break;
    case 1:
        if (kachMotionStyle == 2)
            EVT_AT_SetCam(5021, KACH_BASE, KACH_BASE, 0, 0, 0);
        else
            EVT_AT_SetCam(1021, KACH_BASE, KACH_BASE, 0, 0, 0);
        KachAppendVoice(1, "006");
        KachAppendVoice(1, "007");
        KachAppendVoice(1, "008");
        KachAppendVoice(1, "009");
        kachMachine.state = 0;
        if (!KachCheckSleep()) {
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            KachChooseCashContinuation();
            KachWaitVoices(kachMainTask, 8, 0x20000000U, 0);
        } else {
            KachWaitVoices(kachMainTask, 8, 0x20000000U, 0);
#else
            if (KachChooseCashContinuation())
                KachWaitVoices(kachMainTask, 8, 0, 0);
            else
                KachWaitVoices(kachMainTask, 8, 0x20000000U, 0);
        } else {
            KachWaitVoices(kachMainTask, 8, 0, 0);
#endif
        }
        break;
    }
}
#else
void KachExplainRulesCallback(void *) {
    if (!machine.state) {
        Camera(1103, ryo, ryo);
        Append(0, "003");
        ++machine.state;
        WaitVoices(0);
    } else if (machine.state == 1) {
        Camera(motionStyle == 2 ? 5021 : 1021);
        Append(1, "006");
        Append(1, "007");
        Append(1, "008");
        Append(1, "009");
        machine.state = 0;
        if (!shenGetMinutesUntilNextFrameMinute()) {
            Next(KachSleepCallback);
            WaitVoices(0);
        } else
            WaitVoices(ChooseCashContinuation() ? 0 : 0x20000000U);
    }
}
#endif
#endif
// @verified - p
#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_KACH_PART == 0
#if defined(SHENMUE_EVENT_OVERLAY)
void KachSleepCallback(void *data) {
    EVT_AT_SetFaceLooks(kachMachine.dealer, 0, 16, 1.0f, 0);
    EVT_AT_SetCam(1104, KACH_BASE, KACH_BASE, 0, 0, 0);
    {
        const unsigned int *animation = &kachSleepMotions[kachMotionStyle];
        EVT_AT_SetMot(kachMachine.dealer, *animation, 0, 1.0f, 0x40000000U, 0);
    }
    KachAppendVoice(1, "047");
    KachAppendVoice(0, "012");
    KachAppendVoice(1, "048");
    FTBL.HLib_SetCurrentTaskTo(KachExitCallback);
    KachWaitVoices(kachMainTask, 8, 0, 0);
}
#else
void KachSleepCallback(void *) {
    Face(Normal);
    Camera(1104);
    Motion(machine.dealer, kachSleepMotions[motionStyle]);
    Append(1, "047");
    Append(0, "012");
    Append(1, "048");
    Next(KachExitCallback);
    WaitVoices(0);
}
#endif
#endif
// @verified - p
#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_KACH_PART == 0
#if defined(SHENMUE_EVENT_OVERLAY)
void KachBetCallback(void *data) {
    switch (kachMachine.state) {
    case 0:
        EVT_AT_SetCam(1100, KACH_BASE, KACH_BASE, 0, 0, 0);
        QueueSkMoneyIconWait(kachMainTask, (short)kachMachine.maximumBet, (short)kachMachine.minimumBet, 0);
        EVT_AT_SetMot(kachMachine.dealer, kachIdleMotions[kachMotionStyle], 0, 1.0f, 0x50000000U, 0);
        EVT_AT_SetPoint(KACH_RYO, kachMachine.dealer, 5, 3, 0, 0, 0, 0x20000000U);
        ++kachMachine.state;
        break;
    case 1:
        kachMachine.bet = FTBL.GetNumBet();
        if (kachMachine.bet > 0) {
            FTBL.SetPlayerStat(2, FTBL.GetPlayerStat(2) - kachMachine.bet);
            if (FTBL.shenGetRandomInt32(2))
                KachAppendVoice(1, "011");
            else
                KachAppendVoice(1, "012");
            KachNextCallback(KachSelectPointCallback);
            KachWaitVoices(kachMainTask, 8, 0x20000000U, 0);
        } else {
            KachNextCallback(KachQuitCallback);
        }
        break;
    }
}
#else
void KachBetCallback(void *) {
    if (!machine.state) {
        Camera(1100);
        QueueSkMoneyIconWait(mainTask, static_cast<std::int16_t>(machine.maximumBet), static_cast<std::int16_t>(machine.minimumBet));
        EVT_AT_SetMot(machine.dealer, kachIdleMotions[motionStyle], 0, 1, 0x50000000, 0);
        EVT_AT_SetPoint(ryo, machine.dealer, 5, 3, 0, 0, 0, 0x20000000);
        ++machine.state;
    } else if (machine.state == 1) {
        machine.bet = GetNumBet();
        if (machine.bet <= 0) {
            ResetState();
            Next(KachQuitCallback);
        } else {
            SetPlayerStat(PlayerStatsId::Cash, static_cast<std::uint32_t>(GetPlayerStat(PlayerStatsId::Cash) - machine.bet));
            Append(1, shenGetRandomInt32(2) == 0 ? "012" : "011");
            ResetState();
            Next(KachSelectPointCallback);
            WaitVoices(0x20000000);
        }
    }
}
#endif
#endif
// @verified - p
#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_KACH_PART == 0
#if defined(SHENMUE_EVENT_OVERLAY)
void KachSelectPointCallback(void *data) {
    int neighbours[4][8] = {{0, 0, 2, 2, 1, 3, 3, 0}, {0, 2, 2, 1, 1, 1, 3, 3}, {0, 2, 2, 2, 1, 1, 3, 0}, {0, 0, 2, 1, 1, 3, 3, 3}};
    switch (kachMachine.state) {
    case 0:
        kachSelectionTimer = 0;
        Queue_EVT_AT_CtrlHandUp_1(KACH_HAND, 0, (void *)kachSelectHandPose, 0, 0);
        EVT_AT_SetCam(1020, KACH_BASE, KACH_BASE, 0, 0, 0);
        kachMachine.selection = 0;
        kachMachine.handPosition.x = kachChoicePositions[kachMachine.selection].x;
        kachMachine.handPosition.y = kachChoicePositions[kachMachine.selection].y;
        kachMachine.handPosition.z = kachChoicePositions[kachMachine.selection].z;
        kachMachine.handTarget.x = 0;
        kachMachine.handTarget.y = 0;
        kachMachine.handTarget.z = 0;
        FTBL.EV_EnableCharacterDisplay(KACH_HAND);
        FTBL.EV_EnableCharacterDisplay(KACH_MONEY);
        FTBL.CheckHelpIcon(0, 0, 0);
        FTBL.CheckHelpIcon(32, 0, 0);
        FTBL.AT_SetLocalBaseChara(KACH_MONEY, KACH_HAND);
        EVT_AT_SetPos(KACH_MONEY, KACH_HAND, 0.2f, -0.18f, -0.5f, 0);
        EVT_AT_SetAng(KACH_MONEY, KACH_HAND, 22.5f, 0, 112.5f, 0);
        FTBL.EV_AT_SetPos(KACH_HAND, 0x38000000U, &kachMachine.handPosition);
        EVT_AT_SetAng(KACH_HAND, KACH_BASE, 180, 180, 247.5f, 0);
        ++kachMachine.state;
        break;
    case 1: {
        int nearest = 0, i;
        float closest = 1000.0f;
        int pressed;
        FTBL.GetBattleDataConfig(0, SHEN_NAME4('B', 'T', 'B', 'A'));
        if (kachSelectionTimer++ > 10800) {
            FTBL.CheckHelpIcon(0, 0, 0);
            KachAppendVoice(0, "011");
            EVT_AT_CharaDisp(KACH_RYO, 0, 0);
            EVT_AT_StartMoneyCount(kachMachine.bet, 40);
            FTBL.HLib_SetCurrentTaskTo(KachExitCallback);
            KachWaitVoices(kachMainTask, 8, 0, 0);
            break;
        }
        for (i = 0; i < 4; ++i) {
            float distance = FTBL.CalculatePlanarDistanceBetweenPoints(&kachMachine.handPosition, &kachChoicePositions[i]);
            if (closest > distance) {
                closest = distance;
                nearest = i;
            }
        }
        pressed = FTBL.GetCurrentControlInput(7);
        switch (pressed) {
        case 0x1000:
            kachMachine.selection = neighbours[nearest][0];
            break;
        case 0x5000:
            kachMachine.selection = neighbours[nearest][1];
            break;
        case 0x4000:
            kachMachine.selection = neighbours[nearest][2];
            break;
        case 0x6000:
            kachMachine.selection = neighbours[nearest][3];
            break;
        case 0x2000:
            kachMachine.selection = neighbours[nearest][4];
            break;
        case 0xa000:
            kachMachine.selection = neighbours[nearest][5];
            break;
        case 0x8000:
            kachMachine.selection = neighbours[nearest][6];
            break;
        case 0x9000:
            kachMachine.selection = neighbours[nearest][7];
            break;
        }
        if (pressed)
            kachLastSelectionInput = pressed;
        kachMachine.handTarget.x = kachChoicePositions[kachMachine.selection].x;
        kachMachine.handTarget.y = kachChoicePositions[kachMachine.selection].y;
        kachMachine.handTarget.z = kachChoicePositions[kachMachine.selection].z;
        kachMachine.handPosition.x = kachMachine.handTarget.x * 0.2f + kachMachine.handPosition.x * 0.8f;
        kachMachine.handPosition.y = kachMachine.handTarget.y * 0.2f + kachMachine.handPosition.y * 0.8f;
        kachMachine.handPosition.z = kachMachine.handTarget.z * 0.2f + kachMachine.handPosition.z * 0.8f;
        FTBL.EV_AT_SetPos(KACH_HAND, 0x38000000U, &kachMachine.handPosition);
        EVT_AT_SetAng(KACH_HAND, KACH_BASE, 180, 180, 247.5f, 0);
        if ((pressed & 0x400) && FTBL.GetEuclideanDistance(&kachMachine.handPosition, &kachChoicePositions[kachMachine.selection]) < 0.01f) {
            HLibTask *task;
            FTBL.CheckHelpIcon(0, 0, 0);
            FTBL.CheckHelpIcon(1, 0, 0);
            Queue_EVT_AT_CtrlHandUp_1(KACH_HAND, 0, (void *)kachReleaseCoinPose, 4, 0);
            task = FTBL.HLib_EnqueueTaskWithoutParameter(KachFallMoneyCallback, 4, 11, SHEN_NAME4('m', 'o', 'n', 'y'));
            FTBL.HLib_SetupTimedTask(task, 4);
            FTBL.AT_SetLocalBaseChara(KACH_MONEY, 0xffffffffU);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            if (FTBL.shenGetRandomInt32(2))
                KachPlayVoiceNow(0, "008", 0);
            else
                KachPlayVoiceNow(0, "009", 0);
            KachAssignCallback(KachThrowCallback, 60);
#else
            if (FTBL.shenGetRandomInt32(2))
                KachAppendVoice(0, "008");
            else
                KachAppendVoice(0, "009");
            KachNextCallback(KachThrowCallback);
            KachWaitVoices(kachMainTask, 8, 0, 0);
#endif
        }
    } break;
    }
}
#else
void KachSelectPointCallback(void *) {
    if (!machine.state) {
        selectionTimer = 0;
        Pose(hand, kachSelectHandPose, 0);
        Camera(1020);
        machine.handPosition = kachChoicePositions[0];
        machine.selection = 0;
        machine.handTarget = {};
        EV_EnableCharacterDisplay(hand);
        EV_EnableCharacterDisplay(money);
        Help(0);
        Help(32);
        AT_SetLocalBaseChara(money, hand);
        Place(money, hand, {0.2f, -0.18f, -0.5f});
        Rotate(money, hand, {4096, 0, 20480});
        EV_AT_SetPos(hand, EventTransformFlags::AllAxes, machine.handPosition);
        Rotate(hand, base, {32768, 32768, 45056});
        ++machine.state;
        return;
    }
    if (machine.state != 1)
        return;
    GetBattleDataConfig(0, SHEN_NAME(BTBA));
    if (selectionTimer++ > 10800) {
        Help(0);
        Append(0, "011");
        EV_EnableCharacterDisplay(ryo);
        HLib::Task *const task = HLib::EnqueueTaskWithParameter(EVT_AT_StartMoneyCount_Callback, 6, 0x0b, sizeof(EventMoneyCount), eventName);
        RegisterEventTask(task);
        *static_cast<EventMoneyCount *>(HLib::GetTaskParameter(task)) = {1, static_cast<std::uint32_t>(machine.bet), 40};
        Next(KachExitCallback);
        WaitVoices(0);
        return;
    }
    std::int32_t nearest = 0;
    float closest = 1000;
    for (std::int32_t i = 0; i < 4; ++i) {
        const auto &p = kachChoicePositions[i];
        const float x = machine.handPosition.x - p.x, y = machine.handPosition.y - p.y, z = machine.handPosition.z - p.z;
        const float distance = x * x + y * y + z * z;
        if (closest > distance) {
            closest = distance;
            nearest = i;
        }
    }
    const auto pressed = static_cast<std::uint16_t>(GetCurrentControlInput(INPUT_NEW_PRESSES));
    std::int32_t direction = -1;
    switch (pressed) {
    case 0x1000:
        direction = 0;
        break;
    case 0x5000:
        direction = 1;
        break;
    case 0x4000:
        direction = 2;
        break;
    case 0x6000:
        direction = 3;
        break;
    case 0x2000:
        direction = 4;
        break;
    case 0xa000:
        direction = 5;
        break;
    case 0x8000:
        direction = 6;
        break;
    case 0x9000:
        direction = 7;
        break;
    default:
        break;
    }
    if (direction >= 0) {
        machine.selection = kachNeighbours[nearest][direction];
        const char *const label = kachChoiceLabels[machine.selection];
        if (label) {
            ctrlStopSubtitles();
            const auto *const control = static_cast<const MapControlData *>(HLib::GetTaskParameter(g_mapControlTask));
            SCEN_ShowEventMessage(control->scenarioTask, 0, label);
        }
    }
    machine.handTarget = kachChoicePositions[machine.selection];
    machine.handPosition.x = machine.handTarget.x * 0.2f + machine.handPosition.x * 0.80000001f;
    machine.handPosition.y = machine.handTarget.y * 0.2f + machine.handPosition.y * 0.80000001f;
    machine.handPosition.z = machine.handTarget.z * 0.2f + machine.handPosition.z * 0.80000001f;
    EV_AT_SetPos(hand, EventTransformFlags::AllAxes, machine.handPosition);
    Rotate(hand, base, {32768, 32768, 45056});
    const float x = machine.handPosition.x - machine.handTarget.x, y = machine.handPosition.y - machine.handTarget.y,
                z = machine.handPosition.z - machine.handTarget.z;
    if ((pressed & 0x400) && std::sqrt(x * x + y * y + z * z) < 0.01f) {
        Help(0);
        Help(1);
        Pose(hand, kachReleaseCoinPose, 4);
        auto *const task = HLib::EnqueueTaskWithoutParameter(KachFallMoneyCallback, 4, 0x0b, SHEN_NAME(mony));
        HLib::SetupTimedTask(task, 4);
        AT_SetLocalBaseChara(money, shen_name{0xffffffffU});
        Append(0, shenGetRandomInt32(2) == 0 ? "009" : "008");
        ResetState();
        Next(KachThrowCallback);
        WaitVoices(0);
    }
}
#endif
#endif
// @verified - p
#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_KACH_PART == 0
#if defined(SHENMUE_EVENT_OVERLAY)
void KachFallMoneyCallback(void *data) {
    Vector3 position;
    Vector3i rotation;
    FTBL.AT_SetLocalBaseChara(KACH_MONEY, KACH_BASE);
    FTBL.GetCharaPosition(KACH_MONEY, -1, &position, 0);
    FTBL.GetScenarioCharacterEulerAngles(KACH_MONEY, &rotation, 0);
    position.y -= 0.01f;
    if (position.y < 0.8f) {
        position.y = 0.8f;
        EVT_AT_SetSound(0x4cc, 0);
        FTBL.HLib_DestroyCurrentTask();
    }
    FTBL.EV_AT_SetPos(KACH_MONEY, 0x38000000U, &position);
    FTBL.EV_AT_SetAngY_0(KACH_MONEY, 0x38000000U, &rotation, 0);
}
#else
void KachFallMoneyCallback(void *) {
    AT_SetLocalBaseChara(money, base);
    Vector3 position;
    Vector3i rotation;
    EV_GetCharaPosition(money, CHARACTER_TRANSLATION_ROOT, &position, EventTransformFlags::Local);
    GetScenarioCharacterEulerAngles(money, &rotation, EventTransformFlags::Local);
    position.y += -0.0099999998f;
    if (position.y < 0.80000001f) {
        position.y = 0.80000001f;
        Loop3DSoundEffect(0x4cc);
        HLib::DestroyCurrentTask();
    }
    EV_AT_SetPos(money, EventTransformFlags::AllAxes, position);
    EV_AT_SetAngY(money, EventTransformFlags::AllAxes, rotation);
}
#endif
#endif
// @verified - p
#if !defined(SHENMUE_EVENT_OVERLAY)
void KachLocalDebugNullsub() {
}
#endif
// @verified - p
#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_KACH_PART == 0
#if defined(SHENMUE_EVENT_OVERLAY)
void KachThrowCallback(void *data) {
    const char *outcomes[4][3] = {{"015", "016", "017"}, {"018", "019", "020"}, {"024", "025", "026"}, {"021", "022", "023"}};
    ++kachMachine.timer;
    switch (kachMachine.state) {
    case 0: {
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        int delay;
#else
        int flag = kachDealerEntries[kachMachine.boardIndex].playedFlag;
        int delay;
        if (flag)
            FTBL.EV_SetPlayerFlag(12, flag, 1);
#endif
        EVT_AT_CharaDisp(KACH_HAND, 0, 1);
        EVT_AT_CharaDisp(KACH_MONEY, 0, 1);
        if (FTBL.shenGetRandomInt32(2))
            KachPlayVoiceNow(1, "013", 0);
        else
            KachPlayVoiceNow(1, "014", 0);
        {
            shen_name dealer = kachMachine.dealer;
            const unsigned int *animation = &kachThrowMotions[kachMotionStyle];
            EVT_AT_SetMot(dealer, *animation, 0, 1.0f, 0x50000000U, 0);
        }
        if (kachMotionStyle == 2)
            EVT_AT_SetCam(5003, KACH_BASE, KACH_BASE, 0, 0, 0);
        else
            EVT_AT_SetCam(1003, KACH_BASE, KACH_BASE, 0, 0, 0);
        EVT_AT_DispBlur(kachMachine.dealer, 4, 15, 3, 0, 45, 0);
        Queue_EVT_AT_CtrlHandUp_1(kachMachine.dealer, 0, (void *)areaLoopHandPoses[15], 0, 0);
        Queue_EVT_AT_CtrlHandUp_1(kachMachine.dealer, 0, (void *)areaLoopHandPoses[12], 10, delay = 90);
        Queue_EVT_AT_CtrlHandUp_1(kachMachine.dealer, 0, (void *)areaLoopHandPoses[11], 10, 150);
        EVT_AT_SetPoint(kachMachine.dealer, 0, 0, 3, 0, 0, 0, 0x10000000U);
        KachResetBall();
        kachMachine.result = 0;
        ++kachMachine.state;
        FTBL.HLib_SetupTaskDelay(delay);
    } break;
    case 1:
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        FTBL.SetLoadingBusy();
        FTBL.CheckHelpIcon(0, 0, 0);
        EVT_AT_CharaDisp(KACH_BALL, 0, 0);
#endif
        FTBL.HLib_EnqueueTaskWithoutParameter(KachRollCallback, 4, 13, SHEN_NAME4('k', 'a', 'c', 'h'));
        ((int (*)(unsigned int))FTBL.Loop3DSoundEffect)(0x4c3);
        ++kachMachine.state;
        break;
    case 2:
        if (kachMachine.result) {
            kachMachine.result &= 3;
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            FTBL.FinishLoading();
#endif
            FTBL.DebugLogToFileRemoved("ret:%d\n", kachMachine.result);
            KachPlayVoiceNow(1, outcomes[kachMachine.result][FTBL.shenGetRandomInt32(3)], 0);
            if (kachMachine.selection == (int)kachMachine.result)
                KachAssignCallback(KachWinCallback, 60);
            else
                KachAssignCallback(KachLoseCallback, 60);
        }
        break;
    }
}
#else
void KachThrowCallback(void *) {
    ++machine.timer;
    const char *const outcomes[]{"015", "016", "017", "018", "019", "020", "024", "025", "026", "021", "022", "023"};
    if (!machine.state) {
        const auto flag = kachDealers[boardIndex].playedFlag;
        if (flag)
            EV_SetPlayerFlag(PlayerFlagWriteMode::Internal, flag, 1);
        EV_DisableCharacterDisplay(hand);
        EV_DisableCharacterDisplay(money);
        Immediate(shenGetRandomInt32(2) == 0 ? "014" : "013");
        EVT_AT_SetMot(machine.dealer, kachThrowMotions[motionStyle], 0, 1, 0x50000000, 0);
        Camera(motionStyle == 2 ? 5003 : 1003);
        EVT_AT_DispBlur(machine.dealer, 4, 15, 3, 45, 0);
        Pose(machine.dealer, kachDealerRestPose, 0);
        Queue_EVT_AT_CtrlHandUp_1(machine.dealer, 0, reinterpret_cast<std::byte *>(kachDealerThrowPose), 10, 90);
        Queue_EVT_AT_CtrlHandUp_1(machine.dealer, 0, reinterpret_cast<std::byte *>(kachDealerFinishPose), 10, 150);
        EVT_AT_SetPoint(machine.dealer, shen_name{}, 0, 3, 0, 0, 0, 0x20000000);
        ResetBall();
        ++machine.state;
        machine.result = 0;
        HLib::SetupTaskDelay(90);
    } else if (machine.state == 1) {
        KachLocalDebugNullsub();
        Help(0);
        EV_EnableCharacterDisplay(ball);
        HLib::EnqueueTaskWithoutParameter(KachRollCallback, 4, 0x0d, taskName.name);
        Loop3DSoundEffect(0x4c3);
        ++machine.state;
    } else if (machine.state == 2 && machine.result) {
        machine.result &= 3;
        FinishLoading();
        Immediate(outcomes[machine.result * 3 + shenGetRandomInt32(3)]);
        const bool won = machine.selection == static_cast<std::int32_t>(machine.result);
        ResetState();
        HLib::AssignCallbackForTask(mainTask, won ? KachWinCallback : KachLoseCallback);
        HLib::SetupTimedTask(mainTask, 60);
    }
}
#endif
#endif
// @verified - p
#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_KACH_PART == 0
#if defined(SHENMUE_EVENT_OVERLAY)
void KachWinCallback(void *data) {
    int context = 0;
    if (!kachMachine.state) {
        EVT_AT_SetCam(1101, kachMachine.dealer, kachMachine.dealer, 0, context, context);
        {
            const unsigned int *animation = &kachWinMotions[kachMotionStyle];
            EVT_AT_SetMot(kachMachine.dealer, *animation, 0, 0.7f, 0x40000000U, 0);
        }
        EVT_AT_SetFaceLooks(kachMachine.dealer, 10, 16, 1.0f, 0);
        FTBL.AddThisToCashOrSegaCoins(4 * kachMachine.bet, MONEY_CASH);
        switch ((int)FTBL.shenGetRandomInt32(3)) {
        case 0:
            KachAppendVoice(1, "027");
            break;
        case 1:
            KachAppendVoice(1, "028");
            break;
        case 2:
            KachAppendVoice(1, "029");
            break;
        }
        ++kachMachine.state;
        KachWaitVoices(kachMainTask, 8, 0, 0);
    } else {
        SHENMUE_EVENT_USE(data);
        SHENMUE_EVENT_OPAQUE(context);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        {
            if (!KachCheckSleep()) {
                KachInviteAgain(1);
                KachWaitVoices(kachMainTask, 8, 0x20000000U, 0);
            }
            kachMachine.state = 0;
        }
#else
        if (!FTBL.GetShouldRenderIcons(0)) {
            if (!KachCheckSleep())
                KachInviteAgain(1);
            kachMachine.state = 0;
        }
#endif
    }
}
#else
void KachWinCallback(void *) {
    if (!machine.state) {
        Camera(1101, machine.dealer, machine.dealer);
        Motion(machine.dealer, kachWinMotions[motionStyle], 0.69999999f);
        Face(Pitiable);
        AddThisToCashOrSegaCoins(4 * machine.bet, ECashOrCoins::Cash2);
        const auto choice = shenGetRandomInt32(3);
        Append(1, choice == 0 ? "027" : choice == 1 ? "028" : "029");
        ++machine.state;
        WaitVoices(0);
    } else if (!GetShouldRenderIcons(RenderIconSlot::Any)) {
        if (!shenGetMinutesUntilNextFrameMinute()) {
            Next(KachSleepCallback);
            machine.state = 0;
            return;
        }
        InviteAgain(true);
        machine.state = 0;
    }
}
#endif
#endif
// @verified - p
#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_KACH_PART == 0
#if defined(SHENMUE_EVENT_OVERLAY)
void KachLoseCallback(void *data) {
    EVT_AT_SetCam(1101, kachMachine.dealer, kachMachine.dealer, 0, 0, 0);
    {
        const unsigned int *animation = &kachLoseMotions[kachMotionStyle];
        EVT_AT_SetMot(kachMachine.dealer, *animation, 0, 0.7f, 0x40000000U, 0);
    }
    EVT_AT_SetFaceLooks(kachMachine.dealer, 3, 16, 1.0f, 0);
    switch ((int)FTBL.shenGetRandomInt32(3)) {
    case 0:
        KachAppendVoice(1, "030");
        break;
    case 1:
        KachAppendVoice(1, "031");
        break;
    case 2:
        KachAppendVoice(1, "032");
        break;
    }
    if (FTBL.shenGetRandomInt32(2))
        KachAppendVoice(1, "033");
    else
        KachAppendVoice(1, "034");
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    if (!KachCheckSleep()) {
        KachInviteAgain(0);
    }
    KachWaitVoices(kachMainTask, 8, 0x20000000U, 0);
#else
    if (!KachCheckSleep()) {
        KachInviteAgain(0);
    } else {
        KachWaitVoices(kachMainTask, 8, 0, 0);
    }
#endif
}
#else
void KachLoseCallback(void *) {
    Camera(1101, machine.dealer, machine.dealer);
    Motion(machine.dealer, kachLoseMotions[motionStyle], 0.69999999f);
    Face(Smile);
    const auto choice = shenGetRandomInt32(3);
    Append(1, choice == 0 ? "030" : choice == 1 ? "031" : "032");
    Append(1, shenGetRandomInt32(2) == 0 ? "034" : "033");
    if (!shenGetMinutesUntilNextFrameMinute()) {
        Next(KachSleepCallback);
        WaitVoices(0);
    } else
        InviteAgain(false);
}
#endif
#endif
// @verified - p
#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_KACH_PART == 0
#if defined(SHENMUE_EVENT_OVERLAY)
void KachExitCallback(void *data) {
    int frames = 30;
    FTBL.SetScreenFilmFade(frames, 0, 0, 0, 0, 255, 0, 0, 0);
    KachAssignCallback(KachCleanupCallback, frames);
    FTBL.spmFadeOut(0);
}
#else
void KachExitCallback(void *) {
    SetScreenFilmFade(30, 0, 0, 0, 0, 255, 0, 0, 0);
    ResetState();
    HLib::AssignCallbackForTask(mainTask, KachCleanupCallback);
    HLib::SetupTimedTask(mainTask, 30);
    spmFadeOut();
}
#endif
#endif
// @verified - p
#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_KACH_PART == 0
#if defined(SHENMUE_EVENT_OVERLAY)
void KachCleanupCallback(void *data) {
    FTBL.npcSetAreaName(KACH_AREA, 0, 0.0f, 0);
    EVT_AT_SetPoint(KACH_RYO, 0, 0, 3, 0, 0, 0, 0x10000000U);
    EVT_AT_SetPoint(kachMachine.dealer, 0, 0, 3, 0, 0, 0, 0x10000000U);
    FTBL.EV_EventSetUpHelpIcon_0(0, 0);
    FTBL.LoadCutsceneAndSoundProgramForArea();
    FTBL.EV_spmBeginSampleExecute(0);
    FTBL.ReleaseCharacterFaceCache(FTBL.ctrlGetCharaByName(kachMachine.dealer));
    FTBL.hndlSetFlags(FTBL.ctrlGetCharaByName(KACH_HAND));
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.CheckHelpIcon(0, 0, 0);
#endif
    FTBL.EV_FreeAuthorPak(0, "0292");
    FTBL.EV_refreshPadControlData(0, 1);
    FTBL.EV_refreshPadControlData(1, 1);
    FTBL.camCtrlSetFovTransitionTo(0);
    ET_AT_KillWork(kachReadCharacters);
    FTBL.EV_HLKillOtherHierarchyTask(kachMainTask);
    EventDebugUnregister(3);
    EVT_AT_SetMot(KACH_RYO, 0xf002, 0, 1.0f, 0x40000000U, 0);
    FTBL.EV_NPC_NewLoadSw_0(1);
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, "KACH", 0, 0);
    FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
}
#else
void KachCleanupCallback(void *) {
    npcSetAreaName(area, nullptr, 0, 0);
    EventSetPoint point;
    point.character = ryo;
    point.target = {};
    point.targetBone = 0;
    point.trackingMode = 3;
    point.positionMode = 0;
    point.duration = 0;
    point.flags = 0x10000000;
    point.cleanup = 0;
    point.delay = 0;
    EVT_AT_SetPoint_Callback(&point);
    point.character = machine.dealer;
    EVT_AT_SetPoint_Callback(&point);
    EV_EventSetUpHelpIcon_0(0, 0);
    sbtLoadProgram();
    EV_spmBeginSampleExecute();
    (void)FindMotionWork(ctrlGetCharaByName(machine.dealer));
    hndlSetFlags(ctrlGetCharaByName(hand));
    Help(0);
    EV_FreeAuthorPak(0, "0292");
    RefreshPadControlData(0, 1);
    RefreshPadControlData(1, 1);
    camCtrlSetFovTransitionTo(false);
    ET_AT_KillWork(readCharacters);
    EV_CleanupMapControlTask();
    HLib::EV_HLKillOtherHierarchyTask(mainTask);
    Motion(ryo, 0xf002);
    EV_NPC_NewLoadSw(1);
    EV_pakUtils(PakCategory::Package, PakPackageOp::Free, reinterpret_cast<std::uintptr_t>("KACH"), 0);
    SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
}
#endif
#endif
// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY) && SHENMUE_KACH_PART == 0
void KachResetBall(void) {
    Vector3 zero;
    Vector3i rotation;
    float random;
    kachMachine.ballPosition.y = 0.86300004f;
    kachMachine.bowlOrigin.x = 0;
    kachMachine.bowlOrigin.y = 0.75f;
    if (kachMotionStyle == 2) {
        kachMachine.ballPosition.x = -0.09f;
        kachMachine.ballPosition.z = -0.2f;
        kachMachine.bowlOrigin.z = -0.1f;
    } else {
        kachMachine.ballPosition.x = -0.12f;
        kachMachine.ballPosition.z = 0;
        kachMachine.bowlOrigin.z = 0;
    }
    kachMachine.ballVelocity.x = 0.1f;
    random = FTBL.GetRandomNumberInRange(0.2f);
    kachMachine.ballVelocity.z = -0.6f - random;
    kachMachine.ballVelocity.y = -kachMachine.ballVelocity.z / 3;
    kachMachine.soundFlags = 0;
    FTBL.GetScenarioCharacterEulerAngles(KACH_BASE, &rotation, 0);
    UpdateKachBall(&kachMachine.ballPosition, &kachMachine.ballVelocity, &kachMachine.bowlOrigin, rotation.y);
    zero.x = zero.y = zero.z = 0;
    FTBL.EV_AT_SetPos(KACH_BALL, 0x38000000U, &zero);
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_KACH_PART == 0
#if defined(SHENMUE_EVENT_OVERLAY)
void KachRollCallback(void *data) {
    Vector3 *position = &kachMachine.ballPosition;
    kachMachine.result = UpdateKachBall(position, &kachMachine.ballVelocity, &kachMachine.bowlOrigin, 0x2000);
    FTBL.EV_AT_SetPos(KACH_BALL, 0x38000000U, position);
    if ((kachMachine.result >> 8) && !(kachMachine.soundFlags & 0xff00)) {
        if (kachMachine.soundFlags & 2) {
            ((int (*)(unsigned int))FTBL.Loop3DSoundEffect)(1264);
        } else {
            kachMachine.soundFlags |= 2;
            ((int (*)(unsigned int))FTBL.Loop3DSoundEffect)(1261);
        }
        kachMachine.soundFlags = (kachMachine.soundFlags & 255) | 0x1000;
    }
    if (kachMachine.soundFlags & 0xff00)
        kachMachine.soundFlags -= 256;
    kachMachine.result = (kachMachine.result & 255);
    if (kachMachine.result)
        FTBL.HLib_DestroyCurrentTask();
}
#else
void KachRollCallback(void *) {
    machine.result = UpdateKachBall(&machine.ballPosition, &machine.ballVelocity, &machine.bowlOrigin, 0x2000);
    EV_AT_SetPos(ball, EventTransformFlags::AllAxes, machine.ballPosition);
    if ((machine.result & 0xffffff00U) && !(machine.soundFlags & 0xff00)) {
        if (machine.soundFlags & 2)
            Loop3DSoundEffect(1264);
        else {
            Loop3DSoundEffect(1261);
            machine.soundFlags |= 2;
        }
        machine.soundFlags = static_cast<std::uint8_t>(machine.soundFlags) | 0x1000U;
    }
    if (machine.soundFlags & 0xff00)
        machine.soundFlags -= 256;
    machine.result = static_cast<std::uint8_t>(machine.result);
    if (machine.result)
        HLib::DestroyCurrentTask();
}
#endif
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
#if SHENMUE_KACH_PART == 0
void KachAssignCallback(HLibTaskCallback callback, int delay) {
    kachMachine.state = 0;
    kachMachine.result = 0;
    kachMachine.timer = 0;
    FTBL.HLib_AssignCallbackForTask(kachMainTask, callback);
    if (delay > 0)
        FTBL.HLib_SetupTimedTask(kachMainTask, delay);
}
void KachNextCallback(HLibTaskCallback callback) {
    kachMachine.state = 0;
    kachMachine.result = 0;
    kachMachine.timer = 0;
    FTBL.HLib_SetCurrentTaskTo(callback);
}
#endif
#else
const ScriptAreaDefinition kachScriptDefinition{.areaId = SHEN_NAME(KACH), .field04 = 0, .init = InitKach, .main = QueueKach};
} // namespace shenmue::s2
#endif
