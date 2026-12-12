#if !defined(SHENMUE_EVENT_OVERLAY)
#include "s2/areas/bkw0_sequence.hpp"
#include "s2/areas/bkw0_tables.hpp"
#include "s2/areas/area_arbt.hpp"
#include "s2/character.hpp"
#include "s2/event_runtime.hpp"
#include "s2/fight.hpp"
#include "s2/fight_stage.hpp"
#include "s2/motion_work.hpp"
#include "s2/npc.hpp"
#include "s2/pause.hpp"
#include "s2/training_seqp.hpp"
#include "s2/ui.hpp"
namespace shenmue::s2::areas {
namespace {
inline constexpr std::uint32_t BKW0_FIGHT_PACKAGE[]{SHEN_NAME(BKW0), 0, 0, 0, 14, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
void Bkw0PracticeNullsub() {
}
} // namespace
#endif
#if !defined(SHENMUE_EVENT_OVERLAY) || defined(BKW0_START)
void Bkw0InitializeTrainingSequence(void *data) {
#if defined(SHENMUE_EVENT_OVERLAY)
    Thr *thr = data;
    shen_name ryo;
    float reflector[] = {1, .5f, .5f, .5f};
    FTBL.EV_DisableCharacterDisplay(BKW0_RYO);
    FTBL.EV_EnableCharacterDisplay(BKW0_LKN);
    FTBL.EV_DisableCharacterDisplay(BKW0_DEKU);
    FTBL.EV_AT_SetPos(BKW0_BASE, 0x78000000, &bkw0BasePosition);
    FTBL.EV_AT_SetAngY_0(BKW0_BASE, 0x78000000, &bkw0BaseRotation, 0);
    DisableTrainingAlpha(BKW0_RYO);
    DisableTrainingAlpha(BKW0_LKN);
    ryo = BKW0_RYO;
    SHENMUE_EVENT_OPAQUE(ryo);
    FTBL.EV_SetCharaControllerFlags(ryo, 2, 0);
    FTBL.EV_SetCharaControllerFlags(ryo, 3, 0);
    SHENMUE_EVENT_BOUNDARY();
    FTBL.EV_SetCharaControllerFlags(BKW0_LKN, 2, 0);
    FTBL.EV_SetCharaControllerFlags(BKW0_LKN, 3, 0);
    FTBL.EV_SetCharaControllerFlags(BKW0_DEKU, 2, 0);
    FTBL.EV_SetCharaControllerFlags(BKW0_DEKU, 3, 0);
    FTBL.EV_SetCharaControllerFlags(BKW0_BKN, 2, 0);
    FTBL.EV_SetCharaControllerFlags(BKW0_BKN, 3, 0);
    SHENMUE_EVENT_BOUNDARY();
    FTBL.EV_SetCharaControllerFlags(BKW0_RYO, 1, 0);
    FTBL.EV_SetCharaControllerFlags(BKW0_LKN, 1, 0);
    FTBL.SetScenarioCharacterDrawControl(BKW0_RYO, 1, 1, 0);
    FTBL.SetScenarioCharacterDrawControl(BKW0_LKN, 1, 1, 0);
    FTBL.SetScenarioCharacterDrawControl(BKW0_BKN, 1, 1, 0);
    FTBL.EV_mtwkSetEnabled(FTBL.scenFindMotionwork(BKW0_RYO), 1);
    FTBL.EV_mtwkSetEnabled(FTBL.scenFindMotionwork(BKW0_LKN), 0);
    FTBL.EV_mtwkSetEnabled(FTBL.scenFindMotionwork(BKW0_BKN), 1);
    FTBL.mtwkSetSpeed(FTBL.scenFindMotionwork(BKW0_RYO), 1, 0);
    FTBL.mtwkSetSpeed(FTBL.scenFindMotionwork(BKW0_LKN), 1, 0);
    FTBL.mtwkSetSpeed(FTBL.scenFindMotionwork(BKW0_BKN), 1, 0);
    FTBL.mtwkSetRequestedRootMode(FTBL.scenFindMotionwork(BKW0_RYO), 1);
    FTBL.mtwkSetRequestedRootMode(FTBL.scenFindMotionwork(BKW0_LKN), 1);
    FTBL.mtwkSetRequestedRootMode(FTBL.scenFindMotionwork(BKW0_BKN), 1);
    FTBL.SetScenarioReflectorBoardValues(BKW0_RYO, reflector);
    FTBL.SetScenarioReflectorBoardValues(BKW0_LKN, reflector);
    FTBL.SetScenarioReflectorBoardValues(BKW0_BKN, reflector);
    FTBL.SetRefBoardParamsForCharaById(BKW0_RYO, 1);
    FTBL.SetRefBoardParamsForCharaById(BKW0_LKN, 1);
    FTBL.SetRefBoardParamsForCharaById(BKW0_BKN, 1);
    FTBL.EV_AT_SetPos(BKW0_RYO, 0x78000000, &bkw0InitialPlayerPosition);
    SetTrainingCharacterYaw(BKW0_RYO, bkw0InitialPlayerYaw);
    ClearTrainingMotionFlag(BKW0_RYO);
    FTBL.EV_AT_SetPos(BKW0_LKN, 0x78000000, &bkw0InitialOpponentPosition);
    SetTrainingCharacterYaw(BKW0_LKN, bkw0InitialOpponentYaw);
    ClearTrainingMotionFlag(BKW0_LKN);
    FTBL.GetNpcBatchCountOverride(30);
    Bkw0PlaceCrowd();
    Bkw0TrainCrowd(0, 1);
    ThrSignalParent(thr, 1);
    ThrKillOwn(thr);
#else
    CompiledSequenceWork &sequence = *static_cast<CompiledSequenceWork *>(data);
    const Vector4 reflector{1, .5f, .5f, .5f};
    EV_DisableCharacterDisplay(BKW0_RYO);
    EV_EnableCharacterDisplay(BKW0_LKN);
    EV_DisableCharacterDisplay(BKW0_DEKU);
    EV_AT_SetPos(BKW0_BASE, EventTransformFlags::World | EventTransformFlags::AllAxes, bkw0BasePosition);
    EV_AT_SetAngY(BKW0_BASE, EventTransformFlags::World | EventTransformFlags::AllAxes, bkw0BaseRotation);
    EV_SetCharacterAlphaEnabled(BKW0_RYO, false);
    EV_SetCharacterAlphaEnabled(BKW0_LKN, false);
    for (shen_name character : {BKW0_RYO, BKW0_LKN, BKW0_DEKU, BKW0_BKN}) {
        EV_SetCharaControllerFlags(character, 1, NpcCharacterControllerState::Disabled);
        EV_SetCharaControllerFlags(character, 3, NpcCharacterControllerState::Disabled);
    }
    EV_SetCharaControllerFlags(BKW0_RYO, 2, NpcCharacterControllerState::Disabled);
    EV_SetCharaControllerFlags(BKW0_LKN, 2, NpcCharacterControllerState::Disabled);
    for (shen_name character : {BKW0_RYO, BKW0_LKN, BKW0_BKN})
        SetScenarioCharacterDrawControl(character, 1, 1);
    mtwkSetEnabled(scenFindMotionwork(BKW0_RYO), 1);
    mtwkSetEnabled(scenFindMotionwork(BKW0_LKN), 0);
    mtwkSetEnabled(scenFindMotionwork(BKW0_BKN), 1);
    for (shen_name character : {BKW0_RYO, BKW0_LKN, BKW0_BKN})
        mtwkSetSpeed(scenFindMotionwork(character), 1, MotionRegion::LowerBody);
    for (shen_name character : {BKW0_RYO, BKW0_LKN, BKW0_BKN})
        mtwkSetRequestedRootMode(scenFindMotionwork(character), 1);
    for (shen_name character : {BKW0_RYO, BKW0_LKN, BKW0_BKN})
        SetScenarioReflectorBoardValues(character, &reflector);
    for (shen_name character : {BKW0_RYO, BKW0_LKN, BKW0_BKN})
        EV_SetRefBoardParamsFor(character, 1);
    const Vector3i ryoRotation{0, 32768, 0};
    EV_AT_SetPos(BKW0_RYO, EventTransformFlags::World | EventTransformFlags::AllAxes, BKW0_RYO_INITIAL_POSITION);
    EV_AT_SetAngY(BKW0_RYO, EventTransformFlags::World | EventTransformFlags::AllAxes, ryoRotation);
    mtwkSetRegionFlag(scenFindMotionwork(BKW0_RYO), 71, 0, MotionRegion::LowerBody);
    EV_AT_SetPos(BKW0_LKN, EventTransformFlags::World | EventTransformFlags::AllAxes, BKW0_LKN_POSITION);
    const Vector3i lknRotation{0, arbtCameraRotation.yaw, 0};
    EV_AT_SetAngY(BKW0_LKN, EventTransformFlags::World | EventTransformFlags::AllAxes, lknRotation);
    mtwkSetRegionFlag(scenFindMotionwork(BKW0_LKN), 71, 0, MotionRegion::LowerBody);
    GetNpcBatchCountOverride(30);
    Bkw0PlaceCrowd();
    Bkw0TrainCrowd(0, 1);
    Bkw0Complete(sequence);
#endif
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY) || defined(BKW0_PRACTICE)
#if defined(SHENMUE_EVENT_OVERLAY)
void Bkw0ResetActors(int practice) {
    switch (practice) {
    case 0:
    case 1:
    case 9:
        FTBL.EV_AT_SetPos(BKW0_RYO, 0x78000000, &bkw0ThrowPlayerPosition);
        SetTrainingCharacterYaw(BKW0_RYO, bkw0ThrowPlayerYaw);
        ClearTrainingMotionFlag(BKW0_RYO);
        break;
    }
    if (FTBL.GetMotionAnimationId(FTBL.scenFindMotionwork(BKW0_RYO), 0) != 306) {
        ClearTrainingMotionFlag(BKW0_RYO);
        FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(BKW0_RYO), 0, 0);
        FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(BKW0_RYO), 306, 0);
        ClearTrainingMotionFlag(BKW0_RYO);
        FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(BKW0_RYO), 69, 0, 0);
    }
    FTBL.EV_mtwkSetEnabled(FTBL.scenFindMotionwork(BKW0_RYO), 1);
    FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(BKW0_RYO), 69, 0, 0);
    FTBL.EV_AT_SetPos(BKW0_LKN, 0x78000000, &bkw0ThrowOpponentPosition);
    SetTrainingCharacterYaw(BKW0_LKN, bkw0ThrowOpponentYaw);
    ClearTrainingMotionFlag(BKW0_LKN);
    FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(BKW0_LKN), 3686, 0);
    FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(BKW0_LKN), 69, 0, 0);
}
#else
void Bkw0ResetActors(std::int32_t practice) {
    if (!(practice & ~9) && practice != 8) {
        EV_AT_SetPos(BKW0_RYO, EventTransformFlags::World | EventTransformFlags::AllAxes, BKW0_RYO_POSITION);
        const Vector3i rotation{0, 32768, 0};
        EV_AT_SetAngY(BKW0_RYO, EventTransformFlags::World | EventTransformFlags::AllAxes, rotation);
        mtwkSetRegionFlag(scenFindMotionwork(BKW0_RYO), 71, 0, MotionRegion::LowerBody);
    }
    if (mtwkGetAnimationId(scenFindMotionwork(BKW0_RYO), MotionRegion::LowerBody) != 306) {
        mtwkSetRegionFlag(scenFindMotionwork(BKW0_RYO), 71, 0, MotionRegion::LowerBody);
        mtwkUpdateWithPosition(scenFindMotionwork(BKW0_RYO), nullptr, 0);
        mtwkRequestMotion(scenFindMotionwork(BKW0_RYO), 306, MotionRegion::LowerBody);
        mtwkSetRegionFlag(scenFindMotionwork(BKW0_RYO), 71, 0, MotionRegion::LowerBody);
        mtwkSetRegionFlag(scenFindMotionwork(BKW0_RYO), 69, 0, MotionRegion::LowerBody);
    }
    mtwkSetEnabled(scenFindMotionwork(BKW0_RYO), 1);
    mtwkSetRegionFlag(scenFindMotionwork(BKW0_RYO), 69, 0, MotionRegion::LowerBody);
    EV_AT_SetPos(BKW0_LKN, EventTransformFlags::World | EventTransformFlags::AllAxes, BKW0_LKN_POSITION);
    Bkw0ResetPracticeOpponentAngle();
    mtwkSetRegionFlag(scenFindMotionwork(BKW0_LKN), 71, 0, MotionRegion::LowerBody);
    mtwkRequestMotion(scenFindMotionwork(BKW0_LKN), 3686, MotionRegion::LowerBody);
    mtwkSetRegionFlag(scenFindMotionwork(BKW0_LKN), 69, 0, MotionRegion::LowerBody);
}
#endif
#endif
#if !defined(SHENMUE_EVENT_OVERLAY) || defined(BKW0_CAPTURE)
void Bkw0PracticeSequence(void *data) {
#if defined(SHENMUE_EVENT_OVERLAY)
    Thr *thr = data, *child;
    Bkw0Work *work = ThrGetWork(thr);
    unsigned short instruction = ThrGetUser(thr, 0), second = ThrGetUser(thr, 1);
    Vector3 position;
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            work->practiceReady = 0;
            FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(BKW0_RYO), 0, 0);
            FTBL.EV_SetCharaControllerFlags(BKW0_RYO, 2, 0);
            FTBL.EV_SetCharaControllerFlags(BKW0_RYO, 3, 0);
            FTBL.EV_SetCharaControllerFlags(work->opponent, 2, 0);
            FTBL.EV_SetCharaControllerFlags(work->opponent, 3, 0);
            SHENMUE_EVENT_BOUNDARY();
            FTBL.EV_mtwkSetEnabled(FTBL.scenFindMotionwork(BKW0_RYO), 1);
            FTBL.EV_mtwkSetEnabled(FTBL.scenFindMotionwork(BKW0_LKN), 1);
            FTBL.EV_mtwkSetEnabled(FTBL.scenFindMotionwork(work->opponent), 1);
            ClearTrainingMotionFlag(BKW0_RYO);
            FTBL.EV_AT_SetPos(BKW0_RYO, 0x78000000, &bkw0ThrowPlayerPosition);
            SetTrainingCharacterYaw(BKW0_RYO, bkw0ThrowPlayerYaw);
            ClearTrainingMotionFlag(BKW0_RYO);
            FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(BKW0_RYO), 69, 0, 0);
            FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(BKW0_RYO), 306, 0);
            FTBL.EV_AT_SetPos(BKW0_LKN, 0x78000000, &bkw0ThrowOpponentPosition);
            SetTrainingCharacterYaw(BKW0_LKN, bkw0ThrowOpponentYaw);
            ClearTrainingMotionFlag(BKW0_LKN);
            FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(BKW0_LKN), 3686, 0);
            FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(BKW0_LKN), 69, 2, 0);
            if (FTBL.GetMotionAnimationId(FTBL.scenFindMotionwork(BKW0_BKN), 0) == 7942)
                FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(BKW0_BKN), 7939, 0);
            FTBL.FinishLoading();
            FTBL.CheckHelpIcon(1, 0, 1);
            ThrChangeSeq(thr, 100, 1);
            break;
