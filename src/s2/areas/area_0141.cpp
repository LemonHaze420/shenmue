#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/event_queued_dc.h"
#include "s2/event_utility_dc.h"
#define RYO SHEN_NAME4('R', 'Y', 'O', '_')
#define KUN SHEN_NAME4('K', 'U', 'N', '_')
#define A542 SHEN_NAME4('a', '5', '4', '2')
#define A544 SHEN_NAME4('a', '5', '4', '4')
typedef struct AreaImmediateAuthorTaskParameter {
    HLibTask *self;
    short selection, state;
} AreaImmediateAuthorTaskParameter;
typedef struct AreaImmediateAuthorFrameParameter {
    AreaImmediateAuthorTaskParameter *parent;
    short state, reserved06;
} AreaImmediateAuthorFrameParameter;
shen_name characters[] = {KUN, SHEN_NAME4('S', 'I', 'Z', '_'), -1};
int e0141Choice = 2;
void E0141MainCallback(void *data);
void QueueE0141Loop(AreaImmediateAuthorTaskParameter *parent);
void E0141LoopCallback(void *data);
void ConfigureE0141(void);
void CleanupE0141(AreaImmediateAuthorTaskParameter *parent);
void SetupE0141Characters(void);
void RestoreE0141Characters(void);
void PrepareActor(shen_name name);
void RestoreActor(shen_name name);
void PrepareProp(shen_name name);
void RestoreProp(shen_name name);
#else
#include "s2/debug.hpp"
#include "s2/areas/area_0141.hpp"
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
#include "s2/save.hpp"
#include "s2/screen_film.hpp"

#include <bit>

#include "s2/camera.hpp"
#include "s2/event_queued.hpp"
#include "s2/inventory.hpp"
#include "s2/model_component.hpp"
#include "s2/pak.hpp"
#include "s2/sound_program.hpp"
#include "s2/ui.hpp"

#include "s2/events/event_api.h"
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
namespace shenmue::s2::areas {
std::int32_t e0141Choice = 2;
namespace {
void E0141Main(std::uintptr_t);
void E0141MainCallback(void *taskData);
void QueueE0141Loop(AreaImmediateAuthorTaskParameter *parent);
void E0141LoopCallback(void *taskData);
void CleanupE0141(AreaImmediateAuthorTaskParameter *parent);
void SetupE0141Characters();
void RestoreE0141Characters();

void E0141MainCallback(void *taskData);
void E0141LoopCallback(void *taskData);

// @verified - p
void E0141Init() {
    e0141Choice = 2;
}

#endif
// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void __attribute__((section(".text.entry"))) E0141Main(void)
#else
void E0141Main(std::uintptr_t)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    HLibTask *task;
    AreaImmediateAuthorTaskParameter *parent;
    FTBL.EV_stepSetFlags(0x3da, 0);
    task = FTBL.HLib_EnqueueTaskWithParameter(E0141MainCallback, 4, 11, sizeof(AreaImmediateAuthorTaskParameter), TASK_EVNT);
    parent = (AreaImmediateAuthorTaskParameter *)FTBL.HLib_GetTaskParameter(task);
#else
    EV_stepSetFlags(0, 0x3da);
    HLib::Task *const task = HLib::EnqueueTaskWithParameter(E0141MainCallback, 4, 0x0b, 0x10, AREA_AUTHOR_TASK);
    AreaImmediateAuthorTaskParameter *const parent = static_cast<AreaImmediateAuthorTaskParameter *>(HLib::GetTaskParameter(task));
#endif
    parent->self = task;
#if !defined(SHENMUE_EVENT_OVERLAY)
    parent->selection = 0;
#endif
    parent->state = 1;
#if defined(SHENMUE_EVENT_OVERLAY)
    parent->selection = 0;
    ConfigureE0141();
    Queue_EVT_UTL_LoadNPCChara_3(characters, parent->self);
#else
    EV_authSceneCtrl(AuthSceneCtrl::DisallowSkipAuthor);
    FTBL.SetPlayerControlEnabled(0);
    FTBL.EV_SetNewSceneIndex();
    FTBL.EV_LoadCutsceneFromCurrentScene("0141A000");
    FTBL.EV_FreeAuthorPak(1, "0141");
    Queue_EVT_UTL_LoadNPCChara_3(AREA_0141_CHARACTERS, parent->self);
#endif
}
// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void E0141MainCallback(void *data)
#else
void E0141MainCallback(void *taskData)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    AreaImmediateAuthorTaskParameter *parent = (AreaImmediateAuthorTaskParameter *)data;
    switch (parent->state) {
    case 4:
        if (!FTBL.GetShouldRenderIcons(5))
            parent->state = 3;
        break;
    case 1:
#else
    AreaImmediateAuthorTaskParameter *const parent = static_cast<AreaImmediateAuthorTaskParameter *>(taskData);
    if (parent->state == 1)
#endif
        QueueE0141Loop(parent);
#if defined(SHENMUE_EVENT_OVERLAY)
        break;
    case 3:
#else
    else if (parent->state == 3)
#endif
        CleanupE0141(parent);
#if defined(SHENMUE_EVENT_OVERLAY)
        break;
    }
#else
    else if (parent->state == 4 && !GetShouldRenderIcons(RenderIconSlot::ItemEffectMessage))
        parent->state = 3;
#endif
}
// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void QueueE0141Loop(AreaImmediateAuthorTaskParameter *parent)
#else
void QueueE0141Loop(AreaImmediateAuthorTaskParameter *parent)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    HLibTask *task = FTBL.HLib_EnqueueTaskWithParameter(E0141LoopCallback, 4, 11, sizeof(AreaImmediateAuthorFrameParameter), TASK_EVNT);
    AreaImmediateAuthorFrameParameter *child = (AreaImmediateAuthorFrameParameter *)FTBL.HLib_GetTaskParameter(task);
