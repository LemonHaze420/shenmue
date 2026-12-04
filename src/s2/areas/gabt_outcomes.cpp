#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/areas/area_gabt.hpp"
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
#include "s2/areas/area_gabt.hpp"
#include "s2/blur_figure_pose.hpp"
#include "s2/camera.hpp"
#include "s2/character.hpp"
#include "s2/event_queued.hpp"
#include "s2/event_runtime.hpp"
#include "s2/face.hpp"
#include "s2/game_runtime.hpp"
#include "s2/hand.hpp"
#include "s2/motion.hpp"
#include "s2/motion_work.hpp"
#include "s2/npc.hpp"
#include "s2/screen_film.hpp"
#include "s2/sound_program.hpp"
#include "s2/extra_telop.hpp"
namespace shenmue::s2::areas {
namespace {
std::int32_t choreographyFrame;
void SetChoreographyMotion(shen_name character, std::uint32_t animation) {
    EventSetMotion motion{.cleanup = 0, .character = character, .animation = animation, .frame = 0, .speed = 1, .flags = 0x40000000U, .delay = 0};
    EVT_AT_SetMot_Callback(&motion);
    GetMotionFrameCount(static_cast<std::uint16_t>(animation));
}
void QueueChoreographyVoice(const char *voice, float delay) {
    HLib::Task *task = HLib::EnqueueTaskWithParameter(EVT_AT_SetVoice_Callback, 6, 0x0b, 0x2c, GABT_MOLE_TASK);
    RegisterEventTask(task);
    EventSetVoice &work = *static_cast<EventSetVoice *>(HLib::GetTaskParameter(task));
    work.cleanup = 1;
    work.mode = 1;
    work.delay = delay;
    std::size_t index = 0;
    do {
        work.voice[index] = voice[index];
    } while (voice[index++]);
}
void QueueChoreographyCamera(std::int32_t camera, float delay) {
    HLib::Task *task = HLib::EnqueueTaskWithParameter(EVT_AT_SetCam_Callback, 6, 0x0b, 0x1c, GABT_MOLE_TASK);
    RegisterEventTask(task);
    EventSetCamera &work = *static_cast<EventSetCamera *>(HLib::GetTaskParameter(task));
    work = {.cleanup = 1, .camera = camera, .eye = GABT_MOLE_BASE, .target = GABT_MOLE_BASE, .context = 0, .reserved11 = {}, .angle = 0, .delay = delay};
}
void PrepareChoreographyCharacters() {
    HasCharacterMotionWork(ctrlGetScenarioChara(GABT_MOLE_RYO));
    HasCharacterMotionWork(ctrlGetScenarioChara(GABT_MOLE_GAI));
    for (shen_name character : {GABT_MOLE_RYO, GABT_MOLE_GAI}) {
        SetHighModelXYZ(ctrlGetScenarioChara(character), 1, 0, 0);
        SetHighModelXYZ(ctrlGetScenarioChara(character), 1, 1, 0);
    }
    ApplyCharacterHandPoseCommand(ctrlGetScenarioChara(GABT_MOLE_RYO), 0, reinterpret_cast<std::byte *>(chestHandPoseCommand), 1);
    ApplyCharacterHandPoseCommand(ctrlGetScenarioChara(GABT_MOLE_RYO), 1, reinterpret_cast<std::byte *>(chestHandPoseCommand), 1);
    ApplyCharacterHandPoseCommand(ctrlGetScenarioChara(GABT_MOLE_GAI), 0, reinterpret_cast<std::byte *>(gabtOpponentLeftHandPose), 1);
    ApplyCharacterHandPoseCommand(ctrlGetScenarioChara(GABT_MOLE_GAI), 1, reinterpret_cast<std::byte *>(chestHandPoseCommand), 1);
    AT_SetEyeCtrl(ctrlGetScenarioChara(GABT_MOLE_RYO), 0, 1, 1);
    AT_SetEyeCtrl(ctrlGetScenarioChara(GABT_MOLE_GAI), 0, 1, 1);
    AT_SetLocalBaseChara(GABT_ATTACHMENT, GABT_PIVOT);
    AT_SetLocalBaseChara(GABT_MOLE_RYO, GABT_ATTACHMENT);
    AT_SetLocalBaseChara(GABT_MOLE_GAI, GABT_ATTACHMENT);
}
void SetChoreographyPositions(const Vector3 &pivot, const Vector3 &opponent) {
    EventSetPosition position{.cleanup = 0, .character = GABT_ATTACHMENT, .parent = GABT_PIVOT, .position = {.x = 0, .y = 0, .z = 0}, .delay = 0};
    EVT_AT_SetPosRot(&position);
    EventSetAngle angle{.cleanup = 0, .character = GABT_ATTACHMENT, .parent = GABT_PIVOT, .degrees = 165, .delay = 0};
    EVT_AT_SetAngY_Callback(&angle);
    position.character = GABT_PIVOT;
    position.parent = GABT_MOLE_INVALID;
    position.position = pivot;
    EVT_AT_SetPosRot(&position);
    angle.character = GABT_PIVOT;
    angle.parent = GABT_MOLE_INVALID;
    angle.degrees = 0;
    EVT_AT_SetAngY_Callback(&angle);
    EV_AT_SetPos(GABT_MOLE_SCENERY, EventTransformFlags::World | EventTransformFlags::AllAxes, GABT_SCENERY_POSITION);

    const Vector3i rotation{.x = 0, .y = 0, .z = 0};
    EV_AT_SetAngY(GABT_MOLE_SCENERY, EventTransformFlags::World | EventTransformFlags::AllAxes, rotation);
    position.character = GABT_MOLE_RYO;
    position.parent = GABT_ATTACHMENT;
    position.position = {.x = 0, .y = 0, .z = 0};
    EVT_AT_SetPosRot(&position);
    angle.character = GABT_MOLE_RYO;
    angle.parent = GABT_ATTACHMENT;
    EVT_AT_SetAngY_Callback(&angle);
    position.character = GABT_MOLE_GAI;
    position.position = opponent;
    EVT_AT_SetPosRot(&position);
    angle.character = GABT_MOLE_GAI;
    EVT_AT_SetAngY_Callback(&angle);
}
// @verified - p: native CheckECXequalToZero is deliberately effect-free.
void GabtReflectorNullsub(std::int32_t value) {
    (void)value;
}
} // namespace





} // namespace shenmue::s2::areas
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
namespace shenmue::s2::areas {
#endif
#if defined(SHENMUE_EVENT_OVERLAY) && SHENMUE_GABT_PART == GABT_PART_REFLECTORS
void GabtPrepareReflectors(int flags) {
    FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(GABT_RYO), 0);
    FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(GABT_GAI), 0);
    FTBL.CheckIsArgEquZero(1, 0);
    FTBL.SetRefBoardParamsForCharaById(GABT_RYO, 1);
    FTBL.SetRefBoardParamsForCharaById(GABT_GAI, 1);
    FTBL.SetRefBoardParamsForCharaById(GABT_SCENERY, 1);
    FTBL.SetScenarioReflectorBoardValues(GABT_RYO, gabtPlayerReflector);
    FTBL.SetScenarioReflectorBoardValues(GABT_GAI, gabtOpponentReflector);
    FTBL.SetScenarioReflectorBoardValues(GABT_SCENERY, gabtPlayerReflector);
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
// @verified - p: GabtPrepareReflectors.
void GabtPrepareReflectors() {
    SetPluralControlFor(ctrlGetScenarioChara(GABT_MOLE_RYO), 0);
    SetPluralControlFor(ctrlGetScenarioChara(GABT_MOLE_GAI), 0);
    GabtReflectorNullsub(1);
    EV_SetRefBoardParamsFor(GABT_MOLE_RYO, 1);
    EV_SetRefBoardParamsFor(GABT_MOLE_GAI, 1);
    EV_SetRefBoardParamsFor(GABT_MOLE_SCENERY, 1);
    const Vector4 player{.x = 1, .y = 0, .z = 0, .w = 0}, opponent{.x = 1, .y = -.4f, .z = -.3f, .w = -.4f};
    SetScenarioReflectorBoardValues(GABT_MOLE_RYO, &player);
    SetScenarioReflectorBoardValues(GABT_MOLE_GAI, &opponent);
    SetScenarioReflectorBoardValues(GABT_MOLE_SCENERY, &player);
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY) && SHENMUE_GABT_PART == GABT_PART_REFLECTORS
void GabtFadeToAlpha(unsigned int frames, unsigned int alpha) {
    FTBL.SetScreenFilmFade(frames, 255, 0, 0, 0, alpha, 0, 0, 0);
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY) && SHENMUE_GABT_PART == GABT_PART_REFLECTORS
void GabtResultFadeToAlpha(unsigned int frames, unsigned int alpha) {
    FTBL.SetScreenFilmFade(frames, 255, 0, 0, 0, alpha, 0, 0, 0);
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY) && SHENMUE_GABT_PART == GABT_PART_CHOREOGRAPHY
void GabtSuccessChoreographyCallback(void *data) {
    switch (choreographyFrame) {
    case 0:
        FTBL.figpSetFlagsBlendForBlur(GABT_RYO, 4, 255);
        FTBL.figpAssignModeFor(GABT_RYO, 1);
        break;
    case 20:
        FTBL.figpAssignModeFor(GABT_RYO, 0);
        FTBL.Loop3DSoundEffect(0xb0d);
        break;
    case 30:
        FTBL.mtwkSetSpeed(FTBL.scenFindMotionwork(GABT_RYO), 0.0f, 0);
        FTBL.mtwkSetSpeed(FTBL.scenFindMotionwork(GABT_GAI), 0.0f, 0);
        break;
    case 45:
        FTBL.QueueExtraTelop("\304\260\322\246", 0xc0000000);
        break;
    case 150:
        FTBL.mtwkSetSpeed(FTBL.scenFindMotionwork(GABT_RYO), 1.0f, 0);
        FTBL.mtwkSetSpeed(FTBL.scenFindMotionwork(GABT_GAI), 1.0f, 0);
        break;
    case 220:
        ((void (*)(void *, float, float, float))FTBL.AT_SetEyeCtrl)(FTBL.ctrlGetCharaByName(GABT_RYO), 15, 0.1f, 0.1f);
        break;
    case 320:
        FTBL.SetFacialBlinkDelay(FTBL.ctrlGetCharaByName(GABT_RYO), 90);
        FTBL.HLib_DestroyCurrentTask();
        break;
    }
    ++choreographyFrame;
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
// @verified - p: QteSuccess_Callback107a00.
void GabtSuccessChoreographyCallback(void *) {
    if (choreographyFrame <= 45) {
        switch (choreographyFrame) {
        case 0:
            figpSetFlagsBlendForBlur(GABT_MOLE_RYO, 4, -1);
            figpAssignModeFor(GABT_MOLE_RYO, 1);
            break;
        case 20:
            figpAssignModeFor(GABT_MOLE_RYO, 0);
            Loop3DSoundEffect(0xb0d);
            break;
        case 30:
            mtwkSetSpeed(scenFindMotionwork(GABT_MOLE_RYO), 0, MotionRegion::LowerBody);
            mtwkSetSpeed(scenFindMotionwork(GABT_MOLE_GAI), 0, MotionRegion::LowerBody);
            break;
        case 45:
            QueueExtraTelop("BBBB", static_cast<std::int32_t>(0xc0000000U));
            break;
        default:
            break;
        }
    } else
        switch (choreographyFrame) {
        case 150:
            mtwkSetSpeed(scenFindMotionwork(GABT_MOLE_RYO), 1, MotionRegion::LowerBody);
            mtwkSetSpeed(scenFindMotionwork(GABT_MOLE_GAI), 1, MotionRegion::LowerBody);
            break;
        case 220:
            AT_SetEyeCtrl(ctrlGetScenarioChara(GABT_MOLE_RYO), 15, .1f, .1f);
            break;
        case 320:
            SetFacialBlinkDelay(ctrlGetScenarioChara(GABT_MOLE_RYO), 90);
            HLib::DestroyCurrentTask();
            break;
        default:
            break;
        }
    ++choreographyFrame;
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY) && SHENMUE_GABT_PART == GABT_PART_CHOREOGRAPHY
void GabtFailureChoreographyCallback(void *data) {
    switch (choreographyFrame) {
    case 0:
        break;
    case 160:
        ((void (*)(void *, float, float, float))FTBL.AT_SetEyeCtrl)(FTBL.ctrlGetCharaByName(GABT_RYO), 15, 0.1f, 0.1f);
        break;
    case 200:
        FTBL.SetFacialBlinkDelay(FTBL.ctrlGetCharaByName(GABT_RYO), 90);
        FTBL.HLib_DestroyCurrentTask();
        break;
    }
    ++choreographyFrame;
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
// @verified - p: QteMiss_Callback107bb0.
void GabtFailureChoreographyCallback(void *) {
    if (choreographyFrame == 160)
        AT_SetEyeCtrl(ctrlGetScenarioChara(GABT_MOLE_RYO), 15, .1f, .1f);
    else if (choreographyFrame == 200) {
        SetFacialBlinkDelay(ctrlGetScenarioChara(GABT_MOLE_RYO), 90);
        HLib::DestroyCurrentTask();
    }
    ++choreographyFrame;
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY) && SHENMUE_GABT_PART == GABT_PART_CHOREOGRAPHY
int QueueGabtSuccessChoreography(GabtEventWork *work) {
    choreographyFrame = 0;
    FTBL.HLib_EnqueueTaskWithoutParameter(GabtSuccessChoreographyCallback, 4, 11, GABT_TASK);
    FTBL.SetCharacterFaceParameters(FTBL.ctrlGetCharaByName(GABT_RYO), 1, 0, 0);
    FTBL.SetCharacterFaceParameters(FTBL.ctrlGetCharaByName(GABT_GAI), 1, 0, 0);
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(GABT_RYO), 1, 1, 0);
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(GABT_RYO), 1, 0, 0);
    FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(GABT_RYO), 1, gabtChestHandPose, 1);
    FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(GABT_RYO), 0, gabtChestHandPose, 1);
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(GABT_GAI), 1, 1, 0);
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(GABT_GAI), 1, 0, 0);
    FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(GABT_GAI), 1, gabtOpponentLeftHandPose, 1);
    FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(GABT_GAI), 0, gabtChestHandPose, 1);
    ((void (*)(void *, float, float, float))FTBL.AT_SetEyeCtrl)(FTBL.ctrlGetCharaByName(GABT_RYO), 0, 1.0f, 1.0f);
    ((void (*)(void *, float, float, float))FTBL.AT_SetEyeCtrl)(FTBL.ctrlGetCharaByName(GABT_GAI), 0, 1.0f, 1.0f);
    FTBL.AT_SetLocalBaseChara(GABT_ATTACHMENT, GABT_PIVOT);
    FTBL.AT_SetLocalBaseChara(GABT_RYO, GABT_ATTACHMENT);
    FTBL.AT_SetLocalBaseChara(GABT_GAI, GABT_ATTACHMENT);
    EVT_AT_SetPos(GABT_ATTACHMENT, GABT_PIVOT, 0.0f, 0.0f, 0.0f, 0);
    EVT_AT_SetAngY(GABT_ATTACHMENT, GABT_PIVOT, 165.0f, 0);
    EVT_AT_SetPos(GABT_PIVOT, (shen_name)-1, gabtSuccessPivotPosition.x, gabtSuccessPivotPosition.y, gabtSuccessPivotPosition.z, 0);
    EVT_AT_SetAngY(GABT_PIVOT, (shen_name)-1, 0.0f, 0);
    FTBL.EV_AT_SetPos(GABT_SCENERY, 0x78000000, &gabtSceneryPosition);
    FTBL.EV_AT_SetAngY_0(GABT_SCENERY, 0x78000000, &gabtSceneryAngle, 0);
    EVT_AT_SetPos(GABT_RYO, GABT_ATTACHMENT, gabtSuccessPlayerPosition.x, gabtSuccessPlayerPosition.y, gabtSuccessPlayerPosition.z, 0);
    EVT_AT_SetAngY(GABT_RYO, GABT_ATTACHMENT, 0.0f, 0);
    EVT_AT_SetPos(GABT_GAI, GABT_ATTACHMENT, gabtSuccessOpponentPosition.x, gabtSuccessOpponentPosition.y, gabtSuccessOpponentPosition.z, 0);
    EVT_AT_SetAngY(GABT_GAI, GABT_ATTACHMENT, 0.0f, 0);
    EVT_AT_SetMot(GABT_RYO, 9486, 0.0f, 1.0f, 0x40000000, 0);
    EVT_AT_SetMot(GABT_GAI, 9485, 0.0f, 1.0f, 0x40000000, 0);
    EVT_AT_SetVoice("0232B023", 160);
    EVT_AT_SetVoice("0232B024", 290);
    EVT_AT_SetVoice("0232B025", 410);
    EVT_AT_SetVoice("0232A006", 490);
    EVT_AT_SetCam(9010, GABT_BASE, GABT_BASE, 0, 0, 0);
    EVT_AT_SetCam(9011, GABT_BASE, GABT_BASE, 0, 0, 145);
    EVT_AT_SetCam(9012, GABT_BASE, GABT_BASE, 0, 0, 460);
    GabtResultFadeToAlpha(10, 40);
    return 520;
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
// @verified - p: success producer107c40.
std::int32_t QueueGabtSuccessChoreography() {
    choreographyFrame = 0;
    HLib::EnqueueTaskWithoutParameter(GabtSuccessChoreographyCallback, 4, 0x0b, static_cast<std::int32_t>(GABT_MOLE_TASK.name));
    PrepareChoreographyCharacters();
    SetChoreographyPositions(GABT_SUCCESS_PIVOT_POSITION, GABT_SUCCESS_OPPONENT_POSITION);
    SetChoreographyMotion(GABT_MOLE_RYO, 9486);
    SetChoreographyMotion(GABT_MOLE_GAI, 9485);
    QueueChoreographyVoice("0232B023", 160);
    QueueChoreographyVoice("0232B024", 290);
    QueueChoreographyVoice("0232B025", 410);
    QueueChoreographyVoice("0232A006", 490);
    EventSetCamera camera{
        .cleanup = 0, .camera = 9010, .eye = GABT_MOLE_BASE, .target = GABT_MOLE_BASE, .context = 0, .reserved11 = {}, .angle = 0, .delay = 0};
    EVT_AT_SetCam_Callback(&camera);
    camCtrlDisableFilmBars();
    QueueChoreographyCamera(9011, 145);
    QueueChoreographyCamera(9012, 460);
    SetScreenFilmFade(10, 255, 0, 0, 0, 40, 0, 0, 0);
    return 520;
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY) && SHENMUE_GABT_PART == GABT_PART_CHOREOGRAPHY
int QueueGabtFailureChoreography(GabtEventWork *work) {
    choreographyFrame = 0;
    FTBL.HLib_EnqueueTaskWithoutParameter(GabtFailureChoreographyCallback, 4, 11, GABT_TASK);
    FTBL.SetCharacterFaceParameters(FTBL.ctrlGetCharaByName(GABT_RYO), 1, 0, 0);
    FTBL.SetCharacterFaceParameters(FTBL.ctrlGetCharaByName(GABT_GAI), 1, 0, 0);
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(GABT_RYO), 1, 1, 0);
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(GABT_RYO), 1, 0, 0);
    FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(GABT_RYO), 1, gabtChestHandPose, 1);
    FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(GABT_RYO), 0, gabtChestHandPose, 1);
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(GABT_GAI), 1, 1, 0);
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(GABT_GAI), 1, 0, 0);
    FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(GABT_GAI), 1, gabtOpponentLeftHandPose, 1);
    FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(GABT_GAI), 0, gabtChestHandPose, 1);
    ((void (*)(void *, float, float, float))FTBL.AT_SetEyeCtrl)(FTBL.ctrlGetCharaByName(GABT_RYO), 0, 1.0f, 1.0f);
    ((void (*)(void *, float, float, float))FTBL.AT_SetEyeCtrl)(FTBL.ctrlGetCharaByName(GABT_GAI), 0, 1.0f, 1.0f);
    FTBL.AT_SetLocalBaseChara(GABT_ATTACHMENT, GABT_PIVOT);
    FTBL.AT_SetLocalBaseChara(GABT_RYO, GABT_ATTACHMENT);
    FTBL.AT_SetLocalBaseChara(GABT_GAI, GABT_ATTACHMENT);
    EVT_AT_SetPos(GABT_ATTACHMENT, GABT_PIVOT, 0.0f, 0.0f, 0.0f, 0);
    EVT_AT_SetAngY(GABT_ATTACHMENT, GABT_PIVOT, 165.0f, 0);
    EVT_AT_SetPos(GABT_PIVOT, (shen_name)-1, gabtFailurePivotPosition.x, gabtFailurePivotPosition.y, gabtFailurePivotPosition.z, 0);
    EVT_AT_SetAngY(GABT_PIVOT, (shen_name)-1, 0.0f, 0);
    FTBL.EV_AT_SetPos(GABT_SCENERY, 0x78000000, &gabtSceneryPosition);
    FTBL.EV_AT_SetAngY_0(GABT_SCENERY, 0x78000000, &gabtSceneryAngle, 0);
    EVT_AT_SetPos(GABT_RYO, GABT_ATTACHMENT, gabtFailurePlayerPosition.x, gabtFailurePlayerPosition.y, gabtFailurePlayerPosition.z, 0);
    EVT_AT_SetAngY(GABT_RYO, GABT_ATTACHMENT, 0.0f, 0);
    EVT_AT_SetPos(GABT_GAI, GABT_ATTACHMENT, gabtFailureOpponentPosition.x, gabtFailureOpponentPosition.y, gabtFailureOpponentPosition.z, 0);
    EVT_AT_SetAngY(GABT_GAI, GABT_ATTACHMENT, 0.0f, 0);
    EVT_AT_SetMot(GABT_RYO, 9476, 0.0f, 1.0f, 0x40000000, 0);
    EVT_AT_SetMot(GABT_GAI, 9475, 0.0f, 1.0f, 0x40000000, 0);
    EVT_AT_SetVoice("0232B026", 30);
    EVT_AT_SetVoice("0232B027", 140);
    EVT_AT_SetVoice("0232B028", 210);
    EVT_AT_SetVoice("0232A006", 300);
    EVT_AT_SetCam(9020, GABT_BASE, GABT_BASE, 0, 0, 0);
    EVT_AT_SetCam(9021, GABT_BASE, GABT_BASE, 0, 0, 140);
    GabtResultFadeToAlpha(30, 40);
    EVT_AT_MenCtrl(30, 0, 0, 0, 0, 255, 0, 0, 0, 360);
    return 420;
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
// @verified - p: failure producer108360; preserves all queue6/11 direct producer registrations.
std::int32_t QueueGabtFailureChoreography() {
    choreographyFrame = 0;
    HLib::EnqueueTaskWithoutParameter(GabtFailureChoreographyCallback, 4, 0x0b, static_cast<std::int32_t>(GABT_MOLE_TASK.name));
    PrepareChoreographyCharacters();
    SetChoreographyPositions(GABT_FAILURE_PIVOT_POSITION, GABT_FAILURE_OPPONENT_POSITION);
    SetChoreographyMotion(GABT_MOLE_RYO, 9476);
    SetChoreographyMotion(GABT_MOLE_GAI, 9475);
    QueueChoreographyVoice("0232B026", 30);
    QueueChoreographyVoice("0232B027", 140);
    QueueChoreographyVoice("0232B028", 210);
    QueueChoreographyVoice("0232A006", 300);
    EventSetCamera camera{
        .cleanup = 0, .camera = 9020, .eye = GABT_MOLE_BASE, .target = GABT_MOLE_BASE, .context = 0, .reserved11 = {}, .angle = 0, .delay = 0};
    EVT_AT_SetCam_Callback(&camera);
    camCtrlDisableFilmBars();
    QueueChoreographyCamera(9021, 140);
    SetScreenFilmFade(30, 255, 0, 0, 0, 40, 0, 0, 0);
    HLib::Task *task = HLib::EnqueueTaskWithParameter(EVT_AT_MenCtrl_Callback, 6, 0x0b, 0x2c, GABT_MOLE_TASK);
    RegisterEventTask(task);
    EventFilmControl &film = *static_cast<EventFilmControl *>(HLib::GetTaskParameter(task));
    film = {.cleanup = 1,
        .frames = 30,
        .startAlpha = 0,
        .startRed = 0,
        .startGreen = 0,
        .startBlue = 0,
        .targetAlpha = 255,
        .targetRed = 0,
        .targetGreen = 0,
        .targetBlue = 0,
        .delay = 360};
    return 420;
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
} // namespace shenmue::s2::areas
#endif
