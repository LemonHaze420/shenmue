#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/areas/bkw0_event_dc.h"
#else
#include "s2/areas/bkw0_sequence.hpp"
#include "s2/areas/bkw0_tables.hpp"
#include "s2/camera.hpp"
#include "s2/character.hpp"
#include "s2/conversation.hpp"
#include "s2/event_runtime.hpp"
#include "s2/model_component.hpp"
#include "s2/motion_work.hpp"
#include "s2/npc.hpp"
#include "s2/npc_package.hpp"
#include "s2/screen_film.hpp"
namespace shenmue::s2::areas {
#endif
void Bkw0BowSequence(void *data) {
#if defined(SHENMUE_EVENT_OVERLAY)
    Thr *thr = data;
    Bkw0Work *work = ThrGetWork(thr);
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
#else
    CompiledSequenceWork &sequence = *static_cast<CompiledSequenceWork *>(data);
    Bkw0Work &work = *static_cast<Bkw0Work *>(sequence.event);
    sequence.callbackFlag = 0;
    do {
        sequence.continueLoop = 0;
        switch (sequence.mode) {
#endif
        case 0:
#if defined(SHENMUE_EVENT_OVERLAY)
            FTBL.AT_SetLocalBaseChara(BKW0_BASE, -1);
            FTBL.AT_SetLocalBaseChara(BKW0_RYO, BKW0_BASE);
            FTBL.AT_SetLocalBaseChara(BKW0_MYS, BKW0_BASE);
            FTBL.EV_AT_SetPos(BKW0_BASE, 0x78000000, &bkw0BowBasePosition);
            FTBL.EV_AT_SetAngY_0(BKW0_BASE, 0x78000000, &bkw0BowBaseRotation, 0);
            FTBL.EV_EnableCharacterDisplay(BKW0_RYO);
            FTBL.EV_EnableCharacterDisplay(BKW0_MYS);
            FTBL.EV_SetCharaControllerFlags(BKW0_RYO, 2, 0);
            FTBL.EV_SetCharaControllerFlags(BKW0_RYO, 3, 0);
            FTBL.EV_SetCharaControllerFlags(BKW0_MYS, 2, 0);
            FTBL.EV_SetCharaControllerFlags(BKW0_MYS, 3, 0);
            FTBL.EV_SetCharaControllerFlags(BKW0_RYO, 1, 0);
            FTBL.EV_SetCharaControllerFlags(BKW0_MYS, 1, 0);
            DisableTrainingAlpha(BKW0_RYO);
            DisableTrainingAlpha(BKW0_MYS);
            FTBL.EV_mtwkSetEnabled(FTBL.scenFindMotionwork(BKW0_RYO), 1);
            FTBL.EV_mtwkSetEnabled(FTBL.scenFindMotionwork(BKW0_MYS), 1);
            FTBL.mtwkSetSpeed(FTBL.scenFindMotionwork(BKW0_RYO), 1, 0);
            FTBL.mtwkSetSpeed(FTBL.scenFindMotionwork(BKW0_MYS), 1, 0);
            Bkw0PlaceCrowd();
            Bkw0TrainCrowd(work->selector, 1);
            FTBL.SetRefBoardParamsForCharaById(BKW0_RYO, 1);
            FTBL.SetRefBoardParamsForCharaById(BKW0_MYS, 1);
            ThrChangeSeq(thr, 100, 1);
            break;
#else
            AT_SetLocalBaseChara(BKW0_BASE, EVENT_CHARACTER_INVALID);
            AT_SetLocalBaseChara(BKW0_RYO, BKW0_BASE);
            AT_SetLocalBaseChara(BKW0_MYS, BKW0_BASE);
            EV_AT_SetPos(BKW0_BASE, EventTransformFlags::World | EventTransformFlags::AllAxes, BKW0_BOW_BASE_POSITION);
            EV_AT_SetAngY(BKW0_BASE, EventTransformFlags::World | EventTransformFlags::AllAxes, BKW0_BOW_BASE_ROTATION);
            EV_EnableCharacterDisplay(BKW0_RYO);
            EV_EnableCharacterDisplay(BKW0_MYS);
            for (shen_name character : {BKW0_RYO, BKW0_MYS}) {
                EV_SetCharaControllerFlags(character, 1, NpcCharacterControllerState::Disabled);
                EV_SetCharaControllerFlags(character, 3, NpcCharacterControllerState::Disabled);
            }
            EV_SetCharaControllerFlags(BKW0_RYO, 2, NpcCharacterControllerState::Disabled);
            EV_SetCharaControllerFlags(BKW0_MYS, 2, NpcCharacterControllerState::Disabled);
            EV_SetCharacterAlphaEnabled(BKW0_RYO, false);
            EV_SetCharacterAlphaEnabled(BKW0_MYS, false);
            mtwkSetEnabled(scenFindMotionwork(BKW0_RYO), 1);
            mtwkSetEnabled(scenFindMotionwork(BKW0_MYS), 1);
            mtwkSetSpeed(scenFindMotionwork(BKW0_RYO), 1, MotionRegion::LowerBody);
            mtwkSetSpeed(scenFindMotionwork(BKW0_MYS), 1, MotionRegion::LowerBody);
            Bkw0PlaceCrowd();
            Bkw0TrainCrowd(work.selector, 1);
            EV_SetRefBoardParamsFor(BKW0_RYO, 1);
            EV_SetRefBoardParamsFor(BKW0_MYS, 1);
            Bkw0Advance(sequence, 100);
            break;
#endif
        case 100:
#if defined(SHENMUE_EVENT_OVERLAY)
            FTBL.EV_AT_SetPos(BKW0_RYO, 0x38000000, &bkw0BowPlayerPosition);
            FTBL.EV_AT_SetPos(BKW0_MYS, 0x38000000, &bkw0BowWomanPosition);
            FTBL.EV_AT_SetAngY_0(BKW0_RYO, 0x38000000, &bkw0BowPlayerRotation, 0);
            FTBL.EV_AT_SetAngY_0(BKW0_MYS, 0x38000000, &bkw0BowWomanRotation, 0);
            FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(BKW0_RYO), 7954, 0);
            FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(BKW0_MYS), 7955, 0);
            FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(BKW0_RYO), 71, 0, 0);
            FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(BKW0_MYS), 71, 0, 0);
            TrainingSetLookCamera((TrainingWork *)work, 9050, BKW0_BASE);
            work->frames = 0;
            FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
            ThrChangeSeq(thr, 103, 1);
            break;
