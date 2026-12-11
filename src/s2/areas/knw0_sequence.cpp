#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/areas/area_knw0.hpp"
#endif
#if defined(SHENMUE_EVENT_OVERLAY) && defined(KNW0_NATIVE_ACTORS)
void Knw0InitializeActors(void *data) {
    Thr *thr = data;
    float reflector[4] = {1, .5f, .5f, .5f};
    FTBL.EV_DisableCharacterDisplay(KNW0_RYO);
    FTBL.EV_EnableCharacterDisplay(KNW0_KNK);
    FTBL.EV_DisableCharacterDisplay(TRAINING_DEKU);
    DisableTrainingAlpha(KNW0_RYO);
    DisableTrainingAlpha(KNW0_KNK);
    FTBL.hmdlSetFlagsFor(FTBL.ctrlGetCharaByName(KNW0_RYO), 0, 0, 16);
    FTBL.hmdlSetFlagsFor(FTBL.ctrlGetCharaByName(KNW0_RYO), 1, 0, 16);
    FTBL.hmdlSetFlagsFor(FTBL.ctrlGetCharaByName(KNW0_KNK), 0, 0, 16);
    FTBL.hmdlSetFlagsFor(FTBL.ctrlGetCharaByName(KNW0_KNK), 1, 0, 16);
    do {
        FTBL.EV_SetCharaControllerFlags(KNW0_RYO, 2, 0);
        FTBL.EV_SetCharaControllerFlags(KNW0_RYO, 3, 0);
    } while (0);
    do {
        FTBL.EV_SetCharaControllerFlags(KNW0_KNK, 2, 0);
        FTBL.EV_SetCharaControllerFlags(KNW0_KNK, 3, 0);
    } while (0);
    FTBL.EV_SetCharaControllerFlags(TRAINING_DEKU, 2, 0);
    FTBL.EV_SetCharaControllerFlags(TRAINING_DEKU, 3, 0);
    FTBL.EV_SetCharaControllerFlags(KNW0_RYO, 1, 0);
    FTBL.EV_SetCharaControllerFlags(KNW0_KNK, 1, 0);
    FTBL.SetScenarioCharacterDrawControl(KNW0_RYO, 1, 1, 0.0f);
    FTBL.SetScenarioCharacterDrawControl(KNW0_KNK, 1, 1, 0.0f);
    FTBL.EV_mtwkSetEnabled(FTBL.scenFindMotionwork(KNW0_RYO), 1);
    FTBL.EV_mtwkSetEnabled(FTBL.scenFindMotionwork(KNW0_KNK), 0);
    FTBL.mtwkSetSpeed(FTBL.scenFindMotionwork(KNW0_RYO), 1, 0);
    FTBL.mtwkSetSpeed(FTBL.scenFindMotionwork(KNW0_KNK), 1, 0);
    FTBL.mtwkSetRequestedRootMode(FTBL.scenFindMotionwork(KNW0_RYO), 1);
    FTBL.mtwkSetRequestedRootMode(FTBL.scenFindMotionwork(KNW0_KNK), 1);
    FTBL.SetScenarioReflectorBoardValues(KNW0_RYO, reflector);
    FTBL.SetScenarioReflectorBoardValues(KNW0_KNK, reflector);
    FTBL.SetRefBoardParamsForCharaById(KNW0_RYO, 1);
    FTBL.SetRefBoardParamsForCharaById(KNW0_KNK, 1);
    FTBL.EV_AT_SetPos(KNW0_RYO, 0x78000000, &knmnPlayerPracticePosition);
    SetTrainingCharacterYaw(KNW0_RYO, knmnPlayerPracticeYaw);
    ClearTrainingMotionFlag(KNW0_RYO);
    FTBL.EV_AT_SetPos(KNW0_KNK, 0x78000000, &knmnTeacherPracticePosition);
    SetTrainingCharacterYaw(KNW0_KNK, knmnTeacherPracticeYaw);
    ClearTrainingMotionFlag(KNW0_KNK);
    FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(KNW0_KNK), 0x1902, 0);
    ThrSignalParent(thr, 1);
    ThrKillOwn(thr);
}

