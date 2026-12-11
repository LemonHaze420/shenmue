#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/areas/area_knw0.hpp"
#endif
#if defined(SHENMUE_EVENT_OVERLAY) && defined(KNW0_NATIVE_CAPTURE)
static __inline__ void Knw0SetPracticeControllers(shen_name character, int enabled) {
    FTBL.EV_SetCharaControllerFlags(character, 2, enabled);
    FTBL.EV_SetCharaControllerFlags(character, 3, enabled);
}
void Knw0CapturePractice(void *data) {
    Thr *thr = data, *child;
    Knw0Work *work = ThrGetWork(thr);
    unsigned short instruction = ThrGetUser(thr, 0), second = ThrGetUser(thr, 1);
    Vector3 target;
    register shen_name player __asm__("r13");
    ThrResetLoopCount(thr);
    player = KNW0_RYO;
    SHENMUE_EVENT_USE(player);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            work->following = 0;
            FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(KNW0_RYO), 0, 0);
            FTBL.EV_SetCharaControllerFlags(KNW0_RYO, 2, 1);
            FTBL.EV_SetCharaControllerFlags(KNW0_RYO, 3, 1);
            FTBL.EV_SetCharaControllerFlags(TRAINING_DEKU, 2, 1);
            FTBL.EV_SetCharaControllerFlags(TRAINING_DEKU, 3, 1);
            FTBL.EV_mtwkSetEnabled(FTBL.scenFindMotionwork(KNW0_RYO), 1);
            FTBL.EV_mtwkSetEnabled(FTBL.scenFindMotionwork(KNW0_KNK), 1);
            FTBL.EV_mtwkSetEnabled(FTBL.scenFindMotionwork(TRAINING_DEKU), 1);
            ClearTrainingMotionFlag(KNW0_RYO);
            FTBL.FinishLoading();
            FTBL.CheckHelpIcon(1, 0, 1);
            ThrChangeSeq(thr, 100, 1);
            break;
        case 100:
            ThrWaitFrames(thr, 101, 1, 1);
            break;
        case 101:
            FTBL.EV_AT_SetPos(TRAINING_DEKU, 0x38000000, &knw0PracticeDummyPosition);
            FTBL.vfSetMoveInstructionConfiguration(KNW0_RYO, KNW0_KNK, (short)instruction, (short)second, &work->currentResult);
            FTBL.GetCharaPosition(KNW0_RYO, 5, &target, 0x40000000);
            FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(KNW0_KNK), &target, 0);
            child = ThrMakeChild(thr, TrainingAttackSequence, SHEN_NAME4('B', 'A', 'T', 'T'), work, 0);
            ThrSetUser(child, 0, KNW0_RYO);
            ThrSetUser(child, 1, TRAINING_DEKU);
            ThrSetUserName(child, 2, 0);
            ThrSetUserName(child, 3, 1);
            ThrSetUserLong(child, 4, (long)knw0Package);
            ThrWaitFrames(thr, 102, 1, 10);
            break;
        case 102:
            if (work->currentResult.status == 2) {
                TrainingSuspendFight(work, KNW0_RYO, TRAINING_DEKU);
                ThrChangeSeq(thr, 104, 1);
            }
            break;
        case 103:
            if (!FTBL.IsFightActive())
                ThrChangeSeq(thr, 104, 1);
            else
                TrainingSuspendFight(work, KNW0_RYO, TRAINING_DEKU);
            break;
        case 104:
            ThrWaitChildExit(thr, 105, 1, 0);
            break;
        case 105:
            FTBL.SetLoadingBusy();
            FTBL.CheckHelpIcon(1, 1, 2);
            FTBL.EV_SetCharaControllerFlags(KNW0_RYO, 2, 0);
            FTBL.EV_SetCharaControllerFlags(KNW0_RYO, 3, 0);
            Knw0SetPracticeControllers(TRAINING_DEKU, 0);
            FTBL.DebugLogToFileRemoved(" stat %d//resutl %d//cause %d//m_line %d//pad %x\n", work->currentResult.status, work->currentResult.phase,
                work->currentResult.error, work->currentResult.steps, work->currentResult.detail);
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
#if defined(SHENMUE_EVENT_OVERLAY) && defined(KNW0_NATIVE_PRACTICE_HEAD)
void Knw0CheckPlayerPosition(int line) {
    Vector3 position;
    FTBL.GetCharaPosition(KNW0_RYO, -1, &position, 0x40000000);
    if ((((*(unsigned int *)&position.x) < 0x00800000U || (*(unsigned int *)&position.x) > 0x7f7fffffU) &&
            ((*(unsigned int *)&position.x) < 0x80800000U || (*(unsigned int *)&position.x) > 0xff7fffffU) && (*(unsigned int *)&position.x) != 0 &&
            (*(unsigned int *)&position.x) != 0x80000000U) ||
        (((*(unsigned int *)&position.z) < 0x00800000U || (*(unsigned int *)&position.z) > 0x7f7fffffU) &&
            ((*(unsigned int *)&position.z) < 0x80800000U || (*(unsigned int *)&position.z) > 0xff7fffffU) && (*(unsigned int *)&position.z) != 0 &&
            (*(unsigned int *)&position.z) != 0x80000000U)) {
        FTBL.DebugLogToFileRemoved("/%d\n", line);
        FTBL.EventAssertNullsub("./src/et_kanki2.c", 0x72);
    }
}

