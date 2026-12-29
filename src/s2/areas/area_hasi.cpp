#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/areas/hasi_dc.h"
#else
#include "s2/areas/area_hasi.hpp"
#include "s2/author.hpp"
#include "s2/camera.hpp"
#include "s2/character.hpp"
#include "s2/conversation.hpp"
#include "s2/event_characters.hpp"
#include "s2/event_queued.hpp"
#include "s2/flag.hpp"
#include "s2/inventory.hpp"
#include "s2/map_control.hpp"
#include "s2/math.hpp"
#include "s2/matrix_stack.hpp"
#include "s2/motion.hpp"
#include "s2/motion_work.hpp"
#include "s2/navi.hpp"
#include "s2/npc.hpp"
#include "s2/npc_package.hpp"
#include "s2/pak.hpp"
#include "s2/pause.hpp"
#include "s2/player.hpp"
#include "s2/screen_film.hpp"
#include "s2/sound_program.hpp"
#include "s2/ui.hpp"
#include "s2/world_render.hpp"
#include <bit>
#include <cstring>

#include "s2/events/event_api_pc.hpp"
namespace shenmue::s2 {
namespace {
std::int32_t HasiFailureLevel();
void HasiAuthCallback(void *data);
void HasiEventCallback(void *data);
void InitializeHasiAuth(HLib::Task *task, std::int32_t entry);
void InitializeHasiEvent(HLib::Task *task, std::int32_t entry);
void StartHasiAuthor(HasiEventWork *work);
bool WaitHasiAuthor(HasiEventWork *work);
void HasiVoiceFadeCallback(void *);
void RestoreHasiStages();
Matrix4x4 hasiPlacement;
std::int32_t hasiVoiceFade;
HLib::Task *hasiBridgeTask;
BridgeBendingDefinition hasiBridgeDefinition{.sectionWidth = BRIDGE_SECTION_WIDTH,
    .character = BRIDGE_DUMMY,
    .model = BRIDGE_MODEL,
    .attachedCharacter = {},
    .partCount = 20,
    .reserved14 = 0,
    .parts = BRIDGE_SECTION_PARTS};

#endif
#if defined(SHENMUE_EVENT_OVERLAY)
#if defined(SHENMUE_AREA_HASI_RESTORE)
static HasiStageRestoreDefinition restoreStages[] = {{HASI_STAGE_1, SHEN_NAME4('h', 's', '1', 'a'), SHEN_NAME4('h', 's', '1', 'b'), 2.0f},
    {HASI_STAGE_2, SHEN_NAME4('h', 's', '2', 'a'), SHEN_NAME4('h', 's', '2', 'b'), 2.0f},
    {HASI_STAGE_3, SHEN_NAME4('h', 's', '3', 'a'), SHEN_NAME4('h', 's', '3', 'b'), 1.8f},
    {HASI_STAGE_4, SHEN_NAME4('h', 's', '4', 'a'), SHEN_NAME4('h', 's', '4', 'b'), 1.8f},
    {HASI_STAGE_5, SHEN_NAME4('h', 's', '5', 'a'), SHEN_NAME4('h', 's', '5', 'b'), 1.5f},
    {HASI_STAGE_6, SHEN_NAME4('h', 's', '6', 'a'), SHEN_NAME4('h', 's', '6', 'b'), 1.5f},
    {HASI_STAGE_7, SHEN_NAME4('h', 's', '7', 'a'), SHEN_NAME4('h', 's', '7', 'b'), 2.0f},
    {HASI_STAGE_8, SHEN_NAME4('h', 's', '8', 'a'), SHEN_NAME4('h', 's', '8', 'b'), 1.8f},
    {HASI_STAGE_9, SHEN_NAME4('h', 's', '9', 'a'), SHEN_NAME4('h', 's', '9', 'b'), 2.0f}, {0, 0, 0, 0}};

#else
static float hasiPlacement[16];
static BridgeQteAction HASI_ACTIONS[] = {
    {7401, 7374, 7380, 4, 2000, 1200}, {7402, 7376, 7381, 64, 3000, 1100}, {7401, 7374, 7380, 16, 2000, 1200}, {7402, 7376, 7381, 1, 3000, 1100}};
static HasiStageDefinition HASI_STAGES[10][2] = {
    {{HASI_STAGE_1, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, 0, 1.0f, 20, 0, 0}, {HASI_STAGE_1, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, 0, 1.0f, 20, 0, 0}},
    {{HASI_STAGE_1, {4, 4, 1, 4, 0, 4, 1, 4, 5, 5}, 0, 2.0f, 20, HASI_AUTHOR_A, 1000},
        {HASI_STAGE_1, {4, 4, 1, 4, 1, 4, 0, 4, 5, 5}, 1, 2.0f, 20, HASI_AUTHOR_4, 1000}},
    {{HASI_STAGE_2, {4, 4, 0, 4, 0, 4, 1, 4, 5, 5}, 0, 2.0f, 20, HASI_AUTHOR_9, 1000},
        {HASI_STAGE_2, {4, 4, 0, 4, 1, 4, 0, 4, 5, 5}, 1, 2.0f, 20, HASI_AUTHOR_3, 1000}},
    {{HASI_STAGE_3, {4, 4, 0, 4, 1, 0, 2, 4, 5, 5}, 0, 1.7999999523162842f, 16, HASI_AUTHOR_5, 1010},
        {HASI_STAGE_3, {4, 4, 2, 4, 1, 0, 1, 4, 5, 5}, 1, 1.7999999523162842f, 16, HASI_AUTHOR_9, 1010}},
    {{HASI_STAGE_4, {4, 4, 1, 1, 3, 4, 0, 4, 5, 5}, 0, 1.7999999523162842f, 16, HASI_AUTHOR_0, 1010},
        {HASI_STAGE_4, {4, 4, 1, 4, 0, 1, 3, 4, 5, 5}, 1, 1.7999999523162842f, 16, HASI_AUTHOR_A, 1010}},
    {{HASI_STAGE_5, {4, 4, 2, 0, 3, 1, 0, 4, 5, 5}, 0, 1.7999999523162842f, 12, HASI_AUTHOR_7, 1020},
        {HASI_STAGE_5, {4, 4, 0, 2, 1, 4, 3, 0, 5, 5}, 1, 1.7999999523162842f, 12, HASI_AUTHOR_9, 1020}},
    {{HASI_STAGE_6, {0, 4, 1, 0, 0, 4, 2, 3, 5, 5}, 0, 1.7999999523162842f, 12, HASI_AUTHOR_B, 1020},
        {HASI_STAGE_6, {4, 4, 0, 4, 1, 3, 1, 2, 5, 5}, 1, 1.7999999523162842f, 12, HASI_AUTHOR_A, 1020}},
    {{HASI_STAGE_7, {4, 4, 1, 4, 3, 0, 1, 4, 5, 5}, 0, 2.0f, 16, HASI_AUTHOR_A, 1010},
        {HASI_STAGE_7, {4, 4, 0, 4, 0, 1, 3, 1, 5, 5}, 1, 2.0f, 16, HASI_AUTHOR_6, 1010}},
    {{HASI_STAGE_8, {4, 4, 0, 1, 2, 0, 1, 4, 5, 5}, 0, 1.7999999523162842f, 16, HASI_AUTHOR_9, 1010},
        {HASI_STAGE_8, {4, 4, 1, 0, 2, 4, 1, 1, 5, 5}, 1, 1.7999999523162842f, 16, HASI_AUTHOR_2, 1010}},
    {{HASI_STAGE_9, {4, 4, 0, 4, 1, 4, 1, 4, 5, 5}, 0, 1.0f, 20, HASI_AUTHOR_1, 1000},
        {HASI_STAGE_9, {4, 4, 1, 4, 0, 4, 1, 4, 5, 5}, 1, 1.0f, 20, HASI_AUTHOR_A, 1000}}};
static const HasiStageDefinition *hasiStages[] = {HASI_STAGES[0], HASI_STAGES[1], HASI_STAGES[2], HASI_STAGES[3], HASI_STAGES[4], HASI_STAGES[5],
    HASI_STAGES[6], HASI_STAGES[7], HASI_STAGES[8], HASI_STAGES[9], 0};
static int bridgeParts[] = {162, 163, 164, 165, 166, 167, 168, 169, 170, 171, 152, 153, 154, 155, 156, 157, 158, 159, 160, 161};
BridgeBendingDefinition hasiBridgeDefinition = {0.3714289963245392f, BRIDGE_DUMMY, BRIDGE_MODEL, 0, 20, bridgeParts};
static int hasiVoiceFade = 0;

#endif
#endif
#if !defined(SHENMUE_EVENT_OVERLAY) || !defined(SHENMUE_AREA_HASI_RESTORE)
#if !defined(SHENMUE_EVENT_OVERLAY)
void HasiAdmissionNullsub() {
}

void HasiBridgeCallback(void *data) {
    BridgeBendingWork *const work = static_cast<BridgeBendingWork *>(data);
    if (!work) {
        HLib::DestroyCurrentTask();
        return;
    }
    if (work->phaseStep)
        work->phase = static_cast<std::int32_t>(static_cast<float>(work->phaseStep) * work->tickFactor + static_cast<float>(work->phase));
    BendHasiBridge(work);
    UpdateBridgeAttachedCharacter(work);
}

void QueueHasiBridge() {
    if (hasiBridgeTask)
        return;
    hasiBridgeTask = HLib::EnqueueTaskWithParameter(HasiBridgeCallback, 6, 0x0b, sizeof(BridgeBendingWork), BRIDGE_BENDING_TASK);
    if (!hasiBridgeTask)
        return;
    BridgeBendingWork *const work = static_cast<BridgeBendingWork *>(HLib::GetTaskParameter(hasiBridgeTask));
    if (!work) {
        HLib::DestroyTaskInternal(hasiBridgeTask);
        hasiBridgeTask = nullptr;
        return;
    }
    std::memset(work, 0, sizeof(*work));
    work->phaseStep = 1820;
    work->definition = &hasiBridgeDefinition;
    work->amplitude = 910;
    work->scale = .5f;
    work->pairCount = hasiBridgeDefinition.partCount / 2;
    work->range = static_cast<float>(hasiBridgeDefinition.partCount + 1) * hasiBridgeDefinition.sectionWidth;
    work->tickFactor = 1;
    EV_GetCharaPosition(hasiBridgeDefinition.character, CHARACTER_TRANSLATION_ROOT, &work->position, EventTransformFlags::World);
    GetScenarioCharacterEulerAngles(work->definition->character, &work->rotation, EventTransformFlags::World);
    if (hasiBridgeTask) {
        BridgeBendingWork *const attached = static_cast<BridgeBendingWork *>(HLib::GetTaskParameter(hasiBridgeTask));
        if (attached)
            attached->attachedCharacter = hasiBridgeDefinition.attachedCharacter;
    }
    ResetBridgeSections(work);
    HLib::SetupTimedTask(hasiBridgeTask, 1);
}

void HasiAttachBridgeCallback(void *data) {
    HasiBridgeAttachment *const request = static_cast<HasiBridgeAttachment *>(data);
    if (!request) {
        HLib::DestroyCurrentTask();
        return;
    }
    if (hasiBridgeTask) {
        BridgeBendingWork *const work = static_cast<BridgeBendingWork *>(HLib::GetTaskParameter(hasiBridgeTask));
        if (work)
            work->attachedCharacter = request->character;
    }
    if (request->delay)
        HLib::DestroyCurrentTask();
}

void QueueHasiBridgeAttachment(shen_name character, std::int32_t delay) {
    if (delay) {
        HLib::Task *const task = HLib::EnqueueTaskWithParameter(HasiAttachBridgeCallback, 6, 0x0b, sizeof(HasiBridgeAttachment), BRIDGE_BENDING_TASK);
        if (task) {
            HasiBridgeAttachment *const request = static_cast<HasiBridgeAttachment *>(HLib::GetTaskParameter(task));
            if (request) {
                request->character = character;
                request->delay = delay;
                HLib::SetupTimedTask(task, delay);
            }
        }
    } else if (hasiBridgeTask) {
        BridgeBendingWork *const work = static_cast<BridgeBendingWork *>(HLib::GetTaskParameter(hasiBridgeTask));
        if (work)
            work->attachedCharacter = character;
    }
}

void HasiEndBridgeCallback(void *data) {
    const std::int32_t *const cleanup = static_cast<const std::int32_t *>(data);
    if (!cleanup) {
        HLib::DestroyCurrentTask();
        return;
    }
    if (hasiBridgeTask) {
        BridgeBendingWork *const work = static_cast<BridgeBendingWork *>(HLib::GetTaskParameter(hasiBridgeTask));
        if (work) {
            ResetBridgeSections(work);
            EV_AT_SetPos(work->definition->character, EventTransformFlags::World | EventTransformFlags::AllAxes, work->position);
            EV_AT_SetAngY(work->definition->character, EventTransformFlags::World | EventTransformFlags::AllAxes, work->rotation, nullptr);
            HLib::DestroyTaskInternal(hasiBridgeTask);
            hasiBridgeTask = nullptr;
        }
    }
    if (*cleanup)
        HLib::DestroyCurrentTask();
}

void QueueHasiBridgeEnd(std::int32_t delay) {
    HLib::Task *const task = HLib::EnqueueTaskWithParameter(HasiEndBridgeCallback, 6, 0x0b, sizeof(std::int32_t), BRIDGE_BENDING_TASK);
    if (task) {
        std::int32_t *const cleanup = static_cast<std::int32_t *>(HLib::GetTaskParameter(task));
        if (cleanup) {
            *cleanup = 1;
            HLib::SetupTimedTask(task, delay);
        }
    }
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
} // namespace
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void HasiMain(int entry)
#else
void HasiMain(std::uintptr_t argument)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)