void Knw0RepositionSequence(void *data) {
    Thr *thr = data;
    Vector3 target;
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            ThrChangeSeq(thr, 100, 1);
            break;
        case 100:
            ThrSignalParent(thr, 1);
            FTBL.EV_AT_SetPos(KNW0_RYO, 0x78000000, &knw0PlayerResetPosition);
            SetTrainingCharacterYaw(KNW0_RYO, knw0PlayerResetYaw);
            FTBL.EV_AT_SetPos(KNW0_KNK, 0x78000000, &knw0TeacherResetPosition);
            SetTrainingCharacterYaw(KNW0_KNK, knw0TeacherResetYaw);
            ThrWaitFrames(thr, 101, 1, 1);
            break;
        case 101:
            FTBL.GetCharaPosition(KNW0_RYO, 5, &target, 0x40000000);
            FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(KNW0_KNK), &target, 0);
            FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(KNW0_RYO), 0x1399, 0);
            ThrKillOwn(thr);
            break;
        default:
            ThrProcess(thr);
            break;
        }
        ThrEndStep(thr);
    } while (ThrIsContinue(thr));
}

#endif
#if defined(SHENMUE_EVENT_OVERLAY) && defined(KNW0_NATIVE_RESTORE)
void Knw0ResetAuthorCharacters(Knw0Work *unused) {
    ResetTrainingAuthorCharacter(KNW0_RYO);
    ResetTrainingAuthorCharacter(KNW0_KNK);
}

void Knw0RestoreActors(void) {
    RestoreTrainingCharacter(KNW0_RYO);
    RestoreTrainingCharacter(KNW0_KNK);
}

#endif
#if defined(SHENMUE_EVENT_OVERLAY) && defined(KNW0_NATIVE_SEQUENCE)
void Knw0RootSequence(void *data) {
    Thr *thr = data, *child;
    Knw0Work *work = ThrGetWork(thr);
    TrainingStats *control = &work->control;
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            knw0AdviceShown = 0;
            control->lcdSequence = 0;
            ThrChangeSeq(thr, 103, 1);
            break;
        case 103:
            if (!control->lcdSequence)
                control->lcdSequence = ThrMakeChild(thr, TrainingLcdSequence, SHEN_NAME4('D', 'L', 'C', 'D'), work, 1);
            ThrMakeChild(thr, Knw0StartPractice, SHEN_NAME4('S', '0', '0', '0'), work, 0);
            ThrSetChildDone(thr, 0, 0);
            if (((Knw0Prefix *)work)->entry == 1)
                ThrWaitChildResult(thr, 120, 1, 0);
            else
                ThrWaitChildResult(thr, 106, 1, 0);
            break;
        case 106:
            ThrMakeChild(thr, Knw0Introduction, SHEN_NAME4('S', '0', '1', '0'), work, 0);
            ThrSetChildDone(thr, 0, 0);
            ThrWaitChildResult(thr, 107, 1, 0);
            break;
        case 107:
            if (ThrGetChildValue(thr, 0) == 62)
                ThrChangeSeq(thr, 112, 1);
            else
                ThrChangeSeq(thr, 109, 1);
            break;
        case 109:
            ThrMakeChild(thr, Knw0FirstLesson, SHEN_NAME4('S', '0', '2', '0'), work, 0);
            ThrSetChildDone(thr, 0, 0);
            ThrWaitChildResult(thr, 124, 1, 0);
            break;
        case 112:
            ThrMakeChild(thr, Knw0SecondLesson, SHEN_NAME4('S', '0', '3', '0'), work, 0);
            ThrSetChildDone(thr, 0, 0);
            ThrWaitChildResult(thr, 120, 1, 0);
            break;
        case 115:
            break;
        case 119:
            ThrChangeSeq(thr, 120, 1);
            break;
        case 120:
            child = ThrMakeChild(thr, Knw0Decision, SHEN_NAME4('W', 'D', 'M', 'A'), work, 0);
            ThrSetUserName(child, 0, 0);
            ThrSetUserName(child, 1, 2);
            ThrSetUserName(child, 2, 0xffffffff);
            ThrSetUserName(child, 3, 120);
            ThrSetUserName(child, 4, 120);
            ThrSetUserName(child, 5, 120);
            ThrSetUserName(child, 6, 119);
            ThrSetUserName(child, 7, 124);
            ThrSetChildDone(thr, 0, 0);
            ThrWaitChildSequence(thr, 1, 0);
            break;
        case 124:
            ThrMakeChild(thr, Knw0FinishPractice, SHEN_NAME4('S', '1', '0', '0'), work, 0);
            ThrSetChildDone(thr, 0, 0);
            ThrWaitChildResult(thr, 126, 1, 0);
            break;
        case 126:
            ThrMakeChild(thr, Knw0AwardMove, SHEN_NAME4('S', '2', '0', '0'), work, 0);
            ThrSetChildDone(thr, 0, 0);
            ThrWaitChildResult(thr, 127, 1, 0);
            break;
        case 127:
            work->active = 0;
            if (control->lcdSequence) {
                ThrKillChild(thr, SHEN_NAME4('D', 'L', 'C', 'D'), 1);
                control->lcdSequence = 0;
                FTBL.lcdmInit(0);
                FTBL.CheckHelpIcon(0x800, 0x800, 2);
            }
            ThrKillOwn(thr);
            break;
        default:
            ThrProcess(thr);
            break;
        }
        ThrEndStep(thr);
    } while (ThrIsContinue(thr));
}

