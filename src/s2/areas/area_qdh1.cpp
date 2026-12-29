#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/areas/qdh_dc.h"
#else
#include "s2/areas/area_qdh.hpp"
#include "s2/author.hpp"
#include "s2/camera.hpp"
#include "s2/character.hpp"
#include "s2/conversation.hpp"
#include "s2/door.hpp"
#include "s2/event_characters.hpp"
#include "s2/event_queued.hpp"
#include "s2/map_control.hpp"
#include "s2/motion.hpp"
#include "s2/motion_work.hpp"
#include "s2/npc.hpp"
#include "s2/npc_package.hpp"
#include "s2/pak.hpp"
#include "s2/pause.hpp"
#include "s2/player.hpp"
#include "s2/screen_film.hpp"
#include "s2/sound_program.hpp"
#include "s2/step_event.hpp"
#include "s2/ui.hpp"
#include <bit>
#include <cstring>

namespace shenmue::s2 {
// @verified - p
bool WaitQdhAuthor(QdhEventWork *work) {
    if (work->entry != 1 && work->entry != 2)
        return false;
    if (EV_authSceneCtrl(AuthSceneCtrl::IsLoaded))
        return false;
    if (work->entry == 2)
        EV_FreeAuthorPak(0, "0303");
    mtwkSetExtraFlag(scenFindMotionwork(QDH_RYO), 6, 0);
    EV_SetCharacterAlphaEnabled(QDH_RYO, true);
    mtwkSetExtraFlag(scenFindMotionwork(QDH_REN), 6, 0);
    EV_SetCharacterAlphaEnabled(QDH_REN, true);
    mtwkSetExtraFlag(scenFindMotionwork(QDH_TGY), 6, 0);
    EV_SetCharacterAlphaEnabled(QDH_TGY, true);
    EV_SetCharacterAlphaEnabled(QDH_BACKGROUND, true);
    return true;
}
namespace {
std::int32_t qdh1VoiceFade;
HLib::Task *qdh1BridgeTask;
BridgeBendingDefinition qdh1BridgeDefinition{.sectionWidth = BRIDGE_SECTION_WIDTH,
    .character = BRIDGE_DUMMY,
    .model = BRIDGE_MODEL,
    .attachedCharacter = {},
    .partCount = 20,
    .reserved14 = 0,
    .parts = BRIDGE_SECTION_PARTS};
void Qdh1VoiceFadeCallback(void *);
void StartQdh1Author(QdhEventWork *work);
std::int32_t StartQdh1RenCrossing(QdhEventWork *work);
void InitializeQdh1Event(HLib::Task *task, std::int32_t entry);
void Qdh1EventCallback(void *data);
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
BridgeQteAction QDH_ACTIONS[4] = {
    {7401, 7374, 7380, 4, 2000, 1200},
    {7402, 7376, 7381, 64, 3000, 1100},
    {7401, 7374, 7380, 16, 2000, 1200},
    {7402, 7376, 7381, 1, 3000, 1100},
};
QdhStageDefinition qdhStages[3][2] = {
    {
        {SHEN_NAME4('1', 'B', 'A', 'S'), {{0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}}, 0, 1.0f, 20, 0, 0},
        {SHEN_NAME4('1', 'B', 'A', 'S'), {{0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}}, 0, 1.0f, 20, 0, 0},
    },
    {
        {SHEN_NAME4('1', 'B', 'A', 'S'), {{1, 2}, {0, 4}, {2, 2}, {1, 4}, {3, 4}, {5, 5}}, 0, 2.0f, 12, 0, 1010},
        {SHEN_NAME4('1', 'B', 'A', 'S'), {{1, 2}, {0, 4}, {2, 2}, {1, 4}, {3, 4}, {5, 5}}, 1, 2.0f, 12, 0, 1010},
    },
    {
        {SHEN_NAME4('2', 'B', 'A', 'S'), {{1, 4}, {3, 4}, {2, 0}, {1, 4}, {5, 5}, {5, 5}}, 0, 2.0f, 16, 0, 1010},
        {SHEN_NAME4('2', 'B', 'A', 'S'), {{1, 4}, {3, 4}, {2, 0}, {1, 4}, {5, 5}, {5, 5}}, 1, 2.0f, 16, 0, 1010},
    },
};
QdhStageDefinition *QDH_STAGES[4] = {qdhStages[0], qdhStages[1], qdhStages[2], 0};
int qdhBridgeParts[20] = {162, 163, 164, 165, 166, 167, 168, 169, 170, 171, 152, 153, 154, 155, 156, 157, 158, 159, 160, 161};
BridgeBendingDefinition qdhBridgeDefinition = {0.3714289963245392f, BRIDGE_DUMMY, BRIDGE_MODEL, 0, 20, qdhBridgeParts};
shen_name QDH_CHARACTERS[3] = {QDH_REN, QDH_TGY, 0xffffffffU};
int qdhVoiceFade = 0;

#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
void Qdh1AdmissionNullsub() {
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
void Qdh1BridgeCallback(void *data) {
    BridgeBendingWork *const work = static_cast<BridgeBendingWork *>(data);
    if (!work) {
        HLib::DestroyCurrentTask();
        return;
    }
    if (work->phaseStep)
        work->phase += static_cast<std::int32_t>(static_cast<float>(work->phaseStep) * work->tickFactor);
    BendQdh1Bridge(work);
    UpdateBridgeAttachedCharacter(work);
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
void QueueQdh1Bridge(std::int32_t delay) {
    if (qdh1BridgeTask)
        return;
    qdh1BridgeTask = HLib::EnqueueTaskWithParameter(Qdh1BridgeCallback, 6, 0x0b, sizeof(BridgeBendingWork), BRIDGE_BENDING_TASK);
    if (!qdh1BridgeTask)
        return;
    BridgeBendingWork *const work = static_cast<BridgeBendingWork *>(HLib::GetTaskParameter(qdh1BridgeTask));
    if (!work) {
        HLib::DestroyTaskInternal(qdh1BridgeTask);
        qdh1BridgeTask = nullptr;
        return;
    }
    std::memset(work, 0, sizeof(*work));
    work->phaseStep = 1820;
    work->definition = &qdh1BridgeDefinition;
    work->amplitude = 910;
    work->scale = .5f;
    work->pairCount = qdh1BridgeDefinition.partCount / 2;
    work->range = static_cast<float>(qdh1BridgeDefinition.partCount + 1) * qdh1BridgeDefinition.sectionWidth;
    work->tickFactor = 1;
    EV_GetCharaPosition(qdh1BridgeDefinition.character, CHARACTER_TRANSLATION_ROOT, &work->position, EventTransformFlags::World);
    GetScenarioCharacterEulerAngles(work->definition->character, &work->rotation, EventTransformFlags::World);
    if (qdh1BridgeTask) {
        BridgeBendingWork *const attached = static_cast<BridgeBendingWork *>(HLib::GetTaskParameter(qdh1BridgeTask));
        if (attached)
            attached->attachedCharacter = qdh1BridgeDefinition.attachedCharacter;
    }
    ResetBridgeSections(work);
    if (delay)
        HLib::SetupTimedTask(qdh1BridgeTask, delay);
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
void Qdh1AttachBridgeCallback(void *data) {
    const QdhBridgeAttachment *const request = static_cast<const QdhBridgeAttachment *>(data);
    if (qdh1BridgeTask) {
        BridgeBendingWork *const work = static_cast<BridgeBendingWork *>(HLib::GetTaskParameter(qdh1BridgeTask));
        if (work)
            work->attachedCharacter = request->character;
    }
    if (request->delay)
        HLib::DestroyCurrentTask();
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
void QueueQdh1BridgeAttachment(shen_name character, std::int32_t delay) {
    if (delay) {
        HLib::Task *const task = HLib::EnqueueTaskWithParameter(Qdh1AttachBridgeCallback, 6, 0x0b, sizeof(QdhBridgeAttachment), BRIDGE_BENDING_TASK);
        if (task) {
            QdhBridgeAttachment *const request = static_cast<QdhBridgeAttachment *>(HLib::GetTaskParameter(task));
            if (request) {
                request->character = character;
                request->delay = delay;
                HLib::SetupTimedTask(task, delay);
            }
        }
    } else if (qdh1BridgeTask) {
        BridgeBendingWork *const work = static_cast<BridgeBendingWork *>(HLib::GetTaskParameter(qdh1BridgeTask));
        if (work)
            work->attachedCharacter = character;
    }
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
void Qdh1EndBridgeCallback(void *data) {
    const std::int32_t *const cleanup = static_cast<const std::int32_t *>(data);
    if (qdh1BridgeTask) {
        BridgeBendingWork *const work = static_cast<BridgeBendingWork *>(HLib::GetTaskParameter(qdh1BridgeTask));
        if (work) {
            ResetBridgeSections(work);
            EV_AT_SetPos(work->definition->character, EventTransformFlags::World | EventTransformFlags::AllAxes, work->position);
            EV_AT_SetAngY(work->definition->character, EventTransformFlags::World | EventTransformFlags::AllAxes, work->rotation, nullptr);
            HLib::DestroyTaskInternal(qdh1BridgeTask);
            qdh1BridgeTask = nullptr;
        }
    }
    if (*cleanup)
        HLib::DestroyCurrentTask();
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
void QueueQdh1BridgeEnd(std::int32_t delay) {
    if (delay) {
        HLib::Task *const task = HLib::EnqueueTaskWithParameter(Qdh1EndBridgeCallback, 6, 0x0b, sizeof(std::int32_t), BRIDGE_BENDING_TASK);
        if (task) {
            std::int32_t *const cleanup = static_cast<std::int32_t *>(HLib::GetTaskParameter(task));
            if (cleanup) {
                *cleanup = 1;
                HLib::SetupTimedTask(task, delay);
            }
        }
    } else if (qdh1BridgeTask) {
        BridgeBendingWork *const work = static_cast<BridgeBendingWork *>(HLib::GetTaskParameter(qdh1BridgeTask));
        if (work) {
            ResetBridgeSections(work);
            EV_AT_SetPos(work->definition->character, EventTransformFlags::World | EventTransformFlags::AllAxes, work->position);
            EV_AT_SetAngY(work->definition->character, EventTransformFlags::World | EventTransformFlags::AllAxes, work->rotation, nullptr);
            HLib::DestroyTaskInternal(qdh1BridgeTask);
            qdh1BridgeTask = nullptr;
        }
    }
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
} // namespace
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void QdhMain(int entry)
#else
void Qdh1Main(std::uintptr_t argument)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)

    HLibTask *task;
    FTBL.SetPlayerControlEnabled(0);
    FTBL.SetLoadingBusy();
    FTBL.EV_pakUtils(PAK_TASK, PAK_SET_CURRENT_NAMED, QDH_PACKAGE_NAME, 0, 0);
    FTBL.EV_pakUtils(PAK_TASK, PAK_LOAD_NAMED, QDH_PACKAGE_NAME, 0, 0);
    task = FTBL.HLib_EnqueueTaskWithParameter(QdhEventCallback, 4, 11, sizeof(QdhEventWork), TASK_EVNT);
    InitializeQdhEvent(task, entry);

#else

    SetPlayerControlEnabled(0);
    Qdh1AdmissionNullsub();
    EV_pakUtils(PakCategory::Task, PakTaskOp::SetCurrentNamed, reinterpret_cast<std::uintptr_t>("QDH1"), 0);
    EV_pakUtils(PakCategory::Task, PakTaskOp::LoadNamed, reinterpret_cast<std::uintptr_t>("QDH1"), 0);
    HLib::Task *const task = HLib::EnqueueTaskWithParameter(Qdh1EventCallback, 4, 0x0b, sizeof(QdhEventWork), BRIDGE_BENDING_TASK);
    InitializeQdh1Event(task, std::bit_cast<std::int32_t>(static_cast<std::uint32_t>(argument)));

#endif
}
#if !defined(SHENMUE_EVENT_OVERLAY)
namespace {
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void InitializeQdhEvent(HLibTask *task, int entry)
#else
void InitializeQdh1Event(HLib::Task *task, std::int32_t entry)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)

    Vector3 position;
    QdhEventWork *work = ((QdhEventWork *)(FTBL.HLib_GetTaskParameter(task)));
    memset(work, 0, sizeof(*work));
    work->task = task;
    work->entry = entry;
    work->authorMode = 0;
    work->state = 12;
    work->actions = QDH_ACTIONS;
    FTBL.AT_SetLocalBaseChara(QDH_RYO, QDH_STAGES[entry]->character);
    FTBL.GetCharaPosition(QDH_RYO, 0xffffffffU, &position, 0);
    FTBL.AT_SetLocalBaseChara(QDH_RYO, 0xffffffffU);
    if (position.x > 0)
        work->definition = QDH_STAGES[entry];
    else
        work->definition = QDH_STAGES[entry] + 1;
    work->qteTime = work->definition->qteTime + 4 * QdhFailureLevel(work);
    if (entry == 1) {
        {
            Vector3 scale = {1.3f, 1, 1.5f};
            FTBL.mtwkSetMotionworkScale3(work->definition->character, &scale);
        }
        work->speed = 1.25f;
        if (FTBL.DoesScenarioCharacterExist(QDH_BRIDGE_1))
            FTBL.EV_DisableCharacterDisplay(QDH_BRIDGE_1);
    } else {
        {
            Vector3 scale = {1, 1, 1.5f};
            FTBL.mtwkSetMotionworkScale3(work->definition->character, &scale);
        }
        work->speed = 1;
        if (FTBL.DoesScenarioCharacterExist(QDH_BRIDGE_2))
            FTBL.EV_DisableCharacterDisplay(QDH_BRIDGE_2);
    }
    FTBL.SetRefBoardParamsForCharaById(work->definition->character, 1);
    FTBL.SetRefBoardParamsForCharaById(QDH_BACKGROUND, 1);
    FTBL.SetScenarioCharacterRadius(work->definition->character, 20);
    FTBL.SetScenarioCharacterRadius(QDH_BACKGROUND, 20);
    EVT_AT_SetPos(BRIDGE_MODEL, work->definition->character, 0, 0, 0, 0);
    EVT_AT_SetAngY(BRIDGE_MODEL, work->definition->character, 0, 0);
    EVT_AT_SetPos(BRIDGE_DUMMY, work->definition->character, 0, 0, 0, 0);
    EVT_AT_SetAngY(BRIDGE_DUMMY, work->definition->character, 0, 0);
    if (work->definition->reversed)
        EVT_AT_SetAngY(BRIDGE_DUMMY, BRIDGE_DUMMY, 180, 0);
    FTBL.AT_SetLocalBaseChara(QDH_CAMERA, QDH_RYO);
    EVT_AT_SetPos(QDH_CAMERA, QDH_RYO, 0, 0, 0, 0);
    EVT_AT_SetAngY(QDH_CAMERA, QDH_RYO, 0, 0);
    if (FTBL.GetItemState(6004))
        FTBL.naviSetFlag(1);
    qdhBridgeDefinition.character = work->definition->character;
    FTBL.EV_SetCharaControllerFlags(QDH_RYO, 2, 0);
    FTBL.EV_SetCharaControllerFlags(QDH_RYO, 3, 0);
    do {
        enum { offset = offsetof(EventFunctionTable, EV_SetCharaControllerFlags) - 2 * sizeof(void *) };
        register char *api __asm__("r1") = (char *)&FTBL + offset;
        SHENMUE_EVENT_OPAQUE(api);
        ((EventFunctionTable *)(api - offset))->SetPlayerGameFlags(2, 0);
    } while (0);
    FTBL.SetRefBoardParamsForCharaById(QDH_RYO, 1);
    EVT_AT_SetMot(QDH_RYO, QDH_MOTION_IDLE, 0, 1, 0x40000000U, 0);
    SHENMUE_EVENT_BOUNDARY();
    FTBL.EV_SetNewSceneIndex();
    FTBL.EV_LoadCutsceneFromCurrentScene(QDH_CUTSCENE_NAME);
#if !defined(SHENMUE_AREA_QDH_SECOND)
    FTBL.EV_LoadAudio(QDH_AUDIO_NAME, 0);
    FTBL.EV_spmBeginSampleExecute(0);
#endif
    FTBL.EV_FreeAuthorPak(1, "0289");
    Queue_EVT_UTL_LoadNPCChara_3(QDH_CHARACTERS, work->task);

#else

    QdhEventWork *const work = static_cast<QdhEventWork *>(HLib::GetTaskParameter(task));
    std::memset(work, 0, sizeof(*work));
    work->task = task;
    work->actions = QDH_ACTIONS;
    work->entry = entry;
    work->state = 12;
    AT_SetLocalBaseChara(QDH_RYO, QDH_STAGES[entry][0].character);
    Vector3 position;
    EV_GetCharaPosition(QDH_RYO, CHARACTER_TRANSLATION_ROOT, &position, EventTransformFlags::Local);
    AT_SetLocalBaseChara(QDH_RYO, EVENT_CHARACTER_INVALID);
    work->definition = &QDH_STAGES[entry][position.x <= 0 ? 1 : 0];
    work->qteTime = work->definition->qteTime + 4 * work->failureLevel;
    if (entry == 1) {
        EV_SetCharacterScale(work->definition->character, {1.3f, 1, 1.5f});
        work->speed = 1.25f;
        if (DoesScenarioCharacterExist(QDH_BRIDGE_1))
            EVT_AT_ObjectDisp_1(QDH_BRIDGE_1, 0, 1);
    } else {
        EV_SetCharacterScale(work->definition->character, {1, 1, 1.5f});
        work->speed = 1;
        if (DoesScenarioCharacterExist(QDH_BRIDGE_2))
            EVT_AT_ObjectDisp_1(QDH_BRIDGE_2, 0, 1);
    }
    EV_SetRefBoardParamsFor(work->definition->character, 1);
    EV_SetRefBoardParamsFor(QDH_BACKGROUND, 1);
    SetScenarioCharacterRadius(work->definition->character, 20);
    SetScenarioCharacterRadius(QDH_BACKGROUND, 20);
    EVT_AT_SetPos(BRIDGE_MODEL, work->definition->character, {}, 0);
    EVT_AT_SetAngY(BRIDGE_MODEL, work->definition->character, 0, 0);
    EVT_AT_SetPos(BRIDGE_DUMMY, work->definition->character, {}, 0);
    EVT_AT_SetAngY(BRIDGE_DUMMY, work->definition->character, 0, 0);
    if (work->definition->reversed)
        EVT_AT_SetAngY(BRIDGE_DUMMY, BRIDGE_DUMMY, 180, 0);
    AT_SetLocalBaseChara(QDH_CAMERA, QDH_RYO);
    EVT_AT_SetPos(QDH_CAMERA, QDH_RYO, {}, 0);
    EVT_AT_SetAngY(QDH_CAMERA, QDH_RYO, 0, 0);
    qdh1BridgeDefinition.character = work->definition->character;
    EV_SetCharaControllerFlags(QDH_RYO, ApplyGravity, NpcCharacterControllerState::Disabled);
    EV_SetCharaControllerFlags(QDH_RYO, UpdateHeight | ApplyGravity, NpcCharacterControllerState::Disabled);
    SetPlayerGameFlags(PlayerGameFlagMode::Bit2, nullptr);
    EV_SetRefBoardParamsFor(QDH_RYO, 1);
    EventSetMotion motion{.cleanup = 0, .character = QDH_RYO, .animation = QDH_MOTION_IDLE, .frame = 0, .speed = 1, .flags = 0x40000000U, .delay = 0};
    EVT_AT_SetMot_Callback(&motion);
    GetMotionFrameCount(QDH_MOTION_IDLE);
    EV_SetNewSceneIndex();
    EV_LoadCutsceneFromCurrentScene("0289A000.smp");
    EV_LoadAudio("0289A000", 0);
    EV_spmBeginSampleExecute();
    EV_FreeAuthorPak(1, "0289");
    Queue_EVT_UTL_LoadNPCChara_3(QDH_CHARACTERS, work->task);

#endif
}

#if defined(SHENMUE_EVENT_OVERLAY)
void QdhEventCallback(void *data)
#else
void Qdh1EventCallback(void *data)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)

    QdhEventWork *work = ((QdhEventWork *)(data));
    register int delay __asm__("r12") = 0;

    switch (work->state) {
    case 0:
        FTBL.SetLoadingBusy();
        delay = StartQdhRenCrossing(work);
        if (work->entry == 1) {
            work->authorMode = 1;
            work->state = 12;
        } else {
            work->authorMode = 2;
            work->state = 12;
        }
        break;
    case 1: {
        FTBL.SetLoadingBusy();
        work->qteTime = work->definition->qteTime + 4 * QdhFailureLevel(work);
#if defined(SHENMUE_AREA_QDH_SECOND)
        FTBL.EV_LoadAudio(QDH_AUDIO_NAME, 0);
        FTBL.EV_spmBeginSampleExecute(0);
#endif
        EVT_AT_CharaDisp(QDH_RYO, delay, 0);
        EVT_AT_CharaDisp(QDH_REN, delay, 0);
        EVT_AT_CharaDisp(QDH_TGY, delay, 1);
        EVT_AT_CharaDisp(work->definition->character, delay, 0);
        EVT_AT_CharaDisp(QDH_BACKGROUND, delay, 1);
        FTBL.AT_SetLocalBaseChara(QDH_CAMERA, QDH_RYO);
        EVT_AT_SetPos(QDH_CAMERA, QDH_RYO, 0, 0, 0, delay);
        EVT_AT_SetAngY(QDH_CAMERA, QDH_RYO, 0, delay);
        if (work->entry == 1) {
            EVT_AT_SetPos(QDH_RYO, BRIDGE_DUMMY, 5.5f, 0, 0, delay);
            EVT_AT_SetAngY(QDH_RYO, BRIDGE_DUMMY, 90, delay);
            EVT_AT_SetPos(QDH_REN, BRIDGE_DUMMY, -6, 0, -1.2f, delay);
            EVT_AT_SetAngY(QDH_REN, BRIDGE_DUMMY, 270, delay);
            EVT_AT_SetMot(QDH_REN, QDH_MOTION_CALL, 0, 1, 0x01000000U, delay);
            FTBL.mtwkSetRequestedRootMode(FTBL.scenFindMotionwork(QDH_REN), 1);
        } else {
            EVT_AT_SetPos(QDH_RYO, BRIDGE_DUMMY, 4.4f, 0, 0, delay);
            EVT_AT_SetAngY(QDH_RYO, BRIDGE_DUMMY, 90, delay);
            EVT_AT_SetPos(QDH_REN, BRIDGE_DUMMY, 5.5f, 0, 1, delay);
            EVT_AT_SetAngY(QDH_REN, BRIDGE_DUMMY, 90, delay);
            EVT_AT_SetMot(QDH_REN, QDH_MOTION_IDLE, 0, 1, 0x40000000U, delay);
        }
        EVT_AT_SetMot(QDH_RYO, QDH_MOTION_START, 0, work->speed, 0x40000000U, delay);
        FTBL.mtwkSetRequestedRootMode(FTBL.scenFindMotionwork(QDH_RYO), 3);
        QueueBridgeBending(&qdhBridgeDefinition, delay);
        QueueBridgeAttachment(QDH_RYO, delay);
        EVT_AT_SetCam(work->definition->camera, QDH_CAMERA, QDH_CAMERA, 0, 0, delay);
        EVT_AT_MenCtrl(30, 255, 0, 0, 0, 0, 0, 0, 0, delay);
        delay = (int)(40.0f / work->speed);
        work->action = work->definition->steps[work->sequence][work->step];
        if (work->action <= 3) {
            EVT_AT_QTE((unsigned short)work->actions[work->action].qte, (short)work->qteTime, 0, delay, 0);
            work->state = 2;
        } else {
            delay = (int)(110.0f / work->speed);
            work->state = 4;
        }
        break;
    }
    case 2: {
        if (!FTBL.GetShouldRenderIcons(3)) {
            unsigned int status = FTBL.GetCurrentQteStatus() & 0xfff;
            if (work->actions[work->action].qte == status)
                work->state = 3;
            else
                work->state = 8;
        }
        break;
    }
    case 3:
        if (FTBL.GetMotionFrame(FTBL.scenFindMotionwork(QDH_RYO), 0) >= (float)(int)(110.0f / work->speed))
            work->state = 4;
        break;
    case 4:
        if (++work->step >= 2) {
            work->step = 0;
            ++work->sequence;
        }
        work->action = ((unsigned int)(work->definition->steps[work->sequence][work->step]));
        if (work->action == 5)
            work->state = 9;
        else {
            if (!work->step) {
                EVT_AT_SetMot(QDH_RYO, QDH_MOTION_WALK, 0, work->speed, 0, delay);
                delay = ((int)(45.0f / work->speed));
            }
            work->state = 5;
        }
        break;
    case 5:
        if (work->action > 3)
            work->state = 4;
        else {
            FTBL.AT_SetLocalBaseChara(QDH_CAMERA, 0xffffffffU);
            EVT_AT_SetCam(work->actions[work->action].camera + FTBL.shenGetRandomInt32(2), QDH_CAMERA, QDH_CAMERA, 0, 0, delay);
            EVT_AT_QTE((unsigned short)work->actions[work->action].qte, (short)work->qteTime, 0, delay, 0);
            FTBL.GetCharaPosition(QDH_RYO, 0xffffffffU, &work->previousPosition, 0x40000000);
            EVT_AT_SetMot(QDH_RYO, work->actions[work->action].motion, 0, work->speed, 0, delay);
            switch (FTBL.shenGetRandomInt32(4)) {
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
        }
        FTBL.DebugLogToFileRemoved("-- qte [%d][%d] %d --\n", work->sequence, work->step, work->action);
        break;
    case 6: {
        if (!FTBL.GetShouldRenderIcons(3)) {
            unsigned int status = FTBL.GetCurrentQteStatus() & 0xfff;
            if (work->actions[work->action].qte == status)
                work->state = 7;
            else
                work->state = 8;
        }
        break;
    }
    case 7: {
        FTBL.AT_SetLocalBaseChara(QDH_CAMERA, QDH_RYO);
        EVT_AT_SetPos(QDH_CAMERA, QDH_RYO, 0, 0, 0, 0);
        EVT_AT_SetAngY(QDH_CAMERA, QDH_RYO, 0, 0);
        EVT_AT_SetCam(work->definition->camera, QDH_CAMERA, QDH_CAMERA, 0, 0, delay);
        switch (FTBL.shenGetRandomInt32(4)) {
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
        FTBL.EV_AT_SetPos(QDH_RYO, 0x78000000, &work->previousPosition);
        EVT_AT_SetMot(QDH_RYO, work->actions[work->action].recoverMotion, 0, work->speed, 0x40000000U, delay);
        delay += (int)(70.0f / work->speed);
        work->state = 4;
        break;
    }
    case 8:
        if (!work->sequence && !work->step)
            work->action = 1;
        FTBL.SetScenarioCharacterDrawControl(QDH_RYO, 0, 0, 0);
        SetBridgeAttachedHeightOffset(.1f);
        EVT_AT_SetCam(work->actions[work->action].fallCamera, QDH_CAMERA, QDH_CAMERA, 0, 0, delay);
        EVT_AT_SetMot(QDH_RYO, work->actions[work->action].fallMotion, 0, 1, 0x40000000U, delay);
        EVT_AT_SetVoice("0289A016", delay);
        delay += 40;
        EVT_AT_MenCtrl(30, 0, 0, 0, 0, 255, 0, 0, 0, delay);
        delay += 30;
        QueueQdhVoiceFade(60, delay);
        delay += 60;
        QueueBridgeEnd(delay);
        work->state = 11;
        break;
    case 9:
        EVT_AT_SetMot(QDH_RYO, QDH_MOTION_EXIT, 0, work->speed, 0x20000000U, delay);
        if (work->entry == 1) {
            EVT_AT_MenCtrl(30, 0, 0, 0, 0, 255, 0, 0, 0, delay);
            delay += 30;
            QueueBridgeEnd(delay);
        } else {
            delay += 40;
            EVT_AT_MenCtrl(30, 0, 0, 0, 0, 255, 0, 0, 0, delay);
            delay += 30;
            QueueBridgeEnd(delay);
            EVT_AT_SetMot(QDH_RYO, QDH_MOTION_IDLE, 0, 1, 0, delay);
        }
        if (work->entry == 1) {
            work->authorMode = 2;
            work->state = 12;
        } else
            work->state = 0;
        break;
    case 10:
        if (FTBL.DoesScenarioCharacterExist(QDH_BRIDGE_1))
            FTBL.EV_EnableCharacterDisplay(QDH_BRIDGE_1);
        if (FTBL.DoesScenarioCharacterExist(QDH_BRIDGE_2))
            FTBL.EV_EnableCharacterDisplay(QDH_BRIDGE_2);
        FTBL.camCtrlSetFovTransitionTo(1);
        FTBL.camCtrlSetState(0);
        FTBL.LoadCutsceneAndSoundProgramForArea();
        FTBL.EV_spmBeginSampleExecute(0);
        FTBL.ExecuteCleanupFuncForAreaWithCachedScene();
        FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
        if (work->entry == 1) {
            EVT_AT_SetPos(QDH_RYO, 0xffffffffU, 250.7700043f, 146.8000031f, 167.1600037f, 0);
            EVT_AT_SetAngY(QDH_RYO, 0xffffffffU, 270, 0);
        } else {
            EVT_AT_SetPos(QDH_RYO, 0xffffffffU, 229.0200043f, 143.1999969f, 156.0299988f, 0);
            EVT_AT_SetAngY(QDH_RYO, 0xffffffffU, 45, 0);
        }
        FTBL.EV_SetCharaControllerFlags(QDH_RYO, 2, 1);
        FTBL.EV_SetCharaControllerFlags(QDH_RYO, 3, 1);
        SHENMUE_EVENT_BOUNDARY();
        FTBL.SetPlayerGameFlags(2, 1);
        FTBL.SetPlayerControlEnabled(1);
        FTBL.FinishLoading();
        FTBL.naviSetFlag(0);
        EVT_UTL_FreeNPCChara(QDH_CHARACTERS);
        FTBL.EV_NPC_NewLoadSw_0(1);
#if !defined(SHENMUE_AREA_QDH_SECOND)
        if (work->entry == 1) {
            Vector3 p = {236.1f, 136, 148.2f};
            Vector3i r = {0, 7281, 0};
            FTBL.EV_AT_SetPos(QDH_BRIDGE_1, 0x78000000, &p);
            FTBL.EV_AT_SetAngY_0(QDH_BRIDGE_1, 0x78000000, &r, 0);
        }
#endif
        FTBL.EV_FreeAuthorPak(0, "0289");
        FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, QDH_PACKAGE_NAME, 0, 0);
        FTBL.scenFreeEvent(QDH_SCRIPT_NAME);

        FTBL.HLib_MarkCurrentTaskForCleanup();
        break;
    case 11:
        FTBL.SetScenarioCharacterDrawControl(QDH_RYO, 1, 0, 0);
        RecordQdhFailure(work, QdhFailureLevel(work));
        work->authorMode = 0;
        work->state = 12;
        work->step = 0;
        work->sequence = 0;
        SHENMUE_EVENT_BOUNDARY();
        break;
    case 12:
        StartQdhAuthor(work);
        work->state = 13;
        break;
    case 13:
        if (WaitQdhAuthor(work))
            switch ((unsigned)work->authorMode) {
            case 0:
                if (work->entry == 1)
                    work->state = 0;
                else
                    work->state = 1;
                break;
            case 1:
                work->state = 1;
                break;
            case 2:
                work->state = 10;
                break;
            }
        break;
    default:
        break;
    }
    if (delay)
        FTBL.HLib_SetupTaskDelay(delay);

#else

    using enum CameraState;
    QdhEventWork *const work = static_cast<QdhEventWork *>(data);
    switch (work->state) {
    case 0:
        Qdh1AdmissionNullsub();
        work->waitCount = StartQdh1RenCrossing(work);
        work->state = 14;
        break;
    case 1: {
        Qdh1AdmissionNullsub();
        work->qteTime = work->definition->qteTime + 4 * work->failureLevel;
        EVT_AT_ObjectDisp_1(QDH_RYO, 0, 0);
        EVT_AT_ObjectDisp_1(QDH_REN, 0, 0);
        EVT_AT_ObjectDisp_1(QDH_TGY, 0, 1);
        EVT_AT_ObjectDisp_1(work->definition->character, 0, 0);
        EVT_AT_ObjectDisp_1(QDH_BACKGROUND, 0, 1);
        AT_SetLocalBaseChara(QDH_CAMERA, QDH_RYO);
        EVT_AT_SetPos(QDH_CAMERA, QDH_RYO, {}, 0);
        EVT_AT_SetAngY(QDH_CAMERA, QDH_RYO, 0, 0);
        if (work->entry == 1) {
            EVT_AT_SetPos(QDH_RYO, BRIDGE_DUMMY, {5.5f, 0, 0}, 0);
            EVT_AT_SetAngY(QDH_RYO, BRIDGE_DUMMY, 90, 0);
            EVT_AT_SetPos(QDH_REN, BRIDGE_DUMMY, {-6, 0, -1.2f}, 0);
            EVT_AT_SetAngY(QDH_REN, BRIDGE_DUMMY, 270, 0);
            EVT_AT_SetMot(QDH_REN, QDH_MOTION_CALL, 0, 1, 0x01000000U, 0);
            mtwkSetRequestedRootMode(scenFindMotionwork(QDH_REN), 1);
        } else {
            EVT_AT_SetPos(QDH_RYO, BRIDGE_DUMMY, {4.4f, 0, 0}, 0);
            EVT_AT_SetAngY(QDH_RYO, BRIDGE_DUMMY, 90, 0);
            EVT_AT_SetPos(QDH_REN, BRIDGE_DUMMY, {5.5f, 0, 1}, 0);
            EVT_AT_SetAngY(QDH_REN, BRIDGE_DUMMY, 90, 0);
            EVT_AT_SetMot(QDH_REN, QDH_MOTION_IDLE, 0, 1, 0x40000000U, 0);
        }
        EVT_AT_SetMot(QDH_RYO, QDH_MOTION_START, 0, work->speed, 0x40000000U, 0);
        mtwkSetRequestedRootMode(scenFindMotionwork(QDH_RYO), 3);
        QueueQdh1Bridge(0);
        QueueQdh1BridgeAttachment(QDH_RYO, 0);
        EVT_AT_SetCam(work->definition->camera, QDH_CAMERA, QDH_CAMERA, 0, 0, 0);
        EVT_AT_MenCtrl({.cleanup = 1, .frames = 30, .startAlpha = 255, .targetAlpha = 0, .delay = 0});
        work->action = static_cast<std::uint32_t>(work->definition->steps[2 * work->sequence + work->step]);
        std::int32_t delay = static_cast<std::int32_t>(40.0f / work->speed);
        if (work->action > 3) {
            work->state = 4;
            delay = static_cast<std::int32_t>(110.0f / work->speed);
        } else {
            EVT_AT_QTE(static_cast<std::uint16_t>(work->actions[work->action].qte), static_cast<std::int16_t>(work->qteTime), 0, delay);
            work->state = 2;
        }
        if (delay)
            HLib::SetupTaskDelay(delay);
        break;
    }
    case 2:
        if (!GetShouldRenderIcons(RenderIconSlot::Qte))
            work->state = work->actions[work->action].qte == static_cast<std::uint32_t>(EV_GetCurrentQteStatus() & 0xfff) ? 3 : 8;
        break;
    case 3:
        if (mtwkGetFrame(scenFindMotionwork(QDH_RYO), MotionRegion::LowerBody) >= 110.0f / work->speed)
            work->state = 4;
        break;
    case 4:
        if (++work->step >= 2) {
            ++work->sequence;
            work->step = 0;
        }
        work->action = static_cast<std::uint32_t>(work->definition->steps[2 * work->sequence + work->step]);
        if (work->action == 5)
            work->state = 9;
        else {
            std::int32_t delay = 0;
            if (!work->step) {
                EVT_AT_SetMot(QDH_RYO, QDH_MOTION_WALK, 0, work->speed, 0, 0);
                delay = static_cast<std::int32_t>(45.0f / work->speed);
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
            AT_SetLocalBaseChara(QDH_CAMERA, EVENT_CHARACTER_INVALID);
            EVT_AT_SetCam(work->actions[work->action].camera + shenGetRandomInt32(2), QDH_CAMERA, QDH_CAMERA, 0, 0, 0);
            EVT_AT_QTE(static_cast<std::uint16_t>(work->actions[work->action].qte), static_cast<std::int16_t>(work->qteTime), 0, 0);
            EV_GetCharaPosition(QDH_RYO, CHARACTER_TRANSLATION_ROOT, &work->previousPosition, EventTransformFlags::World);
            EVT_AT_SetMot(QDH_RYO, work->actions[work->action].motion, 0, work->speed, 0, 0);
            EVT_AT_SetVoice(QDH_LEAN_VOICES[shenGetRandomInt32(4)], 0);
            work->state = 6;
        }
        break;
    case 6:
        if (!GetShouldRenderIcons(RenderIconSlot::Qte))
            work->state = work->actions[work->action].qte == static_cast<std::uint32_t>(EV_GetCurrentQteStatus() & 0xfff) ? 7 : 8;
        break;
    case 7: {
        AT_SetLocalBaseChara(QDH_CAMERA, QDH_RYO);
        EVT_AT_SetPos(QDH_CAMERA, QDH_RYO, {}, 0);
        EVT_AT_SetAngY(QDH_CAMERA, QDH_RYO, 0, 0);
        EVT_AT_SetCam(work->definition->camera, QDH_CAMERA, QDH_CAMERA, 0, 0, 0);
        EVT_AT_SetVoice(QDH_RECOVER_VOICES[shenGetRandomInt32(4)], 0);
        EV_AT_SetPos(QDH_RYO, EventTransformFlags::World | EventTransformFlags::AllAxes, work->previousPosition);
        EVT_AT_SetMot(QDH_RYO, work->actions[work->action].recoverMotion, 0, work->speed, 0x40000000U, 0);
        work->state = 4;
        const std::int32_t delay = static_cast<std::int32_t>(70.0f / work->speed);
        if (delay)
            HLib::SetupTaskDelay(delay);
        break;
    }
    case 8: {
        if (!work->sequence && !work->step)
            work->action = 1;
        SetScenarioCharacterDrawControl(QDH_RYO, 0, 0);
        BridgeBendingWork *const bridge = static_cast<BridgeBendingWork *>(HLib::GetTaskParameter(qdh1BridgeTask));
        if (bridge)
            bridge->attachedHeight = .1f;
        EVT_AT_SetCam(work->actions[work->action].fallCamera, QDH_CAMERA, QDH_CAMERA, 0, 0, 0);
        EVT_AT_SetMot(QDH_RYO, work->actions[work->action].fallMotion, 0, 1, 0x40000000U, 0);
        EVT_AT_SetVoice("0289A016", 0);
        EVT_AT_MenCtrl({.cleanup = 1, .frames = 30, .startAlpha = 0, .targetAlpha = 255, .delay = 40});
        HLib::Task *const fade = HLib::EnqueueTaskWithoutParameter(Qdh1VoiceFadeCallback, 4, 0x0b, BRIDGE_BENDING_TASK.name);
        qdh1VoiceFade = 60;
        HLib::SetupTimedTask(fade, 70);
        QueueQdh1BridgeEnd(130);
        work->state = 11;
        HLib::SetupTaskDelay(130);
        break;
    }
    case 9: {
        EVT_AT_SetMot(QDH_RYO, QDH_MOTION_EXIT, 0, work->speed, 0x20000000U, 0);
        std::int32_t delay;
        if (work->entry == 1) {
            delay = 30;
            EVT_AT_MenCtrl({.cleanup = 1, .frames = 30, .startAlpha = 0, .targetAlpha = 255, .delay = 0});
            QueueQdh1BridgeEnd(30);
        } else {
            EVT_AT_MenCtrl({.cleanup = 1, .frames = 30, .startAlpha = 0, .targetAlpha = 255, .delay = 40});
            delay = 70;
            QueueQdh1BridgeEnd(70);
            EVT_AT_SetMot(QDH_RYO, QDH_MOTION_IDLE, 0, 1, 0, 70);
        }
        if (work->entry == 1) {
            work->authorMode = 2;
            work->state = 12;
        } else
            work->state = 0;
        if (delay)
            HLib::SetupTaskDelay(delay);
        break;
    }
    case 10:
        if (DoesScenarioCharacterExist(QDH_BRIDGE_1))
            EVT_AT_ObjectDisp_1(QDH_BRIDGE_1, 0, 0);
        if (DoesScenarioCharacterExist(QDH_BRIDGE_2))
            EVT_AT_ObjectDisp_1(QDH_BRIDGE_2, 0, 0);
        camCtrlSetFovTransitionTo(true);
        camCtrlSetState(Init);
        sbtLoadProgram();
        EV_spmBeginSampleExecute();
        ExecuteCleanupFuncForAreaWithCachedScene();
        SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
        if (work->entry == 1) {
            EVT_AT_SetPos(QDH_RYO, EVENT_CHARACTER_INVALID, {250.7700043f, 146.8000031f, 167.1600037f}, 0);
            EVT_AT_SetAngY(QDH_RYO, EVENT_CHARACTER_INVALID, 270, 0);
        } else {
            EVT_AT_SetPos(QDH_RYO, EVENT_CHARACTER_INVALID, {229.0200043f, 143.1999969f, 156.0299988f}, 0);
            EVT_AT_SetAngY(QDH_RYO, EVENT_CHARACTER_INVALID, 45, 0);
        }
        EV_SetCharaControllerFlags(QDH_RYO, ApplyGravity, NpcCharacterControllerState::Enabled);
        EV_SetCharaControllerFlags(QDH_RYO, UpdateHeight | ApplyGravity, NpcCharacterControllerState::Enabled);
        SetPlayerGameFlags(PlayerGameFlagMode::Bit2, reinterpret_cast<void *>(1));
        SetPlayerControlEnabled(1);
        FinishLoading();
        for (const shen_name *character = QDH_CHARACTERS; character->name != 0xffffffffU; ++character)
            if (DoesScenarioCharacterExist(*character)) {
                EV_npcLockUnlock(*character);
                EV_npcFree(*character);
            }
        EV_NPC_NewLoadSw(1);
        if (work->entry == 1) {
            EV_AT_SetPos(QDH_BRIDGE_1, EventTransformFlags::World | EventTransformFlags::AllAxes, {236.1000061f, 136, 148.2f});
            EV_AT_SetAngY(QDH_BRIDGE_1, EventTransformFlags::World | EventTransformFlags::AllAxes, {0, 7281, 0}, nullptr);
        }
        EV_FreeAuthorPak(0, "0289");
        EV_pakUtils(PakCategory::Package, PakPackageOp::Free, reinterpret_cast<std::uintptr_t>("QDH1"), 0);
        scenFreeEvent("QDH1.EV3");
        EV_CleanupMapControlTask();
        HLib::MarkCurrentTaskForCleanup();
        break;
    case 11:
        SetScenarioCharacterDrawControl(QDH_RYO, 1, 0);
        if (work->failureLevel < 2)
            ++work->failureLevel;
        work->authorMode = 0;
        work->state = 12;
        work->sequence = 0;
        work->step = 0;
        break;
    case 12:
        StartQdh1Author(work);
        work->state = 13;
        break;
    case 13:
        if (!WaitQdhAuthor(work))
            break;
        if ((!GetAuthorFlags() || work->authorMode) && work->authorMode) {
            if (work->authorMode == 1)
                work->state = 1;
            else if (work->authorMode == 2)
                work->state = 10;
        } else
            work->state = work->entry != 1;
        break;
    case 14:
        if (work->waitCount)
            --work->waitCount;
        else {
            EV_CleanupMapControlTask();
            work->state = 12;
            work->authorMode = work->entry == 1 ? 1 : 2;
        }
        break;
    default:
        break;
    }

#endif
}

#if defined(SHENMUE_EVENT_OVERLAY)
int QdhFailureLevel(QdhEventWork *work) {
    return work->failureLevel;
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void RecordQdhFailure(QdhEventWork *work, int level) {
    if (work->failureLevel < 2)
        work->failureLevel = level + 1;
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
int StartQdhRenCrossing(QdhEventWork *work)
#else
std::int32_t StartQdh1RenCrossing(QdhEventWork *work)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)

    int index, time = 0;
    SHENMUE_EVENT_OPAQUE(time);
    EVT_AT_CharaDisp(QDH_RYO, 0, 0);
    EVT_AT_CharaDisp(QDH_REN, 0, 0);
    EVT_AT_CharaDisp(QDH_TGY, 0, 1);
    EVT_AT_CharaDisp(work->definition->character, 0, 0);
    EVT_AT_CharaDisp(QDH_BACKGROUND, 0, 1);
    FTBL.AT_SetLocalBaseChara(QDH_CAMERA, QDH_REN);
    EVT_AT_SetPos(QDH_CAMERA, QDH_REN, 0, 0, 0, 0);
    EVT_AT_SetAngY(QDH_CAMERA, QDH_REN, 0, 0);
    if (work->entry == 1) {
        EVT_AT_SetPos(QDH_RYO, BRIDGE_DUMMY, 6.8f, 0, 1, 0);
        EVT_AT_SetAngY(QDH_RYO, BRIDGE_DUMMY, 90, 0);
    } else {
        EVT_AT_SetPos(QDH_RYO, BRIDGE_DUMMY, -6.3f, 0, -1, time);
        EVT_AT_SetAngY(QDH_RYO, BRIDGE_DUMMY, 270, time);
    }
    EVT_AT_SetMot(QDH_RYO, QDH_MOTION_IDLE, 0, 1, 0x40000000U, time);
    EVT_AT_SetPos(QDH_REN, BRIDGE_DUMMY, 1.5f, 0, 0, time);
    EVT_AT_SetAngY(QDH_REN, BRIDGE_DUMMY, 90, time);
    EVT_AT_SetMot(QDH_REN, QDH_MOTION_WALK, 0, 1, 0x40000000U, time);
    FTBL.mtwkSetRequestedRootMode(FTBL.scenFindMotionwork(QDH_REN), 3);
    QueueBridgeBending(&qdhBridgeDefinition, time + 1);
    QueueBridgeAttachment(QDH_REN, time + 1);
    if (work->entry == 1) {
        EVT_AT_SetCam(1600, BRIDGE_DUMMY, BRIDGE_DUMMY, 0, 0, time);
        EVT_AT_SetCam(1610, BRIDGE_DUMMY, BRIDGE_DUMMY, 0, 0, time + 90);
        EVT_AT_SetCam(1620, BRIDGE_DUMMY, BRIDGE_DUMMY, 0, 0, time + 150);
    } else {
        EVT_AT_SetCam(1500, BRIDGE_DUMMY, BRIDGE_DUMMY, 0, 0, time);
        EVT_AT_SetCam(1510, BRIDGE_DUMMY, BRIDGE_DUMMY, 0, 0, time + 105);
    }
    EVT_AT_MenCtrl(30, 255, 0, 0, 0, 0, 0, 0, 0, time);

    time = 45;
    for (index = 0; index < 2; ++index) {
        EVT_AT_SetMot(QDH_REN, QDH_MOTION_WALK, 0, 1, 0, time);
        time += 45;
        if (work->entry == 1 && !index) {
            EVT_AT_SetMot(QDH_REN, QDH_MOTION_LEAN_RIGHT, 0, 1, 0, time);
            time += 32;
            EVT_AT_SetMot(QDH_REN, QDH_MOTION_RECOVER_RIGHT, 0, 1, 0, time);
            time += 70;
        }
    }
    EVT_AT_SetMot(QDH_REN, QDH_MOTION_WALK, 0, 1, 0, time);
    EVT_AT_MenCtrl(30, 0, 0, 0, 0, 255, 0, 0, 0, time);
    time += 30;
    QueueBridgeEnd(time);
    return time;

#else

    EVT_AT_ObjectDisp_1(QDH_RYO, 0, 0);
    EVT_AT_ObjectDisp_1(QDH_REN, 0, 0);
    EVT_AT_ObjectDisp_1(QDH_TGY, 0, 1);
    EVT_AT_ObjectDisp_1(work->definition->character, 0, 0);
    EVT_AT_ObjectDisp_1(QDH_BACKGROUND, 0, 1);
    AT_SetLocalBaseChara(QDH_CAMERA, QDH_REN);
    EVT_AT_SetPos(QDH_CAMERA, QDH_REN, {}, 0);
    EVT_AT_SetAngY(QDH_CAMERA, QDH_REN, 0, 0);
    if (work->entry == 1) {
        EVT_AT_SetPos(QDH_RYO, BRIDGE_DUMMY, {6.8f, 0, 1}, 0);
        EVT_AT_SetAngY(QDH_RYO, BRIDGE_DUMMY, 90, 0);
    } else {
        EVT_AT_SetPos(QDH_RYO, BRIDGE_DUMMY, {-6.3f, 0, -1}, 0);
        EVT_AT_SetAngY(QDH_RYO, BRIDGE_DUMMY, 270, 0);
    }
    EVT_AT_SetMot(QDH_RYO, QDH_MOTION_IDLE, 0, 1, 0x40000000U, 0);
    EVT_AT_SetPos(QDH_REN, BRIDGE_DUMMY, {1.5f, 0, 0}, 0);
    EVT_AT_SetAngY(QDH_REN, BRIDGE_DUMMY, 90, 0);
    EVT_AT_SetMot(QDH_REN, QDH_MOTION_WALK, 0, 1, 0x40000000U, 0);
    mtwkSetRequestedRootMode(scenFindMotionwork(QDH_REN), 3);
    QueueQdh1Bridge(1);
    QueueQdh1BridgeAttachment(QDH_REN, 1);
    if (work->entry == 1) {
        EVT_AT_SetCam(1600, BRIDGE_DUMMY, BRIDGE_DUMMY, 0, 0, 0);
        EVT_AT_SetCam(1610, BRIDGE_DUMMY, BRIDGE_DUMMY, 0, 0, 90);
        EVT_AT_SetCam(1620, BRIDGE_DUMMY, BRIDGE_DUMMY, 0, 0, 150);
    } else {
        EVT_AT_SetCam(1500, BRIDGE_DUMMY, BRIDGE_DUMMY, 0, 0, 0);
        EVT_AT_SetCam(1510, BRIDGE_DUMMY, BRIDGE_DUMMY, 0, 0, 105);
    }
    EVT_AT_MenCtrl({.cleanup = 1, .frames = 30, .startAlpha = 255, .targetAlpha = 0, .delay = 0});
    std::int32_t time = 45;
    for (std::int32_t index = 0; index < 2; ++index) {
        EVT_AT_SetMot(QDH_REN, QDH_MOTION_WALK, 0, 1, 0, time);
        time += 45;
        if (work->entry == 1 && !index) {
            EVT_AT_SetMot(QDH_REN, QDH_MOTION_LEAN_RIGHT, 0, 1, 0, time);
            time += 32;
            EVT_AT_SetMot(QDH_REN, QDH_MOTION_RECOVER_RIGHT, 0, 1, 0, time);
            time += 70;
        }
    }
    EVT_AT_SetMot(QDH_REN, QDH_MOTION_WALK, 0, 1, 0, time);
    EVT_AT_MenCtrl({.cleanup = 1, .frames = 30, .startAlpha = 0, .targetAlpha = 255, .delay = static_cast<float>(time)});
    QueueQdh1BridgeEnd(time + 30);
    return time + 30;

#endif
}

#if defined(SHENMUE_EVENT_OVERLAY)
int StartQdhAuthor(QdhEventWork *work)
#else
void StartQdh1Author(QdhEventWork *work)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)

    EVT_AT_CharaDisp(QDH_RYO, 0, 0);
    EVT_AT_CharaDisp(QDH_REN, 0, 0);
    EVT_AT_CharaDisp(QDH_TGY, 0, 0);
    EVT_AT_CharaDisp(work->definition->character, 0, 1);
    EVT_AT_CharaDisp(QDH_BACKGROUND, 0, 0);
    HideQdhCharacter(QDH_RYO);
    HideQdhCharacter(QDH_REN);
    HideQdhCharacter(QDH_TGY);
    HideQdhProp(QDH_BACKGROUND);
    switch (work->entry) {
    case 1:
#if !defined(SHENMUE_AREA_QDH_SECOND)
        FTBL.EV_authSceneCtrl(-7);
#endif
        EVT_AT_MenCtrl(30, 255, 0, 0, 0, 0, 0, 0, 0, 0);
        switch ((unsigned)work->authorMode) {
        case 0:
            FTBL.EV_authSceneCtrl(QDH_AUTHOR_KYA0);
            break;
        case 1:
            FTBL.EV_authSceneCtrl(QDH_AUTHOR_KYA1);
            break;
        case 2:
            FTBL.EV_authSceneCtrl(QDH_AUTHOR_KYA2);
            break;
        }
        break;
    case 2:
        FTBL.EV_authSceneCtrl(-8);
        FTBL.EV_FreeAuthorPak(1, "0303");
        switch (work->authorMode) {
        case 0:
            FTBL.EV_authSceneCtrl(QDH_AUTHOR_NOA0);
            break;
        case 2:
            FTBL.EV_authSceneCtrl(QDH_AUTHOR_NOA1);
            break;
        }
        break;
    }
    return 1;

#else

    EVT_AT_ObjectDisp_1(QDH_RYO, 0, 0);
    EVT_AT_ObjectDisp_1(QDH_REN, 0, 0);
    EVT_AT_ObjectDisp_1(QDH_TGY, 0, 0);
    EVT_AT_ObjectDisp_1(work->definition->character, 0, 1);
    EVT_AT_ObjectDisp_1(QDH_BACKGROUND, 0, 0);
    mtwkSetExtraFlag(scenFindMotionwork(QDH_RYO), 6, 2);
    EV_SetCharacterAlphaEnabled(QDH_RYO, false);
    mtwkSetExtraFlag(scenFindMotionwork(QDH_REN), 6, 2);
    EV_SetCharacterAlphaEnabled(QDH_REN, false);
    mtwkSetExtraFlag(scenFindMotionwork(QDH_TGY), 6, 2);
    EV_SetCharacterAlphaEnabled(QDH_TGY, false);
    EV_SetCharacterAlphaEnabled(QDH_BACKGROUND, false);
    if (work->entry == 1) {
        EV_authSceneCtrl(AuthSceneCtrl::ShowFilmBars);
        EVT_AT_MenCtrl({.cleanup = 1, .frames = 30, .startAlpha = 255, .targetAlpha = 0, .delay = 0});
        EV_authSceneCtrl(AuthSceneCtrl::AllowSkipAuthor);
        if (work->authorMode == 2)
            EV_authSceneCtrl(static_cast<AuthSceneCtrl>(QDH_AUTHOR_KYA2.name));
        else if (work->authorMode == 0 || work->authorMode == 1) {
            if (work->failureLevel > 0)
                EV_SetAuthorActiveTo(1);
            EV_authSceneCtrl(static_cast<AuthSceneCtrl>(work->authorMode ? QDH_AUTHOR_KYA1.name : QDH_AUTHOR_KYA0.name));
        }
    } else if (work->entry == 2) {
        EV_authSceneCtrl(AuthSceneCtrl::HideFilmBars);
        EV_FreeAuthorPak(1, "0303");
        if (work->authorMode == 2)
            EV_authSceneCtrl(static_cast<AuthSceneCtrl>(QDH_AUTHOR_NOA1.name));
        else if (!work->authorMode) {
            if (work->failureLevel > 0)
                EV_SetAuthorActiveTo(1);
            EV_authSceneCtrl(static_cast<AuthSceneCtrl>(QDH_AUTHOR_NOA0.name));
        }
    }

#endif
}

#if defined(SHENMUE_EVENT_OVERLAY)
int WaitQdhAuthor(QdhEventWork *work) {
    switch (work->entry) {
    case 1:
        if (FTBL.EV_authSceneCtrl(-1))
            goto done;
        break;
    case 2:
        if (FTBL.EV_authSceneCtrl(-1))
            goto done;
        FTBL.EV_FreeAuthorPak(0, "0303");
        break;
    default:
        return 0;
    }
    ShowQdhCharacter(QDH_RYO);
    ShowQdhCharacter(QDH_REN);
    ShowQdhCharacter(QDH_TGY);
    ShowQdhProp(QDH_BACKGROUND);
    return 1;
done:
    return 0;
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void QdhVoiceFadeCallback(void *data)
#else
void Qdh1VoiceFadeCallback(void *)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    FTBL.hsFadeVoice(0, qdhVoiceFade);
    FTBL.HLib_DestroyCurrentTask();
#else

    hsFadeVoice(nullptr, qdh1VoiceFade);
    HLib::DestroyCurrentTask();

#endif
}

#if defined(SHENMUE_EVENT_OVERLAY)
void QueueQdhVoiceFade(int frames, int delay) {
    if (delay) {
        HLibTask *task = FTBL.HLib_EnqueueTaskWithoutParameter(QdhVoiceFadeCallback, 4, 11, TASK_EVNT);
        qdhVoiceFade = frames;
        FTBL.HLib_SetupTimedTask(task, delay);
    } else
        FTBL.hsFadeVoice(0, frames);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void HideQdhCharacter(shen_name character) {
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(character), 6, 2);
    FTBL.EV_SetCharacterAlphaEnabled(character, 0);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void ShowQdhCharacter(shen_name character) {
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(character), 6, 0);
    FTBL.EV_SetCharacterAlphaEnabled(character, 1);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void HideQdhProp(shen_name character) {
    FTBL.EV_SetCharacterAlphaEnabled(character, 0);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void ShowQdhProp(shen_name character) {
    FTBL.EV_SetCharacterAlphaEnabled(character, 1);
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
} // namespace
void Qdh1Init() {
    qdh1VoiceFade = 0;
    qdh1BridgeTask = nullptr;
}
const ScriptAreaDefinition qdh1ScriptDefinition{.areaId = AREA_QDH1, .field04 = 0, .init = Qdh1Init, .main = Qdh1Main};
} // namespace shenmue::s2
#endif