void Knw0ExitPractice(void *data) {
    Thr *thr = data;
    Knw0Work *work = ThrGetWork(thr);
    int retry = ThrGetUser(thr, 1), finish = ThrGetUser(thr, 3);
    TrainingStats *control = &work->control;
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            ThrChangeSeq(thr, 100, 1);
            break;
        case 100:
            FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(KNW0_KNK), 0x1902, 0);
            if (control->practiceExpired)
                ThrChangeSeq(thr, 101, 1);
            else if (control->practiceWarning)
                ThrChangeSeq(thr, 105, 1);
            else {
                ThrSetReturnValue(thr, retry);
                ThrChangeSeq(thr, 125, 1);
            }
            break;
        case 101:
            control->conversationActive = 1;
            Knw0ResetAuthorCharacters(work);
            Knw0QueueAuthor(SHEN_NAME4('A', 'U', '_', '5'));
            ThrWaitAuthor(thr, 103, 0);
            break;
        case 103:
            Knw0RestoreActors();
            Knw0ResetAuthorCharacters(work);
            Knw0QueueAuthor(SHEN_NAME4('A', 'U', '_', '6'));
            ThrWaitAuthor(thr, 104, 0);
            break;
        case 104:
            Knw0RestoreActors();
            ThrSetReturnValue(thr, finish);
            control->practiceExpired = 0;
            ThrChangeSeq(thr, 125, 1);
            break;
        case 125:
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

#endif
#if defined(SHENMUE_EVENT_OVERLAY) && defined(KNW0_NATIVE_PRACTICE_TAIL)
int Knw0CaptureNoop(Thr *unused, int practice) {
    return 0;
}