void Knw0CameraSequence(void *data) {
    Thr *thr = data;
    Knw0Work *work = ThrGetWork(thr);
    int camera = ThrGetUser(thr, 0);
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            ThrWaitFrames(thr, 100, 1, 2);
            break;
        case 100:
            ThrWaitEventCamera(thr, 101, 1);
            break;
        case 101:
            TrainingSetCamera(work, (unsigned short)camera);
            ThrWaitFrames(thr, 100, 1, 2);
            break;
        default:
            ThrProcess(thr);
            break;
        }
        ThrEndStep(thr);
    } while (ThrIsContinue(thr));
}

int Knw0ChooseCamera(Knw0Work *work, int practice) {
    int camera = 0;
    TrainingStats *control = &work->control;
    if (!control->changeCamera)
        return control->practiceCamera;
    {
        if (practice >= 0 && (practice <= 3 || practice == 9)) {
            if (control->practiceCamera == 9010)
                camera = 9011;
            else
                camera = 9010;
        } else
            FTBL.EventAssertMessageNullsub("./src/et_kanki2.c", 0x387, "Illigal step number !");
        control->changeCamera = 0;
    }
    return camera;
}

void Knw0ClearCamera(TrainingStats *control) {
    TrainingKillOtherHandle(&control->cameraSequence, SHEN_NAME4('W', 'D', 'C', 'A'));
}

void Knw0SetCameraSequence(Thr *thr, unsigned int camera) {
    Knw0Work *work = ThrGetWork(thr);
    Thr *child;
    TrainingStats *control = &work->control;
    if (work->camera != camera) {
        FTBL.DebugLogToFileRemoved("cam old %d new %d\n", work->camera, camera);
        TrainingSetCamera(work, (unsigned short)camera);
    }
    Knw0ClearCamera(control);
    child = ThrMakeChild(thr, Knw0CameraSequence, SHEN_NAME4('W', 'D', 'C', 'A'), work, 3);
    ThrSetUserName(child, 0, camera);
    control->cameraSequence = child;
}

#endif
#if defined(SHENMUE_EVENT_OVERLAY) && defined(KNW0_NATIVE_LESSON)
void Knw0StartPractice(void *data) {
    Thr *thr = data;
    Knw0Work *work = ThrGetWork(thr);
    TrainingStats *control = &work->control;
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            ThrChangeSeq(thr, 100, 1);
            break;
        case 100:
            control->firstFailures[0] = 0;
            control->firstFailures[1] = 0;
            control->firstFailures[2] = 0;
            work->greeting = 0;
            work->learnedMove = 0;
            control->restCount = 0;
            control->elapsed = 0;
            control->conversationActive = 0;
            control->retained5a0 = 0;
            control->demonstrationCamera = 0;
            TrainingClearFailures(work);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
#endif
            ThrMakeChild(thr, Knw0InitializeActors, SHEN_NAME4('I', 'W', 'D', 'E'), work, 0);
            ThrSetChildDone(thr, 0, 0);
            ThrWaitChildResult(thr, 105, 1, 0);
            break;
        case 105:
            ThrSignalParent(thr, 1);
            ThrKillOwn(thr);
            break;
        default:
            ThrProcess(thr);
            break;
        }
        ThrEndStep(thr);
    } while (ThrIsContinue(thr));
}