#else
    HLib::Task *const task = HLib::EnqueueTaskWithParameter(E0141LoopCallback, 4, 0x0b, 0x10, AREA_AUTHOR_TASK);
    AreaImmediateAuthorFrameParameter *const child = static_cast<AreaImmediateAuthorFrameParameter *>(HLib::GetTaskParameter(task));
    child->state = 0;
#endif
    child->parent = parent;
#if defined(SHENMUE_EVENT_OVERLAY)
    child->state = 0;
#endif
    FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
    FTBL.EV_LoadAudio("0141A000", 0);
#if defined(SHENMUE_EVENT_OVERLAY)
    FTBL.EV_spmBeginSampleExecute(0);
#else
    BeginSecondarySampleExecution(0);
#endif
    SetupE0141Characters();
#if defined(SHENMUE_EVENT_OVERLAY)
    FTBL.EV_authSceneCtrl(SHEN_NAME4('0', '1', '4', '1'));
#else
    EV_authSceneCtrl(static_cast<AuthSceneCtrl>(AREA_0141_AREA.name));
#endif
    parent->state = 2;
}
// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void E0141LoopCallback(void *data)
#else
void E0141LoopCallback(void *taskData)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    AreaImmediateAuthorFrameParameter *child = (AreaImmediateAuthorFrameParameter *)data;
    {
        Vector3 leftPosition = {0, 0, 0}, rightPosition = {0, 0, 0};
        Vector3i leftRotation = {0, 0, 0}, rightRotation = {0, 0, 0};
        short frame = FTBL.EV_authSceneCtrl(-6);
        switch (frame) {
        case 3445:
            if (child->state == 0) {
                EVT_AT_KsIcon_Enqueue(65535, 69, 68, 65535, 600, 65535, 2, 0);
                child->state = 1;
                FTBL.EV_authSceneCtrl(-2);
            }
            break;
        case 3446:
            rightPosition.x = .122f;
            rightPosition.y = .023f;
            rightPosition.z = .059f;
            rightRotation.x = 6551;
            rightRotation.y = 62892;
            rightRotation.z = 50970;
            leftPosition.x = .124f;
            leftPosition.y = -.004f;
            leftPosition.z = -.061f;
            leftRotation.x = 38229;
            leftRotation.y = 63879;
            leftRotation.z = 14195;
            if (e0141Choice == 0) {
                FTBL.AttachScenarioCharacter(A542, KUN, 14, &leftPosition, &leftRotation);
                FTBL.AttachScenarioCharacter(A544, KUN, 21, &rightPosition, &rightRotation);
            } else {
                FTBL.AttachScenarioCharacter(A542, KUN, 21, &rightPosition, &rightRotation);
                FTBL.AttachScenarioCharacter(A544, KUN, 14, &leftPosition, &leftRotation);
            }
            break;
        case 3717:
            if (e0141Choice == 0)
                FTBL.ResetScenarioCharacterAttachment(A542);
            else
                FTBL.ResetScenarioCharacterAttachment(A544);
            break;
        case 3725:
            leftPosition.x = .133f;
            leftPosition.y = 0;
            leftPosition.z = -.052f;
            leftRotation.x = 41852;
            leftRotation.y = 726;
            leftRotation.z = 15654;
            if (e0141Choice == 0)
                FTBL.AttachScenarioCharacter(A542, RYO, 14, &leftPosition, &leftRotation);
            else
                FTBL.AttachScenarioCharacter(A544, RYO, 14, &leftPosition, &leftRotation);
            break;
        case 3895:
            if (e0141Choice == 0) {
                FTBL.ResetScenarioCharacterAttachment(A542);
                FTBL.EV_DisableCharacterDisplay(A542);
            } else {
                FTBL.ResetScenarioCharacterAttachment(A544);
                FTBL.EV_DisableCharacterDisplay(A544);
            }
            break;
#else
    AreaImmediateAuthorFrameParameter *const child = static_cast<AreaImmediateAuthorFrameParameter *>(taskData);
    const std::int32_t frame = static_cast<std::int32_t>(FTBL.EV_authSceneCtrl(-6));
    if (frame == 3445 && child->state == 0) {
        std::int16_t choices[]{-1, 69, 68, -1};
        SetupControlSpeakAndUI(choices, 600, -1, 2);
        child->state = 1;
        EV_authSceneCtrl(AuthSceneCtrl::SetAuthorStopped);
    } else if (frame == 3446) {
        const Vector3 rightPosition{0.122f, 0.023f, 0.059f};
        const Vector3 leftPosition{0.124f, -0.004f, -0.061f};
        const std::array<std::int32_t, 3> rightRotation{6551, 62892, 50970};
        const std::array<std::int32_t, 3> leftRotation{38229, 63879, 14195};
        if (e0141Choice != 0) {
            SetFixoDataForMotionWork(ctrlGetScenarioChara(AREA_0141_A542), ctrlGetScenarioChara(AREA_0141_KUN_), 21, rightPosition, rightRotation);
            SetFixoDataForMotionWork(ctrlGetScenarioChara(AREA_0141_A544), ctrlGetScenarioChara(AREA_0141_KUN_), 14, leftPosition, leftRotation);
        } else {
            SetFixoDataForMotionWork(ctrlGetScenarioChara(AREA_0141_A542), ctrlGetScenarioChara(AREA_0141_KUN_), 14, leftPosition, leftRotation);
            SetFixoDataForMotionWork(ctrlGetScenarioChara(AREA_0141_A544), ctrlGetScenarioChara(AREA_0141_KUN_), 21, rightPosition, rightRotation);
#endif
        }
#if !defined(SHENMUE_EVENT_OVERLAY)
    }
    else if (frame == 3717) {
        ResetCharaFixo(ctrlGetScenarioChara(e0141Choice ? AREA_0141_A544 : AREA_0141_A542));
    }
    else if (frame == 3725) {
        const Vector3 position{0.133f, 0.0f, -0.052f};
        const std::array<std::int32_t, 3> rotation{41852, 11616, 15654};
        SetFixoDataForMotionWork(ctrlGetScenarioChara(e0141Choice ? AREA_0141_A544 : AREA_0141_A542), ctrlGetScenarioChara(AREA_AUTHOR_RYO), 14, position,
                                 rotation);
    }
    else if (frame == 3895) {
        const shen_name object = e0141Choice ? AREA_0141_A544 : AREA_0141_A542;
        ResetCharaFixo(ctrlGetScenarioChara(object));
        DisableScenarioCharacterDisplay(object);
#endif
    }
#if defined(SHENMUE_EVENT_OVERLAY)
    if (child->state == 1 && !FTBL.GetShouldRenderIcons(2)) {
        if (FTBL.shenGetCtrlSpeakIconFlag() == 69)
            e0141Choice = 0;
        else
            e0141Choice = 1;
        FTBL.EV_authSceneCtrl(-3);
#else
    if (child->state == 1 && !GetShouldRenderIcons(RenderIconSlot::ActionSelector)) {
        e0141Choice = static_cast<std::uint16_t>(shenGetCtrlSpeakIconFlag()) != 69;
        EV_authSceneCtrl(AuthSceneCtrl::ResetAuthorStopped);
#endif
        child->state = -1;
    }
#if defined(SHENMUE_EVENT_OVERLAY)
    if (FTBL.EV_authSceneCtrl(-1))
#else
    if (static_cast<std::uint32_t>(FTBL.EV_authSceneCtrl(-1)) != 0)
#endif
        return;
#if defined(SHENMUE_EVENT_OVERLAY)
    switch (e0141Choice) {
    case 0:
        FTBL.AddInventoryItem(8016, 1, 1);
        break;
    case 1:
        FTBL.AddInventoryItem(8017, 1, 1);
        break;
    default:
        FTBL.DebugLogToFileRemoved("Author Skip!!\n");
        FTBL.AddInventoryItem(8017, 1, 1);
        break;
#else
    std::uint32_t item;
    if (e0141Choice != 0) {
        if (e0141Choice != 1)
            EV_debug_log("0141\\e0141_et_0141.c", 278, "Author Skip!!\n");
        item = 8017;
    } else {
        item = 8016;
#endif
    }
#if !defined(SHENMUE_EVENT_OVERLAY)
    AddInventoryItem(item, 1, 1);
#endif
    RestoreE0141Characters();
    child->parent->state = 4;
    FTBL.SetScreenFilmFade(0, 0, 0, 0, 0, 255, 0, 0, 0);
    FTBL.HLib_DestroyCurrentTask();
}
#if defined(SHENMUE_EVENT_OVERLAY)
void ConfigureE0141(void) {
    FTBL.EV_authSceneCtrl(-11);
    FTBL.SetPlayerControlEnabled(0);
    FTBL.EV_SetNewSceneIndex();
    FTBL.EV_LoadCutsceneFromCurrentScene("0141A000");
    FTBL.EV_FreeAuthorPak(1, "0141");
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void CleanupE0141(AreaImmediateAuthorTaskParameter *parent)
#else
void CleanupE0141(AreaImmediateAuthorTaskParameter *parent)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    EVT_UTL_FreeNPCChara(characters);
#else
    using enum CameraState;
    for (const shen_name *character = AREA_0141_CHARACTERS; character->name != AREA_AUTHOR_INVALID.name; ++character) {
        if (ctrlGetScenarioChara(*character)) {
            EV_npcLockUnlock(*character);
            EV_npcFree(*character);
        }
    }
#endif
    FTBL.EV_authSceneCtrl(-10);
#if defined(SHENMUE_EVENT_OVERLAY)
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, "0141A", 0, 0);
#else
    EV_pakUtils(PakCategory::Package, PakPackageOp::Free, reinterpret_cast<std::uintptr_t>("0141A"), 0);
#endif
    FTBL.EV_FreeAuthorPak(0, "0141");
#if defined(SHENMUE_EVENT_OVERLAY)
    FTBL.HLib_DestroyTask(parent->self);
    if (g_currentMap == SHEN_NAME4('W', 'B', '0', '0')) {
#else
    EV_CleanupMapControlTask();
    HLib::DestroyTask(parent->self);
    if (g_currentMap.name == AREA_0141_WB00.name) {
#endif
        FTBL.EV_NPC_NewLoadSw_0(1);
#if defined(SHENMUE_EVENT_OVERLAY)
        FTBL.LoadCutsceneAndSoundProgramForArea();
        EVT_AT_SetPos(RYO, -1, 330.57f, 127.0f, 234.25f, 0);
        EVT_AT_SetAng(RYO, -1, 0, 155.2f, 0, 0);
#else
        sbtLoadProgram();
        EventSetPosition position{0, AREA_AUTHOR_RYO, AREA_AUTHOR_INVALID, {330.57000732421875f, 127.0f, 234.25f}, 0.0f};
        EVT_AT_SetPosRot(&position);
        EventSetRawAngle angle{0, AREA_AUTHOR_RYO, AREA_AUTHOR_INVALID, {0, 28253, 0}, 0.0f};
        EVT_AT_SetAng_Callback(&angle);
#endif
        FTBL.camCtrlSetFovTransitionTo(1);
        FTBL.camCtrlSetState(0);
        FTBL.SetPlayerControlEnabled(1);
#if defined(SHENMUE_EVENT_OVERLAY)
        FTBL.EV_spmBeginSampleExecute(0);
#else
        BeginSecondarySampleExecution(0);
#endif
        FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
#if defined(SHENMUE_EVENT_OVERLAY)
    } else
        FTBL.EV_scenQueueLoad(g_actNumber, g_currentMap, g_entryPoint);
#else
    } else {
        EV_scenQueueLoad(g_actNumber, g_currentMap, g_entryPoint);
    }
#endif
}
// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void SetupE0141Characters(void)
#else
void SetupE0141Characters()
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    int i;
    PrepareActor(RYO);
    PrepareProp(A542);
    PrepareProp(A544);
    PrepareProp(SHEN_NAME4('a', '0', '4', '8'));
    PrepareProp(SHEN_NAME4('a', '2', '5', '6'));
    for (i = 0; characters[i] != -1; i++)
        PrepareActor(characters[i]);
#else
    mtwkSetExtraFlag(scenFindMotionwork(AREA_AUTHOR_RYO), 6, 2);
    EV_SetCharacterAlphaEnabled(AREA_AUTHOR_RYO, false);
    EV_SetCharacterAlphaEnabled(AREA_0141_A542, false);
    EV_SetCharacterAlphaEnabled(AREA_0141_A544, false);
    EV_SetCharacterAlphaEnabled(AREA_0141_A048, false);
    EV_SetCharacterAlphaEnabled(AREA_0141_A256, false);
    for (const shen_name *character = AREA_0141_CHARACTERS; character->name != AREA_AUTHOR_INVALID.name; ++character) {
        mtwkSetExtraFlag(scenFindMotionwork(*character), 6, 2);
        EV_SetCharacterAlphaEnabled(*character, false);
    }
#endif
}
// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void RestoreE0141Characters(void)
#else
void RestoreE0141Characters()
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    int i;
    RestoreActor(RYO);
    RestoreProp(A542);
    RestoreProp(A544);
    RestoreProp(SHEN_NAME4('a', '0', '4', '8'));
    RestoreProp(SHEN_NAME4('a', '2', '5', '6'));
    for (i = 0; characters[i] != -1; i++)
        RestoreActor(characters[i]);
#else
    mtwkSetExtraFlag(scenFindMotionwork(AREA_AUTHOR_RYO), 6, 0);
    EV_SetCharacterAlphaEnabled(AREA_AUTHOR_RYO, true);
    EV_SetCharacterAlphaEnabled(AREA_0141_A542, true);
    EV_SetCharacterAlphaEnabled(AREA_0141_A544, true);
    EV_SetCharacterAlphaEnabled(AREA_0141_A048, true);
    EV_SetCharacterAlphaEnabled(AREA_0141_A256, true);
    for (const shen_name *character = AREA_0141_CHARACTERS; character->name != AREA_AUTHOR_INVALID.name; ++character) {
        mtwkSetExtraFlag(scenFindMotionwork(*character), 6, 0);
        EV_SetCharacterAlphaEnabled(*character, true);
    }
#endif
}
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
#if defined(SHENMUE_EVENT_OVERLAY)
void PrepareProp(shen_name name) {
    FTBL.EV_SetCharacterAlphaEnabled(name, 0);
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void RestoreProp(shen_name name) {
    FTBL.EV_SetCharacterAlphaEnabled(name, 1);
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
} // namespace

const ScriptAreaDefinition area0141ScriptDefinition{.areaId = AREA_0141_AREA, .field04 = 0, .init = E0141Init, .main = E0141Main};

} // namespace shenmue::s2::areas

#endif
