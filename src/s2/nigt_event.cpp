#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/event_queued_dc.h"
#include "s2/event_sleep_dc.h"
#define RYO SHEN_NAME4('R', 'Y', 'O', '_')
#define YORU SHEN_NAME4('Y', 'O', 'R', 'U')
typedef struct NIGTTaskParameter {
    HLibTask *self, *callingParent;
    unsigned int authorCommand;
    int state;
} NIGTTaskParameter;
void NIGTMainCallback(void *data);
void NIGTExitCallback(void *data);
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
void QueueNIGTMessage(char *text);
void NIGTMessageCallback(void *data);
#endif
#else
#include "s2/nigt_event.hpp"
#include "s2/author.hpp"
#include "s2/camera.hpp"
#include "s2/character.hpp"
#include "s2/date_time.hpp"
#include "s2/event_runtime.hpp"
#include "s2/hlib.hpp"
#include "s2/lighting.hpp"
#include "s2/map_control.hpp"
#include "s2/motion_work.hpp"
#include "s2/npc_package.hpp"
#include "s2/pak.hpp"
#include "s2/player.hpp"
#include "s2/screen_film.hpp"
#include "s2/sound_program.hpp"

#include "s2/events/event_api.h"
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
namespace shenmue::s2 {
void NIGTMain(std::uintptr_t argument);
void NIGTMainCallback(void *taskData);
void NIGTExitCallback(void *taskData);

// @verified - p
void NIGTInit() {}

const ScriptAreaDefinition nigtScriptDefinition{.areaId = NIGT_AREA, .field04 = 0, .init = &NIGTInit, .main = &NIGTMain};

#endif
// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void __attribute__((section(".text.entry"))) NIGTMain(unsigned int *argument)
#else
void NIGTMain(std::uintptr_t argument)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    HLibTask *task = FTBL.HLib_EnqueueTaskWithParameter(NIGTMainCallback, 5, 11, sizeof(NIGTTaskParameter), TASK_EVNT);
    NIGTTaskParameter *params = (NIGTTaskParameter *)FTBL.HLib_GetTaskParameter(task);
#else
    HLib::Task *const task = HLib::EnqueueTaskWithParameter(NIGTMainCallback, 5, 0x0b, sizeof(NIGTTaskParameter), NIGT_TASK);
    NIGTTaskParameter *const params = static_cast<NIGTTaskParameter *>(HLib::GetTaskParameter(task));
#endif
    params->self = task;
#if defined(SHENMUE_EVENT_OVERLAY)
    params->authorCommand = *argument;
    params->callingParent = FTBL.HLib_GetCurrentTask();
#else
    params->authorCommand = *reinterpret_cast<const std::uint32_t *>(argument);
    params->callingParent = HLib::GetCurrentTask();
#endif
    params->state = 0;
#if defined(SHENMUE_EVENT_OVERLAY)
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    FTBL.EV_FreeAuthorPak(1, "0182");
#endif
#else
    FTBL.EV_FreeAuthorPak(1, NIGT_AUTHOR_PACKAGE);
#endif
    FTBL.EV_NPC_NewLoadSw_0(0);
#if defined(SHENMUE_EVENT_OVERLAY)
    FTBL.EV_SetNewSceneIndex();
#else
    (void)FTBL.EV_SetNewSceneIndex();
#endif
    FTBL.SetPlayerControlEnabled(0);
#if defined(SHENMUE_EVENT_OVERLAY)
    FTBL.HLib_SetupTaskDelay(-1);
#else
    HLib::SetupTaskDelay(-1);
#endif
}
// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void NIGTMainCallback(void *data)
#else
void NIGTMainCallback(void *taskData)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    NIGTTaskParameter *params = (NIGTTaskParameter *)data;
#else
    using enum CameraState;
    NIGTTaskParameter *const params = static_cast<NIGTTaskParameter *>(taskData);