    HLibTask *task;
    FTBL.EV_SetNewSceneIndex();
    if (entry < 0) {
        FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, "HASI", 0, 0);
        RestoreHasiStages();
        FTBL.scenFreeEvent("HASI.EV3");
        FTBL.SetPlayerControlEnabled(1);
    } else if (entry == 10) {
        FTBL.SetPlayerControlEnabled(0);
        FTBL.SetLoadingBusy();
        FTBL.EV_pakUtils(PAK_TASK, PAK_SET_CURRENT_NAMED, "HASI", 0, 0);
        FTBL.EV_pakUtils(PAK_TASK, PAK_LOAD_NAMED, "HASI", 0, 0);
        task = FTBL.HLib_EnqueueTaskWithParameter(HasiAuthCallback, 4, 11, sizeof(HasiEventWork), EVNT);
        InitializeHasiAuth(task, 10);
    } else {
        FTBL.SetPlayerControlEnabled(0);
        FTBL.SetLoadingBusy();
        FTBL.EV_pakUtils(PAK_TASK, PAK_SET_CURRENT_NAMED, "HASI", 0, 0);
        FTBL.EV_pakUtils(PAK_TASK, PAK_LOAD_NAMED, "HASI", 0, 0);
        task = FTBL.HLib_EnqueueTaskWithParameter(HasiEventCallback, 4, 11, sizeof(HasiEventWork), EVNT);
        InitializeHasiEvent(task, entry);
        if (FTBL.EV_GetShenmueFlag(0x141))
            FTBL.EV_stepSetFlags(0x141, 0);
    }

