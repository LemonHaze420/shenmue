#include "s2/areas/area_0264.hpp"
#include "s2/events/event_api.h"
#if !defined(SHENMUE_EVENT_OVERLAY)
#include "s2/sound_program.hpp"
#include "s2/character.hpp"
#include "s2/pak.hpp"
#include "s2/inventory.hpp"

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
#include "s2/event_queued.hpp"
#include "s2/ui.hpp"
#include "s2/save.hpp"
#include "s2/screen_film.hpp"

#include <bit>

namespace shenmue::s2::areas {
namespace {
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
typedef struct E0264LoopParameter {
    AreaImmediateAuthorTaskParameter *parent;
} E0264LoopParameter;

shen_name AREA_0264_CHARACTERS[] = {AREA_0264_CHN_, 0xffffffffU};
void E0264MainCallback(void *taskData);
void QueueE0264Loop(AreaImmediateAuthorTaskParameter *parent);
void E0264LoopCallback(void *taskData);
void ConfigureE0264Environment(void);
void CleanupE0264(AreaImmediateAuthorTaskParameter *parent);
void SetupE0264Characters(void);
void RestoreE0264Characters(void);
void Prepare0264Actor(shen_name character);
void Restore0264Actor(shen_name character);
void Prepare0264Prop(shen_name character);
void Restore0264Prop(shen_name character);
void __attribute__((section(".text.entry"))) E0264Main(void) {
    HLibTask *task;
    AreaImmediateAuthorTaskParameter *parent;
    FTBL.SetPlayerControlEnabled(0);
    FTBL.EV_NPC_NewLoadSw_0(0);
    FTBL.EV_ResetFreeTalkFlags();
    task = FTBL.HLib_EnqueueTaskWithParameter(E0264MainCallback, 4, 11, sizeof(AreaImmediateAuthorTaskParameter), TASK_EVNT);
    parent = (AreaImmediateAuthorTaskParameter *)FTBL.HLib_GetTaskParameter(task);
    parent->self = task;
    parent->state = 1;
    parent->selection = 0;
    ConfigureE0264Environment();
    Queue_EVT_UTL_LoadNPCChara_3(AREA_0264_CHARACTERS, parent->self);
}

void E0264MainCallback(void *data) {
    AreaImmediateAuthorTaskParameter *parent = (AreaImmediateAuthorTaskParameter *)data;
    switch (parent->state) {
    case 4:
        if (!FTBL.GetShouldRenderIcons(5))
            parent->state = 3;
        break;
    case 1:
        QueueE0264Loop(parent);
        break;
    case 3:
        CleanupE0264(parent);
        break;
    }
}

void QueueE0264Loop(AreaImmediateAuthorTaskParameter *parent) {
    HLibTask *task = FTBL.HLib_EnqueueTaskWithParameter(E0264LoopCallback, 4, 11, sizeof(E0264LoopParameter), TASK_EVNT);
    E0264LoopParameter *child = (E0264LoopParameter *)FTBL.HLib_GetTaskParameter(task);
    child->parent = parent;
    FTBL.ForceLoadNpc(AREA_0264_SZY_);
    FTBL.ForceLoadNpc(AREA_0264_TKY_);
    FTBL.ForceLoadNpc(AREA_0264_SIK_);
    FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
    SetupE0264Characters();
    FTBL.EV_authSceneCtrl(AREA_0264_AREA);
    parent->state = 2;
}

void E0264LoopCallback(void *data) {
    E0264LoopParameter *child = (E0264LoopParameter *)data;
    short frame = FTBL.EV_authSceneCtrl(-6);
    if (frame == 467) {
        FTBL.EV_NPC_NewLoadSw_0(0);
        FTBL.EV_ResetFreeTalkFlags();
    }
    if (!FTBL.EV_authSceneCtrl(-1)) {
        RestoreE0264Characters();
        child->parent->state = 4;
        FTBL.SetScreenFilmFade(0, 0, 0, 0, 0, 255, 0, 0, 0);
        FTBL.AddInventoryItem(0x1781, 1, 1);
        FTBL.HLib_DestroyCurrentTask();
    }
}
#else

void E0264MainCallback(void *taskData);
void E0264LoopCallback(void *taskData);

// @verified - p
void E0264Init() {
}
#endif

// @verified - p
void ConfigureE0264Environment() {
    Vector3 center = {116.51f, 92.7f, 170.56f};
    FTBL.npcSetAreaName(AREA_0264_ANP1, &center, 5.0f, 1);
    FTBL.SetPlayerControlEnabled(0);
    FTBL.EV_SetNewSceneIndex();
    FTBL.EV_LoadCutsceneFromCurrentScene("0264A000");
    FTBL.EV_FreeAuthorPak(1, AREA_0264_CONVERSATION);
}

#if !defined(SHENMUE_EVENT_OVERLAY)
// @verified - p
void E0264Main(std::uintptr_t) {
    SetPlayerControlEnabled(0);
    EV_NPC_NewLoadSw(0);
    EV_ResetFreeTalkFlags();
    HLib::Task *const task = HLib::EnqueueTaskWithParameter(E0264MainCallback, 4, 0x0b, 0x10, AREA_AUTHOR_TASK);
    AreaImmediateAuthorTaskParameter *const parent = static_cast<AreaImmediateAuthorTaskParameter *>(HLib::GetTaskParameter(task));
    parent->self = task;
    parent->selection = 0;
    parent->state = 1;
    ConfigureE0264Environment();
    Queue_EVT_UTL_LoadNPCChara_3(AREA_0264_CHARACTERS, parent->self);
}
#else
void CleanupE0264(AreaImmediateAuthorTaskParameter *parent) {
    EVT_UTL_FreeNPCChara(AREA_0264_CHARACTERS);
    FTBL.npcLockUnlock(AREA_0264_SIK_);
    FTBL.npcLockUnlock(AREA_0264_SZY_);
    FTBL.npcLockUnlock(AREA_0264_TKY_);
    FTBL.npcSetAreaName(AREA_0264_ANP1, 0, 0, 0);
    FTBL.EV_FreeAuthorPak(0, "0264");
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, "0264A", 0, 0);
    FTBL.HLib_DestroyTask(parent->self);
    if (g_currentMap == AREA_0264_AREA)
        FTBL.EV_scenQueueLoad(g_actNumber, AREA_0264_AREA, g_entryPoint);
    else
        FTBL.EV_scenQueueLoad(g_actNumber, SHEN_NAME4('0', '3', '0', '8'), 0);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void SetupE0264Characters(void) {
    Prepare0264Actor(AREA_AUTHOR_RYO);
    Prepare0264Actor(AREA_0264_CHN_);
    Prepare0264Prop(AREA_0264_A520);
}
#else
// @verified - p
void SetupE0264Characters() {
    EV_EnableCharacterDisplay(AREA_AUTHOR_RYO);
    EV_SetCharaControllerFlags(AREA_AUTHOR_RYO, UpdateHeight, NpcCharacterControllerState::Disabled);
    EV_SetCharaControllerFlags(AREA_AUTHOR_RYO, UpdateHeight | ApplyGravity, NpcCharacterControllerState::Disabled);
    mtwkSetExtraFlag(scenFindMotionwork(AREA_AUTHOR_RYO), 6, 2);
    EV_SetCharacterAlphaEnabled(AREA_AUTHOR_RYO, false);
    EV_EnableCharacterDisplay(AREA_0264_CHN_);
    EV_SetCharaControllerFlags(AREA_0264_CHN_, UpdateHeight, NpcCharacterControllerState::Disabled);
    EV_SetCharaControllerFlags(AREA_0264_CHN_, UpdateHeight | ApplyGravity, NpcCharacterControllerState::Disabled);
    mtwkSetExtraFlag(scenFindMotionwork(AREA_0264_CHN_), 6, 2);
    EV_SetCharacterAlphaEnabled(AREA_0264_CHN_, false);
    EV_EnableCharacterDisplay(AREA_0264_A520);
    EV_SetCharaControllerFlags(AREA_0264_A520, UpdateHeight, NpcCharacterControllerState::Disabled);
    EV_SetCharaControllerFlags(AREA_0264_A520, UpdateHeight | ApplyGravity, NpcCharacterControllerState::Disabled);
    EV_SetCharacterAlphaEnabled(AREA_0264_A520, false);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void RestoreE0264Characters(void) {
    Restore0264Actor(AREA_AUTHOR_RYO);
    Restore0264Actor(AREA_0264_CHN_);
    Restore0264Prop(AREA_0264_A520);
    EVT_AT_SetPos(AREA_AUTHOR_RYO, -1, 100.1f, 90.8f, 173.1f, 0);
    EVT_AT_SetAng(AREA_AUTHOR_RYO, -1, 0, 90, 0, 0);
}
#else
// @verified - p
void RestoreE0264Characters() {
    EnableCharDisplayAndSetMotionworkData(AREA_AUTHOR_RYO);
    EnableCharDisplayAndSetMotionworkData(AREA_0264_CHN_);
    EV_EnableCharacterDisplay(AREA_0264_A520);
    EV_SetCharaControllerFlags(AREA_0264_A520, UpdateHeight, NpcCharacterControllerState::Enabled);
    EV_SetCharaControllerFlags(AREA_0264_A520, ApplyGravity, NpcCharacterControllerState::Enabled);
    EV_SetCharaControllerFlags(AREA_0264_A520, UpdateHeight | ApplyGravity, NpcCharacterControllerState::Enabled);
    EV_SetCharacterAlphaEnabled(AREA_0264_A520, true);
    EventSetPosition position{0, AREA_AUTHOR_RYO, AREA_AUTHOR_INVALID, {100.1f, 90.8f, 173.1f}, 0.0f};
    EVT_AT_SetPosRot(&position);
    EventSetRawAngle rotation{0, AREA_AUTHOR_RYO, AREA_AUTHOR_INVALID, {0, 0x4000, 0}, 0.0f};
    EVT_AT_SetAng_Callback(&rotation);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void Prepare0264Actor(shen_name name) {
    FTBL.EV_EnableCharacterDisplay(name);
    FTBL.EV_SetCharaControllerFlags(name, 1, 0);
    FTBL.EV_SetCharaControllerFlags(name, 3, 0);
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(name), 6, 2);
    FTBL.EV_SetCharacterAlphaEnabled(name, 0);
}

void Restore0264Actor(shen_name name) {
    do {
        FTBL.EV_EnableCharacterDisplay(name);
    } while (0);
    FTBL.EV_SetCharaControllerFlags(name, 1, 1);
    FTBL.EV_SetCharaControllerFlags(name, 2, 1);
    FTBL.EV_SetCharaControllerFlags(name, 3, 1);
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(name), 6, 0);
    FTBL.EV_SetCharacterAlphaEnabled(name, 1);
}

void Prepare0264Prop(shen_name name) {
    FTBL.EV_EnableCharacterDisplay(name);
    FTBL.EV_SetCharaControllerFlags(name, 1, 0);
    FTBL.EV_SetCharaControllerFlags(name, 3, 0);
    FTBL.EV_SetCharacterAlphaEnabled(name, 0);
}

void Restore0264Prop(shen_name name) {
    do {
        FTBL.EV_EnableCharacterDisplay(name);
    } while (0);
    FTBL.EV_SetCharaControllerFlags(name, 1, 1);
    FTBL.EV_SetCharaControllerFlags(name, 2, 1);
    FTBL.EV_SetCharaControllerFlags(name, 3, 1);
    FTBL.EV_SetCharacterAlphaEnabled(name, 1);
}
#else

// @verified - p
void CleanupE0264(AreaImmediateAuthorTaskParameter *parent) {
    for (const shen_name *character = AREA_0264_CHARACTERS; character->name != AREA_AUTHOR_INVALID.name; ++character) {
        if (ctrlGetScenarioChara(*character)) {
            EV_npcLockUnlock(*character);
            EV_npcFree(*character);
        }
    }
    EV_npcLockUnlock(AREA_0264_SIK_);
    EV_npcLockUnlock(AREA_0264_SZY_);
    EV_npcLockUnlock(AREA_0264_TKY_);
    npcSetAreaName(AREA_0264_ANP1, nullptr, 0.0f, 0);
    EV_FreeAuthorPak(0, AREA_0264_CONVERSATION);
    EV_pakUtils(PakCategory::Package, PakPackageOp::Free, reinterpret_cast<std::uintptr_t>("0264A"), 0);

    EV_CleanupMapControlTask();
    HLib::DestroyTask(parent->self);
    if (g_currentMap.name == AREA_0264_AREA.name)
        EV_scenQueueLoad(g_actNumber, AREA_0264_AREA, g_entryPoint);
    else
        EV_scenQueueLoad(g_actNumber, AREA_0264_0308, 0);
}

// @verified - p
void E0264MainCallback(void *taskData) {
    AreaImmediateAuthorTaskParameter *const parent = static_cast<AreaImmediateAuthorTaskParameter *>(taskData);
    if (parent->state == 1) {
        HLib::Task *const task = HLib::EnqueueTaskWithParameter(E0264LoopCallback, 4, 0x0b, 0x8, AREA_AUTHOR_TASK);
        AreaImmediateAuthorFrameParameter *const child = static_cast<AreaImmediateAuthorFrameParameter *>(HLib::GetTaskParameter(task));
        child->parent = parent;
        EV_ForceLoadNpc(AREA_0264_SZY_);
        EV_ForceLoadNpc(AREA_0264_TKY_);
        EV_ForceLoadNpc(AREA_0264_SIK_);
        SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
        SetupE0264Characters();
        EV_authSceneCtrl(static_cast<AuthSceneCtrl>(AREA_0264_AREA.name));
        parent->state = 2;
    } else if (parent->state == 3)
        CleanupE0264(parent);
    else if (parent->state == 4 && !GetShouldRenderIcons(RenderIconSlot::ItemEffectMessage))
        parent->state = 3;
}

// @verified - p
void E0264LoopCallback(void *taskData) {
    if (static_cast<std::uint32_t>(EV_authSceneCtrl(AuthSceneCtrl::GetCurrentFrame)) == 467) {
        EV_NPC_NewLoadSw(0);
        EV_ResetFreeTalkFlags();
    }
    if (static_cast<std::uint32_t>(EV_authSceneCtrl(AuthSceneCtrl::IsLoaded)) != 0)
        return;
    RestoreE0264Characters();
    static_cast<AreaImmediateAuthorFrameParameter *>(taskData)->parent->state = 4;
    SetScreenFilmFade(0, 0, 0, 0, 0, 255, 0, 0, 0);
    AddInventoryItem(0x1781, 1, 1);
    HLib::DestroyCurrentTask();
}

} // namespace

const ScriptAreaDefinition area0264ScriptDefinition{.areaId = AREA_0264_AREA, .field04 = 0, .init = E0264Init, .main = E0264Main};

} // namespace shenmue::s2::areas
#endif
