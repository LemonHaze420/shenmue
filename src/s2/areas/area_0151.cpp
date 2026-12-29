#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/event_queued_dc.h"
#define RYO SHEN_NAME4('R', 'Y', 'O', '_')
#define WB00 SHEN_NAME4('W', 'B', '0', '0')
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
#define FIRST_AUTHOR SHEN_NAME4('B', '0', '0', '0')
#define SECOND_AUTHOR SHEN_NAME4('B', '0', '1', '0')
#else
#define FIRST_AUTHOR SHEN_NAME4('1', '5', '1', 'A')
#define SECOND_AUTHOR SHEN_NAME4('1', '5', '1', 'B')
#endif
#define ANP1 SHEN_NAME4('A', 'N', 'P', '1')
typedef struct E0151TaskParameter {
    HLibTask *self;
    unsigned int selection;
    short state, reserved0a;
} E0151TaskParameter;
typedef struct E0151LoopParameter {
    E0151TaskParameter *parent;
} E0151LoopParameter;
void E0151MainCallback(void *data);
void QueueE0151Loop(E0151TaskParameter *parent);
void E0151LoopCallback(void *data);
void ConfigureE0151Environment(void);
void CleanupE0151(E0151TaskParameter *parent);
void SetupE0151Characters(void);
void RestoreE0151Characters(void);
void PrepareActor(shen_name name);
void RestoreActor(shen_name name);
#else
#include "s2/areas/area_0151.hpp"
#include "s2/pak.hpp"
#include "s2/character.hpp"

#include "s2/author.hpp"
#include "s2/author_viewer_event.hpp"
#include "s2/conversation.hpp"
#include "s2/date_time.hpp"
#include "s2/event_runtime.hpp"
#include "s2/input.hpp"
#include "s2/lighting.hpp"
#include "s2/map_assets.hpp"
#include "s2/map_control.hpp"
#include "s2/motion.hpp"
#include "s2/motion_work.hpp"
#include "s2/npc_package.hpp"
#include "s2/player.hpp"
#include "s2/npc.hpp"
#include "s2/sound_program.hpp"
#include "s2/camera.hpp"
#include "s2/event_queued.hpp"
#include "s2/save.hpp"
#include "s2/screen_film.hpp"

#include <bit>