#endif
    switch (params->state) {
    case 0: {
#if defined(SHENMUE_EVENT_OVERLAY)
        EventDateTime dateTime;
        FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(RYO), 0xf003, 0);
        FTBL.GetCurrentDateTime((DateTime *)&dateTime);
        FTBL.CreateEventCharacter(3, 0, YORU);
        if (*(unsigned short *)&dateTime.hour == 19)
            params->state = 1;
        else
            params->state = 3;
#else
        (void)mtwkRequestMotion(scenFindMotionwork(NIGT_RYO), 0xf003, MotionRegion::LowerBody);
        DateTime dateTime;
        shenGetCurrentDateTime(dateTime);
        (void)CreateEventCharacter(CharacterCreationHighModel, nullptr, NIGT_YORU);
        params->state = dateTime.hour == 19 && dateTime.minute == 0 ? 1 : 3;
#endif
        break;
    }
    case 1:
        if (!FTBL.filmCheckFadeTrackColour()) {
#if defined(SHENMUE_EVENT_OVERLAY)
            FTBL.EV_lightLoad(LIGHT_DEFAULT_DEFINITION);
#else
            EV_lightLoad(NIGT_LIGHT);
#endif
            FTBL.PushGlobalLightingProgram();
#if defined(SHENMUE_EVENT_OVERLAY)
            FTBL.CheckIsArgEquZero(1, 1);
            FTBL.SetObjectFlagByIndex(7, 1);
            FTBL.SetObjectFlagByIndex(6, 0);
            FTBL.EV_LoadAudio("AK00_000", 1);
            FTBL.EV_DisableCharacterDisplay(RYO);
            FTBL.EV_ToggleCharacterFlag(RYO);
            FTBL.EV_authSceneCtrl(params->authorCommand);
#else
            (void)CheckIsArgEquZero(1);
            (void)EV_SetObjectFlagByIndex(7, 1);
            (void)EV_SetObjectFlagByIndex(6, 0);
            (void)FTBL.EV_LoadAudio(NIGT_AUDIO_BANK, 1);
            EV_DisableCharacterDisplay(NIGT_RYO);
            EV_ToggleCharacterFlag(NIGT_RYO);
            (void)EV_authSceneCtrl(static_cast<AuthSceneCtrl>(params->authorCommand));
            // Preserve SetFadeIn's request bytes: ff 00 00 00 -> 00 00 00 00, duration 30.
#endif
            FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
#if defined(SHENMUE_EVENT_OVERLAY)
            EVT_AT_SetSample(30, 0, 0);
#else
            (void)FTBL.EV_spmBeginSampleExecute(0);
#endif
            params->state = 2;
        }
        break;
    case 2:
#if defined(SHENMUE_EVENT_OVERLAY)
        if (!FTBL.EV_authSceneCtrl(-1)) {
            FTBL.EV_EnsureCharacterDraw(RYO);
            FTBL.EV_EnableCharacterDisplay(RYO);
            FTBL.EVS_LoopCamera(0, 0, 0);
            FTBL.camCtrlSetFovTransitionTo(1);
#else
        if (static_cast<std::uint32_t>(FTBL.EV_authSceneCtrl(-1)) == 0) {
            EV_EnsureCharacterDraw(NIGT_RYO);
            EV_EnableCharacterDisplay(NIGT_RYO);
            (void)EVS_LoopCamera(0, shen_name{}, shen_name{});
            (void)FTBL.camCtrlSetFovTransitionTo(1);
#endif
            FTBL.camCtrlSetState(0);
#if defined(SHENMUE_EVENT_OVERLAY)
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
            QueueNIGTMessage("●青そろそろ倉庫の中を＆さがしてみるか");
#endif
            FTBL.HLib_SetupTaskDelay(50);
#else
            HLib::SetupTaskDelay(50);
#endif
            params->state = 4;
        }
        break;
    case 3:
#if defined(SHENMUE_EVENT_OVERLAY)
        if (!FTBL.EV_authSceneCtrl(-1)) {
            FTBL.EV_EnsureCharacterDraw(RYO);
            FTBL.EV_EnableCharacterDisplay(RYO);
#else
        if (static_cast<std::uint32_t>(FTBL.EV_authSceneCtrl(-1)) == 0) {
            EV_EnsureCharacterDraw(NIGT_RYO);
            EV_EnableCharacterDisplay(NIGT_RYO);
#endif
            FTBL.camCtrlSetState(0);
#if defined(SHENMUE_EVENT_OVERLAY)
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
            QueueNIGTMessage("●青８番倉庫…＆夜、ここにヘヴンズが…。");
#endif
            FTBL.HLib_SetupTaskDelay(50);
#else
            HLib::SetupTaskDelay(50);
#endif
            params->state = 4;
        }
        break;
    case 4:
#if defined(SHENMUE_EVENT_OVERLAY)
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        FTBL.EV_authSceneCtrl(-8);
#endif
        FTBL.EV_authSceneCtrl(SHEN_NAME4('R', 'E', 'D', 'S'));
#else
        (void)FTBL.EV_authSceneCtrl(-8);
        (void)EV_authSceneCtrl(static_cast<AuthSceneCtrl>(NIGT_FINAL_AUTHOR.name));
#endif
        params->state = 5;
        break;
    case 5: {
#if defined(SHENMUE_EVENT_OVERLAY)
        int frames = FTBL.EV_authSceneCtrl(-5);
        int current = FTBL.EV_authSceneCtrl(-6);
        if (frames - current == 30)
            EVT_AT_SetSample(30, 1, 0);
        if (!FTBL.EV_authSceneCtrl(-1)) {
            EVT_AT_SetSample(30, 0, 0);
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
            FTBL.EV_EnableCharacterDisplay(RYO);
            FTBL.EV_EnsureCharacterDraw(RYO);
            FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
#endif
            FTBL.SetScenarioCharacterKillMode(YORU, 1);
            FTBL.HLib_SetCurrentTaskTo(NIGTExitCallback);
#else
        const std::uint32_t currentFrame = static_cast<std::uint32_t>(FTBL.EV_authSceneCtrl(-6));
        const std::uint32_t framesRemaining = static_cast<std::uint32_t>(EV_authSceneCtrl(AuthSceneCtrl::GetFramesRemaining));
        if (framesRemaining - currentFrame == 30U)
            spmFadeOut();
        if (static_cast<std::uint32_t>(FTBL.EV_authSceneCtrl(-1)) == 0) {
            (void)FTBL.EV_spmBeginSampleExecute(0);
            SetCharaKill(NIGT_YORU, 1);
            HLib::SetCurrentTaskTo(NIGTExitCallback);
#endif
        }
        break;
    }
#if !defined(SHENMUE_EVENT_OVERLAY)
    default:
        return;
#endif
    }
}
// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void NIGTExitCallback(void *data)
#else
void NIGTExitCallback(void *taskData)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    NIGTTaskParameter *params = (NIGTTaskParameter *)data;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    FTBL.LoadCutsceneAndSoundProgramForArea();
    FTBL.EVS_LoopCamera(0, 0, 0);
    FTBL.camCtrlSetFovTransitionTo(1);
    FTBL.camCtrlSetState(0);
    FTBL.SetPlayerControlEnabled(1);
    FTBL.HLib_ResolveDeferredCallback(FTBL.HLib_GetCurrentParentTask());
#else
    FTBL.EV_FreeAuthorPak(0, "0182");
#endif
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, "NIGT", 0, 0);
    FTBL.EV_HLKillOtherHierarchyTask(params->self);
    FTBL.EV_scenQueueLoad(g_actNumber, SHEN_NAME4('A', 'K', 'A', '3'), 1);
#else
    NIGTTaskParameter *const params = static_cast<NIGTTaskParameter *>(taskData);
    FTBL.EV_FreeAuthorPak(0, NIGT_AUTHOR_PACKAGE);
    (void)EV_pakUtils(PakCategory::Package, PakPackageOp::Free, reinterpret_cast<std::uintptr_t>(NIGT_PACKAGE), 0, 0);
    HLib::EV_HLKillOtherHierarchyTask(params->self);
    EV_scenQueueLoad(g_actNumber, NIGT_RETURN_AREA, 1);
#endif
}
#if defined(SHENMUE_EVENT_OVERLAY) && SHENMUE_TARGET_S2_DC_JP_GAMEJAM
void QueueNIGTMessage(char *text) {
    HLibTask *task = FTBL.HLib_EnqueueTaskWithoutParameter(NIGTMessageCallback, 4, 11, TASK_EVNT);
    FTBL.dbgPrintEventMessage(text);
    FTBL.HLib_SetupTimedTask(task, 40);
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY) && SHENMUE_TARGET_S2_DC_JP_GAMEJAM
void NIGTMessageCallback(void *data) {
    FTBL.ctrlStopSubtitles();
    FTBL.HLib_DestroyCurrentTask();
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
} // namespace shenmue::s2

#endif