void Knw0Success(void *data) {
    Thr *thr = data;
    int continuation = ThrGetUser(thr, 3);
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
            ThrChangeSeq(thr, 103, 1);
            break;
        case 101:
        case 102:
            break;
        case 103:
            if (control->conversationActive == 0) {
                Knw0ResetAuthorCharacters(work);
                Knw0QueueAuthor(SHEN_NAME4('A', 'U', '_', '4'));
            } else {
                Knw0ResetAuthorCharacters(work);
                Knw0QueueAuthor(SHEN_NAME4('A', 'U', '_', '4'));
            }
            ThrWaitAuthor(thr, 133, 0);
            break;
        case 133:
            Knw0RestoreActors();
            ThrSetReturnValue(thr, continuation);
            if (control->retained5a0) {
                Knw0ResetAuthorCharacters(work);
                Knw0QueueAuthor(SHEN_NAME4('A', 'U', '_', '6'));
            } else {
                Knw0ResetAuthorCharacters(work);
                Knw0QueueAuthor(SHEN_NAME4('A', 'U', '_', '6'));
            }
            ThrWaitAuthor(thr, 134, 0);
            break;
        case 134:
            Knw0RestoreActors();
            ThrWaitFrames(thr, 142, 1, 2);
            break;
        case 142:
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

int Knw0NeedsFacingReset(int practice) {
    int target = 0, difference;
    Vector3i rotation;
    if (practice >= 0 && (practice < 2 || practice == 9))
        target = knw0PlayerResetYaw;
    FTBL.GetScenarioCharacterEulerAngles(KNW0_RYO, &rotation, 0x40000000);
    difference = TrainingFacingDifference(target, rotation.y);
    if (difference < 0)
        difference = -difference;
    if (difference > 0x2aaa)
        return 1;
    return 0;
}

#endif
#if defined(SHENMUE_EVENT_OVERLAY) && defined(KNW0_NATIVE_RESET)
void Knw0ResetActors(int practice) {
    if (practice >= 0 && (practice < 2 || practice == 9)) {
        FTBL.EV_AT_SetPos(KNW0_RYO, 0x78000000, &knw0PlayerResetPosition);
        SetTrainingCharacterYaw(KNW0_RYO, knw0PlayerResetYaw);
        ClearTrainingMotionFlag(KNW0_RYO);
    }
    if (FTBL.GetMotionAnimationId(FTBL.scenFindMotionwork(KNW0_RYO), 0) != 306) {
        ClearTrainingMotionFlag(KNW0_RYO);
        FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(KNW0_RYO), 0, 0);
        FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(KNW0_RYO), 306, 0);
        ClearTrainingMotionFlag(KNW0_RYO);
        FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(KNW0_RYO), 69, 0, 0);
    }
    FTBL.EV_mtwkSetEnabled(FTBL.scenFindMotionwork(KNW0_RYO), 1);
    FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(KNW0_RYO), 69, 0, 0);
    FTBL.EV_AT_SetPos(KNW0_KNK, 0x78000000, &knw0TeacherResetPosition);
    SetTrainingCharacterYaw(KNW0_KNK, knw0TeacherResetYaw);
    ClearTrainingMotionFlag(KNW0_KNK);
    FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(KNW0_KNK), 0x1902, 0);
}