#include "s2/events/event_api.h"
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
namespace shenmue::s2::areas {
namespace {
void E0151Main(std::uintptr_t argument);
void E0151MainCallback(void *taskData);
void E0151LoopCallback(void *taskData);
void ConfigureE0151Environment();
void CleanupE0151(E0151TaskParameter *parent);

void E0151MainCallback(void *taskData);
void E0151LoopCallback(void *taskData);

// @verified - p
void E0151Init() {}

#endif
// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void __attribute__((section(".text.entry"))) E0151Main(unsigned int *argument)
#else
void E0151Main(std::uintptr_t argument)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    HLibTask *task;
    E0151TaskParameter *parent;
#endif
    FTBL.SetPlayerControlEnabled(0);
#if defined(SHENMUE_EVENT_OVERLAY)
    task = FTBL.HLib_EnqueueTaskWithParameter(E0151MainCallback, 4, 11, sizeof(E0151TaskParameter), TASK_EVNT);
    parent = (E0151TaskParameter *)FTBL.HLib_GetTaskParameter(task);
#else
    HLib::Task *const task = HLib::EnqueueTaskWithParameter(E0151MainCallback, 4, 0x0b, 0x10, AREA_AUTHOR_TASK);
    E0151TaskParameter *const parent = static_cast<E0151TaskParameter *>(HLib::GetTaskParameter(task));
#endif
    parent->self = task;
#if defined(SHENMUE_EVENT_OVERLAY)
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    parent->state = 1;
#else
    parent->state = 2;
#endif
    if (g_currentMap == WB00)
        parent->selection = *argument;
    else
        parent->selection = g_entryPoint != 0;
#else
    parent->selection =
        g_currentMap.name == AREA_0151_WB00.name ? *reinterpret_cast<const std::uint32_t *>(argument) : static_cast<std::uint32_t>(g_entryPoint != 0);
    parent->state = 2;
#endif
    ConfigureE0151Environment();
}
// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void E0151MainCallback(void *data)
#else
void E0151MainCallback(void *taskData)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    E0151TaskParameter *parent = (E0151TaskParameter *)data;
    switch (parent->state) {
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    case 1:
        QueueE0151Loop(parent);
        break;
    case 3:
        CleanupE0151(parent);
        break;
#else
    case 0:
        FTBL.EV_NPC_NewLoadSw_0(1);
        FTBL.LoadCutsceneAndSoundProgramForArea();
        FTBL.EV_spmBeginSampleExecute(0);
        FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
        FTBL.SetRenderClockAndCompassTo(0);
        parent->state = 1;
        break;
    case 1:
        if (!FTBL.filmCheckFadeTrackColour())
            parent->state = 4;
        break;
    case 2:
        QueueE0151Loop(parent);
        break;
    case 4:
        CleanupE0151(parent);
        break;
#endif
#else
    E0151TaskParameter *const parent = static_cast<E0151TaskParameter *>(taskData);
    if (parent->state == 2) {
        HLib::Task *const task = HLib::EnqueueTaskWithParameter(E0151LoopCallback, 4, 0x0b, 0x8, AREA_AUTHOR_TASK);
        E0151LoopParameter *const child = static_cast<E0151LoopParameter *>(HLib::GetTaskParameter(task));
        child->parent = parent;
        FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
        FTBL.EV_spmBeginSampleExecute(0);
        mtwkSetExtraFlag(scenFindMotionwork(AREA_AUTHOR_RYO), 6, 2);
        EV_SetCharacterAlphaEnabled(AREA_AUTHOR_RYO, false);
        FTBL.EV_NPC_NewLoadSw_0(1);
        EV_authSceneCtrl(static_cast<AuthSceneCtrl>(parent->selection == 0 ? AREA_0151_151A.name : AREA_0151_151B.name));
        parent->state = 3;
    } else if (parent->state == 4)
        CleanupE0151(parent);
    else if (parent->state == 1) {
        if (!FTBL.filmCheckFadeTrackColour())
            parent->state = 4;
    } else if (parent->state == 0) {
        FTBL.EV_NPC_NewLoadSw_0(1);
        sbtLoadProgram();
        FTBL.EV_spmBeginSampleExecute(0);
        FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
        FTBL.SetRenderClockAndCompassTo(0);
        parent->state = 1;
#endif
    }
}
#if defined(SHENMUE_EVENT_OVERLAY)
void QueueE0151Loop(E0151TaskParameter *parent) {
    HLibTask *task = FTBL.HLib_EnqueueTaskWithParameter(E0151LoopCallback, 4, 11, sizeof(E0151LoopParameter), TASK_EVNT);
    E0151LoopParameter *child = (E0151LoopParameter *)FTBL.HLib_GetTaskParameter(task);
    child->parent = parent;
    FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
    FTBL.EV_spmBeginSampleExecute(0);
    SetupE0151Characters();
    FTBL.EV_NPC_NewLoadSw_0(1);
    if (parent->selection != 0)
        FTBL.EV_authSceneCtrl(SECOND_AUTHOR);
    else
        FTBL.EV_authSceneCtrl(FIRST_AUTHOR);
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    parent->state = 2;
#else
    parent->state = 3;
#endif
}
#endif
// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void E0151LoopCallback(void *data)
#else
void E0151LoopCallback(void *taskData)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    E0151LoopParameter *child = (E0151LoopParameter *)data;
    if (!FTBL.EV_authSceneCtrl(-1)) {
        RestoreE0151Characters();
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        child->parent->state = 3;
        FTBL.SetScreenFilmFade(30, 0, 0, 0, 0, 255, 0, 0, 0);
        FTBL.HLib_SetupTimedTask(child->parent->self, 30);
#else
        child->parent->state = 0;
        FTBL.SetScreenFilmFade(0, 0, 0, 0, 0, 255, 0, 0, 0);
        FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(RYO), 0xf003, 0);
        EVT_AT_SetPos(RYO, -1, 335.85f, 127.0f, 275.0f, 0);
        EVT_AT_SetAng(RYO, -1, 0, 355.67f, 0, 0);
        FTBL.camCtrlSetFovTransitionTo(1);
        FTBL.camCtrlSetState(0);
#endif
        FTBL.HLib_DestroyCurrentEventTask();
    }