void Knw0Introduction(void *data) {
    Thr *thr = data;
    int state;
    Knw0Work *work = ThrGetWork(thr);
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        state = ThrGetSeq(thr);
        switch (state) {
        case 0:
            ThrChangeSeq(thr, 100, 1);
            break;
        case 100:
            Knw0ResetAuthorCharacters(work);
            Knw0QueueAuthor(SHEN_NAME4('A', 'U', '_', '0'));
            ThrWaitAuthor(thr, 101, 0);
            break;
        case 101:
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            FTBL.SetScreenFilmFade(30, 0, 0, 0, 0, 255, 0, 0, 0);
#endif
            ThrWaitFrames(thr, 102, 1, 2);
            break;
        case 102:
            ThrWaitFade(thr, 103, 1);
            break;
        case 103:
            ThrWaitFrames(thr, 104, 1, 60);
            break;
        case 104:
            Knw0RestoreActors();
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
#endif
            Knw0ResetAuthorCharacters(work);
            Knw0QueueAuthor(SHEN_NAME4('A', 'U', '_', '1'));
            ThrWaitAuthor(thr, 105, 0);
            break;
        case 105:
            Knw0RestoreActors();
            TrainingSetCamera(work, 9001);
            FTBL.EV_AT_SetPos(KNW0_RYO, 0x78000000, &knmnPlayerPracticePosition);
            SetTrainingCharacterYaw(KNW0_RYO, knmnPlayerPracticeYaw);
            FTBL.EV_AT_SetPos(KNW0_KNK, 0x78000000, &knmnTeacherPracticePosition);
            SetTrainingCharacterYaw(KNW0_KNK, knmnTeacherPracticeYaw);
            ClearTrainingMotionFlag(KNW0_RYO);
            ClearTrainingMotionFlag(KNW0_KNK);
            FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(KNW0_KNK), 0x1903, 0);
            FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(KNW0_RYO), 0xf003, 0);
            ThrChangeSeq(thr, 121, 1);
            break;
        case 121:
            TrainingQueueLookCamera(thr, 3, 9001, SHEN_NAME4('B', 'O', 'X', '_'));
            TrainingSpeak(-1, 62, 60, -1, 450);
            ThrWaitSpeakChoice(thr, 122, 1);
            break;
        case 122:
            TrainingKillLookCamera(thr, 3);
            ThrSetReturnValue(thr, ThrGetSpeakChoice(thr));
            ThrReturnToParent(thr, 1);
            ThrKillOwn(thr);
            break;
        default:
            ThrProcess(thr);
            break;
        }
        ThrEndStep(thr);
    } while (ThrIsContinue(thr));
}

void Knw0FirstLesson(void *data) {
    Thr *thr = data;
    Knw0Work *work = ThrGetWork(thr);
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            ThrChangeSeq(thr, 100, 1);
            break;
        case 100:
            Knw0ResetAuthorCharacters(work);
            Knw0QueueAuthor(SHEN_NAME4('A', 'U', '_', '2'));
            ThrWaitAuthor(thr, 101, 0);
            break;
        case 101:
            Knw0RestoreActors();
            ThrWaitFrames(thr, 107, 1, 2);
            break;
        case 107:
            work->learnedMove = -1;
            ThrSignalParent(thr, 1);
            ThrKillOwn(thr);
            break;
        default:
            ThrProcess(thr);
            break;
        }
        ThrEndStep(thr);
    } while (ThrIsContinue(thr));
}

void Knw0SecondLesson(void *data) {
    Thr *thr = data;
    Knw0Work *work = ThrGetWork(thr);
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            ThrChangeSeq(thr, 100, 1);
            break;
        case 100:
            Knw0ResetAuthorCharacters(work);
            Knw0QueueAuthor(SHEN_NAME4('A', 'U', '_', '3'));
            ThrWaitAuthor(thr, 101, 0);
            break;
        case 101:
            Knw0RestoreActors();
            ThrWaitFrames(thr, 106, 1, 2);
            break;
        case 106:
            ThrSignalParent(thr, 1);
            ThrKillOwn(thr);
            break;
        default:
            ThrProcess(thr);
            break;
        }
        ThrEndStep(thr);
    } while (ThrIsContinue(thr));
}

void Knw0FinishPractice(void *data) {
    Thr *thr = data;
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            ThrChangeSeq(thr, 100, 1);
            break;
        case 100:
            FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(KNW0_RYO), 0, 0);
            FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(KNW0_KNK), 0, 0);
            FTBL.ProcessAicaCommand(0xaa0, 30);
            ThrSignalParent(thr, 1);
            ThrKillOwn(thr);
            break;
        default:
            ThrProcess(thr);
            break;
        }
        ThrEndStep(thr);
    } while (ThrIsContinue(thr));
}

void Knw0AwardMove(void *data) {
    Thr *thr = data;
    Knw0Work *work = ThrGetWork(thr);
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            ThrChangeSeq(thr, 100, 1);
            break;
        case 100:
            ThrWaitFade(thr, 101, 1);
            break;
        case 101: {
            int learned = work->learnedMove;
            if (learned == -1)
                ThrChangeSeq(thr, 103, 1);
            else {
                if (learned == 2) {
                    FTBL.SetMoveLearningEntry(0, 1, 22, 12);
                    FTBL.SetNewEwzoTypeForMoveLearned(0, 1, 22);
                } else if (work->learnedMove == 0) {
                    FTBL.SetMoveLearningEntry(0, 1, 22, 1);
                    FTBL.SetNewEwzoTypeForMoveLearned(2, 1, 22);
                }
                work->resultFrames = 150;
                ThrChangeSeq(thr, 102, 1);
            }
            break;
        }
        case 102:
            --work->resultFrames;
            if (FTBL.GetCurrentControlInput(1) == 512 || work->resultFrames == 0) {
                FTBL.SetNewEwzoTypeForMoveLearned(1, 0, 0);
                ThrChangeSeq(thr, 103, 1);
            }
            break;
        case 103:
            ThrSignalParent(thr, 1);
            ThrKillOwn(thr);
            break;
        default:
            ThrProcess(thr);
            break;
        }
        ThrEndStep(thr);
    } while (ThrIsContinue(thr));
}