#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
#include "s2/areas/area_knw0.hpp"
#include "s2/author.hpp"
#include "s2/character.hpp"
#include "s2/event_runtime.hpp"
#include "s2/fight.hpp"
#include "s2/fight_stage.hpp"
#include "s2/motion_work.hpp"
#include "s2/npc.hpp"
#include "s2/pause.hpp"
#include "s2/save.hpp"
#include "s2/training_seqp.hpp"
#include "s2/ui.hpp"
namespace shenmue::s2::areas {
namespace {
const std::uint8_t knw0MoveLcd[194]{0x06, 0x20, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x04, 0x03, 0x87, 0x0f, 0x03, 0xf0, 0x06, 0x02, 0x49, 0x09, 0x02, 0x10, 0x05, 0x02,
    0x49, 0x09, 0x04, 0x08, 0x04, 0x81, 0x32, 0x09, 0x04, 0xc8, 0x3c, 0x41, 0x32, 0x79, 0xe9, 0x24, 0x20, 0x20, 0x84, 0x40, 0x29, 0x24, 0x20, 0x10, 0x84, 0x40,
    0x29, 0xe4, 0x20, 0x20, 0x84, 0x40, 0x28, 0x04, 0x3c, 0x41, 0x32, 0x79, 0xe8, 0x04, 0x04, 0x81, 0x32, 0x09, 0x09, 0xe4, 0x05, 0x02, 0x49, 0x09, 0x09, 0x24,
    0x06, 0x02, 0x49, 0x09, 0x09, 0x24, 0x04, 0x03, 0x87, 0x0f, 0x0f, 0x3c};

#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
void Knw0CaptureNoop() {
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)

} // namespace

#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
void Knw0ShowLcd(Knw0Work &work) {
    work.lcdBitmap = knw0MoveLcd;
    work.lcdFrames = 600;
    LcdmSelectMessage(1);
    LcdmInit(reinterpret_cast<std::uintptr_t>(work.lcdBitmap));
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
bool Knw0NeedsFacingReset(std::int32_t practice) {
    return TrainingNeedsFacingReset(practice);
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
void Knw0ResetActors(std::int32_t practice) {
    if (!(practice & ~9) && practice != 8) {
        EV_AT_SetPos(KNW0_RYO, EventTransformFlags::World | EventTransformFlags::AllAxes, KNW0_PLAYER_POSITION);
        SetTrainingCharacterYaw(KNW0_RYO, 32768);
        mtwkSetRegionFlag(scenFindMotionwork(KNW0_RYO), 71, 0, MotionRegion::LowerBody);
    }
    if (mtwkGetAnimationId(scenFindMotionwork(KNW0_RYO), MotionRegion::LowerBody) != 306) {
        mtwkSetRegionFlag(scenFindMotionwork(KNW0_RYO), 71, 0, MotionRegion::LowerBody);
        mtwkUpdateWithPosition(scenFindMotionwork(KNW0_RYO), nullptr, 0);
        mtwkRequestMotion(scenFindMotionwork(KNW0_RYO), 306, MotionRegion::LowerBody);
        mtwkSetRegionFlag(scenFindMotionwork(KNW0_RYO), 71, 0, MotionRegion::LowerBody);
        mtwkSetRegionFlag(scenFindMotionwork(KNW0_RYO), 69, 0, MotionRegion::LowerBody);
    }
    mtwkSetEnabled(scenFindMotionwork(KNW0_RYO), 1);
    mtwkSetRegionFlag(scenFindMotionwork(KNW0_RYO), 69, 0, MotionRegion::LowerBody);
    EV_AT_SetPos(KNW0_KNK, EventTransformFlags::World | EventTransformFlags::AllAxes, KNW0_TEACHER_POSITION);
    SetTrainingCharacterYaw(KNW0_KNK, 14563);
    mtwkSetRegionFlag(scenFindMotionwork(KNW0_KNK), 71, 0, MotionRegion::LowerBody);
    mtwkRequestMotion(scenFindMotionwork(KNW0_KNK), 0x1902, MotionRegion::LowerBody);
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
void Knw0CapturePractice(void *data) {
    CompiledSequenceWork &sequence = *static_cast<CompiledSequenceWork *>(data);
    Knw0Work &work = *static_cast<Knw0Work *>(sequence.event);
    const std::int64_t instruction = Knw0Value<std::int64_t>(data, 0x138), second = Knw0Value<std::int64_t>(data, 0x140);
    sequence.callbackFlag = 0;
    do {
        sequence.continueLoop = 0;
        switch (sequence.mode) {
        case 0:
            work.practiceReady = 0;
            mtwkUpdateWithPosition(scenFindMotionwork(KNW0_RYO), nullptr, 0);
            for (shen_name character : {KNW0_RYO, KNW0_DEKU}) {
                EV_SetCharaControllerFlags(character, NpcCharacterControllerFlags::ApplyGravity, NpcCharacterControllerState::Enabled);
                EV_SetCharaControllerFlags(character, 3, NpcCharacterControllerState::Enabled);
            }
            for (shen_name character : {KNW0_RYO, KNW0_KNK, KNW0_DEKU})
                mtwkSetEnabled(scenFindMotionwork(character), 1);
            mtwkSetRegionFlag(scenFindMotionwork(KNW0_RYO), 71, 0, MotionRegion::LowerBody);
            FinishLoading();
            CheckHelpIcon(1, 0, CheckHelpIconOp::Add);
            Knw0Advance(sequence, 100);
            break;
        case 100:
            Knw0Wait(sequence, 2, 101, 1);
            return;
        case 101: {
            const Vector3 dummy{.x = 335.399993896484375f, .y = 127, .z = 270.100006103515625f};
            EV_AT_SetPos(KNW0_DEKU, EventTransformFlags::AllAxes, dummy);
            vfSetMoveInstructionConfiguration(
                KNW0_RYO, KNW0_KNK, static_cast<std::int16_t>(instruction), static_cast<std::int16_t>(second), reinterpret_cast<std::byte *>(work.results));
            Vector3 target;
            EV_GetCharaPosition(KNW0_RYO, 5, &target, EventTransformFlags::World);
            mtwkUpdateWithPosition(scenFindMotionwork(KNW0_KNK), &target, 0);
            CompiledSequenceWork *child = Knw0Child(sequence, TrainingAttackSequence, SHEN_NAME(BATT), 0);
            Knw0Value(child, 0x138, KNW0_RYO);
            Knw0Value(child, 0x140, KNW0_DEKU);
            Knw0Value(child, 0x148, std::int32_t{0});
            Knw0Value(child, 0x150, std::int32_t{1});
            Knw0Value(child, 0x158, static_cast<const void *>("KNW0"));
            Knw0Wait(sequence, 2, 102, 10);
            break;
        }
        case 102:
            if (work.results[0].status != 2)
                return;
            work.fightSuspended = 1;
            SuspendFight();
            mtwkSetRequestedRootMode(scenFindMotionwork(KNW0_RYO), 1);
            Knw0Advance(sequence, 104);
            break;
        case 103:
            if (!IsFightActive())
                Knw0Advance(sequence, 104);
            else {
                work.fightSuspended = 1;
                SuspendFight();
                mtwkSetRequestedRootMode(scenFindMotionwork(KNW0_RYO), 1);
            }
            break;
        case 104:
            sequence.waitChildIndex = 0;
            Knw0Wait(sequence, 10, 105);
            return;
        case 105:
            Knw0CaptureNoop();
            CheckHelpIcon(1, 1, CheckHelpIconOp::Remove);
            for (shen_name character : {KNW0_RYO, KNW0_DEKU}) {
                EV_SetCharaControllerFlags(character, NpcCharacterControllerFlags::ApplyGravity, NpcCharacterControllerState::Disabled);
                EV_SetCharaControllerFlags(character, 3, NpcCharacterControllerState::Disabled);
            }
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
void Knw0ExitPractice(void *data) {
    CompiledSequenceWork &sequence = *static_cast<CompiledSequenceWork *>(data);
    Knw0Work &work = *static_cast<Knw0Work *>(sequence.event);
    const std::int64_t retry = Knw0Value<std::int64_t>(data, 0x140), finish = Knw0Value<std::int64_t>(data, 0x150);
    sequence.callbackFlag = 0;
    do {
        sequence.continueLoop = 0;
        switch (sequence.mode) {
        case 0:
            Knw0Advance(sequence, 100);
            break;
        case 100:
            mtwkRequestMotion(scenFindMotionwork(KNW0_KNK), 0x1902, MotionRegion::LowerBody);
            if (work.practiceExpired)
                Knw0Advance(sequence, 101);
            else if (work.practiceWarning)
                Knw0Advance(sequence, 105);
            else {
                sequence.reserved88 = static_cast<std::uint32_t>(retry);
                sequence.reserved1a0 = 1;
                Knw0Advance(sequence, 125);
            }
            break;
        case 101:
            work.conversationActive = 1;
            Knw0QueueAuthor(SHEN_NAME(AU_5));
            Knw0Wait(sequence, 13, 103, 5, 0);
            break;
        case 103:
            Knw0RestoreActors();
            Knw0QueueAuthor(SHEN_NAME(AU_6));
            Knw0Wait(sequence, 13, 104, 5, 0);
            break;
        case 104:
            Knw0RestoreActors();
            sequence.reserved88 = static_cast<std::uint32_t>(finish);
            sequence.reserved1a0 = 1;
            work.practiceExpired = 0;
            Knw0Advance(sequence, 125);
            break;
        case 125:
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
void Knw0Success(void *data) {
    CompiledSequenceWork &sequence = *static_cast<CompiledSequenceWork *>(data);
    const std::int64_t success = Knw0Value<std::int64_t>(data, 0x150);
    sequence.callbackFlag = 0;
    do {
        sequence.continueLoop = 0;
        switch (sequence.mode) {
        case 0:
            Knw0Advance(sequence, 100);
            break;
        case 100:
            Knw0Advance(sequence, 103);
            break;
        case 101:
        case 102:
            return;
        case 103:
            Knw0QueueAuthor(SHEN_NAME(AU_4));
            Knw0Wait(sequence, 13, 133, 5, 0);
            break;
        case 133:
            Knw0RestoreActors();
            sequence.reserved88 = static_cast<std::uint32_t>(success);
            sequence.reserved1a0 = 1;
            Knw0QueueAuthor(SHEN_NAME(AU_6));
            Knw0Wait(sequence, 13, 134, 5, 0);
            break;
        case 134:
            Knw0RestoreActors();
            Knw0Wait(sequence, 2, 142, 2);
            break;
        case 142:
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

} // namespace shenmue::s2::areas

#endif