#else

    const std::int32_t entry = std::bit_cast<std::int32_t>(static_cast<std::uint32_t>(argument));
    EV_SetNewSceneIndex();
    if (entry >= 0) {
        SetPlayerControlEnabled(0);
        HasiAdmissionNullsub();
        EV_pakUtils(PakCategory::Task, PakTaskOp::SetCurrentNamed, reinterpret_cast<std::uintptr_t>("HASI"), 0);
        EV_pakUtils(PakCategory::Task, PakTaskOp::LoadNamed, reinterpret_cast<std::uintptr_t>("HASI"), 0);
        if (entry == 10) {
            HLib::Task *const task = HLib::EnqueueTaskWithParameter(HasiAuthCallback, 4, 0x0b, sizeof(HasiEventWork), BRIDGE_BENDING_TASK);
            InitializeHasiAuth(task, 10);
        } else {
            HLib::Task *const task = HLib::EnqueueTaskWithParameter(HasiEventCallback, 4, 0x0b, sizeof(HasiEventWork), BRIDGE_BENDING_TASK);
            InitializeHasiEvent(task, entry);
            if (EV_GetShenmueFlag(0x141))
                EV_stepSetFlags(0, 0x141);
        }
    } else {
        EV_pakUtils(PakCategory::Package, PakPackageOp::Free, reinterpret_cast<std::uintptr_t>("HASI"), 0);
        RestoreHasiStages();
        scenFreeEvent("HASI.EV3");
        SetPlayerControlEnabled(1);
    }

#endif
}
#if !defined(SHENMUE_EVENT_OVERLAY)
namespace {
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void InitializeHasiEvent(HLibTask *task, int entry)
#else
void InitializeHasiEvent(HLib::Task *task, std::int32_t entry)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)

    HasiEventWork *work = FTBL.HLib_GetTaskParameter(task);
    Vector3 position, stage;
    memset(work, 0, sizeof(*work));
    work->task = task;
    work->entry = entry;
    work->state = 0;
    work->actions = HASI_ACTIONS;
    FTBL.AT_SetLocalBaseChara(HASI_RYO, hasiStages[entry]->character);
    FTBL.GetCharaPosition(HASI_RYO, 0xffffffffU, &position, 0);
    FTBL.AT_SetLocalBaseChara(HASI_RYO, 0xffffffffU);
    if (position.x > 0.0f)
        work->definition = hasiStages[entry];
    else
        work->definition = hasiStages[entry] + 1;
    {
        int level = HasiFailureLevel();
        const HasiStageDefinition *definition = work->definition;
        work->qteTime = level * 4 + definition->qteTime;
    }
    work->author = work->definition->author;
    work->translation.x = 0;
    work->translation.y = 0;
    work->translation.z = 4.6f;
    FTBL.GetCharaPosition(work->definition->character, 0xffffffffU, &stage, 0x40000000);
    FTBL.GetScenarioCharacterEulerAngles(work->definition->character, &work->rotation, 0x40000000);
    if (work->definition->reversed)
        work->rotation.y -= 0x4000;
    else
        work->rotation.y += 0x4000;
    FTBL.ApplyScenarioTranslationAndRotation(&stage, &work->rotation, &work->translation);
    EVT_AT_SetPos(BRIDGE_MODEL, work->definition->character, 0, 0, 0, 0);
    EVT_AT_SetAngY(BRIDGE_MODEL, work->definition->character, 0, 0);
    EVT_AT_SetPos(BRIDGE_DUMMY, work->definition->character, 0, 0, 0, 0);
    EVT_AT_SetAngY(BRIDGE_DUMMY, work->definition->character, 0, 0);
    EVT_AT_SetAng(BRIDGE_DUMMY, work->definition->character, 0, 0, 0, 0);
    if (work->definition->reversed)
        EVT_AT_SetAngY(BRIDGE_DUMMY, BRIDGE_DUMMY, 180.0f, 0);
    FTBL.AT_SetLocalBaseChara(HASI_CAMERA, HASI_RYO);
    EVT_AT_SetPos(HASI_CAMERA, HASI_RYO, 0, 0, 0, 0);
    EVT_AT_SetAngY(HASI_CAMERA, HASI_RYO, 0, 0);
    if (FTBL.GetItemState(0x1774))
        FTBL.naviSetFlag(1);
    hasiBridgeDefinition.character = work->definition->character;
    FTBL.EV_SetCharaControllerFlags(HASI_RYO, 2, 0);
    FTBL.EV_SetCharaControllerFlags(HASI_RYO, 3, 0);
    SHENMUE_EVENT_BOUNDARY();
    FTBL.SetPlayerGameFlags(2, 0);
    SHENMUE_EVENT_BOUNDARY();
    FTBL.SetRefBoardParamsForCharaById(HASI_RYO, 1);
    EVT_AT_SetMot(HASI_RYO, 0xf003, 0, 1, 0x40000000, 0);
    FTBL.EV_SetNewSceneIndex();
    FTBL.EV_LoadCutsceneFromCurrentScene("0332E000.smp");
    FTBL.EV_LoadAudio("0332E000", 0);
    FTBL.EV_spmBeginSampleExecute(0);
    FTBL.EV_FreeAuthorPak(1, "0289");
    FTBL.EV_FreeAuthorPak(1, "0332");
    StartHasiAuthor(work);