#else
    CompiledSequenceWork &sequence = *static_cast<CompiledSequenceWork *>(data);
    Bkw0Work &work = *static_cast<Bkw0Work *>(sequence.event);
    const std::int32_t instruction = Bkw0SequenceValue<std::int32_t>(sequence, 0x138), second = Bkw0SequenceValue<std::int32_t>(sequence, 0x140);
    sequence.callbackFlag = 0;
    do {
        sequence.continueLoop = 0;
        switch (sequence.mode) {
        case 0: {
            work.practiceReady = 0;
            mtwkUpdateWithPosition(scenFindMotionwork(BKW0_RYO), nullptr, 0);
            for (shen_name character : {BKW0_RYO, work.opponent}) {
                EV_SetCharaControllerFlags(character, 1, NpcCharacterControllerState::Disabled);
                EV_SetCharaControllerFlags(character, 3, NpcCharacterControllerState::Disabled);
            }
            mtwkSetEnabled(scenFindMotionwork(BKW0_RYO), 1);
            mtwkSetEnabled(scenFindMotionwork(BKW0_LKN), 1);
            mtwkSetEnabled(scenFindMotionwork(work.opponent), 1);
            mtwkSetRegionFlag(scenFindMotionwork(BKW0_RYO), 71, 0, MotionRegion::LowerBody);
            EV_AT_SetPos(BKW0_RYO, EventTransformFlags::World | EventTransformFlags::AllAxes, BKW0_RYO_POSITION);
            const Vector3i rotation{0, 32768, 0};
            EV_AT_SetAngY(BKW0_RYO, EventTransformFlags::World | EventTransformFlags::AllAxes, rotation);
            mtwkSetRegionFlag(scenFindMotionwork(BKW0_RYO), 71, 0, MotionRegion::LowerBody);
            mtwkSetRegionFlag(scenFindMotionwork(BKW0_RYO), 69, 0, MotionRegion::LowerBody);
            mtwkRequestMotion(scenFindMotionwork(BKW0_RYO), 306, MotionRegion::LowerBody);
            EV_AT_SetPos(BKW0_LKN, EventTransformFlags::World | EventTransformFlags::AllAxes, BKW0_LKN_POSITION);
            Bkw0ResetPracticeOpponentAngle();
            mtwkSetRegionFlag(scenFindMotionwork(BKW0_LKN), 71, 0, MotionRegion::LowerBody);
            mtwkRequestMotion(scenFindMotionwork(BKW0_LKN), 3686, MotionRegion::LowerBody);
            mtwkSetRegionFlag(scenFindMotionwork(BKW0_LKN), 69, 2, MotionRegion::LowerBody);
            if (mtwkGetAnimationId(scenFindMotionwork(BKW0_BKN), MotionRegion::LowerBody) == 7942)
                mtwkRequestMotion(scenFindMotionwork(BKW0_BKN), 7939, MotionRegion::LowerBody);
            FinishLoading();
            CheckHelpIcon(1, 0, CheckHelpIconOp::Add);
            Bkw0Advance(sequence, 100);
            break;
        }
#endif
        case 100:
#if defined(SHENMUE_EVENT_OVERLAY)
            ThrWaitFrames(thr, 101, 1, 1);
            break;
        case 101:
            FTBL.EV_AT_SetPos(work->opponent, 0x38000000, &bkw0ThrowOpponentPosition);
            FTBL.vfSetMoveInstructionConfiguration(BKW0_RYO, BKW0_LKN, (short)instruction, (short)second, &work->currentResult);
            FTBL.GetCharaPosition(BKW0_RYO, 5, &position, 0x40000000);
            FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(BKW0_BKN), &position, 0);
            child = ThrMakeChild(thr, Bkw0LookSequence, SHEN_NAME4('T', 'R', 'T', 'S'), work, 1);
            ThrSetUser(child, 0, BKW0_BKN);
            ThrSetUser(child, 1, BKW0_RYO);
            child = ThrMakeChild(thr, TrainingAttackSequence, SHEN_NAME4('B', 'A', 'T', 'T'), work, 0);
            ThrSetUser(child, 0, BKW0_RYO);
            ThrSetUser(child, 1, BKW0_LKN);
            ThrSetUserName(child, 2, 0);
            ThrSetUserName(child, 3, 32);
            ThrSetUserLong(child, 4, (long)bkw0FightPackage);
            ThrWaitFrames(thr, 102, 1, 10);
            break;
#else
            Bkw0Wait(sequence, 2, 101, 1);
            break;
        case 101: {
            EV_AT_SetPos(work.opponent, EventTransformFlags::AllAxes, BKW0_LKN_POSITION);
            vfSetMoveInstructionConfiguration(BKW0_RYO, BKW0_LKN, static_cast<std::int16_t>(instruction), static_cast<std::int16_t>(second), work.fightResults);
            Vector3 position;
            EV_GetCharaPosition(BKW0_RYO, 5, &position, EventTransformFlags::World);
            mtwkUpdateWithPosition(scenFindMotionwork(BKW0_BKN), &position, 0);
            CompiledSequenceWork *look = Bkw0Child(sequence, Bkw0LookSequence, BKW0_LOOK, 1);
            Bkw0SequenceValue(*look, 0x138, BKW0_BKN);
            Bkw0SequenceValue(*look, 0x140, BKW0_RYO);
            CompiledSequenceWork *attack = Bkw0Child(sequence, TrainingAttackSequence, BKW0_ATTACK, 0);
            Bkw0SequenceValue(*attack, 0x138, BKW0_RYO);
            Bkw0SequenceValue(*attack, 0x140, BKW0_LKN);
            Bkw0SequenceValue(*attack, 0x148, std::int32_t{0});
            Bkw0SequenceValue(*attack, 0x150, std::int32_t{32});
            Bkw0SequenceValue(*attack, 0x158, static_cast<const void *>(BKW0_FIGHT_PACKAGE));
            Bkw0Wait(sequence, 2, 102, 10);
            break;
        }
#endif
        case 102:
#if defined(SHENMUE_EVENT_OVERLAY)
            if (work->currentResult.status == 2) {
                TrainingSuspendFight((TrainingWork *)work, BKW0_RYO, work->opponent);
                ThrChangeSeq(thr, 104, 1);
            }
#else
            if (work.fightResults[0] != std::byte{2})
                return;
            work.fightSuspended = 1;
            SuspendFight();
            mtwkSetRequestedRootMode(scenFindMotionwork(BKW0_RYO), 1);
            Bkw0Advance(sequence, 104);
#endif
            break;
        case 103:
#if defined(SHENMUE_EVENT_OVERLAY)
            if (!FTBL.IsFightActive())
                ThrChangeSeq(thr, 104, 1);
            else
                TrainingSuspendFight((TrainingWork *)work, BKW0_RYO, work->opponent);
#else
            if (IsFightActive())
                Bkw0Advance(sequence, 104);
            else {
                work.fightSuspended = 1;
                SuspendFight();
                mtwkSetRequestedRootMode(scenFindMotionwork(BKW0_RYO), 1);
            }
#endif
            break;
        case 104:
#if defined(SHENMUE_EVENT_OVERLAY)
            ThrWaitChildExit(thr, 105, 1, 0);
#else
            sequence.waitChildIndex = 0;
            Bkw0Wait(sequence, 10, 105);
#endif
            break;
        case 105:
#if defined(SHENMUE_EVENT_OVERLAY)
            FTBL.SetLoadingBusy();
            FTBL.CheckHelpIcon(1, 1, 2);
            FTBL.EV_SetCharaControllerFlags(BKW0_RYO, 2, 0);
            FTBL.EV_SetCharaControllerFlags(BKW0_RYO, 3, 0);
            FTBL.EV_SetCharaControllerFlags(work->opponent, 2, 0);
            FTBL.EV_SetCharaControllerFlags(work->opponent, 3, 0);
            if (ThrGetChildTask(thr, 1))
                ThrKillChild(thr, SHEN_NAME4('T', 'R', 'T', 'S'), 1);
            FTBL.DebugLogToFileRemoved(" stat %d:result %d:cause %d:m_line %d:pad %x:flags %x\n", work->currentResult.status, work->currentResult.phase,
                work->currentResult.error, work->currentResult.steps, work->currentResult.detail, (unsigned char)work->currentResult.flags);
            ThrSignalParent(thr, 1);
            ThrKillOwn(thr);
            break;
#else
            Bkw0PracticeNullsub();
            CheckHelpIcon(1, 1, CheckHelpIconOp::Remove);
            for (shen_name character : {BKW0_RYO, work.opponent}) {
                EV_SetCharaControllerFlags(character, 1, NpcCharacterControllerState::Disabled);
                EV_SetCharaControllerFlags(character, 3, NpcCharacterControllerState::Disabled);
            }
            Bkw0KillSequence(sequence.children[1]);
            Bkw0Complete(sequence);
            return;
#endif
        default:
#if defined(SHENMUE_EVENT_OVERLAY)
            ThrProcess(thr);
            break;
        }
        ThrEndStep(thr);
    } while (ThrIsContinue(thr));
#else
            UpdateCompiledSequenceWait(&sequence);
            break;
        }
    } while (sequence.continueLoop);
#endif
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
} // namespace shenmue::s2::areas
#endif