#else
    using enum CameraState;
    if (static_cast<std::uint32_t>(FTBL.EV_authSceneCtrl(-1)) != 0)
        return;
    mtwkSetExtraFlag(scenFindMotionwork(AREA_AUTHOR_RYO), 6, 0);
    EV_SetCharacterAlphaEnabled(AREA_AUTHOR_RYO, true);
    static_cast<E0151LoopParameter *>(taskData)->parent->state = 0;
    FTBL.SetScreenFilmFade(0, 0, 0, 0, 0, 255, 0, 0, 0);
    mtwkRequestMotion(scenFindMotionwork(AREA_AUTHOR_RYO), 0xf003, MotionRegion::LowerBody);
    EventSetPosition position{0, AREA_AUTHOR_RYO, AREA_AUTHOR_INVALID, {335.85f, 127.0f, 275.0f}, 0.0f};
    EVT_AT_SetPosRot(&position);
    EventSetRawAngle rotation{0, AREA_AUTHOR_RYO, AREA_AUTHOR_INVALID, {0, 64747, 0}, 0.0f};
    EVT_AT_SetAng_Callback(&rotation);
    FTBL.camCtrlSetFovTransitionTo(1);
    FTBL.camCtrlSetState(0);
    FTBL.HLib_DestroyCurrentTask();
#endif
}
// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void ConfigureE0151Environment(void)
#else
void ConfigureE0151Environment()
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    Vector3 center = {335.84f, 126.0f, 275.82f};
    FTBL.npcSetAreaName(ANP1, &center, 4.0f, 1);
#else
    const Vector3 center{335.84f, 126.0f, 275.82f};
    npcSetAreaName(AREA_0151_ANP1, &center, 4.0f, 1);
#endif
    FTBL.EV_SetNewSceneIndex();
#if defined(SHENMUE_EVENT_OVERLAY)
    FTBL.EV_FreeAuthorPak(1, "0151");
#else
    FTBL.EV_FreeAuthorPak(1, AREA_0151_CONVERSATION);
#endif
    FTBL.EV_LoadCutsceneFromCurrentScene("0151A000");
}
// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void CleanupE0151(E0151TaskParameter *parent)
#else
void CleanupE0151(E0151TaskParameter *parent)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    FTBL.EV_FreeAuthorPak(0, "0151");
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, "0151A", 0, 0);
    FTBL.npcSetAreaName(ANP1, 0, 0, 0);
    FTBL.HLib_DestroyTask(parent->self);
    if (g_currentMap == WB00) {
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        FTBL.LoadCutsceneAndSoundProgramForArea();
        EVT_AT_SetPos(RYO, -1, 335.85f, 127.0f, 275.0f, 0);
        EVT_AT_SetAng(RYO, -1, 0, 355.67f, 0, 0);
        FTBL.camCtrlSetFovTransitionTo(1);
        FTBL.camCtrlSetState(0);
        FTBL.SetPlayerControlEnabled(1);
        FTBL.EV_spmBeginSampleExecute(0);
        FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
#else
        FTBL.SetPlayerControlEnabled(1);
#endif
    } else
        FTBL.EV_scenQueueLoad(g_actNumber, g_currentMap, g_entryPoint);
#else
    FTBL.EV_FreeAuthorPak(0, AREA_0151_CONVERSATION);
    EV_pakUtils(PakCategory::Package, PakPackageOp::Free, reinterpret_cast<std::uintptr_t>("0151A"), 0);
    npcSetAreaName(AREA_0151_ANP1, nullptr, 0.0f, 0);

    EV_CleanupMapControlTask();
    HLib::DestroyTask(parent->self);
    if (g_currentMap.name == AREA_0151_WB00.name)
        FTBL.SetPlayerControlEnabled(1);
    else
        EV_scenQueueLoad(g_actNumber, g_currentMap, g_entryPoint);
#endif
}
#if defined(SHENMUE_EVENT_OVERLAY)
void SetupE0151Characters(void) {
    PrepareActor(RYO);
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void RestoreE0151Characters(void) {
    RestoreActor(RYO);
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void PrepareActor(shen_name name) {
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(name), 6, 2);
    FTBL.EV_SetCharacterAlphaEnabled(name, 0);
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void RestoreActor(shen_name name) {
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(name), 6, 0);
    FTBL.EV_SetCharacterAlphaEnabled(name, 1);
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
} // namespace

const ScriptAreaDefinition area0151ScriptDefinition{.areaId = AREA_0151_AREA, .field04 = 0, .init = E0151Init, .main = E0151Main};

} // namespace shenmue::s2::areas

#endif
