#include "s2/areas/qes_event.hpp"
#if !defined(SHENMUE_EVENT_OVERLAY)
#include "s2/blur_figure_pose.hpp"
#include "s2/camera.hpp"
#include "s2/character.hpp"
#include "s2/conversation.hpp"
#include "s2/event_characters.hpp"
#include "s2/event_gameplay_queued.hpp"
#include "s2/event_queued.hpp"
#include "s2/event_runtime.hpp"
#include "s2/face.hpp"
#include "s2/motion_work.hpp"
#include "s2/npc.hpp"
#include "s2/sk_event.hpp"
#include "s2/sound_program.hpp"
#include <xmmintrin.h>
namespace shenmue::s2 {
SoundEffectHandle *qesSoundHandle;
float qesSoundIntensity, qesFloorHeight;
std::uint16_t qesMissedInputs;
shen_name qesPairedCharacters[3];
std::int16_t qesPairedPhase;
namespace {
std::int32_t QesPairFirstSuccess();
std::int32_t QesPairFirstFailure();
std::int32_t QesPairDoubleFailure();
std::int32_t QesPairSecondSuccess();
std::int32_t QesPairSecondFailure();
std::int32_t QesPairSecondRecovery();
std::int32_t QesPairCounterFailure();
std::int32_t QesPairCounterSuccess();
} // namespace
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_EVENT_QES_PAIRED)
static shen_name qesPairedCharacters[3];
static short qesPairedPhase;
#endif
#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_EVENT_QES_SOUND)
static void *qesSoundHandle = 0;
static float qesSoundIntensity;
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && (defined(SHENMUE_EVENT_QES_CORE) || defined(SHENMUE_EVENT_QES2_ANGLE))
void QesAngleCallback(void *data) {
    QesAngleWork *work = data;
    if (work->frames-- > 0)
        EVT_AT_SetAngY(work->character, work->character, work->degrees, 0);
    else
        FTBL.HLib_DestroyCurrentTask();
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
void QesAngleCallback(void *data) {
    QesAngleWork *const work = static_cast<QesAngleWork *>(data);
    const std::int32_t frames = work->frames--;
    if (frames <= 0)
        HLib::DestroyCurrentTask();
    else {
        EventSetAngle angle{.cleanup = 0, .character = work->character, .parent = work->character, .degrees = work->degrees, .delay = 0};
        EVT_AT_SetAngY_Callback(&angle);
    }
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && (defined(SHENMUE_EVENT_QES_CORE) || defined(SHENMUE_EVENT_QES2_ANGLE))
void QueueQesAngle(shen_name character, float degrees, int frames, int delay) {
    HLibTask *task;
    QesAngleWork *work;
    task = FTBL.HLib_EnqueueTaskWithParameter(QesAngleCallback, 6, 11, sizeof(QesAngleWork), TASK_EVNT);
    if (delay > 0)
        FTBL.HLib_SetupTimedTask(task, delay);
    work = FTBL.HLib_GetTaskParameter(task);
    work->character = character;
    work->degrees = degrees;
    work->frames = frames;
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
QesAngleWork *QueueQesAngle(shen_name character, float degrees, std::int32_t frames, std::int32_t delay) {
    HLib::Task *const task = HLib::EnqueueTaskWithParameter(QesAngleCallback, 6, 0x0b, sizeof(QesAngleWork), QES_TASK);
    HLib::SetupTimedTask(task, delay);
    QesAngleWork *const work = static_cast<QesAngleWork *>(HLib::GetTaskParameter(task));
    work->character = character;
    work->degrees = degrees;
    work->frames = frames;
    return work;
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && (defined(SHENMUE_EVENT_QES_CORE) || defined(SHENMUE_EVENT_QES2_RETRY))
void QueueQesRetryFade(int delay) {
#if defined(SHENMUE_TARGET_S2_DC_US) || defined(SHENMUE_TARGET_S2_DC_EU)
    enum { fadeComponent = 255 };
#else
    enum { fadeComponent = 0 };
#endif
    EVT_AT_MenCtrl(30, 0, 0, 0, 0, 255, 255, fadeComponent, fadeComponent, delay);
    EVT_AT_MenCtrl(30, 255, 255, fadeComponent, fadeComponent, 255, 0, 0, 0, delay + 60);
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
void QueueQesRetryFade(std::int32_t delay) {
    EVT_AT_MenCtrl(EventFilmControl{.cleanup = 1,
        .frames = 30,
        .startAlpha = 0,
        .startRed = 0,
        .startGreen = 0,
        .startBlue = 0,
        .targetAlpha = 255,
        .targetRed = 255,
        .targetGreen = 255,
        .targetBlue = 255,
        .delay = static_cast<float>(delay)});
    EVT_AT_MenCtrl(EventFilmControl{.cleanup = 1,
        .frames = 30,
        .startAlpha = 255,
        .startRed = 255,
        .startGreen = 255,
        .startBlue = 255,
        .targetAlpha = 255,
        .targetRed = 0,
        .targetGreen = 0,
        .targetBlue = 0,
        .delay = static_cast<float>(delay + 60)});
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_EVENT_QES_CORE)
void PrepareQesCharacter(shen_name character) {
    FTBL.GetCharacterFaceCacheIndex(FTBL.ctrlGetCharaByName(character));
    FTBL.SelectCharacterFacialNode(FTBL.ctrlGetCharaByName(character), 1);
    FTBL.SetRefBoardParamsForCharaById(character, 1);
    FTBL.EV_SetCharacterAlphaEnabled(character, 0);
    do {
        FTBL.EV_SetCharaControllerFlags(character, 2, 0);
        FTBL.EV_SetCharaControllerFlags(character, 3, 0);
    } while (0);
    FTBL.EV_SetCharaControllerFlags(character, 1, 0);
    FTBL.SetScenarioCharacterDrawControl(character, 1, 1, 0);
    FTBL.AT_SetLocalBaseChara(character, QES_INVALID);
    FTBL.figpSetFlagsBlendForBlur(character, 2, 1);
    FTBL.EV_mtwkSetEnabled(FTBL.scenFindMotionwork(character), 1);
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(character), 0, 0);
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(character), 3, 2);
    FTBL.mtwkSetRequestedRootMode(FTBL.scenFindMotionwork(character), 3);
    FTBL.SetMotionFrameTime(FTBL.scenFindMotionwork(character), 7, 0);
    FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(character), 66, 2, 0);
    FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(character), 69, 2, 0);
    FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(character), 71, 2, 0);
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
void PrepareQesCharacter(shen_name character) {
    HasCharacterMotionWork(ctrlGetCharaByName(character));
    SetFaceFlagsForChara_0(ctrlGetCharaByName(character), FacialNodeReplacement);
    EV_SetRefBoardParamsFor(character, 1);
    EV_SetCharacterAlphaEnabled(character, false);
    EV_SetCharaControllerFlags(character, ApplyGravity, NpcCharacterControllerState::Disabled);
    EV_SetCharaControllerFlags(character, UpdateHeight | ApplyGravity, NpcCharacterControllerState::Disabled);
    EV_SetCharaControllerFlags(character, UpdateHeight, NpcCharacterControllerState::Disabled);
    SetScenarioCharacterDrawControl(character, 1, 1);
    AT_SetLocalBaseChara(character, QES_INVALID);
    figpSetFlagsBlendForBlur(character, 2, 1);
    mtwkSetEnabled(scenFindMotionwork(character), 1);
    mtwkSetExtraFlag(scenFindMotionwork(character), 0, 0);
    mtwkSetExtraFlag(scenFindMotionwork(character), 3, 2);
    mtwkSetRequestedRootMode(scenFindMotionwork(character), 3);
    mtwkSetFrameTime(scenFindMotionwork(character), 7, MotionRegion::LowerBody);
    mtwkSetRegionFlag(scenFindMotionwork(character), 66, 2, MotionRegion::LowerBody);
    mtwkSetRegionFlag(scenFindMotionwork(character), 69, 2, MotionRegion::LowerBody);
    mtwkSetRegionFlag(scenFindMotionwork(character), 71, 2, MotionRegion::LowerBody);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_EVENT_QES_PAIRED)
void InitializeQesPairedSequence(float x, float y, float z, float degrees) {
    qesPairedPhase = 0;
    EVT_AT_SetPos(QES_BASE, QES_INVALID, x, y, z, 0);
    EVT_AT_SetAngY(QES_BASE, QES_INVALID, degrees, 0);
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
void InitializeQesPairedSequence(float x, float z, float degrees) {
    qesPairedPhase = 0;
    EVT_AT_SetPos(QES_BASE, QES_INVALID, {x, qesFloorHeight, z}, 0);
    EVT_AT_SetAngY(QES_BASE, QES_INVALID, degrees, 0);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_EVENT_QES_PAIRED)
void SetQesPairedCharacters(shen_name first, shen_name second, shen_name third) {
    qesPairedCharacters[0] = first;
    qesPairedCharacters[1] = second;
    qesPairedCharacters[2] = third;
    FTBL.adfsSetCameraIdxForChara(second, SHEN_NAME4('d', 'a', 'm', 'y'));
    FTBL.adfsSetCameraIdxForChara(third, SHEN_NAME4('d', 'a', 'm', 'B'));
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_EVENT_QES_PAIRED)
int UpdateQesPairedSequence(int *result) {
    int outcome = -1;
    switch (qesPairedPhase) {
    case 0:
        EVT_AT_CharaDisp(qesPairedCharacters[1], 0, 0);
        EVT_AT_CharaDisp(qesPairedCharacters[2], 0, 1);
        EVT_AT_SetPos(qesPairedCharacters[0], QES_BASE, 0, 0, 2.5f, 0);
        EVT_AT_SetAngY(qesPairedCharacters[0], QES_BASE, 0, 0);
        EVT_AT_SetPos(qesPairedCharacters[1], qesPairedCharacters[0], 2.3f, 0, -2.7f, 0);
        EVT_AT_SetAngY(qesPairedCharacters[1], qesPairedCharacters[0], 0, 0);
        EVT_AT_SetMot(qesPairedCharacters[0], 7893, 0, 1, 0x60000000, 0);
        EVT_AT_SetMot(qesPairedCharacters[1], 7904, 0, 1, 0x60000000, 0);
        QueueSkQteWait(result, 256, 24, 20, QesPairFirstSuccess, QesPairFirstFailure, 10);
        QueueQesCamera(7000, QES_BASE, QES_BASE, 0);
        qesPairedPhase = 1;
        break;
    case 1:
        if (result[3])
            qesPairedPhase = 4;
        else
            qesPairedPhase = 2;
        break;
    case 2:
        EVT_AT_CharaDisp(qesPairedCharacters[2], 0, 0);
        EVT_AT_SetPos(qesPairedCharacters[2], QES_BASE, 2.9f, 0, -1.2f, 0);
        EVT_AT_SetAngY(qesPairedCharacters[2], QES_BASE, 180, 0);
        EVT_AT_SetMot(qesPairedCharacters[2], 7914, 0, 1, 0x60000000, 0);
        QueueSkQteWait(result, 512, 24, 20, QesPairSecondSuccess, QesPairDoubleFailure, 0);
        QueueQesCamera(7001, QES_BASE, QES_BASE, 0);
        qesPairedPhase = 3;
        break;
    case 3:
        if (result[3])
            qesPairedPhase = 8;
        else
            qesPairedPhase = 9;
        break;
    case 4:
        EVT_AT_SetPos(qesPairedCharacters[2], qesPairedCharacters[0], -.5f, 0, -2, 30);
        EVT_AT_SetAngY(qesPairedCharacters[2], qesPairedCharacters[0], 0, 30);
        EVT_AT_SetMot(qesPairedCharacters[0], 7894, 0, 1, 0x60000000, 30);
        EVT_AT_SetMot(qesPairedCharacters[2], 7910, 0, 1, 0x60000000, 30);
        QueueSkQteWait(result, 4, 24, 20, QesPairSecondRecovery, QesPairSecondFailure, 20);
        QueueQesCamera(7005, QES_BASE, QES_BASE, 30);
        qesPairedPhase = 5;
        break;
    case 5:
        if (result[3])
            qesPairedPhase = 8;
        else
            qesPairedPhase = 6;
        break;
    case 6:
        EVT_AT_SetPos(qesPairedCharacters[2], qesPairedCharacters[0], -1.5f, 0, .8f, 0);
        EVT_AT_SetAngY(qesPairedCharacters[2], qesPairedCharacters[0], 0, 0);
        EVT_AT_SetMot(qesPairedCharacters[0], 7883, 5, 1, 0x60000000, 0);
        EVT_AT_SetMot(qesPairedCharacters[2], 7908, 5, 1, 0x60000000, 0);
        QueueQesCamera(7007, QES_BASE, QES_BASE, 0);
        QueueSkQteWait(result, 512, 24, 20, QesPairCounterSuccess, QesPairCounterFailure, 0);
        qesPairedPhase = 7;
        break;
    case 7:
        if (result[3])
            qesPairedPhase = 8;
        else
            qesPairedPhase = 9;
        break;
    case 8:
        FTBL.ClearConversationTaskRegistration(qesPairedCharacters[1]);
        FTBL.ClearConversationTaskRegistration(qesPairedCharacters[2]);
        outcome = 1;
        break;
    case 9:
        FTBL.ClearConversationTaskRegistration(qesPairedCharacters[1]);
        FTBL.ClearConversationTaskRegistration(qesPairedCharacters[2]);
        outcome = 0;
        break;
    }
    return outcome;
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
std::int32_t UpdateQesPairedSequence(std::int32_t *result) {
    switch (qesPairedPhase) {
    case 0:
        EV_EnableCharacterDisplay(qesPairedCharacters[1]);
        EV_DisableCharacterDisplay(qesPairedCharacters[2]);
        EVT_AT_SetPos(qesPairedCharacters[0], QES_BASE, {0, 0, 2.5f}, 0);
        EVT_AT_SetAngY(qesPairedCharacters[0], QES_BASE, 0, 0);
        EVT_AT_SetPos(qesPairedCharacters[1], qesPairedCharacters[0], QES_PAIR_FIRST_POSITION, 0);
        EVT_AT_SetAngY(qesPairedCharacters[1], qesPairedCharacters[0], 0, 0);
        EVT_AT_SetMot(qesPairedCharacters[0], 7893, 0, 1, 0x60000000U, 0);
        EVT_AT_SetMot(qesPairedCharacters[1], 7904, 0, 1, 0x60000000U, 0);
        QueueSkQteWait(result, 256, 24, 20, QesPairFirstSuccess, QesPairFirstFailure, 10);
        camCtrlSetSplineShouldRebuildRotTo(true);
        EVS_LoopCamera(7000, QES_BASE, QES_BASE);
        qesPairedPhase = 1;
        break;
    case 1:
        qesPairedPhase = result[3] ? 4 : 2;
        break;
    case 2:
        EV_EnableCharacterDisplay(qesPairedCharacters[2]);
        EVT_AT_SetPos(qesPairedCharacters[2], QES_BASE, QES_PAIR_SECOND_POSITION, 0);
        EVT_AT_SetAngY(qesPairedCharacters[2], QES_BASE, 180, 0);
        EVT_AT_SetMot(qesPairedCharacters[2], 7914, 0, 1, 0x60000000U, 0);
        QueueSkQteWait(result, 512, 24, 20, QesPairSecondSuccess, QesPairDoubleFailure, 0);
        camCtrlSetSplineShouldRebuildRotTo(true);
        EVS_LoopCamera(7001, QES_BASE, QES_BASE);
        qesPairedPhase = 3;
        break;
    case 3:
    case 7:
        qesPairedPhase = result[3] ? 8 : 9;
        break;
    case 4: {
        EVT_AT_SetPos(qesPairedCharacters[2], qesPairedCharacters[0], {-0.5f, 0, -2}, 30);
        EVT_AT_SetAngY(qesPairedCharacters[2], qesPairedCharacters[0], 0, 30);
        EVT_AT_SetMot(qesPairedCharacters[0], 7894, 0, 1, 0x60000000U, 30);
        EVT_AT_SetMot(qesPairedCharacters[2], 7910, 0, 1, 0x60000000U, 30);
        QueueSkQteWait(result, 4, 24, 20, QesPairSecondRecovery, QesPairSecondFailure, 20);
        HLib::Task *const task = HLib::EnqueueTaskWithParameter(QesCameraCallback, 6, 0x0b, sizeof(QesCameraWork), QES_TASK);
        HLib::SetupTimedTask(task, 30);
        QesCameraWork *const work = static_cast<QesCameraWork *>(HLib::GetTaskParameter(task));
        *work = {.cleanup = 1, .camera = 7005, .eye = QES_BASE, .target = QES_BASE};
        qesPairedPhase = 5;
        break;
    }
    case 5:
        qesPairedPhase = result[3] ? 8 : 6;
        break;
    case 6:
        EVT_AT_SetPos(qesPairedCharacters[2], qesPairedCharacters[0], QES_PAIR_COUNTER_POSITION, 0);
        EVT_AT_SetAngY(qesPairedCharacters[2], qesPairedCharacters[0], 0, 0);
        EVT_AT_SetMot(qesPairedCharacters[0], 7883, 5, 1, 0x60000000U, 0);
        EVT_AT_SetMot(qesPairedCharacters[2], 7908, 5, 1, 0x60000000U, 0);
        camCtrlSetSplineShouldRebuildRotTo(true);
        EVS_LoopCamera(7007, QES_BASE, QES_BASE);
        QueueSkQteWait(result, 512, 24, 20, QesPairCounterSuccess, QesPairCounterFailure, 0);
        qesPairedPhase = 7;
        break;
    case 8:
    case 9:
        RemoveConversationSpeakerAlias(qesPairedCharacters[1]);
        RemoveConversationSpeakerAlias(qesPairedCharacters[2]);
        return qesPairedPhase == 8 ? 1 : 0;
    default:
        break;
    }
    return -1;
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
namespace {
#endif
#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_EVENT_QES_PAIRED)
int QesPairFirstSuccess(void) {
    EVT_AT_DispBlur(qesPairedCharacters[0], 8, 10, 1, 0, 20, 0);
    EVT_AT_CharaDisp(qesPairedCharacters[2], 0, 0);
    EVT_AT_SetPos(qesPairedCharacters[2], QES_BASE, 2.9f, 0, -1.2f, 0);
    EVT_AT_SetAngY(qesPairedCharacters[2], QES_BASE, 180, 0);
    EVT_AT_SetMot(qesPairedCharacters[2], 7914, 0, 1, 0x60000000, 0);
    EVT_AT_SetVoice("S2BVA005", 20);
    return 0;
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
std::int32_t QesPairFirstSuccess() {
    EVT_AT_DispBlur(qesPairedCharacters[0], 8, 10, 1, 20, 0);
    EV_EnableCharacterDisplay(qesPairedCharacters[2]);
    EVT_AT_SetPos(qesPairedCharacters[2], QES_BASE, QES_PAIR_SECOND_POSITION, 0);
    EVT_AT_SetAngY(qesPairedCharacters[2], QES_BASE, 180, 0);
    EVT_AT_SetMot(qesPairedCharacters[2], 7914, 0, 1, 0x60000000U, 0);
    EVT_AT_SetVoice("S2BVA005", 1, 20);
    return 0;
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_EVENT_QES_PAIRED)
int QesPairFirstFailure(void) {
    EVT_AT_SetPos(qesPairedCharacters[0], QES_BASE, 0, 0, 2.5f, 0);
    EVT_AT_SetAngY(qesPairedCharacters[0], QES_BASE, 0, 0);
    EVT_AT_SetPos(qesPairedCharacters[1], qesPairedCharacters[0], 0, 0, 0, 0);
    EVT_AT_SetAngY(qesPairedCharacters[1], qesPairedCharacters[0], 0, 0);
    EVT_AT_SetMot(qesPairedCharacters[0], 7896, 40, 1, 0x64000000, 0);
    EVT_AT_SetMot(qesPairedCharacters[1], 7905, 40, 1, 0x64000000, 0);
    EVT_AT_SetFaceLooks(qesPairedCharacters[0], 6, 8, 1, 10);
    EVT_AT_SetFaceLooks(qesPairedCharacters[0], 1, 8, 1, 30);
    EVT_AT_SetVoice("S2BVB008", 0);
    QueueQesCamera(7013, QES_BASE, QES_BASE, 0);
    return 30;
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
std::int32_t QesPairFirstFailure() {
    EVT_AT_SetPos(qesPairedCharacters[0], QES_BASE, {0, 0, 2.5f}, 0);
    EVT_AT_SetAngY(qesPairedCharacters[0], QES_BASE, 0, 0);
    EVT_AT_SetPos(qesPairedCharacters[1], qesPairedCharacters[0], {0, 0, 0}, 0);
    EVT_AT_SetAngY(qesPairedCharacters[1], qesPairedCharacters[0], 0, 0);
    EVT_AT_SetMot(qesPairedCharacters[0], 7896, 40, 1, 0x64000000U, 0);
    EVT_AT_SetMot(qesPairedCharacters[1], 7905, 40, 1, 0x64000000U, 0);
    EVT_AT_SetFaceLooks(qesPairedCharacters[0], FacialExpressionId::Suffer, 8, 1, 10);
    EVT_AT_SetFaceLooks(qesPairedCharacters[0], FacialExpressionId::Angry, 8, 1, 30);
    EVT_AT_SetVoice("S2BVB008", 1, 0);
    camCtrlSetSplineShouldRebuildRotTo(true);
    EVS_LoopCamera(7013, QES_BASE, QES_BASE);
    return 30;
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_EVENT_QES_PAIRED)
int QesPairSecondSuccess(void) {
    EVT_AT_SetPos(qesPairedCharacters[1], qesPairedCharacters[0], -.3f, 0, -1.8f, 0);
    EVT_AT_SetAngY(qesPairedCharacters[1], qesPairedCharacters[0], 0, 0);
    EVT_AT_SetPos(qesPairedCharacters[2], qesPairedCharacters[0], 0, 0, -2.7f, 0);
    EVT_AT_SetAngY(qesPairedCharacters[2], qesPairedCharacters[0], 0, 0);
    EVT_AT_SetMot(qesPairedCharacters[0], 7898, 0, 1, 0x64000000, 0);
    EVT_AT_SetMot(qesPairedCharacters[1], 7906, 0, 1, 0x64000000, 0);
    EVT_AT_SetMot(qesPairedCharacters[2], 7912, 0, 1, 0x64000000, 0);
    EVT_AT_DispBlur(qesPairedCharacters[0], 7, 10, 2, 0, 5, 0);
    EVT_AT_DispBlur(qesPairedCharacters[0], 7, 10, 2, 0, 10, 30);
    QueueQesCamera(7003, QES_BASE, QES_BASE, 0);
    QueueQesCamera(7004, QES_BASE, QES_BASE, 30);
    QueueQesCamera(7015, QES_BASE, QES_BASE, 60);
    EVT_AT_SetVoice("S2BVC020", 40);
    EVT_AT_SetVoice("S2BVB022", 50);
    return 100;
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
std::int32_t QesPairSecondSuccess() {
    EVT_AT_SetPos(qesPairedCharacters[1], qesPairedCharacters[0], QES_PAIR_SPLIT_FAILURE_POSITIONS[0], 0);
    EVT_AT_SetAngY(qesPairedCharacters[1], qesPairedCharacters[0], 0, 0);
    EVT_AT_SetPos(qesPairedCharacters[2], qesPairedCharacters[0], QES_PAIR_SPLIT_FAILURE_POSITIONS[1], 0);
    EVT_AT_SetAngY(qesPairedCharacters[2], qesPairedCharacters[0], 0, 0);
    EVT_AT_SetMot(qesPairedCharacters[0], 7898, 0, 1, 0x64000000U, 0);
    EVT_AT_SetMot(qesPairedCharacters[1], 7906, 0, 1, 0x64000000U, 0);
    EVT_AT_SetMot(qesPairedCharacters[2], 7912, 0, 1, 0x64000000U, 0);
    EVT_AT_DispBlur(qesPairedCharacters[0], 7, 10, 2, 5, 0);
    EVT_AT_DispBlur(qesPairedCharacters[0], 7, 10, 2, 10, 30);
    camCtrlSetSplineShouldRebuildRotTo(true);
    EVS_LoopCamera(7003, QES_BASE, QES_BASE);
    HLib::Task *task = HLib::EnqueueTaskWithParameter(QesCameraCallback, 6, 0x0b, sizeof(QesCameraWork), QES_TASK);
    HLib::SetupTimedTask(task, 30);
    QesCameraWork *work = static_cast<QesCameraWork *>(HLib::GetTaskParameter(task));
    *work = {.cleanup = 1, .camera = 7004, .eye = QES_BASE, .target = QES_BASE};
    task = HLib::EnqueueTaskWithParameter(QesCameraCallback, 6, 0x0b, sizeof(QesCameraWork), QES_TASK);
    HLib::SetupTimedTask(task, 60);
    work = static_cast<QesCameraWork *>(HLib::GetTaskParameter(task));
    *work = {.cleanup = 1, .camera = 7015, .eye = QES_BASE, .target = QES_BASE};
    EVT_AT_SetVoice("S2BVC020", 1, 40);
    EVT_AT_SetVoice("S2BVB022", 1, 50);
    return 100;
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_EVENT_QES_PAIRED)
int QesPairDoubleFailure(void) {
    EVT_AT_SetPos(qesPairedCharacters[1], qesPairedCharacters[0], -.2f, 0, -1.9f, 0);
    EVT_AT_SetAngY(qesPairedCharacters[1], qesPairedCharacters[0], 0, 0);
    EVT_AT_SetMot(qesPairedCharacters[0], 7899, 30, 1, 0x64000000, 0);
    EVT_AT_SetMot(qesPairedCharacters[1], 7907, 30, 1, 0x64000000, 0);
    QueueQesCamera(7002, QES_BASE, QES_BASE, 0);
    EVT_AT_SetVoice("S2BVB009", 0);
    EVT_AT_SetFaceLooks(qesPairedCharacters[0], 6, 8, 1, 5);
    return 60;
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
std::int32_t QesPairDoubleFailure() {
    EVT_AT_SetPos(qesPairedCharacters[1], qesPairedCharacters[0], QES_PAIR_DOUBLE_FAILURE_POSITION, 0);
    EVT_AT_SetAngY(qesPairedCharacters[1], qesPairedCharacters[0], 0, 0);
    EVT_AT_SetMot(qesPairedCharacters[0], 7899, 30, 1, 0x64000000U, 0);
    EVT_AT_SetMot(qesPairedCharacters[1], 7907, 30, 1, 0x64000000U, 0);
    camCtrlSetSplineShouldRebuildRotTo(true);
    EVS_LoopCamera(7002, QES_BASE, QES_BASE);
    EVT_AT_SetVoice("S2BVB009", 1, 0);
    EVT_AT_SetFaceLooks(qesPairedCharacters[0], FacialExpressionId::Suffer, 8, 1, 5);
    return 60;
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_EVENT_QES_PAIRED)
int QesPairSecondRecovery(void) {
    EVT_AT_DispBlur(qesPairedCharacters[0], 1, 10, 2, 0, 15, 0);
    EVT_AT_DispBlur(qesPairedCharacters[0], 5, 10, 2, 0, 20, 20);
    QueueQesCamera(7011, QES_BASE, QES_BASE, 0);
    QueueQesCamera(7014, QES_BASE, QES_BASE, 40);
    EVT_AT_SetFaceLooks(qesPairedCharacters[2], 6, 8, 1, 5);
    EVT_AT_SetVoice("S2BVA002", 0);
    EVT_AT_SetVoice("S2BVC023", 35);
    return 60;
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
std::int32_t QesPairSecondRecovery() {
    EVT_AT_DispBlur(qesPairedCharacters[0], 1, 10, 2, 15, 0);
    EVT_AT_DispBlur(qesPairedCharacters[0], 5, 10, 2, 20, 20);
    camCtrlSetSplineShouldRebuildRotTo(true);
    EVS_LoopCamera(7011, QES_BASE, QES_BASE);
    HLib::Task *const task = HLib::EnqueueTaskWithParameter(QesCameraCallback, 6, 0x0b, sizeof(QesCameraWork), QES_TASK);
    HLib::SetupTimedTask(task, 40);
    QesCameraWork *const work = static_cast<QesCameraWork *>(HLib::GetTaskParameter(task));
    *work = {.cleanup = 1, .camera = 7014, .eye = QES_BASE, .target = QES_BASE};
    EVT_AT_SetFaceLooks(qesPairedCharacters[2], FacialExpressionId::Suffer, 8, 1, 5);
    EV_PlayDialogue("S2BVA002");
    EVT_AT_SetVoice("S2BVC023", 1, 35);
    return 60;
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_EVENT_QES_PAIRED)
int QesPairSecondFailure(void) {
    QueueQesCamera(7006, QES_BASE, QES_BASE, 0);
    EVT_AT_SetPos(qesPairedCharacters[2], qesPairedCharacters[0], .2f, 0, -2.4f, 0);
    EVT_AT_SetAngY(qesPairedCharacters[2], qesPairedCharacters[0], 0, 0);
    EVT_AT_SetMot(qesPairedCharacters[0], 7897, 10, 1, 0x64000000, 0);
    EVT_AT_SetMot(qesPairedCharacters[2], 7911, 10, 1, 0x64000000, 0);
    EVT_AT_SetVoice("S2BVA009", 15);
    return 45;
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
std::int32_t QesPairSecondFailure() {
    camCtrlSetSplineShouldRebuildRotTo(true);
    EVS_LoopCamera(7006, QES_BASE, QES_BASE);
    EVT_AT_SetPos(qesPairedCharacters[2], qesPairedCharacters[0], QES_PAIR_SECOND_FAILURE_POSITION, 0);
    EVT_AT_SetAngY(qesPairedCharacters[2], qesPairedCharacters[0], 0, 0);
    EVT_AT_SetMot(qesPairedCharacters[0], 7897, 10, 1, 0x64000000U, 0);
    EVT_AT_SetMot(qesPairedCharacters[2], 7911, 10, 1, 0x64000000U, 0);
    EVT_AT_SetVoice("S2BVA009", 1, 15);
    return 45;
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_EVENT_QES_PAIRED)
int QesPairCounterSuccess(void) {
    EVT_AT_DispBlur(qesPairedCharacters[0], 1, 10, 2, 0, 20, 0);
    QueueQesCamera(7008, QES_BASE, QES_BASE, 0);
    EVT_AT_SetVoice("S2BVC004", 0);
    EVT_AT_SetVoice("S2BVA003", 10);
    return 35;
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
std::int32_t QesPairCounterSuccess() {
    EVT_AT_DispBlur(qesPairedCharacters[0], 1, 10, 2, 20, 0);
    camCtrlSetSplineShouldRebuildRotTo(true);
    EVS_LoopCamera(7008, QES_BASE, QES_BASE);
    EV_PlayDialogue("S2BVC004");
    EVT_AT_SetVoice("S2BVA003", 1, 10);
    return 35;
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_EVENT_QES_PAIRED)
int QesPairCounterFailure(void) {
    EVT_AT_SetAngY(qesPairedCharacters[0], qesPairedCharacters[0], -45, 0);
    EVT_AT_SetPos(qesPairedCharacters[2], qesPairedCharacters[0], -.8f, 0, -1.5f, 0);
    EVT_AT_SetAngY(qesPairedCharacters[2], qesPairedCharacters[0], 0, 0);
    EVT_AT_SetMot(qesPairedCharacters[0], 7884, 20, 1, 0x64000000, 0);
    EVT_AT_SetMot(qesPairedCharacters[2], 7909, 20, 1, 0x64000000, 0);
    EVT_AT_SetFaceLooks(qesPairedCharacters[0], 6, 8, 1, 5);
    QueueQesCamera(7010, QES_BASE, QES_BASE, 0);
    QueueQesCamera(7012, QES_BASE, QES_BASE, 30);
    EVT_AT_SetVoice("S2BVC013", 0);
    EVT_AT_SetVoice("S2BVA012", 30);
    return 60;
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
std::int32_t QesPairCounterFailure() {
    EVT_AT_SetAngY(qesPairedCharacters[0], qesPairedCharacters[0], -45, 0);
    EVT_AT_SetPos(qesPairedCharacters[2], qesPairedCharacters[0], QES_PAIR_COUNTER_FAILURE_POSITION, 0);
    EVT_AT_SetAngY(qesPairedCharacters[2], qesPairedCharacters[0], 0, 0);
    EVT_AT_SetMot(qesPairedCharacters[0], 7884, 20, 1, 0x64000000U, 0);
    EVT_AT_SetMot(qesPairedCharacters[2], 7909, 20, 1, 0x64000000U, 0);
    EVT_AT_SetFaceLooks(qesPairedCharacters[0], FacialExpressionId::Suffer, 8, 1, 5);
    camCtrlSetSplineShouldRebuildRotTo(true);
    EVS_LoopCamera(7010, QES_BASE, QES_BASE);
    HLib::Task *const task = HLib::EnqueueTaskWithParameter(QesCameraCallback, 6, 0x0b, sizeof(QesCameraWork), QES_TASK);
    HLib::SetupTimedTask(task, 30);
    QesCameraWork *const work = static_cast<QesCameraWork *>(HLib::GetTaskParameter(task));
    *work = {.cleanup = 1, .camera = 7012, .eye = QES_BASE, .target = QES_BASE};
    EVT_AT_SetVoice("S2BVC013", 1, 0);
    EVT_AT_SetVoice("S2BVA012", 1, 30);
    return 60;
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && (defined(SHENMUE_EVENT_QES_CORE) || defined(SHENMUE_EVENT_QES2_RETRY))
#if defined(SHENMUE_EVENT_QES_CORE)
int Qes1DefeatAudio(Qes1EventWork *work) {
#else
int Qes2DefeatAudio(Qes2EventWork *work) {
#endif
    int start = 0;
    int wait = 0;
    if (FTBL.GetRandomNumberInRange(100) < 50) {
        EVT_AT_SetVoice("S2BVB010", start + 23);
        EVT_AT_SetVoice("S2BVA010", start + 92);
        EVT_AT_SetSound(653, start + 53);
        EVT_AT_SetSound(651, start + 85);
        EVT_AT_SetSound(652, start + 115);
        EVT_AT_SetSound(652, start + 131);
        EVT_AT_SetSound(650, start + 142);
        EVT_AT_SetSound(649, start + 158);
        EVT_AT_SetSound(628, start + 45);
        EVT_AT_SetSound(629, start + 51);
        EVT_AT_SetSound(649, start + 58);
        EVT_AT_SetSound(650, start + 70);
        EVT_AT_SetSound(653, start + 47);
        wait += 225;
    } else {
        EVT_AT_SetVoice("S2BVC007", start + 21);
        EVT_AT_SetVoice("S2BVC009", start + 57);
        EVT_AT_SetVoice("S2BVA012", start + 105);
        EVT_AT_SetSound(649, start + 62);
        EVT_AT_SetSound(650, start + 76);
        EVT_AT_SetSound(132, start + 87);
        EVT_AT_SetSound(653, start + 98);
        EVT_AT_SetSound(651, start + 114);
        SHENMUE_EVENT_CLOBBER("r12");
        EVT_AT_SetSound(652, 130);
        EVT_AT_SetSound(649, 140);
        EVT_AT_SetSound(628, 155);
        EVT_AT_SetSound(652, 160);
        EVT_AT_SetSound(650, 187);
        EVT_AT_SetSound(628, start + 52);
        EVT_AT_SetSound(629, start + 58);
        EVT_AT_SetSound(653, start + 91);
        EVT_AT_SetSound(132, start + 127);
        EVT_AT_SetSound(133, 165);
        EVT_AT_SetSound(649, 194);
        EVT_AT_SetSound(653, start + 103);
        EVT_AT_SetSound(628, 160);
        EVT_AT_SetSound(629, 166);
        wait += 260;
    }
    work->phase = 1;
    return wait;
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
} // namespace
#endif
#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_EVENT_QES_PAIRED)
void QesCameraCallback(void *data) {
    QesCameraWork *work = data;
    FTBL.camCtrlSetSplineShouldRebuildRotTo(1);
    if (work->eye == QES_INVALID && work->target == QES_INVALID)
        FTBL.EVS_LoopCamera(work->camera, 0, 0);
    else
        FTBL.EVS_LoopCamera(work->camera, work->eye, work->target);
    if (work->cleanup)
        FTBL.HLib_DestroyCurrentTask();
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
void QesCameraCallback(void *data) {
    QesCameraWork *const work = static_cast<QesCameraWork *>(data);
    camCtrlSetSplineShouldRebuildRotTo(true);
    const bool unnamed = work->eye.name == 0xffffffffU && work->target.name == 0xffffffffU;
    EVS_LoopCamera(work->camera, unnamed ? shen_name{} : work->eye, unnamed ? shen_name{} : work->target);
    if (work->cleanup)
        HLib::DestroyCurrentTask();
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_EVENT_QES_PAIRED)
void QueueQesCamera(int camera, shen_name eye, shen_name target, int delay) {
    HLibTask *task;
    QesCameraWork *work;
    if (delay) {
        task = FTBL.HLib_EnqueueTaskWithParameter(QesCameraCallback, 6, 11, sizeof(QesCameraWork), TASK_EVNT);
        if (delay > 0)
            FTBL.HLib_SetupTimedTask(task, delay);
        work = FTBL.HLib_GetTaskParameter(task);
        work->cleanup = 1;
        work->camera = camera;
        work->eye = eye;
        work->target = target;
    } else {
        QesCameraWork local;
        local.cleanup = 0;
        local.camera = camera;
        local.eye = eye;
        local.target = target;
        QesCameraCallback(&local);
    }
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_EVENT_QES_SOUND)
void InitializeQesSound(int key) {
    qesSoundHandle = ((void *(*)(int))FTBL.AllocateMaterialSoundEffect)(key);
    qesSoundIntensity = 0;
    FTBL.ExecuteAicaCommand_Wrapper(qesSoundHandle, 0xa6, 0);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_EVENT_QES_SOUND)
void StopQesSound(void) {
    if (qesSoundHandle) {
        FTBL.StopMaterialSoundEffect(qesSoundHandle);
        qesSoundHandle = 0;
    }
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_EVENT_QES_SOUND)
void QueueQesSoundIntensity(int initial, int target, int frames, int delay) {
    HLibTask *task;
    QesSoundIntensityWork *work;
    if (qesSoundHandle) {
        task = FTBL.HLib_EnqueueTaskWithParameter(QesSoundIntensityCallback, 6, 11, sizeof(QesSoundIntensityWork), TASK_EVNT);
        if (delay > 0)
            FTBL.HLib_SetupTimedTask(task, delay);
        work = FTBL.HLib_GetTaskParameter(task);
        if (initial > 0) {
            work->initial = initial;
            work->target = target;
        } else {
            work->initial = (int)qesSoundIntensity;
            work->target = target;
        }
        SHENMUE_EVENT_CLOBBER("r8");
        SHENMUE_EVENT_CLOBBER("r9");
        SHENMUE_EVENT_CLOBBER("r10");
        SHENMUE_EVENT_CLOBBER("r11");
        work->frames = frames;
        if (work->initial == target)
            work->step = 0;
        else
            work->step = (float)(work->target - work->initial) / (float)frames;
        work->phase = 0;
    }
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_EVENT_QES_SOUND)
void QesSoundIntensityCallback(void *data) {
    QesSoundIntensityWork *work = data;
    if (work->phase == 0) {
        work->phase = 1;
        qesSoundIntensity = (float)work->initial;
        if (work->initial == work->target)
            FTBL.HLib_DestroyCurrentTask();
    } else {
        qesSoundIntensity += work->step;
        if (--work->frames <= 0) {
            qesSoundIntensity = (float)work->target;
            FTBL.HLib_DestroyCurrentTask();
        }
    }
    FTBL.ExecuteAicaCommand_Wrapper(qesSoundHandle, 0xa6, (int)qesSoundIntensity);
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
void QesSoundIntensityCallback(void *data) {
    QesSoundIntensityWork *const work = static_cast<QesSoundIntensityWork *>(data);
    if (work->phase) {
        qesSoundIntensity += work->step;
        if (--work->frames <= 0) {
            qesSoundIntensity = static_cast<float>(work->target);
            HLib::DestroyCurrentTask();
        }
    } else {
        work->phase = 1;
        qesSoundIntensity = static_cast<float>(work->initial);
        if (work->initial == work->target)
            HLib::DestroyCurrentTask();
    }
    ExecuteMaterialSoundHandleCommand(qesSoundHandle, 0xa6, _mm_cvttss_si32(_mm_set_ss(qesSoundIntensity)));
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
} // namespace shenmue::s2
#endif