#else

    HasiEventWork *const work = static_cast<HasiEventWork *>(HLib::GetTaskParameter(task));
    std::memset(work, 0, sizeof(*work));
    work->task = task;
    work->entry = entry;
    work->actions = HASI_ACTIONS;
    AT_SetLocalBaseChara(HASI_RYO, HASI_STAGES[entry][0].character);
    Vector3 position;
    EV_GetCharaPosition(HASI_RYO, CHARACTER_TRANSLATION_ROOT, &position, EventTransformFlags::Local);
    AT_SetLocalBaseChara(HASI_RYO, EVENT_CHARACTER_INVALID);
    work->definition = &HASI_STAGES[entry][position.x <= 0 ? 1 : 0];
    const std::uint32_t time = static_cast<std::uint32_t>(work->definition->qteTime + 4 * HasiFailureLevel());
    work->qteTime = static_cast<std::uint16_t>(time);
    work->reserved1a = static_cast<std::uint16_t>(time >> 16);
    work->author = work->definition->author;
    work->translation = {0, 0, 4.6f};
    EV_GetCharaPosition(work->definition->character, CHARACTER_TRANSLATION_ROOT, &position, EventTransformFlags::World);
    GetScenarioCharacterEulerAngles(work->definition->character, &work->rotation, EventTransformFlags::World);
    work->rotation.y += work->definition->reversed ? -0x4000 : 0x4000;
    scenApplyTransRot(&position, &work->rotation, &work->translation);
    EVT_AT_SetPos(BRIDGE_MODEL, work->definition->character, {}, 0);
    EVT_AT_SetAngY(BRIDGE_MODEL, work->definition->character, 0, 0);
    EVT_AT_SetPos(BRIDGE_DUMMY, work->definition->character, {}, 0);
    EVT_AT_SetAngY(BRIDGE_DUMMY, work->definition->character, 0, 0);
    EventSetRawAngle rotation{.cleanup = 0, .character = BRIDGE_DUMMY, .parent = work->definition->character, .rotation = {}, .delay = 0};
    EVT_AT_SetAng_Callback(&rotation);
    if (work->definition->reversed)
        EVT_AT_SetAngY(BRIDGE_DUMMY, BRIDGE_DUMMY, 180, 0);
    AT_SetLocalBaseChara(HASI_CAMERA, HASI_RYO);
    EVT_AT_SetPos(HASI_CAMERA, HASI_RYO, {}, 0);
    EVT_AT_SetAngY(HASI_CAMERA, HASI_RYO, 0, 0);
    if (GetItemState(6004))
        SetNaviDisplayOverride(true);
    hasiBridgeDefinition.character = work->definition->character;
    EV_SetCharaControllerFlags(HASI_RYO, ApplyGravity, NpcCharacterControllerState::Disabled);
    EV_SetCharaControllerFlags(HASI_RYO, UpdateHeight | ApplyGravity, NpcCharacterControllerState::Disabled);
    SetPlayerGameFlags(PlayerGameFlagMode::Bit2, nullptr);
    EV_SetRefBoardParamsFor(HASI_RYO, 1);
    EventSetMotion motion{.cleanup = 0, .character = HASI_RYO, .animation = HASI_MOTION_IDLE, .frame = 0, .speed = 1, .flags = 0x40000000U, .delay = 0};
    EVT_AT_SetMot_Callback(&motion);
    GetMotionFrameCount(HASI_MOTION_IDLE);
    EV_SetNewSceneIndex();
    EV_LoadCutsceneFromCurrentScene("0332E000.smp");
    EV_LoadAudio("0332E000", 0);
    EV_spmBeginSampleExecute();
    EV_FreeAuthorPak(1, "0289");
    EV_FreeAuthorPak(1, "0332");
    StartHasiAuthor(work);

#endif
}

#if defined(SHENMUE_EVENT_OVERLAY)
void InitializeHasiAuth(HLibTask *task, int entry)
#else
void InitializeHasiAuth(HLib::Task *task, std::int32_t entry)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)

    HasiEventWork *work = FTBL.HLib_GetTaskParameter(task);
    memset(work, 0, sizeof(*work));
    work->task = task;
    work->entry = entry;
    work->author = HASI_AUTHOR_8;
    FTBL.EV_SetCharaControllerFlags(HASI_RYO, 2, 0);
    FTBL.EV_SetCharaControllerFlags(HASI_RYO, 3, 0);
    SHENMUE_EVENT_BOUNDARY();
    FTBL.SetPlayerGameFlags(2, 0);
    SHENMUE_EVENT_BOUNDARY();
    FTBL.SetRefBoardParamsForCharaById(HASI_RYO, 1);
    EVT_AT_SetMot(HASI_RYO, 0xf003, 0, 1, 0x40000000, 0);
    FTBL.EV_SetNewSceneIndex();
    FTBL.EV_LoadCutsceneFromCurrentScene("0332E000.smp");
    FTBL.EV_LoadAudio("0332E000", 0);
    FTBL.EV_spmBeginSampleExecute(0);
    FTBL.EV_FreeAuthorPak(1, "0289");
    FTBL.EV_FreeAuthorPak(1, "0332");

#else

    HasiEventWork *const work = static_cast<HasiEventWork *>(HLib::GetTaskParameter(task));
    std::memset(work, 0, sizeof(*work));
    work->task = task;
    work->entry = entry;
    work->author = HASI_AUTHOR_8;
    EV_SetCharaControllerFlags(HASI_RYO, ApplyGravity, NpcCharacterControllerState::Disabled);
    EV_SetCharaControllerFlags(HASI_RYO, UpdateHeight | ApplyGravity, NpcCharacterControllerState::Disabled);
    SetPlayerGameFlags(PlayerGameFlagMode::Bit2, nullptr);
    EV_SetRefBoardParamsFor(HASI_RYO, 1);
    EventSetMotion motion{.cleanup = 0, .character = HASI_RYO, .animation = HASI_MOTION_IDLE, .frame = 0, .speed = 1, .flags = 0x40000000U, .delay = 0};
    EVT_AT_SetMot_Callback(&motion);
    GetMotionFrameCount(HASI_MOTION_IDLE);
    EV_SetNewSceneIndex();
    EV_LoadCutsceneFromCurrentScene("0332E000.smp");
    EV_LoadAudio("0332E000", 0);
    EV_spmBeginSampleExecute();
    EV_FreeAuthorPak(1, "0289");
    EV_FreeAuthorPak(1, "0332");

#endif
}

