#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/areas/area_gabt.hpp"
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
#include "s2/areas/area_gabt.hpp"
#include "s2/author.hpp"
#include "s2/blur_figure_pose.hpp"
#include "s2/character.hpp"
#include "s2/date_time.hpp"
#include "s2/door.hpp"
#include "s2/event_queued.hpp"
#include "s2/event_runtime.hpp"
#include "s2/extra_telop.hpp"
#include "s2/fight.hpp"
#include "s2/hand.hpp"
#include "s2/input.hpp"
#include "s2/inventory.hpp"
#include "s2/lighting.hpp"
#include "s2/map_control.hpp"
#include "s2/motion.hpp"
#include "s2/motion_work.hpp"
#include "s2/moves_scroll.hpp"
#include "s2/npc.hpp"
#include "s2/pak.hpp"
#include "s2/pause.hpp"
#include "s2/player.hpp"
#include "s2/save.hpp"
#include "s2/scene_data.hpp"
#include "s2/screen_film.hpp"
#include "s2/sound_program.hpp"
#include "s2/weather.hpp"
#include "s2/world_render.hpp"
namespace shenmue::s2::areas {
namespace {
void PrepareGabtResources(GabtEventWork &work);
void QueueGabtAuthor(shen_name author);
void RetireGabtEvent(GabtEventWork &work);
} // namespace
} // namespace shenmue::s2::areas
namespace shenmue::s2::areas {
namespace {
// @verified - p: native nullsub_0 remains a deliberate effect-free boundary.
void GabtSequenceSetupNullsub() {
}
void RootTransition(CompiledSequenceWork &work, std::uint16_t next) {
    work.previousMode = work.mode;
    work.mode = next;
    work.continueAfterWait = 1;
    work.continueLoop = 1;
}
void RootWait(CompiledSequenceWork &work, std::uint16_t wait, std::uint16_t next, std::int32_t delay, std::int32_t continueAfterWait = 1) {
    work.mode = wait;
    work.nextMode = next;
    work.delay = delay;
    work.continueAfterWait = continueAfterWait;
}

void PrepareGabtHands() {
    for (shen_name character : {GABT_MOLE_RYO, GABT_MOLE_GAI}) {
        HasCharacterMotionWork(ctrlGetScenarioChara(character));
        SetHighModelXYZ(ctrlGetScenarioChara(character), 1, 0, 0);
        SetHighModelXYZ(ctrlGetScenarioChara(character), 1, 1, 0);
        ApplyCharacterHandPoseCommand(ctrlGetScenarioChara(character), 0, reinterpret_cast<std::byte *>(chestHandPoseCommand), 1);
        ApplyCharacterHandPoseCommand(ctrlGetScenarioChara(character), 1, reinterpret_cast<std::byte *>(chestHandPoseCommand), 1);
    }
}
void ResetGabtBase() {
    EventSetPosition position{.cleanup = 0, .character = GABT_MOLE_BASE, .parent = GABT_MOLE_INVALID, .position = {.x = 0, .y = 0, .z = 0}, .delay = 0};
    EVT_AT_SetPosRot(&position);
    EventSetAngle angle{.cleanup = 0, .character = GABT_MOLE_BASE, .parent = GABT_MOLE_INVALID, .degrees = 0, .delay = 0};
    EVT_AT_SetAngY_Callback(&angle);
}


} // namespace



void InitializeGabtEvent() {
    InitializeGabtMoleGlobals();
}

const ScriptAreaDefinition gabtScriptDefinition{.areaId = GABT_AREA, .field04 = 0, .init = InitializeGabtEvent, .main = RunGabtEvent};
} // namespace shenmue::s2::areas
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
namespace shenmue::s2::areas {
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
namespace {
#endif
#if defined(SHENMUE_EVENT_OVERLAY) && SHENMUE_GABT_PART == GABT_PART_AUTHOR_QUEUE
void QueueGabtAuthor(shen_name author) {
    HLibTask *task = FTBL.HLib_EnqueueTaskWithParameter(GabtAuthorMainCallback, 4, 11, sizeof(GabtAuthorWork), GABT_TASK);
    GabtAuthorWork *work = FTBL.HLib_GetTaskParameter(task);
    work->task = task;
    work->state = 1;
    work->author = author;
    GabtPrepareAuthorLighting(work);
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
void QueueGabtAuthor(shen_name author) {
    HLib::Task *task = HLib::EnqueueTaskWithParameter(GabtAuthorMainCallback, 4, 0x0b, 0x18, GABT_MOLE_TASK);
    GabtAuthorWork &work = *static_cast<GabtAuthorWork *>(HLib::GetTaskParameter(task));
    work.task = task;
    work.state = 1;
    work.author = author;
    GabtPrepareAuthorLighting(&work);
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
} // namespace
#endif
#if defined(SHENMUE_EVENT_OVERLAY) && SHENMUE_GABT_PART == GABT_PART_ENTRY
void RunGabtEvent(int argument) {
    int entry = g_entryPoint;
    if (entry == 99) {
        const char *directory = FTBL.Filepath_Gen(FILEPATH_SCENE_DIRECTORY);
        FTBL.EV_pakUtils(PAK_PACKAGE, PAK_LOAD, directory, (unsigned int)"GABT", 0);
        FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FINISH_LOADING, 0, 0, 0);
        QueueGabtMoleAttack(99);
    } else
        QueueGabtEvent(entry);
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
// @verified - p: GABTmain1062f0 ignores its formal ABI parameter and uses EntryPoint.
void RunGabtEvent(std::uintptr_t) {
    if (g_entryPoint == 99) {
        EV_pakUtils(PakCategory::Package, PakPackageOp::Load, reinterpret_cast<std::uintptr_t>(Filepath_Gen(FilepathGenMode::SceneDirectory)),
            reinterpret_cast<std::uintptr_t>("GABT"));
        EV_pakUtils(PakCategory::Package, PakPackageOp::FinishLoading, 0, 0);
        QueueGabtMoleAttack(99);
    } else
        QueueGabtEvent(g_entryPoint);
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY) && SHENMUE_GABT_PART == GABT_PART_LIFECYCLE
void QueueGabtEvent(int entry) {
    HLibTask *task;
    GabtEventWork *work;
    switch (entry) {
    case 1:
        gabtOutcome = 1;
        break;
    case 2:
        gabtOutcome = -1;
        break;
    }
    FTBL.SetPlayerControlEnabled(0);
    FTBL.SetScreenFilmFade(1, 0, 0, 0, 0, 255, 0, 0, 0);
    task = FTBL.HLib_EnqueueTaskWithParameter(GabtRootCallback, 4, 11, sizeof(GabtEventWork), GABT_TASK);
    work = FTBL.HLib_GetTaskParameter(task);
    work->task = task;
    work->entry = entry;
    work->state = 0;
    work->frames = 0;
    work->characters = Queue_EVT_AT_ReadChr(task, gabtEventCharacters);
    PrepareGabtResources(work);
    EventDebugRegister(3, GabtDebugExit, work, 36000);
    FTBL.DebugLogToFileRemoved("gw : %x\n", work);
    FTBL.DebugLogToFileRemoved("htask : %x\n", work->task);
    FTBL.DebugLogToFileRemoved("End of initialyze\n");
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
// @verified - p: producer106460 preserves entry1/2 outcome overrides and all unwritten0x80 fields.
void QueueGabtEvent(std::int32_t entry) {
    if (entry == 1)
        gabtOutcome = 1;
    else if (entry == 2)
        gabtOutcome = -1;
    SetPlayerControlEnabled(0);
    SetScreenFilmFade(1, 0, 0, 0, 0, 255, 0, 0, 0);
    HLib::Task *task = HLib::EnqueueTaskWithParameter(GabtRootCallback, 4, 0x0b, 0x80, GABT_MOLE_TASK);
    GabtEventWork &work = *static_cast<GabtEventWork *>(HLib::GetTaskParameter(task));
    work.task = task;
    work.entry = entry;
    work.state = 0;
    work.frames = 0;
    work.characters = Queue_EVT_AT_ReadChr(task, GABT_MOLE_CHARACTERS);
    PrepareGabtResources(work);
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
namespace {
#endif
#if defined(SHENMUE_EVENT_OVERLAY) && SHENMUE_GABT_PART == GABT_PART_LIFECYCLE
void PrepareGabtResources(GabtEventWork *work) {
    if (FTBL.IsFightActive())
        FTBL.check_dead_status(1);
    work->motions[0] = 0;
    FTBL.EV_pakUtils(PAK_TASK, PAK_SET_CURRENT_NAMED, "GABT", 0, 0);
    FTBL.EV_pakUtils(PAK_TASK, PAK_LOAD_NAMED, "GABT", 0, 0);
    FTBL.CreateEventCharacter(3, 0, GABT_BASE);
    FTBL.CreateEventCharacter(3, 0, GABT_ATTACHMENT);
    FTBL.CreateEventCharacter(3, 0, GABT_PIVOT);
    FTBL.EV_FreeAuthorPak(1, "0232");
    FTBL.EV_SetNewSceneIndex();
    FTBL.EV_LoadCutsceneFromCurrentScene("0232A000");
    FTBL.SetMapControlStatusFlag(0, 0);
    FTBL.SetIsSkySetup(0);
    FTBL.FinishLoading();
    FTBL.SetRenderClockAndCompassTo(1);
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
void PrepareGabtResources(GabtEventWork &work) {
    if (IsFightActive())
        check_dead_status(1);
    work.motions[0] = 0;
    EV_pakUtils(PakCategory::Task, PakTaskOp::SetCurrentNamed, reinterpret_cast<std::uintptr_t>("GABT"), 0);
    EV_pakUtils(PakCategory::Task, PakTaskOp::LoadNamed, reinterpret_cast<std::uintptr_t>("GABT"), 0);
    CreateEventCharacter(CharacterCreationHighModel, nullptr, GABT_MOLE_BASE);
    CreateEventCharacter(CharacterCreationHighModel, nullptr, GABT_ATTACHMENT);
    CreateEventCharacter(CharacterCreationHighModel, nullptr, GABT_PIVOT);
    EV_FreeAuthorPak(1, "0232");
    EV_SetNewSceneIndex();
    EV_LoadCutsceneFromCurrentScene("0232A000");
    SetMapControlStatusFlag(0, 0);
    SetIsSkySetup(0);
    FinishLoading();
    shenSetClockAndCompassRenderTo(1);
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY) && SHENMUE_GABT_PART == GABT_PART_LIFECYCLE
void GabtDebugExit(void *data) {
    RetireGabtEvent(data);
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY) && SHENMUE_GABT_PART == GABT_PART_LIFECYCLE
void RetireGabtEvent(GabtEventWork *work) {
    int i;
    EventDebugUnregister(3);
    FTBL.ReleaseCharacterFaceCache(FTBL.ctrlGetCharaByName(GABT_RYO));
    FTBL.ReleaseCharacterFaceCache(FTBL.ctrlGetCharaByName(GABT_GAI));
    FTBL.hndlSetFlags(FTBL.ctrlGetCharaByName(GABT_RYO));
    FTBL.hndlSetFlags(FTBL.ctrlGetCharaByName(GABT_GAI));
    ET_AT_KillWork(work->characters);
    FTBL.SetPlayerControlEnabled(0);
    FTBL.SetScenarioCharacterKillMode(GABT_BASE, 1);
    FTBL.SetScenarioCharacterKillMode(GABT_PIVOT, 1);
    FTBL.SetScenarioCharacterKillMode(GABT_ATTACHMENT, 1);
    FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(GABT_RYO), 71, 0, 0);
    i = 0;
    while (work->motions[i]) {
        FTBL.DeleteMotion((void *)work->motions[i]);
        ++i;
    }
    FTBL.EV_FreeAuthorPak(0, "0232");
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, "GABT", 0, 0);
    FTBL.LoadCutsceneAndSoundProgramForArea();
    FTBL.SetRenderClockAndCompassTo(0);
    FTBL.ActivateDefaultDoor(1, 0);
    FTBL.RemoveInventoryItem(39, 1);
    FTBL.EV_HLKillOtherHierarchyTask(work->task);
    FTBL.EV_scenQueueLoad(g_actNumber, SHEN_NAME4('Q', 'E', '0', '0'), 96);
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
void RetireGabtEvent(GabtEventWork &work) {
    HasCharacterMotionWork(ctrlGetScenarioChara(GABT_MOLE_RYO));
    HasCharacterMotionWork(ctrlGetScenarioChara(GABT_MOLE_GAI));
    hndlSetFlags(ctrlGetScenarioChara(GABT_MOLE_RYO));
    hndlSetFlags(ctrlGetScenarioChara(GABT_MOLE_GAI));
    ET_AT_KillWork(work.characters);
    SetPlayerControlEnabled(0);
    SetScenarioCharacterKillMode(GABT_MOLE_BASE, 1);
    SetScenarioCharacterKillMode(GABT_PIVOT, 1);
    SetScenarioCharacterKillMode(GABT_ATTACHMENT, 1);
    mtwkSetRegionFlag(scenFindMotionwork(GABT_MOLE_RYO), 71, 0, MotionRegion::LowerBody);
    for (std::size_t index = 0; work.motions[index]; ++index)
        DeleteMotion(static_cast<std::int32_t>(work.motions[index]));
    EV_FreeAuthorPak(0, "0232");
    EV_pakUtils(PakCategory::Package, PakPackageOp::Free, reinterpret_cast<std::uintptr_t>("GABT"), 0);
    sbtLoadProgram();
    shenSetClockAndCompassRenderTo(0);
    SetQeDoorSceneState(1);
    RemoveInventoryItem(39, 1);
    EV_CleanupMapControlTask();
    HLib::EV_HLKillOtherHierarchyTask(work.task);
    EV_scenQueueLoad(g_actNumber, GABT_RETURN, 96);
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY) && SHENMUE_GABT_PART == GABT_PART_LIFECYCLE
void GabtDetachCharacter(shen_name character) {
    Vector3 position;
    Vector3i angles;
    FTBL.GetCharaPosition(character, (shen_name)-1, &position, 0x40000000);
    FTBL.GetScenarioCharacterEulerAngles(character, &angles, 0x40000000);
    FTBL.AT_SetLocalBaseChara(character, (shen_name)-1);
    FTBL.EV_AT_SetPos(character, 0x78000000, &position);
    FTBL.EV_AT_SetAngY_0(character, 0x78000000, &angles, 0);
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
} // namespace
#endif
#if defined(SHENMUE_EVENT_OVERLAY) && SHENMUE_GABT_PART == GABT_PART_LIFECYCLE
void GabtRootCallback(void *data) {
    GabtEventWork *work = data;
    switch (work->state) {
    case 0:
        EventDebugCheck(3, 4);
        work->state = 3;
        break;
    case 3:
        FTBL.EV_pakUtils(PAK_TASK, PAK_LOAD_NAMED, "GABT", 0, 0);
        FTBL.LoadBlurModelForCharacter_0(GABT_RYO, "RYO_B.MT7", 1.0f);
        FTBL.GetCharacterFaceCacheIndex(FTBL.ctrlGetCharaByName(GABT_RYO));
        FTBL.GetCharacterFaceCacheIndex(FTBL.ctrlGetCharaByName(GABT_GAI));
        FTBL.SetLowQualityHands(FTBL.ctrlGetCharaByName(GABT_RYO));
        FTBL.SetLowQualityHands(FTBL.ctrlGetCharaByName(GABT_GAI));
        FTBL.SetCharacterFaceParameters(FTBL.ctrlGetCharaByName(GABT_RYO), 1, 0, 0);
        FTBL.SetCharacterFaceParameters(FTBL.ctrlGetCharaByName(GABT_GAI), 1, 0, 0);
        FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(GABT_RYO), 1, 1, 0);
        FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(GABT_RYO), 1, 0, 0);
        FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(GABT_RYO), 1, gabtChestHandPose, 1);
        FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(GABT_RYO), 0, gabtChestHandPose, 1);
        FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(GABT_GAI), 1, 1, 0);
        FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(GABT_GAI), 1, 0, 0);
        FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(GABT_GAI), 1, gabtChestHandPose, 1);
        FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(GABT_GAI), 0, gabtChestHandPose, 1);
        work->sequence = ThrCreate(GabtRootSequenceCallback, SHEN_NAME4('S', 'E', 'Q', 'P'), work);
        work->active = 1;
        FTBL.DebugLogToFileRemoved("MODE_MAIN\n");
        work->state = 4;
        break;
    case 4:
        if (!work->active) {
            FTBL.DebugLogToFileRemoved("MODE_MAIN2\n");
            work->state = 5;
        }
        break;
    case 5:
        FTBL.DebugLogToFileRemoved("MODE_EXIT\n");
        work->state = 6;
        break;
    case 6:
        FTBL.DebugLogToFileRemoved("MODE_EXIT2\n");
        work->state = 7;
        break;
    case 7:
        RetireGabtEvent(work);
        break;
    default:
        FTBL.DebugLogToFileRemoved("mode error ! : %d\n", work->state);
        FTBL.EventAssertNullsub("./src/et_gai.c", 485);
        break;
    }
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
// @verified - p: BoutGaiMain_Callback106780.
void GabtRootCallback(void *data) {
    GabtEventWork &work = *static_cast<GabtEventWork *>(data);
    switch (work.state) {
    case 0:
        work.state = 3;
        break;
    case 3:
        EV_pakUtils(PakCategory::Task, PakTaskOp::LoadNamed, reinterpret_cast<std::uintptr_t>("GABT"), 0);
        LoadBlurModelForCharacter(GABT_MOLE_RYO, "RYO_B.MT7", 1);
        HasCharacterMotionWork(ctrlGetScenarioChara(GABT_MOLE_RYO));
        HasCharacterMotionWork(ctrlGetScenarioChara(GABT_MOLE_GAI));
        SetLowQualityHands(ctrlGetScenarioChara(GABT_MOLE_RYO));
        SetLowQualityHands(ctrlGetScenarioChara(GABT_MOLE_GAI));
        PrepareGabtHands();
        work.sequence = QueueCompiledSequence(GabtRootSequenceCallback, GABT_SEQUENCE, &work);
        work.active = 1;
        work.state = 4;
        break;
    case 4:
        if (!work.active)
            work.state = 5;
        break;
    case 5:
        work.state = 6;
        break;
    case 6:
        work.state = 7;
        break;
    case 7:
        RetireGabtEvent(work);
        break;
    default:
        break;
    }
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY) && SHENMUE_GABT_PART == GABT_PART_LIFECYCLE
void GabtRootSequenceCallback(void *data) {
    Thr *thr = data;
    GabtEventWork *work = ThrGetWork(thr);
    unsigned short next;
    ThrSetDebugId(ThrGetId(thr));
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            EVT_AT_SetPos(GABT_BASE, (shen_name)-1, 0.0f, 0.0f, 0.0f, 0);
            EVT_AT_SetAngY(GABT_BASE, (shen_name)-1, 0.0f, 0);
            FTBL.EV_AT_SetPos(GABT_RYO, 0x78000000, &gabtPlayerPosition);
            FTBL.EV_AT_SetPos(GABT_GAI, 0x78000000, &gabtOpponentPosition);
            do {
                FTBL.EV_SetCharaControllerFlags(GABT_RYO, 1, 0);
                FTBL.EV_SetCharaControllerFlags(GABT_GAI, 1, 0);
                FTBL.EV_SetCharaControllerFlags(GABT_RYO, 2, 0);
                FTBL.EV_SetCharaControllerFlags(GABT_RYO, 3, 0);
            } while (0);
            do {
                FTBL.EV_SetCharaControllerFlags(GABT_GAI, 2, 0);
                FTBL.EV_SetCharaControllerFlags(GABT_GAI, 3, 0);
            } while (0);
            do {
                FTBL.EV_SetCharaControllerFlags(GABT_SCENERY, 2, 0);
                FTBL.EV_SetCharaControllerFlags(GABT_SCENERY, 3, 0);
            } while (0);
            FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('a', '3', '3', '3'));
            FTBL.EV_ToggleCharacterFlag(SHEN_NAME4('a', '3', '3', '3'));
            FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('a', '3', '3', '9'));
            FTBL.EV_ToggleCharacterFlag(SHEN_NAME4('a', '3', '3', '9'));
            FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('a', '3', '4', '0'));
            FTBL.EV_ToggleCharacterFlag(SHEN_NAME4('a', '3', '4', '0'));
            FTBL.mtwkSetRequestedRootMode(FTBL.scenFindMotionwork(GABT_RYO), 0);
            FTBL.mtwkSetRequestedRootMode(FTBL.scenFindMotionwork(GABT_GAI), 0);
            ThrChangeSeq(thr, 100, 1);
            break;
        case 100:
            switch (work->entry) {
            case 1:
            case 2:
                ThrWaitFrames(thr, 109, 1, 10);
                break;
            case 3:
                ThrChangeSeq(thr, 103, 1);
                break;
            default:
                ThrWaitFrames(thr, 101, 1, 10);
                break;
            }
            break;
        case 101:
            QueueGabtAuthor(GABT_INTRO);
            ThrWaitAuthor(thr, 102, 0);
            break;
        case 102:
            ThrWaitFade(thr, 103, 1);
            break;
        case 103:
            FTBL.ReinitializeLights(0);
            FTBL.SetMapModelDataDefaultVertexShader();
            FTBL.EV_pakUtils(PAK_TASK, PAK_LOAD_NAMED, "GABT", 0, 0);
            FTBL.EV_lightLoad(SHEN_NAME4('l', '3', '0', '4'));
            FTBL.PushGlobalLightingProgram();
            ThrMakeChild(thr, GabtBattleSequenceCallback, SHEN_NAME4('B', 'S', 'B', 'T'), work, 0);
            ThrWaitChildExit(thr, 104, 1, 0);
            break;
        case 104:
            ThrChangeSeq(thr, 105, 1);
            break;
        case 105:
            QueueGabtAuthor(GABT_PRACTICE);
            ThrWaitAuthor(thr, 106, 0);
            break;
        case 106:
            ThrWaitFrames(thr, 107, 1, 32);
            break;
        case 107:
            QueueGabtMoleAttack(work->entry);
            ThrWaitFrames(thr, 108, 1, 1);
            break;
        case 108:
            if (GetGabtOutcome())
                ThrChangeSeq(thr, 109, 1);
            break;
        case 109:
            FTBL.SetWeatherUpdateEnabledTo(0);
            FTBL.SetMapModelDataDefaultVertexShader();
            FTBL.EV_pakUtils(PAK_TASK, PAK_LOAD_NAMED, "GABT", 0, 0);
            FTBL.EV_lightLoad(SHEN_NAME4('l', '3', '0', '4'));
            FTBL.PushGlobalLightingProgram();
            FTBL.SetLoadingBusy();
            GabtPrepareReflectors(0);
            EVT_AT_SetPos(GABT_BASE, (shen_name)-1, 0.0f, 0.0f, 0.0f, 0);
            EVT_AT_SetAngY(GABT_BASE, (shen_name)-1, 0.0f, 0);
            FTBL.EV_SetCharacterAlphaEnabled(GABT_RYO, 0);
            FTBL.EV_SetCharacterAlphaEnabled(GABT_GAI, 0);
            switch (GetGabtOutcome()) {
            case 1:
                ThrWaitFrames(thr, 111, 1, 10);
                break;
            case -1:
                ThrWaitFrames(thr, 110, 1, 10);
                break;
            }
            break;
        case 110:
            GabtPrepareReflectors(0);
            {
                int task = QueueGabtFailureChoreography(work);
                FTBL.HLib_SetupTaskDelay(task);
            }
            ThrWaitFrames(thr, 114, 1, 1);
            break;
        case 111:
            GabtPrepareReflectors(0);
            FTBL.QueueExtraTelop("\304\260\322\246", 99);
            {
                int task = QueueGabtSuccessChoreography(work);
                FTBL.HLib_SetupTaskDelay(task);
            }
            if (work->entry == 1)
                ThrWaitFrames(thr, 111, 1, 1);
            else
                ThrWaitFrames(thr, 112, 1, 1);
            break;
        case 112:
            FTBL.SetMoveLearningEntry(0, 3, 21, 12);
            FTBL.SetNewEwzoTypeForMoveLearned(0, 3, 21);
            work->authorFrames = 150;
            ThrWaitFrames(thr, 113, 1, 1);
            break;
        case 113:
            --work->authorFrames;
            if (work->authorFrames == 30)
                FTBL.SetScreenFilmFade(30, 0, 0, 0, 0, 255, 0, 0, 0);
            if (FTBL.GetCurrentControlInput(1) == 0x200 || !work->authorFrames) {
                FTBL.SetNewEwzoTypeForMoveLearned(1, 0, 0);
                ThrChangeSeq(thr, 114, 1);
            }
            break;
        case 114:
            GabtDetachCharacter(GABT_RYO);
            GabtDetachCharacter(GABT_GAI);
            FTBL.EV_authSceneCtrl(-11);
            QueueGabtAuthor(GABT_RESULT);
            ThrWaitAuthor(thr, 115, 0);
            break;
        case 115:
            FTBL.EV_authSceneCtrl(-10);
            ThrChangeSeq(thr, 116, 1);
            break;
        case 116:
            ThrWaitFrames(thr, 117, 1, 1);
            break;
        case 117:
            work->active = 0;
            ThrKillOwn(thr);
            break;
        default:
            ThrProcess(thr);
            break;
        }
        ThrEndStep(thr);
    } while (ThrIsContinue(thr));
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
// @verified - p: root compiled sequence106a10, including authored, battle, practice and both complete result branches.
void GabtRootSequenceCallback(void *data) {
    CompiledSequenceWork &work = *static_cast<CompiledSequenceWork *>(data);
    GabtEventWork &event = *static_cast<GabtEventWork *>(work.event);
    work.callbackFlag = 0;
    do {
        work.continueLoop = 0;
        switch (work.mode) {
        case 0:
            ResetGabtBase();
            EV_AT_SetPos(GABT_MOLE_RYO, EventTransformFlags::World | EventTransformFlags::AllAxes, GABT_PLAYER_POSITION);
            EV_AT_SetPos(GABT_MOLE_GAI, EventTransformFlags::World | EventTransformFlags::AllAxes, GABT_OPPONENT_POSITION);
            EV_SetCharaControllerFlags(GABT_MOLE_RYO, UpdateHeight, NpcCharacterControllerState::Disabled);
            EV_SetCharaControllerFlags(GABT_MOLE_GAI, UpdateHeight, NpcCharacterControllerState::Disabled);
            EV_SetCharaControllerFlags(GABT_MOLE_RYO, ApplyGravity, NpcCharacterControllerState::Disabled);
            EV_SetCharaControllerFlags(GABT_MOLE_RYO, UpdateHeight | ApplyGravity, NpcCharacterControllerState::Disabled);
            EV_SetCharaControllerFlags(GABT_MOLE_GAI, ApplyGravity, NpcCharacterControllerState::Disabled);
            EV_SetCharaControllerFlags(GABT_MOLE_GAI, UpdateHeight | ApplyGravity, NpcCharacterControllerState::Disabled);
            EV_SetCharaControllerFlags(GABT_MOLE_SCENERY, ApplyGravity, NpcCharacterControllerState::Disabled);
            EV_SetCharaControllerFlags(GABT_MOLE_SCENERY, UpdateHeight | ApplyGravity, NpcCharacterControllerState::Disabled);
            for (std::size_t index = 0; index < 3; ++index) {
                EV_DisableCharacterDisplay(GABT_AUTHOR_SCENERY[index]);
                EV_ToggleCharacterFlag(GABT_AUTHOR_SCENERY[index]);
            }
            mtwkSetRequestedRootMode(scenFindMotionwork(GABT_MOLE_RYO), 0);
            mtwkSetRequestedRootMode(scenFindMotionwork(GABT_MOLE_GAI), 0);
            RootTransition(work, 100);
            break;
        case 100:
            if (event.entry > 0 && event.entry <= 2)
                RootWait(work, 2, 109, 10);
            else if (event.entry == 3)
                RootTransition(work, 103);
            else
                RootWait(work, 2, 101, 10);
            break;
        case 101:
            QueueGabtAuthor(GABT_AUTHOR_INTRO);
            RootWait(work, 13, 102, 5, 0);
            break;
        case 102:
            RootWait(work, 11, 103, 2);
            break;
        case 103: {
            EV_ReinitLights(0);
            EV_SetModelDataDefaultVertexShader();
            EV_pakUtils(PakCategory::Task, PakTaskOp::LoadNamed, reinterpret_cast<std::uintptr_t>("GABT"), 0);
            EV_lightLoad(GABT_AUTHOR_LIGHT_INTRO);
            PushGlobalLightingProgram();
            CompiledSequenceWork *child = QueueCompiledSequence(GabtBattleSequenceCallback, GABT_BATTLE, &event);
            if (!work.children[0])
                work.children[0] = child;
            child->parent = &work;
            child->childSlot = 0;
            child->reference = work.reference + 1;
            work.timer = 0;
            *reinterpret_cast<std::int32_t *>(work.parameters) = 0;
            work.waitChildIndex = 0;
            work.mode = 10;
            work.nextMode = 104;
            work.continueAfterWait = 1;
            break;
        }
        case 104:
            RootTransition(work, 105);
            break;
        case 105:
            QueueGabtAuthor(GABT_AUTHOR_PRACTICE);
            RootWait(work, 13, 106, 5, 0);
            break;
        case 106:
            RootWait(work, 2, 107, 32);
            break;
        case 107:
            QueueGabtMoleAttack(event.entry);
            RootWait(work, 2, 108, 1);
            break;
        case 108:
            if (gabtOutcome)
                RootTransition(work, 109);
            break;
        case 109:
            SetWeatherUpdateEnabledTo(0);
            EV_SetModelDataDefaultVertexShader();
            EV_pakUtils(PakCategory::Task, PakTaskOp::LoadNamed, reinterpret_cast<std::uintptr_t>("GABT"), 0);
            EV_lightLoad(GABT_AUTHOR_LIGHT_INTRO);
            PushGlobalLightingProgram();
            GabtSequenceSetupNullsub();
            GabtPrepareReflectors();
            ResetGabtBase();
            EV_SetCharacterAlphaEnabled(GABT_MOLE_RYO, false);
            EV_SetCharacterAlphaEnabled(GABT_MOLE_GAI, false);
            if (gabtOutcome == -1)
                RootWait(work, 2, 110, 10);
            else if (gabtOutcome == 1)
                RootWait(work, 2, 112, 10);
            break;
        case 110:
            GabtPrepareReflectors();
            event.authorFrames = QueueGabtFailureChoreography();
            RootWait(work, 2, 111, 1);
            break;
        case 111:
            if (authGetFinished()) {
                EV_CleanupMapControlTask();
                event.authorFrames = 0;
            }
            if (event.authorFrames)
                --event.authorFrames;
            else
                RootWait(work, 2, 116, 1);
            break;
        case 112:
            GabtPrepareReflectors();
            QueueExtraTelop("BBBB", 99);
            event.authorFrames = QueueGabtSuccessChoreography();
            RootWait(work, 2, 113, 1);
            break;
        case 113:
            if (event.authorFrames)
                --event.authorFrames;
            else
                RootWait(work, 2, event.entry == 1 ? 112 : 114, 1);
            break;
        case 114:
            SetMoveProficiency(0, 3, 21, 12);
            SetNewEwzoTypeForMoveLearned(0, 3, 21);
            event.moveTimer = 150;
            RootWait(work, 2, 115, 1);
            break;
        case 115:
            if (--event.moveTimer == 30)
                SetScreenFilmFade(30, 0, 0, 0, 0, 255, 0, 0, 0);
            if (GetCurrentControlInput(INPUT_PRESSED) == 0x200 || !event.moveTimer) {
                SetNewEwzoTypeForMoveLearned(1, 0, 0);
                RootTransition(work, 116);
            }
            break;
        case 116: {
            Vector3 position;
            Vector3i rotation;
            EV_GetCharaPosition(GABT_MOLE_RYO, CHARACTER_TRANSLATION_ROOT, &position, EventTransformFlags::World);
            GetScenarioCharacterEulerAngles(GABT_MOLE_RYO, &rotation, EventTransformFlags::World);
            AT_SetLocalBaseChara(GABT_MOLE_RYO, GABT_MOLE_INVALID);
            EV_AT_SetPos(GABT_MOLE_RYO, EventTransformFlags::World | EventTransformFlags::AllAxes, position);
            EV_AT_SetAngY(GABT_MOLE_RYO, EventTransformFlags::World | EventTransformFlags::AllAxes, rotation);
            EV_GetCharaPosition(GABT_MOLE_GAI, CHARACTER_TRANSLATION_ROOT, &position, EventTransformFlags::World);
            GetScenarioCharacterEulerAngles(GABT_MOLE_GAI, &rotation, EventTransformFlags::World);
            AT_SetLocalBaseChara(GABT_MOLE_GAI, GABT_MOLE_INVALID);
            EV_AT_SetPos(GABT_MOLE_GAI, EventTransformFlags::World | EventTransformFlags::AllAxes, position);
            EV_AT_SetAngY(GABT_MOLE_GAI, EventTransformFlags::World | EventTransformFlags::AllAxes, rotation);
            EV_authSceneCtrl(AuthSceneCtrl::DisallowSkipAuthor);
            QueueGabtAuthor(GABT_AUTHOR_RESULT);
            RootWait(work, 13, 117, 5, 0);
            break;
        }
        case 117:
            EV_authSceneCtrl(AuthSceneCtrl::AllowSkipAuthor);
            RootTransition(work, 118);
            break;
        case 118:
            RootWait(work, 2, 119, 1);
            break;
        case 119:
            event.active = 0;
            RetireCompiledSequenceLinks(&work);
            HLib::DestroyCurrentTask();
            break;
        default:
            UpdateCompiledSequenceWait(&work);
            break;
        }
    } while (work.continueLoop);
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
} // namespace shenmue::s2::areas
#endif