#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
#include "s2/areas/area_knw0.hpp"
#include "s2/areas/knw0_authored.hpp"
#include "s2/author.hpp"
#include "s2/camera.hpp"
#include "s2/character.hpp"
#include "s2/event_runtime.hpp"
#include "s2/hand.hpp"
#include "s2/model_component.hpp"
#include "s2/input.hpp"
#include "s2/moves_scroll.hpp"
#include "s2/motion_work.hpp"
#include "s2/npc.hpp"
#include "s2/player.hpp"
#include "s2/save.hpp"
#include "s2/sound_program.hpp"
#include "s2/training_seqp.hpp"
#include "s2/ui.hpp"
namespace shenmue::s2::areas {
extern std::int32_t knw0AdviceShown;

#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
CompiledSequenceWork *Knw0Child(CompiledSequenceWork &parent, HLib::TaskCallback callback, shen_name token, std::int32_t slot) {
    CompiledSequenceWork *child = QueueCompiledSequence(callback, token, parent.event);
    if (!parent.children[slot])
        parent.children[slot] = child;
    child->parent = &parent;
    child->childSlot = slot;
    child->reference = parent.reference + 1;
    parent.timer = slot;
    Knw0Value(&parent, 0x90 + 4 * slot, std::int32_t{0});
    return child;
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
void Knw0Complete(CompiledSequenceWork &sequence, bool result) {
    if (sequence.parent) {
        Knw0Value(sequence.parent, 0x90 + 4 * sequence.childSlot, std::int32_t{1});
        if (result)
            Knw0Value(sequence.parent, 0xb8 + 4 * sequence.childSlot, sequence.reserved88);
    }
    RetireCompiledSequenceLinks(&sequence);
    HLib::DestroyCurrentTask();
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
void Knw0KillSequence(CompiledSequenceWork *sequence) {
    if (sequence && sequence->task) {
        HLib::Task *task = sequence->task;
        RetireCompiledSequenceLinks(sequence);
        HLib::DestroyTaskInternal(task);
    }
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
void Knw0QueueAuthor(shen_name command) {
    ResetTrainingAuthorCharacter(KNW0_RYO);
    ResetTrainingAuthorCharacter(KNW0_KNK);
    HLib::Task *task = HLib::EnqueueTaskWithParameter(Knw0AuthorMainCallback, 4, 0x0b, 0x18, KNW0_TASK);
    Knw0AuthorWork &work = *static_cast<Knw0AuthorWork *>(HLib::GetTaskParameter(task));
    work.task = task;
    work.state = 1;
    work.author = command;
    SetPlayerControlEnabled(0);
    EV_SetObjectFlagByIndex(2, 0);
    EV_SetObjectFlagByIndex(4, 0);
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
void Knw0RestoreActors() {
    const Vector4 reflector{.x = 1, .y = .30000001192092896f, .z = .30000001192092896f, .w = .30000001192092896f};
    for (shen_name character : {KNW0_RYO, KNW0_KNK}) {
        EV_SetCharaControllerFlags(character, NpcCharacterControllerFlags::ApplyGravity, NpcCharacterControllerState::Disabled);
        EV_SetCharaControllerFlags(character, 3, NpcCharacterControllerState::Disabled);
        EV_SetCharacterAlphaEnabled(character, false);
        mtwkSetRequestedRootMode(scenFindMotionwork(character), 1);
        SetScenarioReflectorBoardValues(character, &reflector);
        EV_SetRefBoardParamsFor(character, 1);
    }
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
void Knw0InitializeActors(void *data) {
    CompiledSequenceWork &sequence = *static_cast<CompiledSequenceWork *>(data);
    const Vector4 reflector{.x = 1, .y = .5f, .z = .5f, .w = .5f};
    EV_DisableCharacterDisplay(KNW0_RYO);
    EV_EnableCharacterDisplay(KNW0_KNK);
    EV_DisableCharacterDisplay(KNW0_DEKU);
    EV_SetCharacterAlphaEnabled(KNW0_RYO, false);
    EV_SetCharacterAlphaEnabled(KNW0_KNK, false);
    for (shen_name character : {KNW0_RYO, KNW0_KNK}) {
        hmdlSetFlagsFor(ctrlGetScenarioChara(character), 0, 0, 16);
        hmdlSetFlagsFor(ctrlGetScenarioChara(character), 1, 0, 16);
    }
    for (shen_name character : {KNW0_RYO, KNW0_KNK, KNW0_DEKU}) {
        EV_SetCharaControllerFlags(character, NpcCharacterControllerFlags::ApplyGravity, NpcCharacterControllerState::Disabled);
        EV_SetCharaControllerFlags(character, 3, NpcCharacterControllerState::Disabled);
    }
    for (shen_name character : {KNW0_RYO, KNW0_KNK})
        EV_SetCharaControllerFlags(character, NpcCharacterControllerFlags::UpdateHeight, NpcCharacterControllerState::Disabled);
    SetScenarioCharacterDrawControl(KNW0_RYO, 1, 1);
    SetScenarioCharacterDrawControl(KNW0_KNK, 1, 1);
    mtwkSetEnabled(scenFindMotionwork(KNW0_RYO), 1);
    mtwkSetEnabled(scenFindMotionwork(KNW0_KNK), 0);
    mtwkSetSpeed(scenFindMotionwork(KNW0_RYO), 1, MotionRegion::LowerBody);
    mtwkSetSpeed(scenFindMotionwork(KNW0_KNK), 1, MotionRegion::LowerBody);
    for (shen_name character : {KNW0_RYO, KNW0_KNK})
        mtwkSetRequestedRootMode(scenFindMotionwork(character), 1);
    for (shen_name character : {KNW0_RYO, KNW0_KNK})
        SetScenarioReflectorBoardValues(character, &reflector);
    for (shen_name character : {KNW0_RYO, KNW0_KNK})
        EV_SetRefBoardParamsFor(character, 1);

    EV_AT_SetPos(KNW0_RYO, EventTransformFlags::World | EventTransformFlags::AllAxes, KNW0_INITIAL_PLAYER);
    SetTrainingCharacterYaw(KNW0_RYO, 49152);
    mtwkSetRegionFlag(scenFindMotionwork(KNW0_RYO), 71, 0, MotionRegion::LowerBody);
    EV_AT_SetPos(KNW0_KNK, EventTransformFlags::World | EventTransformFlags::AllAxes, KNW0_INITIAL_TEACHER);
    SetTrainingCharacterYaw(KNW0_KNK, 16384);
    mtwkSetRegionFlag(scenFindMotionwork(KNW0_KNK), 71, 0, MotionRegion::LowerBody);
    mtwkRequestMotion(scenFindMotionwork(KNW0_KNK), 0x1902, MotionRegion::LowerBody);
    Knw0Complete(sequence);
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
void Knw0RootSequence(void *data) {
    CompiledSequenceWork &sequence = *static_cast<CompiledSequenceWork *>(data);
    Knw0Work &work = *static_cast<Knw0Work *>(sequence.event);
    sequence.callbackFlag = 0;
    do {
        sequence.continueLoop = 0;
        switch (sequence.mode) {
        case 0:
            work.lcdSequence = nullptr;
            knw0AdviceShown = 0;
            Knw0Advance(sequence, 103);
            break;
        case 103:
            if (!work.lcdSequence)
                work.lcdSequence = Knw0Child(sequence, CompiledLcdCountdownCallback, SHEN_NAME(DLCD), 1);
            Knw0Child(sequence, Knw0StartPractice, SHEN_NAME(S000), 0);
            sequence.resultSlot = 0;
            Knw0Wait(sequence, 8, work.entryPoint == 1 ? 120 : 106);
            break;
        case 106:
            Knw0Child(sequence, Knw0Introduction, SHEN_NAME(S010), 0);
            sequence.resultSlot = 0;
            Knw0Wait(sequence, 8, 107);
            break;
        case 107:
            Knw0Advance(sequence, Knw0Value<std::int32_t>(data, 0xb8) == 62 ? 112 : 109);
            break;
        case 109:
            Knw0Child(sequence, Knw0FirstLesson, SHEN_NAME(S020), 0);
            sequence.resultSlot = 0;
            Knw0Wait(sequence, 8, 124);
            break;
        case 112:
            Knw0Child(sequence, Knw0SecondLesson, SHEN_NAME(S030), 0);
            sequence.resultSlot = 0;
            Knw0Wait(sequence, 8, 120);
            break;
        case 115:
            break;
        case 119:
            Knw0Advance(sequence, 120);
            break;
        case 120: {
            CompiledSequenceWork *child = Knw0Child(sequence, Knw0Decision, SHEN_NAME(WDMA), 0);
            const std::int32_t arguments[]{0, 2, -1, 120, 120, 120, 119, 124};
            for (std::size_t i = 0; i < 8; ++i)
                Knw0Value(child, 0x138 + 8 * i, arguments[i]);
            sequence.resultSlot = 0;
            sequence.mode = 9;
            sequence.continueAfterWait = 1;
            break;
        }
        case 124:
            Knw0Child(sequence, Knw0FinishPractice, SHEN_NAME(S100), 0);
            sequence.resultSlot = 0;
            Knw0Wait(sequence, 8, 126);
            break;
        case 126:
            Knw0Child(sequence, Knw0AwardMove, SHEN_NAME(S200), 0);
            sequence.resultSlot = 0;
            Knw0Wait(sequence, 8, 127);
            break;
        case 127:
            work.active = 0;
            if (work.lcdSequence) {
                Knw0KillSequence(sequence.children[1]);
                work.lcdSequence = nullptr;
                LcdmInit(0);
                CheckHelpIcon(2048, 2048, CheckHelpIconOp::Remove);
            }
            RetireCompiledSequenceLinks(&sequence);
            HLib::DestroyCurrentTask();
            return;
        default:
            UpdateCompiledSequenceWait(&sequence);
            break;
        }
    } while (sequence.continueLoop);
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
void Knw0StartPractice(void *data) {
    CompiledSequenceWork &sequence = *static_cast<CompiledSequenceWork *>(data);
    Knw0Work &work = *static_cast<Knw0Work *>(sequence.event);
    sequence.callbackFlag = 0;
    do {
        sequence.continueLoop = 0;
        switch (sequence.mode) {
        case 0:
            Knw0Advance(sequence, 100);
            break;
        case 100:
            Knw0Value(&work, 0x558, std::uint64_t{0});
            Knw0Value(&work, 0x560, std::uint32_t{0});
            Knw0Value(&work, 0x65c, std::uint8_t{0});
            work.learnedMove = 0;
            Knw0Value(&work, 0x5a8, std::uint64_t{0});
            work.elapsed = 0;
            work.combinedPracticeEntries = 0;
            work.demonstrationCamera = 0;
            work.turning = 0;
            for (std::size_t i = 0; i < 10; ++i) {
                work.firstFailures[i] = 0;
                work.repeatedFailures[i] = 0;
            }
            Knw0Child(sequence, Knw0InitializeActors, SHEN_NAME(IWDE), 0);
            sequence.resultSlot = 0;
            Knw0Wait(sequence, 8, 105);
            break;
        case 105:
            Knw0Complete(sequence);
            return;
        default:
            UpdateCompiledSequenceWait(&sequence);
            break;
        }
    } while (sequence.continueLoop);
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
void Knw0Introduction(void *data) {
    CompiledSequenceWork &sequence = *static_cast<CompiledSequenceWork *>(data);
    Knw0Work &work = *static_cast<Knw0Work *>(sequence.event);
    sequence.callbackFlag = 0;
    do {
        sequence.continueLoop = 0;
        switch (sequence.mode) {
        case 0:
            Knw0Advance(sequence, 100);
            break;
        case 100:
            Knw0QueueAuthor(SHEN_NAME(AU_0));
            Knw0Wait(sequence, 13, 101, 5, 0);
            break;
        case 101:
            Knw0Wait(sequence, 2, 102, 2);
            return;
        case 102:
            Knw0Wait(sequence, 11, 103, 2);
            return;
        case 103:
            Knw0Wait(sequence, 2, 104, 60);
            return;
        case 104:
            Knw0RestoreActors();
            Knw0QueueAuthor(SHEN_NAME(AU_1));
            Knw0Wait(sequence, 13, 105, 5, 0);
            break;
        case 105:
            Knw0RestoreActors();
            work.camera = 9001;
            EVS_LoopCamera(9001, shen_name{}, shen_name{});
            EV_AT_SetPos(KNW0_RYO, EventTransformFlags::World | EventTransformFlags::AllAxes, KNW0_INITIAL_PLAYER);
            SetTrainingCharacterYaw(KNW0_RYO, 49152);
            EV_AT_SetPos(KNW0_KNK, EventTransformFlags::World | EventTransformFlags::AllAxes, KNW0_INITIAL_TEACHER);
            SetTrainingCharacterYaw(KNW0_KNK, 16384);
            mtwkSetRegionFlag(scenFindMotionwork(KNW0_RYO), 71, 0, MotionRegion::LowerBody);
            mtwkSetRegionFlag(scenFindMotionwork(KNW0_KNK), 71, 0, MotionRegion::LowerBody);
            mtwkRequestMotion(scenFindMotionwork(KNW0_KNK), 0x1903, MotionRegion::LowerBody);
            mtwkRequestMotion(scenFindMotionwork(KNW0_RYO), 0xf003, MotionRegion::LowerBody);
            Knw0Advance(sequence, 121);
            break;
        case 121: {
            QueueTrainingCameraLookAt(&sequence, 9001, SHEN_NAME(BOX_));
            std::int16_t choices[]{-1, 62, 60, -1};
            SetupControlSpeakAndUI(choices, 450, 0, 2);
            Knw0Wait(sequence, 6, 122);
            break;
        }
        case 122:
            Knw0KillSequence(sequence.children[3]);
            sequence.reserved88 = sequence.choice;
            sequence.reserved1a0 = 1;
            Knw0Complete(sequence, true);
            return;
        default:
            UpdateCompiledSequenceWait(&sequence);
            break;
        }
    } while (sequence.continueLoop);
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)

namespace {

#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
void Knw0Lesson(void *data, shen_name author, std::uint16_t finish, bool skipAward) {
    CompiledSequenceWork &sequence = *static_cast<CompiledSequenceWork *>(data);
    Knw0Work &work = *static_cast<Knw0Work *>(sequence.event);
    sequence.callbackFlag = 0;
    do {
        sequence.continueLoop = 0;
        switch (sequence.mode) {
        case 0:
            Knw0Advance(sequence, 100);
            break;
        case 100:
            Knw0QueueAuthor(author);
            Knw0Wait(sequence, 13, 101, 5, 0);
            break;
        case 101:
            Knw0RestoreActors();
            Knw0Wait(sequence, 2, finish, 2);
            break;
        default:
            if (sequence.mode == finish) {
                if (skipAward)
                    work.learnedMove = -1;
                Knw0Complete(sequence);
                return;
            }
            UpdateCompiledSequenceWait(&sequence);
            break;
        }
    } while (sequence.continueLoop);
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)

} // namespace

#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
void Knw0FirstLesson(void *data) {
    Knw0Lesson(data, SHEN_NAME(AU_2), 107, true);
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
void Knw0SecondLesson(void *data) {
    Knw0Lesson(data, SHEN_NAME(AU_3), 106, false);
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
void Knw0FinishPractice(void *data) {
    CompiledSequenceWork &sequence = *static_cast<CompiledSequenceWork *>(data);
    sequence.callbackFlag = 0;
    do {
        sequence.continueLoop = 0;
        if (!sequence.mode)
            Knw0Advance(sequence, 100);
        else if (sequence.mode == 100) {
            mtwkUpdateWithPosition(scenFindMotionwork(KNW0_RYO), nullptr, 0);
            mtwkUpdateWithPosition(scenFindMotionwork(KNW0_KNK), nullptr, 0);
            ProcessAicaCommand(0xaa0, 30);
            Knw0Complete(sequence);
            return;
        } else
            UpdateCompiledSequenceWait(&sequence);
    } while (sequence.continueLoop);
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
void Knw0AwardMove(void *data) {
    CompiledSequenceWork &sequence = *static_cast<CompiledSequenceWork *>(data);
    Knw0Work &work = *static_cast<Knw0Work *>(sequence.event);
    sequence.callbackFlag = 0;
    do {
        sequence.continueLoop = 0;
        switch (sequence.mode) {
        case 0:
            Knw0Advance(sequence, 100);
            break;
        case 100:
            Knw0Wait(sequence, 11, 101, 2);
            break;
        case 101:
            if (work.learnedMove == -1)
                Knw0Advance(sequence, 103);
            else {
                if (work.learnedMove == 2 || work.learnedMove == 0) {
                    SetMoveProficiency(0, 1, 22, work.learnedMove == 2 ? 12 : 1);
                    SetNewEwzoTypeForMoveLearned(work.learnedMove == 2 ? 0 : 2, 1, 22);
                }
                work.resultFrames = 150;
                Knw0Advance(sequence, 102);
            }
            break;
        case 102:
            --work.resultFrames;
            if (GetCurrentControlInput(INPUT_PRESSED) == 512 || !work.resultFrames) {
                SetNewEwzoTypeForMoveLearned(1, 0, 0);
                Knw0Advance(sequence, 103);
            }
            break;
        case 103:
            Knw0Complete(sequence);
            return;
        default:
            UpdateCompiledSequenceWait(&sequence);
            break;
        }
    } while (sequence.continueLoop);
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)

} // namespace shenmue::s2::areas

#endif