void HasiEventCallback(void *data) {
#if defined(SHENMUE_EVENT_OVERLAY)

    HasiEventWork *work = (HasiEventWork *)data;
    int delay = 0;
    int choice, frames;
    register unsigned int status __asm__("r7");
    switch (work->state) {
    case 0:
        if (WaitHasiAuthor(work))
            work->state = 1;
        break;
    case 1: {
        Vector3 position;
        Vector3i rotation;
        register unsigned int flags __asm__("r9");
        register shen_name player __asm__("r10");
        EventFunctionTable *api;
        FTBL.SetLoadingBusy();
        position.x = 4.4f;
        position.y = 0.0f;
        position.z = 0.0f;
        rotation.x = 0;
        rotation.y = 0x4000;
        rotation.z = 0;
        {
            int transformOffset = offsetof(EventFunctionTable, SetRefBoardParamsForCharaById);
            register EventFunctionTable *source __asm__("r11") = &FTBL;
            __asm__("" : "+r"(source) : "r"(transformOffset));
            api = source;
        }
        api->AT_SetLocalBaseChara(player = HASI_RYO, BRIDGE_DUMMY);
        api->EV_AT_SetPos(player, flags = 0x38000000, &position);
        api->EV_AT_SetAngY_0(player, flags, &rotation, 0);
        api->AT_SetLocalBaseChara(player, 0xffffffffU);
        EVT_AT_SetMot(player, 0x1cd8, 0, 1, 0x40000000, delay);
        FTBL.mtwkSetRequestedRootMode(FTBL.scenFindMotionwork(player), 3);
        delay = 1;
        api->AT_SetLocalBaseChara(HASI_CAMERA, player);
        EVT_AT_SetPos(HASI_CAMERA, player, 0, 0, 0, 0);
        EVT_AT_SetAng(HASI_CAMERA, player, 0, 0, 0, 0);
        EVT_AT_SetCam(work->definition->camera, HASI_CAMERA, HASI_CAMERA, 0, 0, delay);
        EVT_AT_MenCtrl(30, 255, 0, 0, 0, 0, 0, 0, 0, delay);
        QueueBridgeBending(&hasiBridgeDefinition, delay);
        QueueBridgeAttachment(player, delay);
        delay = 40;
        work->action = work->definition->steps[work->sequence][work->step];
        if (work->action < 4) {
            EVT_AT_QTE((short)work->actions[work->action].qte, (short)work->qteTime, 0, delay, 0);
            work->state = 2;
        } else {
            delay = 110;
            work->state = 4;
        }
        break;
    }
    case 2:
        if (!FTBL.GetShouldRenderIcons(3)) {
            status = FTBL.GetCurrentQteStatus() & 0xfff;
            if (work->actions[work->action].qte == status)
                work->state = 3;
            else
                work->state = 8;
        }
        break;
    case 3:
        if (FTBL.GetMotionFrame(FTBL.scenFindMotionwork(HASI_RYO), 0) >= 110.0f)
            work->state = 4;
        break;
    case 4:
        if (++work->step > 1) {
            work->step = 0;
            work->sequence++;
        }
        work->action = work->definition->steps[work->sequence][work->step];
        if (work->action == 5)
            work->state = 9;
        else {
            if (!work->step) {
                EVT_AT_SetMot(HASI_RYO, 0x1cdb, 0, 1, 0, delay);
                delay = 44;
            }
            work->state = 5;
        }
        break;
    case 5:
        if (work->action < 4) {
            FTBL.AT_SetLocalBaseChara(HASI_CAMERA, 0xffffffffU);
            EVT_AT_SetCam(FTBL.shenGetRandomInt32(2) + work->actions[work->action].camera, HASI_CAMERA, HASI_CAMERA, 0, 0, delay);
            EVT_AT_QTE((short)work->actions[work->action].qte, (short)work->qteTime, 0, delay, 0);
            FTBL.GetCharaPosition(HASI_RYO, 0xffffffffU, &work->previousPosition, 0x40000000);
            if (1) {
                EVT_AT_SetMot(HASI_RYO, work->actions[work->action].motion, 0, 1, 0, delay);
            }
            choice = FTBL.shenGetRandomInt32(4);
            switch (choice) {
            case 0:
                EVT_AT_SetVoice("0289A007", delay);
                break;
            case 1:
                EVT_AT_SetVoice("0289A008", delay);
                break;
            case 2:
                EVT_AT_SetVoice("0289A009", delay);
                break;
            default:
                EVT_AT_SetVoice("0289A010", delay);
                break;
            }
            work->state = 6;
        } else
            work->state = 4;
        FTBL.DebugLogToFileRemoved("-- qte [%d][%d] %d --\n", work->sequence, work->step, work->action);
        break;
    case 6:
        if (!FTBL.GetShouldRenderIcons(3)) {
            status = FTBL.GetCurrentQteStatus() & 0xfff;
            if (work->actions[work->action].qte == status)
                work->state = 7;
            else
                work->state = 8;
        }
        break;
    case 7:
        FTBL.AT_SetLocalBaseChara(HASI_CAMERA, HASI_RYO);
        EVT_AT_SetPos(HASI_CAMERA, HASI_RYO, 0, 0, 0, 0);
        EVT_AT_SetAngY(HASI_CAMERA, HASI_RYO, 0, 0);
        if (1) {
            EVT_AT_SetCam(work->definition->camera, HASI_CAMERA, HASI_CAMERA, 0, 0, delay);
        }
        choice = FTBL.shenGetRandomInt32(4);
        switch (choice) {
        case 0:
            EVT_AT_SetVoice("0289A011", delay);
            break;
        case 1:
            EVT_AT_SetVoice("0289A012", delay);
            break;
        case 2:
            EVT_AT_SetVoice("0289A013", delay);
            break;
        default:
            EVT_AT_SetVoice("0289A014", delay);
            break;
        }
        FTBL.EV_AT_SetPos(HASI_RYO, 0x78000000, &work->previousPosition);
        EVT_AT_SetMot(HASI_RYO, work->actions[work->action].recoverMotion, 0, 1, 0x40000000, delay);
        delay = 70;
        work->state = 4;
        break;
    case 8:
        if (!work->sequence && !work->step)
            work->action = 1;
        FTBL.SetScenarioCharacterDrawControl(HASI_RYO, 0, 0, 0);
        SetBridgeAttachedHeightOffset(.1f);
        EVT_AT_SetCam(work->actions[work->action].fallCamera, HASI_CAMERA, HASI_CAMERA, 0, 0, delay);
        EVT_AT_SetMot(HASI_RYO, work->actions[work->action].fallMotion, 0, 1, 0x40000000, delay);
        EVT_AT_SetVoice("0289A016", delay);
        delay += 40;
        EVT_AT_MenCtrl(30, 0, 0, 0, 0, 255, 0, 0, 0, delay);
        delay += 30;
        EVT_AT_SetSample(0, 1, delay);
        QueueHasiVoiceFade(60, delay);
        delay += 60;
        QueueBridgeEnd(delay);
        work->state = 11;
        break;
    case 9:
        EVT_AT_SetMot(HASI_RYO, 0x1cdf, 0, 1, 0x20000000, delay);
        delay += 40;
        EVT_AT_MenCtrl(30, 0, 0, 0, 0, 255, 0, 0, 0, delay);
        EVT_AT_SetSample(0, 1, delay);
        delay += 30;
        QueueBridgeEnd(delay);
        EVT_AT_SetMot(HASI_RYO, 0xf003, 0, 1, 0, delay);
        work->state = 10;
        break;
    case 10:
        if (FTBL.EV_GetShenmueFlag(0x1a8) && work->definition->character == HASI_STAGE_6)
            FTBL.EV_stepSetFlags(0x1a8, 0);
        FTBL.camCtrlSetState(0);
        FTBL.LoadCutsceneAndSoundProgramForArea();
        FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
        FTBL.EV_spmBeginSampleExecute(0);
        do {
            FTBL.EV_SetCharaControllerFlags(HASI_RYO, 2, 1);
            FTBL.EV_SetCharaControllerFlags(HASI_RYO, 3, 1);
        } while (0);
        FTBL.SetPlayerGameFlags(2, 1);
        FTBL.FinishLoading();
        FTBL.SetPlayerControlEnabled(1);
        FTBL.naviSetFlag(0);
        FTBL.EV_NPC_NewLoadSw_0(1);
        FTBL.EV_FreeAuthorPak(0, "0289");
        FTBL.EV_FreeAuthorPak(0, "0332");
        FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, "HASI", 0, 0);
        FTBL.scenFreeEvent("HASI.EV3");
        FTBL.HLib_MarkCurrentTaskForCleanup();
        break;
    case 11:
        FTBL.SetScenarioCharacterDrawControl(HASI_RYO, 1, 0, 0);
        RecordHasiFailure(HasiFailureLevel());
        if (work->definition->character == HASI_STAGE_9)
            FTBL.EV_scenQueueLoad(g_actNumber, HASI_RETURN_AREA, 5);
        else {
            FTBL.EV_scenQueueLoad(g_actNumber, HASI_RETURN_AREA, 4);
            FTBL.EV_SetPlayerFlag(12, 2071, 1);
        }
        break;
    }
    if (delay)
        FTBL.HLib_SetupTaskDelay(delay);