#else
            EV_AT_SetPos(BKW0_RYO, EventTransformFlags::AllAxes, bkw0BowRyoPosition);
            EV_AT_SetPos(BKW0_MYS, EventTransformFlags::AllAxes, BKW0_BOW_MYS_POSITION);
            EV_AT_SetAngY(BKW0_RYO, EventTransformFlags::AllAxes, bkw0BowRyoRotation);
            EV_AT_SetAngY(BKW0_MYS, EventTransformFlags::AllAxes, bkw0BowMysRotation);
            mtwkRequestMotion(scenFindMotionwork(BKW0_RYO), 7954, MotionRegion::LowerBody);
            mtwkRequestMotion(scenFindMotionwork(BKW0_MYS), 7955, MotionRegion::LowerBody);
            mtwkSetRegionFlag(scenFindMotionwork(BKW0_RYO), 71, 0, MotionRegion::LowerBody);
            mtwkSetRegionFlag(scenFindMotionwork(BKW0_MYS), 71, 0, MotionRegion::LowerBody);
            work.camera = 9050;
            EVS_LoopCamera(9050, BKW0_BASE, BKW0_BASE);
            work.frames = 0;
            SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
            Bkw0Advance(sequence, 103);
            break;
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
#define NpcWait FTBL.NpcWait
#define CountNpcLiveStreams FTBL.CountNpcLiveStreams
#define SetScreenFilmFade FTBL.SetScreenFilmFade
#define EV_PlayDialogue FTBL.EV_PlayDialogue
#define hmdlSetFlagsFor FTBL.hmdlSetFlagsFor
#define ctrlGetScenarioChara FTBL.ctrlGetCharaByName
#define Bkw0Advance(sequence, next) ThrChangeSeq(thr, next, 1)
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
#define BKW0_FRAMES work->frames
#else
#define BKW0_FRAMES work.frames
#endif
        case 101:
            if (!NpcWait() && BKW0_FRAMES <= 60)
                break;
            BKW0_FRAMES = 0;
            Bkw0Advance(sequence, 102);
            break;
        case 102:
            if (NpcWait() && CountNpcLiveStreams() < 5 && BKW0_FRAMES <= 1800)
                break;
            SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
            BKW0_FRAMES = 0;
            Bkw0Advance(sequence, 103);
            break;
        case 103:
            switch (BKW0_FRAMES) {
            case 30:
                EV_PlayDialogue("0068D001");
                break;
            case 80:
                EV_PlayDialogue("0068A016");
                break;
            case 160:
                EV_PlayDialogue("0068D002");
                break;
            case 260:
                EV_PlayDialogue("0068D003");
                break;
            case 340:
                EV_PlayDialogue("0068A017");
                break;
            case 400:
#if defined(SHENMUE_EVENT_OVERLAY)
                TrainingSetLookCamera((TrainingWork *)work, 9051, BKW0_BASE);
#else
                work.camera = 9051;
                EVS_LoopCamera(9051, BKW0_BASE, BKW0_BASE);
#endif
                EV_PlayDialogue("0068D004");
                break;
            case 510:
                hmdlSetFlagsFor(ctrlGetScenarioChara(BKW0_MYS), 0, 0, 16);
                hmdlSetFlagsFor(ctrlGetScenarioChara(BKW0_MYS), 1, 1, 16);
                break;
            case 570:
                hmdlSetFlagsFor(ctrlGetScenarioChara(BKW0_MYS), 0, 2, 16);
                hmdlSetFlagsFor(ctrlGetScenarioChara(BKW0_MYS), 1, 2, 16);
                break;
            case 590:
                EV_PlayDialogue("0068A018");
                break;
            case 610:
                SetScreenFilmFade(30, 0, 0, 0, 0, 255, 0, 0, 0);
                break;
            case 640:
                Bkw0Advance(sequence, 104);
                break;
            default:
                break;
            }
            break;
#undef BKW0_FRAMES
#if defined(SHENMUE_EVENT_OVERLAY)
        case 104:
            FTBL.AT_SetLocalBaseChara(BKW0_RYO, -1);
            FTBL.AT_SetLocalBaseChara(BKW0_MYS, -1);
            work->active = 0;
            ThrSignalParent(thr, 1);
            ThrKillOwn(thr);
            break;
        default:
            ThrProcess(thr);
            break;
        }
        ThrEndStep(thr);
    } while (ThrIsContinue(thr));
#else
        case 104:
            AT_SetLocalBaseChara(BKW0_RYO, EVENT_CHARACTER_INVALID);
            AT_SetLocalBaseChara(BKW0_MYS, EVENT_CHARACTER_INVALID);
            work.active = 0;
            Bkw0Complete(sequence);
            return;
        default:
            UpdateCompiledSequenceWait(&sequence);
            break;
        }
    } while (sequence.continueLoop);
#endif
}
#if !defined(SHENMUE_EVENT_OVERLAY)
} // namespace shenmue::s2::areas
#endif
