#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/event_sleep_dc.h"
#include "s2/event_queued_dc.h"
#include "s2/event_utility_dc.h"
#define PLAYER SHEN_NAME4('R', 'Y', 'O', '_')
#define WTA0 SHEN_NAME4('W', 'T', 'A', '0')
#define AREA0033 SHEN_NAME4('0', '0', '3', '3')
#define ACTOR(a, b, c, d) SHEN_NAME4(a, b, c, d)
typedef struct E0033TaskParameter {
    HLibTask *self;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    void *motion;
#endif
    short selection, state;
    signed char mode;
    unsigned char nextDay;
    short reserved;
} E0033TaskParameter;
typedef struct E0033LoopParameter {
    E0033TaskParameter *parent;
} E0033LoopParameter;
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
shen_name e0033Characters[] = {ACTOR('S', 'Y', 'P', '_'), ACTOR('K', 'U', 'N', '_'), ACTOR('S', 'Y', 'X', '_'), ACTOR('S', 'Y', 'E', '_'), -1};
#endif
shen_name e0033First[] = {ACTOR('S', 'Y', 'X', '_'), ACTOR('S', 'Y', 'E', '_'), -1};
shen_name e0033Second[] = {ACTOR('S', 'Y', 'P', '_'), ACTOR('K', 'U', 'N', '_'), -1};
shen_name *e0033Selected[] = {e0033First, e0033Second, 0};
int e0033LoadingFrame = 0;
void E0033MainCallback(void *data);
void QueueE0033Loop(E0033TaskParameter *parent);
void E0033LoopCallback(void *data);
void E0033LoadingCallback(void *data);
void E0033AlternateLoopCallback(void *data);
void ConfigureE0033Environment(void);
void CleanupE0033(E0033TaskParameter *parent);
void SetupE0033Characters(signed char mode);
void RestoreE0033Characters(signed char mode);
void PrepareE0033Character(shen_name character);
void RestoreE0033Character(shen_name character);
void HideE0033Prop(shen_name character);
void ShowE0033Prop(shen_name character);
#else
#include "s2/areas/area_0033.hpp"
#include "s2/pak.hpp"
#include "s2/author.hpp"
#include "s2/author_viewer_event.hpp"
#include "s2/character.hpp"
#include "s2/conversation.hpp"
#include "s2/date_time.hpp"
#include "s2/event_runtime.hpp"
#include "s2/event_queued.hpp"
#include "s2/camera.hpp"
#include "s2/input.hpp"
#include "s2/lighting.hpp"
#include "s2/map_assets.hpp"
#include "s2/map_control.hpp"
#include "s2/motion_work.hpp"
#include "s2/npc.hpp"
#include "s2/npc_package.hpp"
#include "s2/player.hpp"
#include "s2/save.hpp"
#include "s2/screen_film.hpp"
#include "s2/sound_program.hpp"
#include "s2/weather.hpp"
#include "s2/load_title.hpp"
#include "s2/events/event_api.h"
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
namespace shenmue::s2::areas {
namespace {
void E0033Main(std::uintptr_t argument);
void E0033MainCallback(void *data);
void QueueE0033Loop(E0033TaskParameter *parent);
void E0033LoopCallback(void *data);
void E0033LoadingCallback(void *);
void E0033AlternateLoopCallback(void *data);
void CleanupE0033(E0033TaskParameter *parent);
void SetupE0033Characters(std::int8_t mode);
void RestoreE0033Characters(std::int8_t mode);

std::int32_t e0033LoadingFrame;
void E0033LoadingCallback(void *data);
void E0033AlternateLoopCallback(void *data);
void E0033MainCallback(void *data);
void E0033LoopCallback(void *data);
// @verified - p
void E0033Init() {
    e0033LoadingFrame = 0;
}

#endif
// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void __attribute__((section(".text.entry"))) E0033Main(short *argument)
#else
void E0033Main(std::uintptr_t argument)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    HLibTask *task;
    E0033TaskParameter *parent;
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    FTBL.EventFunction870(0);
    FTBL.SetScenarioFollowCharacter(0);
#endif
#else
    ReleaseNpcScriptRouteOwner();
    SetScenarioFollowCharacter(shen_name{});
#endif
    FTBL.EV_NPC_NewLoadSw_0(0);
    FTBL.EV_ResetFreeTalkFlags();
#if defined(SHENMUE_EVENT_OVERLAY)
    task = FTBL.HLib_EnqueueTaskWithParameter(E0033MainCallback, 4, 11, sizeof(E0033TaskParameter), TASK_EVNT);
    parent = (E0033TaskParameter *)FTBL.HLib_GetTaskParameter(task);
#else
    HLib::Task *const task = HLib::EnqueueTaskWithParameter(E0033MainCallback, 4, 0x0b, 0x10, AREA_AUTHOR_TASK);
    E0033TaskParameter *const parent = static_cast<E0033TaskParameter *>(HLib::GetTaskParameter(task));
#endif
    parent->self = task;
#if defined(SHENMUE_EVENT_OVERLAY)
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    parent->state = 1;
    if (g_currentMap == WTA0) {
        parent->selection = 0;
        parent->mode = 0;
    } else {
        parent->motion = FTBL.ReadMotiFromDirectory(g_actNumber, g_currentMap, "0033A.MOT");
        parent->selection = (unsigned int)g_entryPoint < 9 ? g_entryPoint : 0;
        parent->mode = g_entryPoint != 0;
    }
    ConfigureE0033Environment();
    Queue_EVT_UTL_LoadNPCChara_3(e0033Selected[parent->mode], parent->self);
#else
    parent->nextDay = 0;
    ConfigureE0033Environment();
    if (g_currentMap == WTA0) {
        parent->state = 1;
        parent->selection = *argument;
        parent->mode = 0;
        Queue_EVT_UTL_LoadNPCChara_3(e0033Selected[0], parent->self);
    } else {
        parent->selection = 0;
        parent->state = 0;
        Queue_EVT_UTL_LoadNPCChara_3(e0033Characters, parent->self);
    }
#endif
#else
    parent->nextDay = 0;
    FTBL.SetPlayerControlEnabled(0);
    FTBL.EV_SetNewSceneIndex();
    FTBL.EV_FreeAuthorPak(1, "0033");
    FTBL.EV_FreeAuthorPak(1, "0192");
    if (g_currentMap.name == AREA_0033_WTA0.name)
        EV_DisableCharacterDisplay(AREA_0033_LIGHT_1);
    else {
        if (static_cast<std::uint32_t>(g_entryPoint - 4) > 4)
            EV_lightLoad(AREA_0033_LIGHT_1);
        else {
            EV_DisableCharacterDisplay(AREA_0033_FIRE);
            EV_SetObjectFlagByIndex(2, 0);
            EV_lightLoad(AREA_0033_LIGHT_0);
        }
        FTBL.PushGlobalLightingProgram();
    }
    if (g_currentMap.name == AREA_0033_WTA0.name) {
        parent->state = 1;
        parent->selection = *reinterpret_cast<const std::int16_t *>(argument);
        parent->mode = 0;
        Queue_EVT_UTL_LoadNPCChara_3(AREA_0033_SELECTED_CHARACTERS[0], parent->self);
    } else {
        parent->selection = 0;
        parent->state = 0;
        Queue_EVT_UTL_LoadNPCChara_3(AREA_0033_CHARACTERS, parent->self);
    }
#endif
}
// @verified - p
void E0033MainCallback(void *data)
{
#if defined(SHENMUE_EVENT_OVERLAY)
    E0033TaskParameter *parent = (E0033TaskParameter *)data;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    switch (parent->state) {
    case 1:
        QueueE0033Loop(parent);
        break;
    case 3:
        CleanupE0033(parent);
        break;
    }
#else
    switch (parent->state) {
    case 0: {
        unsigned int input = FTBL.EVT_GetControllerInput(0, 1);
        if (input == 1024)
            parent->state = 1;
        else if (input == 64) {
            if (--parent->selection < 0)
                parent->selection = 8;
        } else if (input == 128) {
            if (++parent->selection > 8)
                parent->selection = 0;
        }
        switch (parent->selection) {
        case 0:
            FTBL.SetDebugScreenTextPosition(2, 4);
            FTBL.DebugLogToScreen("0033A000.c\n");
            break;
        case 1:
            FTBL.SetDebugScreenTextPosition(2, 4);
            FTBL.DebugLogToScreen("0033A010.c\n");
            break;
        case 2:
            FTBL.SetDebugScreenTextPosition(2, 4);
            FTBL.DebugLogToScreen("0033A011.c\n");
            break;
        case 3:
            FTBL.SetDebugScreenTextPosition(2, 4);
            FTBL.DebugLogToScreen("0033A012.c\n");
            break;
        case 4:
            FTBL.SetDebugScreenTextPosition(2, 4);
            FTBL.DebugLogToScreen("0033A020.c\n");
            break;
        case 5:
            FTBL.SetDebugScreenTextPosition(2, 4);
            FTBL.DebugLogToScreen("0033A021.c\n");
            break;
        case 6:
            FTBL.SetDebugScreenTextPosition(2, 4);
            FTBL.DebugLogToScreen("0033A022.c\n");
            break;
        case 7:
            FTBL.SetDebugScreenTextPosition(2, 4);
            FTBL.DebugLogToScreen("0033A030.c\n");
            break;
        case 8:
            FTBL.SetDebugScreenTextPosition(2, 4);
            FTBL.DebugLogToScreen("0033A040.c\n");
            break;
        }
        FTBL.SetDebugScreenTextPosition(2, 5);
        FTBL.DebugLogToScreen("seqdata%x.avb\n", parent->selection);
        break;
    }
    case 1:
        QueueE0033Loop(parent);
        break;
    case 3:
        CleanupE0033(parent);
        break;
    }
#endif
#else
    E0033TaskParameter *const parent = static_cast<E0033TaskParameter *>(data);
    if (parent->state == 1)
        QueueE0033Loop(parent);
    else if (parent->state == 3)
        CleanupE0033(parent);
    else if (parent->state == 0) {
        const std::int16_t input = static_cast<std::int16_t>(EVT_GetControllerInput(0, INPUT_PRESSED));
        if (input == 1024)
            parent->state = 1;
        else if (input == 64) {
            if (--parent->selection < 0)
                parent->selection = 8;
        } else if (input == 128 && ++parent->selection > 8)
            parent->selection = 0;
        if (parent->selection >= 0 && parent->selection <= 8) {
            EV_set_debug_text_pos(2, 4);
            EV_debug_log_to_screen(AREA_0033_DEBUG_NAMES[parent->selection]);
        }
        EV_set_debug_text_pos(2, 5);
        EV_debug_log_to_screen("seqdata%x.avb\n", parent->selection);
    }
#endif
}
// @verified - p
void QueueE0033Loop(E0033TaskParameter *parent)
{
#if defined(SHENMUE_EVENT_OVERLAY)
    HLibTaskCallback callbacks[] = {E0033LoopCallback, E0033AlternateLoopCallback};
    int index =
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        parent->selection != 0;
#else
        parent->selection > 1;
#endif
    HLibTask *task = FTBL.HLib_EnqueueTaskWithParameter(callbacks[index], 4, 11, sizeof(E0033LoopParameter), TASK_EVNT);
    E0033LoopParameter *child = (E0033LoopParameter *)FTBL.HLib_GetTaskParameter(task);
#else
    HLib::Task *const task =
        HLib::EnqueueTaskWithParameter(parent->selection > 1 ? E0033AlternateLoopCallback : E0033LoopCallback, 4, 0x0b, 0x8, AREA_AUTHOR_TASK);
    E0033LoopParameter *const child = static_cast<E0033LoopParameter *>(HLib::GetTaskParameter(task));
#endif
    child->parent = parent;
    SetupE0033Characters(parent->mode);
#if defined(SHENMUE_EVENT_OVERLAY)
    if (g_currentMap == WTA0) {
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        FTBL.EV_LoadCutsceneFromCurrentScene("0192E000");
#endif
#else
    AuthSceneCtrl author;
    if (g_currentMap.name == AREA_0033_WTA0.name) {
#endif
        FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
        FTBL.EV_authSceneCtrl(-8);
#if defined(SHENMUE_EVENT_OVERLAY)
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        FTBL.EV_authSceneCtrl(SHEN_NAME4('0', '1', '9', '2'));
#else
        if (parent->selection) {
            parent->nextDay = 1;
            FTBL.EV_authSceneCtrl(SHEN_NAME4('1', '9', '2', 'B'));
        } else
            FTBL.EV_authSceneCtrl(SHEN_NAME4('1', '9', '2', 'A'));
#endif
    } else if (parent->selection) {
#else
        if (parent->selection != 0) {
            parent->nextDay = 1;
            author = static_cast<AuthSceneCtrl>(AREA_0033_AUTHOR_192B.name);
        } else
            author = static_cast<AuthSceneCtrl>(AREA_0033_AUTHOR_192A.name);
    } else if (parent->selection != 0) {
#endif
        FTBL.EV_authSceneCtrl(-8);
        FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
#if defined(SHENMUE_EVENT_OVERLAY)
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        FTBL.EV_LoadCutsceneFromCurrentScene("0033A000");
#else
        FTBL.EV_LoadCutsceneFromCurrentScene("0033A010");
#endif
        FTBL.EV_authSceneCtrl(parent->selection);
#else
        FTBL.EV_LoadCutsceneFromCurrentScene("0033A010");
        author = static_cast<AuthSceneCtrl>(parent->selection);
#endif
    } else {
#if defined(SHENMUE_EVENT_OVERLAY)
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        FTBL.EV_LoadCutsceneFromCurrentScene("0033A000");
#endif
        FTBL.EV_authSceneCtrl(AREA0033);
#else
        FTBL.EV_LoadCutsceneFromCurrentScene("0033A000");
        author = static_cast<AuthSceneCtrl>(AREA_0033_AREA.name);
#endif
    }
#if !defined(SHENMUE_EVENT_OVERLAY)
    EV_authSceneCtrl(author);
#endif
    parent->state = 2;
}
// @verified - p
void E0033LoopCallback(void *data)
{
#if defined(SHENMUE_EVENT_OVERLAY)
    E0033LoopParameter *child = (E0033LoopParameter *)data;
    short frame = FTBL.EV_authSceneCtrl(-6);
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    if (child->parent->selection == 1 || g_currentMap != WTA0) {
#else
    if (child->parent->selection == 2 && g_currentMap == WTA0) {
#endif
        switch (frame) {
        case 971:
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
            if (!child->parent->nextDay)
#endif
            {
                EventDateTime time;
                FTBL.GetCurrentDateTime((DateTime *)&time);
#else
    E0033LoopParameter *const child = static_cast<E0033LoopParameter *>(data);
    E0033TaskParameter *const parent = child->parent;
    const std::int32_t frame = static_cast<std::int32_t>(FTBL.EV_authSceneCtrl(-6));
    if (parent->selection == 2 && g_currentMap.name == AREA_0033_WTA0.name) {
        if (frame == 971) {
            if (parent->nextDay == 0) {
                DateTime time;
                shenGetCurrentDateTime(time);
#endif
                time.hour = 23;
                time.minute = 30;
#if defined(SHENMUE_EVENT_OVERLAY)
                FTBL.Shenmue_SetCurrentDateTimeTo((DateTime *)&time);
#else
                SetCurrentDateTimeTo(time);
#endif
            }
#if defined(SHENMUE_EVENT_OVERLAY)
            FTBL.Queue_ST_LoadTitleFadeIn(SHEN_NAME4('W', 'T', 'S', 'H'));
            FTBL.EV_authSceneCtrl(-2);
            FTBL.HLib_SetCurrentTaskTo(E0033LoadingCallback);
            break;
        case 1100:
            FTBL.SetPlayerGameFlags(4, 0);
            break;
#else
            Queue_ST_LoadTitleFadeIn(AREA_0033_WTSH);
            EV_authSceneCtrl(AuthSceneCtrl::SetAuthorStopped);
            HLib::SetCurrentTaskTo(E0033LoadingCallback);
        } else if (frame == 1100)
            SetPlayerGameFlags(PlayerGameFlagMode::Bit5, nullptr);
    }
    if (FTBL.EV_authSceneCtrl(-1))
        return;
    FTBL.SetScreenFilmFade(0, 0, 0, 0, 0, 255, 0, 0, 0);
    if (parent->selection > 1) {
        if (g_currentMap.name == AREA_0033_WTA0.name) {
            RestoreE0033Characters(parent->mode);
            parent->state = 3;
            HLib::SetupTimedTask(parent->self, 60);
            FTBL.HLib_DestroyCurrentTask();
            return;
#endif
        }
#if !defined(SHENMUE_EVENT_OVERLAY)
    } else if (g_currentMap.name == AREA_0033_WTA0.name) {
        parent->selection = 2;
        FTBL.EV_authSceneCtrl(-7);
        EV_authSceneCtrl(static_cast<AuthSceneCtrl>(AREA_0033_AREA.name));
        FTBL.EV_LoadCutsceneFromCurrentScene("0033A000");
        return;
#endif
    }
#if defined(SHENMUE_EVENT_OVERLAY)
    if (!FTBL.EV_authSceneCtrl(-1)) {
        FTBL.SetScreenFilmFade(0, 0, 0, 0, 0, 255, 0, 0, 0);
        if (
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
            !child->parent->selection
#else
            child->parent->selection < 2
#endif
            && g_currentMap == WTA0) {
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
            child->parent->selection = 1;
#else
            child->parent->selection = 2;
            FTBL.EV_authSceneCtrl(-7);
#endif
            FTBL.EV_authSceneCtrl(AREA0033);
            FTBL.EV_LoadCutsceneFromCurrentScene("0033A000");
        } else {
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
            RestoreE0033Characters(child->parent->mode);
            FTBL.HLib_SetupTimedTask(child->parent->self, 60);
            child->parent->state = 3;
#else
            if (g_currentMap == WTA0) {
                RestoreE0033Characters(child->parent->mode);
                child->parent->state = 3;
                FTBL.HLib_SetupTimedTask(child->parent->self, 60);
            } else
                child->parent->state = 0;
#endif
            FTBL.HLib_DestroyCurrentTask();
        }
    }
#else
    parent->state = 0;
    FTBL.HLib_DestroyCurrentTask();
#endif
}
// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void E0033LoadingCallback(void *data)
#else
void E0033LoadingCallback(void *)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    switch (e0033LoadingFrame) {
    case 120:
        FTBL.ST_LoadTitleFade();
        break;
    case 150:
        FTBL.EV_authSceneCtrl(-3);
        FTBL.HLib_SetCurrentTaskTo(E0033LoopCallback);
        e0033LoadingFrame = 0;
        break;
    }
    e0033LoadingFrame++;
#else
    if (e0033LoadingFrame == 120) {
        ST_LoadTitleFade();
        ++e0033LoadingFrame;
    } else if (e0033LoadingFrame == 150) {
        EV_authSceneCtrl(AuthSceneCtrl::ResetAuthorStopped);
        HLib::SetCurrentTaskTo(E0033LoopCallback);
        e0033LoadingFrame = 1;
    } else
        ++e0033LoadingFrame;
#endif
}
// @verified - p
void E0033AlternateLoopCallback(void *data)
{
#if defined(SHENMUE_EVENT_OVERLAY)
    E0033LoopParameter *child = (E0033LoopParameter *)data;
    if (!FTBL.EV_authSceneCtrl(-1)) {
        FTBL.SetScreenFilmFade(0, 0, 0, 0, 0, 255, 0, 0, 0);
        RestoreE0033Characters(child->parent->mode);
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        child->parent->state = 3;
#else
        child->parent->state = 0;
#endif
        FTBL.HLib_DestroyCurrentTask();
    }
#else
    E0033TaskParameter *const parent = static_cast<E0033LoopParameter *>(data)->parent;
    if (FTBL.EV_authSceneCtrl(-1))
        return;
    FTBL.SetScreenFilmFade(0, 0, 0, 0, 0, 255, 0, 0, 0);
    RestoreE0033Characters(parent->mode);
    parent->state = 0;
    FTBL.HLib_DestroyCurrentTask();
#endif
}
#if defined(SHENMUE_EVENT_OVERLAY)
void ConfigureE0033Environment(void) {
    FTBL.SetPlayerControlEnabled(0);
    FTBL.EV_SetNewSceneIndex();
    FTBL.EV_FreeAuthorPak(1, "0033");
    FTBL.EV_FreeAuthorPak(1, "0192");
    if (g_currentMap != WTA0) {
        switch ((unsigned int)g_entryPoint) {
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
            FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('f', 'i', 'r', 'e'));
            FTBL.SetObjectFlagByIndex(2, 0);
            FTBL.EV_lightLoad(SHEN_NAME4('0', '0', '0', '0'));
            break;
        default:
            FTBL.EV_lightLoad(SHEN_NAME4('0', '0', '0', '1'));
            break;
        }
        FTBL.PushGlobalLightingProgram();
    } else
        FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('0', '0', '0', '1'));
}
#endif
// @verified - p
void CleanupE0033(E0033TaskParameter *parent)
{
#if defined(SHENMUE_EVENT_OVERLAY)
    EVT_UTL_FreeNPCChara(e0033Selected[parent->mode]);
    AdvanceSleepToMorning();
    FTBL.EV_stepSetFlags(39, 0);
#else
    for (const shen_name *character = AREA_0033_SELECTED_CHARACTERS[parent->mode]; character->name != AREA_AUTHOR_INVALID.name; ++character)
        if (ctrlGetScenarioChara(*character)) {
            EV_npcLockUnlock(*character);
            EV_npcFree(*character);
        }
    shenUpdateCurrentDateTime();
    EV_stepSetFlags(0, 39);
#endif
    FTBL.EV_FreeAuthorPak(0, "0033");
    FTBL.EV_FreeAuthorPak(0, "0192");
#if defined(SHENMUE_EVENT_OVERLAY)
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, "0033A", 0, 0);
    FTBL.HLib_DestroyTask(parent->self);
    if (g_currentMap == WTA0) {
        FTBL.SetSceneInfos(2, WTA0, 99);
        FTBL.StartShowScreenOfId(4);
    } else {
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        FTBL.DeleteMotion(parent->motion);
        FTBL.scenSetTaskFlags(9);
#endif
        FTBL.EV_scenQueueLoad(g_actNumber, g_currentMap, g_entryPoint);
    }
#else
    EV_pakUtils(PakCategory::Package, PakPackageOp::Free, reinterpret_cast<std::uintptr_t>("0033A"), 0);
    EV_CleanupMapControlTask();
    HLib::DestroyTask(parent->self);
    if (g_currentMap.name == AREA_0033_WTA0.name) {
        SetSceneInfos(2, AREA_0033_WTA0, 99);
        StartShowScreenOfId(4);
    } else
        EV_scenQueueLoad(g_actNumber, g_currentMap, g_entryPoint);
#endif
}
// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void SetupE0033Characters(signed char mode)
#else
void SetupE0033Characters(std::int8_t mode)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    int i;
    PrepareE0033Character(PLAYER);
    HideE0033Prop(ACTOR('a', '0', '4', '7'));
    HideE0033Prop(ACTOR('a', '0', '4', '4'));
    HideE0033Prop(ACTOR('a', '0', '4', '5'));
    HideE0033Prop(ACTOR('a', '0', '4', '6'));
    HideE0033Prop(ACTOR('a', '3', '5', '3'));
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    if (g_currentMap != WTA0)
        HideE0033Prop(ACTOR('a', '0', '4', '8'));
    for (i = 0; e0033Selected[mode][i] != -1; i++)
        PrepareE0033Character(e0033Selected[mode][i]);
#else
    if (g_currentMap == AREA0033) {
        HideE0033Prop(ACTOR('a', '0', '4', '8'));
        for (i = 0; e0033Characters[i] != -1; i++)
            PrepareE0033Character(e0033Characters[i]);
    } else
        for (i = 0; e0033Selected[mode][i] != -1; i++)
            PrepareE0033Character(e0033Selected[mode][i]);
#endif
#else
    mtwkSetExtraFlag(scenFindMotionwork(AREA_AUTHOR_RYO), 6, 2);
    EV_SetCharacterAlphaEnabled(AREA_AUTHOR_RYO, false);
    EV_SetCharacterAlphaEnabled(AREA_0033_A047, false);
    EV_SetCharacterAlphaEnabled(AREA_0033_A044, false);
    EV_SetCharacterAlphaEnabled(AREA_0033_A045, false);
    EV_SetCharacterAlphaEnabled(AREA_0033_A046, false);
    EV_SetCharacterAlphaEnabled(AREA_0033_A353, false);
    if (g_currentMap.name == AREA_0033_AREA.name)
        EV_SetCharacterAlphaEnabled(AREA_0033_A048, false);
    const shen_name *const table = g_currentMap.name == AREA_0033_AREA.name ? AREA_0033_CHARACTERS : AREA_0033_SELECTED_CHARACTERS[mode];
    for (const shen_name *character = table; character->name != AREA_AUTHOR_INVALID.name; ++character) {
        mtwkSetExtraFlag(scenFindMotionwork(*character), 6, 2);
        EV_SetCharacterAlphaEnabled(*character, false);
    }
#endif
}
// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void RestoreE0033Characters(signed char mode)
#else
void RestoreE0033Characters(std::int8_t mode)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    int i;
    RestoreE0033Character(PLAYER);
    ShowE0033Prop(ACTOR('a', '0', '4', '7'));
    ShowE0033Prop(ACTOR('a', '0', '4', '4'));
    ShowE0033Prop(ACTOR('a', '0', '4', '5'));
    ShowE0033Prop(ACTOR('a', '0', '4', '6'));
    ShowE0033Prop(ACTOR('a', '3', '5', '3'));
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    if (g_currentMap != WTA0)
        HideE0033Prop(ACTOR('a', '0', '4', '8'));
    for (i = 0; e0033Selected[mode][i] != -1; i++)
        RestoreE0033Character(e0033Selected[mode][i]);
#else
    if (g_currentMap == AREA0033) {
        HideE0033Prop(ACTOR('a', '0', '4', '8'));
        for (i = 0; e0033Characters[i] != -1; i++)
            RestoreE0033Character(e0033Characters[i]);
    } else
        for (i = 0; e0033Selected[mode][i] != -1; i++)
            RestoreE0033Character(e0033Selected[mode][i]);
#endif
#else
    mtwkSetExtraFlag(scenFindMotionwork(AREA_AUTHOR_RYO), 6, 0);
    EV_SetCharacterAlphaEnabled(AREA_AUTHOR_RYO, true);
    EV_SetCharacterAlphaEnabled(AREA_0033_A047, true);
    EV_SetCharacterAlphaEnabled(AREA_0033_A044, true);
    EV_SetCharacterAlphaEnabled(AREA_0033_A045, true);
    EV_SetCharacterAlphaEnabled(AREA_0033_A046, true);
    EV_SetCharacterAlphaEnabled(AREA_0033_A353, true);
    if (g_currentMap.name == AREA_0033_AREA.name)
        EV_SetCharacterAlphaEnabled(AREA_0033_A048, false);
    const shen_name *const table = g_currentMap.name == AREA_0033_AREA.name ? AREA_0033_CHARACTERS : AREA_0033_SELECTED_CHARACTERS[mode];
    for (const shen_name *character = table; character->name != AREA_AUTHOR_INVALID.name; ++character) {
        mtwkSetExtraFlag(scenFindMotionwork(*character), 6, 0);
        EV_SetCharacterAlphaEnabled(*character, true);
    }
#endif
}
#if defined(SHENMUE_EVENT_OVERLAY)
void PrepareE0033Character(shen_name character) {
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    FTBL.EV_EnableCharacterDisplay(character);
    FTBL.EV_SetCharaControllerFlags(character, 1, 0);
    FTBL.EV_SetCharaControllerFlags(character, 3, 0);
#endif
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(character), 6, 2);
    FTBL.EV_SetCharacterAlphaEnabled(character, 0);
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void RestoreE0033Character(shen_name character) {
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    FTBL.EV_EnableCharacterDisplay(character);
    {
        FTBL.EV_SetCharaControllerFlags(character, 1, 1);
        FTBL.EV_SetCharaControllerFlags(character, 2, 1);
        FTBL.EV_SetCharaControllerFlags(character, 3, 1);
    }
    SHENMUE_EVENT_BOUNDARY();
#endif
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(character), 6, 0);
    FTBL.EV_SetCharacterAlphaEnabled(character, 1);
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void HideE0033Prop(shen_name character) {
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    FTBL.EV_EnableCharacterDisplay(character);
    FTBL.EV_SetCharaControllerFlags(character, 1, 0);
    FTBL.EV_SetCharaControllerFlags(character, 3, 0);
#endif
    FTBL.EV_SetCharacterAlphaEnabled(character, 0);
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void ShowE0033Prop(shen_name character) {
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    FTBL.EV_EnableCharacterDisplay(character);
    {
        FTBL.EV_SetCharaControllerFlags(character, 1, 1);
        FTBL.EV_SetCharaControllerFlags(character, 2, 1);
        FTBL.EV_SetCharaControllerFlags(character, 3, 1);
    }
    SHENMUE_EVENT_BOUNDARY();
#endif
    FTBL.EV_SetCharacterAlphaEnabled(character, 1);
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
} // namespace
const ScriptAreaDefinition area0033ScriptDefinition{.areaId = AREA_0033_AREA, .field04 = 0, .init = E0033Init, .main = E0033Main};
} // namespace shenmue::s2::areas

#endif