#else

    using enum CameraState;
    HasiEventWork *const work = static_cast<HasiEventWork *>(data);
    switch (work->state) {
    case 0:
        if (WaitHasiAuthor(work))
            work->state = 1;
        break;
    case 1:
        SetGlobalShadowLightingEnabled(false);
        HasiAdmissionNullsub();
        AT_SetLocalBaseChara(HASI_RYO, BRIDGE_DUMMY);
        EV_AT_SetPos(HASI_RYO, EventTransformFlags::AllAxes, {4.4f, 0, 0});
        EV_AT_SetAngY(HASI_RYO, EventTransformFlags::AllAxes, {0, 0x4000, 0}, nullptr);
        AT_SetLocalBaseChara(HASI_RYO, EVENT_CHARACTER_INVALID);
        EVT_AT_SetMot(HASI_RYO, HASI_MOTION_START, 0, 1, 0x40000000U, 0);
        mtwkSetRequestedRootMode(scenFindMotionwork(HASI_RYO), 3);
        AT_SetLocalBaseChara(HASI_CAMERA, HASI_RYO);
        EVT_AT_SetPos(HASI_CAMERA, HASI_RYO, {}, 0);
        EVT_AT_SetAng_Enqueue(HASI_CAMERA, HASI_RYO, 0, 0, 0, 0);
        EVT_AT_SetCam(work->definition->camera, HASI_CAMERA, HASI_CAMERA, 0, 0, 1);
        EVT_AT_MenCtrl({.cleanup = 1, .frames = 30, .startAlpha = 255, .targetAlpha = 0, .delay = 1});
        QueueHasiBridge();
        QueueHasiBridgeAttachment(HASI_RYO, 1);
        work->action = static_cast<std::uint32_t>(work->definition->steps[work->step + 2 * work->sequence]);
        if (work->action > 3) {
            work->state = 4;
            HLib::SetupTaskDelay(110);
        } else {
            EVT_AT_QTE(static_cast<std::uint16_t>(work->actions[work->action].qte), static_cast<std::int16_t>(work->qteTime), 0, 40);
            work->state = 2;
            HLib::SetupTaskDelay(40);
        }
        break;
    case 2:
        if (!GetShouldRenderIcons(RenderIconSlot::Qte))
            work->state = work->actions[work->action].qte == static_cast<std::uint32_t>(EV_GetCurrentQteStatus() & 0xfff) ? 3 : 8;
        break;
    case 3:
        if (mtwkGetFrame(scenFindMotionwork(HASI_RYO), MotionRegion::LowerBody) >= 110)
            work->state = 4;
        break;
    case 4:
        if (++work->step >= 2) {
            ++work->sequence;
            work->step = 0;
        }
        work->action = static_cast<std::uint32_t>(work->definition->steps[work->step + 2 * work->sequence]);
        if (work->action == 5)
            work->state = 9;
        else {
            std::int32_t delay = 0;
            if (!work->step) {
                EVT_AT_SetMot(HASI_RYO, HASI_MOTION_WALK, 0, 1, 0, 0);
                delay = 44;
            }
            work->state = 5;
            if (delay)
                HLib::SetupTaskDelay(delay);
        }
        break;
    case 5:
        if (work->action > 3)
            work->state = 4;
        else {
            AT_SetLocalBaseChara(HASI_CAMERA, EVENT_CHARACTER_INVALID);
            EVT_AT_SetCam(work->actions[work->action].camera + shenGetRandomInt32(2), HASI_CAMERA, HASI_CAMERA, 0, 0, 0);
            EVT_AT_QTE(static_cast<std::uint16_t>(work->actions[work->action].qte), static_cast<std::int16_t>(work->qteTime), 0, 0);
            EV_GetCharaPosition(HASI_RYO, CHARACTER_TRANSLATION_ROOT, &work->previousPosition, EventTransformFlags::World);
            EVT_AT_SetMot(HASI_RYO, work->actions[work->action].motion, 0, 1, 0, 0);
            EVT_AT_SetVoice(HASI_LEAN_VOICES[shenGetRandomInt32(4)], 0);
            work->state = 6;
        }
        break;
    case 6:
        if (!GetShouldRenderIcons(RenderIconSlot::Qte))
            work->state = work->actions[work->action].qte == static_cast<std::uint32_t>(EV_GetCurrentQteStatus() & 0xfff) ? 7 : 8;
        break;
    case 7: {
        AT_SetLocalBaseChara(HASI_CAMERA, HASI_RYO);
        EVT_AT_SetPos(HASI_CAMERA, HASI_RYO, {}, 0);
        EVT_AT_SetAngY(HASI_CAMERA, HASI_RYO, 0, 0);
        EVT_AT_SetCam(work->definition->camera, HASI_CAMERA, HASI_CAMERA, 0, 0, 0);
        EVT_AT_SetVoice(HASI_RECOVER_VOICES[shenGetRandomInt32(4)], 0);
        EV_AT_SetPos(HASI_RYO, EventTransformFlags::World | EventTransformFlags::AllAxes, work->previousPosition);
        EVT_AT_SetMot(HASI_RYO, work->actions[work->action].recoverMotion, 0, 1, 0x40000000U, 0);
        work->state = 4;
        HLib::SetupTaskDelay(70);
        break;
    }
    case 8: {
        if (!work->sequence && !work->step)
            work->action = 1;
        SetScenarioCharacterDrawControl(HASI_RYO, 0, 0);
        BridgeBendingWork *const bridge = static_cast<BridgeBendingWork *>(HLib::GetTaskParameter(hasiBridgeTask));
        if (bridge)
            bridge->attachedHeight = .1f;
        EVT_AT_SetCam(work->actions[work->action].fallCamera, HASI_CAMERA, HASI_CAMERA, 0, 0, 0);
        EVT_AT_SetMot(HASI_RYO, work->actions[work->action].fallMotion, 0, 1, 0x40000000U, 0);
        EVT_AT_SetVoice("0289A016", 0);
        EVT_AT_MenCtrl({.cleanup = 1, .frames = 30, .startAlpha = 0, .targetAlpha = 255, .delay = 40});
        EVT_AT_FadeBGM(0, 1, 70);
        HLib::Task *const fade = HLib::EnqueueTaskWithoutParameter(HasiVoiceFadeCallback, 4, 0x0b, BRIDGE_BENDING_TASK.name);
        hasiVoiceFade = 60;
        HLib::SetupTimedTask(fade, 70);
        QueueHasiBridgeEnd(130);
        work->state = 11;
        HLib::SetupTaskDelay(130);
        break;
    }
    case 9:
        EVT_AT_SetMot(HASI_RYO, HASI_MOTION_EXIT, 0, 1, 0x20000000U, 0);
        EVT_AT_MenCtrl({.cleanup = 1, .frames = 30, .startAlpha = 0, .targetAlpha = 255, .delay = 40});
        EVT_AT_FadeBGM(0, 1, 40);
        QueueHasiBridgeEnd(70);
        EVT_AT_SetMot(HASI_RYO, HASI_MOTION_IDLE, 0, 1, 0, 70);
        work->state = 10;
        HLib::SetupTaskDelay(70);
        break;
    case 10:
        SetGlobalShadowLightingEnabled(true);
        if (EV_GetShenmueFlag(0x1a8) && work->definition->character.name == HASI_STAGE_6.name)
            EV_stepSetFlags(0, 0x1a8);
        camCtrlSetState(Init);
        sbtLoadProgram();
        SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
        EV_spmBeginSampleExecute();
        EV_SetCharaControllerFlags(HASI_RYO, ApplyGravity, NpcCharacterControllerState::Enabled);
        EV_SetCharaControllerFlags(HASI_RYO, UpdateHeight | ApplyGravity, NpcCharacterControllerState::Enabled);
        SetPlayerGameFlags(PlayerGameFlagMode::Bit2, reinterpret_cast<void *>(1));
        FinishLoading();
        SetPlayerControlEnabled(1);
        SetNaviDisplayOverride(false);
        EV_NPC_NewLoadSw(1);
        EV_FreeAuthorPak(0, "0289");
        EV_FreeAuthorPak(0, "0332");
        EV_pakUtils(PakCategory::Package, PakPackageOp::Free, reinterpret_cast<std::uintptr_t>("HASI"), 0);
        scenFreeEvent("HASI.EV3");
        EV_CleanupMapControlTask();
        HLib::MarkCurrentTaskForCleanup();
        break;
    case 11: {
        SetScenarioCharacterDrawControl(HASI_RYO, 1, 0);
        const std::int32_t level = HasiFailureLevel();
        if (level < 3)
            EV_SetPlayerFlag(PlayerFlagWriteMode::Internal, static_cast<std::int16_t>(1286 + level), 1);
        if (work->definition->character.name == HASI_STAGE_9.name)
            EV_scenQueueLoad(g_actNumber, HASI_RETURN_AREA, 5);
        else {
            EV_scenQueueLoad(g_actNumber, HASI_RETURN_AREA, 4);
            EV_SetPlayerFlag(PlayerFlagWriteMode::Internal, 2071, 1);
        }
        break;
    }
    default:
        break;
    }

#endif
}

void HasiAuthCallback(void *data) {
#if defined(SHENMUE_EVENT_OVERLAY)

    HasiEventWork *work = (HasiEventWork *)data;
    int delay = 0;
    switch (work->state) {
    case 0:
        delay = 10;
        work->state = 1;
        break;
    case 1:
        StartHasiAuthor(work);
        work->state = 2;
        break;
    case 2:
        if (WaitHasiAuthor(work)) {
            delay += 30;
            work->state = 3;
        }
        break;
    case 3:
        FTBL.camCtrlSetState(0);
        FTBL.LoadCutsceneAndSoundProgramForArea();
        FTBL.EV_spmBeginSampleExecute(0);
        FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
        do {
            FTBL.EV_SetCharaControllerFlags(HASI_RYO, 2, 1);
            FTBL.EV_SetCharaControllerFlags(HASI_RYO, 3, 1);
        } while (0);
        FTBL.SetPlayerGameFlags(2, 1);
        FTBL.FinishLoading();
        FTBL.SetPlayerControlEnabled(1);
        FTBL.EV_NPC_NewLoadSw_0(1);
        FTBL.naviSetFlag(0);
        FTBL.EV_FreeAuthorPak(0, "0289");
        FTBL.EV_FreeAuthorPak(0, "0332");
        FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, "HASI", 0, 0);
        FTBL.scenFreeEvent("HASI.EV3");
        FTBL.HLib_MarkCurrentTaskForCleanup();
    }
    if (delay)
        FTBL.HLib_SetupTaskDelay(delay);

#else

    using enum CameraState;
    HasiEventWork *const work = static_cast<HasiEventWork *>(data);
    switch (work->state) {
    case 0:
        work->state = 1;
        HLib::SetupTaskDelay(10);
        break;
    case 1:
        StartHasiAuthor(work);
        work->state = 2;
        break;
    case 2:
        if (WaitHasiAuthor(work)) {
            work->state = 3;
            HLib::SetupTaskDelay(30);
        }
        break;
    case 3:
        camCtrlSetState(Init);
        sbtLoadProgram();
        EV_spmBeginSampleExecute();
        SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
        EV_SetCharaControllerFlags(HASI_RYO, ApplyGravity, NpcCharacterControllerState::Enabled);
        EV_SetCharaControllerFlags(HASI_RYO, UpdateHeight | ApplyGravity, NpcCharacterControllerState::Enabled);
        SetPlayerGameFlags(PlayerGameFlagMode::Bit2, reinterpret_cast<void *>(1));
        FinishLoading();
        SetPlayerControlEnabled(1);
        EV_NPC_NewLoadSw(1);
        SetNaviDisplayOverride(false);
        EV_FreeAuthorPak(0, "0289");
        EV_FreeAuthorPak(0, "0332");
        EV_pakUtils(PakCategory::Package, PakPackageOp::Free, reinterpret_cast<std::uintptr_t>("HASI"), 0);
        scenFreeEvent("HASI.EV3");
        EV_CleanupMapControlTask();
        HLib::MarkCurrentTaskForCleanup();
        break;
    default:
        break;
    }

#endif
}

int HasiFailureLevel(void) {
    int level = FTBL.EV_GetPlayerFlag(11, 1286) != 0;
    if (FTBL.EV_GetPlayerFlag(11, 1287))
        level = 2;
    if (FTBL.EV_GetPlayerFlag(11, 1288))
        level = 3;
    return level;
}

#if defined(SHENMUE_EVENT_OVERLAY)
void RecordHasiFailure(int level) {
    switch (level) {
    case 0:
        FTBL.EV_SetPlayerFlag(12, 1286, 1);
        break;
    case 1:
        FTBL.EV_SetPlayerFlag(12, 1287, 1);
        break;
    case 2:
        FTBL.EV_SetPlayerFlag(12, 1288, 1);
        break;
    }
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
std::int32_t HasiAuthorIndex(shen_name author) {
    for (std::int32_t index = 0; index < 12; ++index)
        if (author.name == HASI_AUTHORS[index].name)
            return index + 17;
    return 0;
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
int StartHasiAuthor(HasiEventWork *work)
#else
void StartHasiAuthor(HasiEventWork *work)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)

    if (!FTBL.EV_GetShenmueFlag(0x1a8)) {
        switch (work->author) {
        case HASI_AUTHOR_2:
        case HASI_AUTHOR_3:
        case HASI_AUTHOR_4:
        case HASI_AUTHOR_5:
        case HASI_AUTHOR_B:
            work->author = HASI_AUTHOR_1;
            break;
        }
    }
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(HASI_RYO), 6, 2);
    FTBL.EV_SetCharacterAlphaEnabled(HASI_RYO, 0);
    FTBL.matrix_stack_Matrix4x4_Push(0);
    FTBL.matrix_stack_UnitCurrentMatrix();
    FTBL.matrix_stack_TranslateVector(&work->translation);
    FTBL.Matrix4x4_RotateAroundY_Wrapper(work->rotation.y);
    FTBL.Matrix4x4_GetTransformMatrix(hasiPlacement);
    FTBL.PopCurrentMatrix(1);
    if (work->author != HASI_AUTHOR_8) {
        if (work->author == HASI_AUTHOR_B)
            FTBL.EV_authSceneCtrl(-8);
        else {
            FTBL.Author_SetPlacementMatrix(hasiPlacement);
            FTBL.EV_authSceneCtrl(-8);
        }
    }
    FTBL.EV_authSceneCtrl(work->author);
    return 1;

#else

    if (!EV_GetShenmueFlag(0x1a8) &&
        (work->author.name == HASI_AUTHOR_2.name || work->author.name == HASI_AUTHOR_3.name || work->author.name == HASI_AUTHOR_4.name ||
            work->author.name == HASI_AUTHOR_5.name || work->author.name == HASI_AUTHOR_B.name))
        work->author = HASI_AUTHOR_1;
    mtwkSetExtraFlag(scenFindMotionwork(HASI_RYO), 6, 2);
    EV_SetCharacterAlphaEnabled(HASI_RYO, false);
    Matrix4x4_Push(&transformMatrix_prePass);
    Matrix4x4::preTranslate(work->translation.x, work->translation.y, work->translation.z);
    const std::uint16_t angle = static_cast<std::uint16_t>(work->rotation.y);
    const std::uint16_t folded = angle <= 0x8000 ? angle : static_cast<std::uint16_t>(-angle);
    const float cosine = sin_fixed16(static_cast<std::int16_t>(0x4000 - folded));
    const float sine = sin_fixed16(static_cast<std::int16_t>(angle));
    ApplyShearToPrePassMatrix(sine, cosine);
    hasiPlacement = workTransformMatrix;
    Matrix4x4::Pop(1);
    if (work->author.name != HASI_AUTHOR_8.name) {
        if (work->author.name != HASI_AUTHOR_B.name)
            Author_SetPlacementMatrix(&hasiPlacement);
        EV_authSceneCtrl(AuthSceneCtrl::HideFilmBars);
    }
    EV_authSceneCtrl(AuthSceneCtrl::AllowSkipAuthor);
    if (IsAuthorStateFlagSet(HasiAuthorIndex(work->author)))
        EV_SetAuthorActiveTo(1);
    EV_authSceneCtrl(static_cast<AuthSceneCtrl>(work->author.name));

#endif
}

#if defined(SHENMUE_EVENT_OVERLAY)
int WaitHasiAuthor(HasiEventWork *work)
#else
bool WaitHasiAuthor(HasiEventWork *work)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)

    int ready;
    if (FTBL.EV_authSceneCtrl(-1) == 0) {
        if (work->author == HASI_AUTHOR_8)
            FTBL.spmFadeOut(0);
        FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(HASI_RYO), 6, 0);
        ready = 1;
    } else
        ready = 0;
    return ready;

#else

    if (EV_authSceneCtrl(AuthSceneCtrl::IsLoaded))
        return false;
    if (work->author.name == HASI_AUTHOR_8.name)
        spmFadeOut();
    SetAuthorStateFlag(HasiAuthorIndex(work->author), 1);
    mtwkSetExtraFlag(scenFindMotionwork(HASI_RYO), 6, 0);
    return true;

#endif
}

void HasiVoiceFadeCallback(void *data) {
    FTBL.hsFadeVoice(0, hasiVoiceFade);
    FTBL.HLib_DestroyCurrentTask();
}

#if defined(SHENMUE_EVENT_OVERLAY)
void QueueHasiVoiceFade(int frames, int delay) {
    if (delay) {
        HLibTask *task = FTBL.HLib_EnqueueTaskWithoutParameter(HasiVoiceFadeCallback, 4, 11, EVNT);
        hasiVoiceFade = frames;
        FTBL.HLib_SetupTimedTask(task, delay);
    } else
        FTBL.hsFadeVoice(0, frames);
}
#endif

#endif

#if !defined(SHENMUE_EVENT_OVERLAY) || defined(SHENMUE_AREA_HASI_RESTORE)
#if defined(SHENMUE_EVENT_OVERLAY)
void RestoreHasiStages(void)
#else
void RestoreHasiStages()
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)

    Vector3 scale = {1, 1, 1};
    HasiStageRestoreDefinition *definition = restoreStages;
    while (definition->stage) {
        if (FTBL.DoesScenarioCharacterExist(definition->stage)) {
            if (!FTBL.DoesScenarioCharacterExist(definition->first)) {
                FTBL.CreateEventCharacter(3, 0, definition->first);
                EVT_AT_SetPos(definition->first, definition->stage, 3.8f, 0, 0, 0);
                EVT_AT_SetAngY(definition->first, definition->stage, 0, 0);
            }
            if (!FTBL.DoesScenarioCharacterExist(definition->second)) {
                FTBL.CreateEventCharacter(3, 0, definition->second);
                EVT_AT_SetPos(definition->second, definition->stage, -3.8f, 0, 0, 0);
                EVT_AT_SetAngY(definition->second, definition->stage, 180.0f, 0);
            }
            scale.z = definition->scale;
            FTBL.mtwkSetMotionworkScale3(definition->stage, &scale);
            FTBL.SetScenarioCharacterRadius(definition->stage, 20.0f);
        }
        definition++;
    }

#else

    Vector3 scale{1, 1, 1};
    for (const HasiStageRestoreDefinition &definition : HASI_RESTORE_STAGES) {
        if (!DoesScenarioCharacterExist(definition.stage))
            continue;
        if (!DoesScenarioCharacterExist(definition.first)) {
            CreateEventCharacter(CharacterCreationHighModel, nullptr, definition.first);
            EVT_AT_SetPos(definition.first, definition.stage, {3.8f, 0, 0}, 0);
            EVT_AT_SetAngY(definition.first, definition.stage, 0, 0);
        }
        if (!DoesScenarioCharacterExist(definition.second)) {
            CreateEventCharacter(CharacterCreationHighModel, nullptr, definition.second);
            EVT_AT_SetPos(definition.second, definition.stage, {-3.8f, 0, 0}, 0);
            EVT_AT_SetAngY(definition.second, definition.stage, 180, 0);
        }
        scale.z = definition.scale;
        EV_SetCharacterScale(definition.stage, scale);
        SetScenarioCharacterRadius(definition.stage, 20);
    }

#endif
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
} // namespace
void HasiInit() {
    std::memset(&hasiPlacement, 0, sizeof(hasiPlacement));
    hasiVoiceFade = 0;
    hasiBridgeTask = nullptr;
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
const ScriptAreaDefinition hasiScriptDefinition{.areaId = AREA_HASI, .field04 = 0, .init = HasiInit, .main = HasiMain};
} // namespace shenmue::s2
#endif
