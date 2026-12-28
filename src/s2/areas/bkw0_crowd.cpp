#if !defined(SHENMUE_EVENT_OVERLAY)
#include "s2/areas/bkw0_sequence.hpp"
#include "s2/areas/bkw0_tables.hpp"
#include "s2/areas/area_arbt.hpp"
#include "s2/character.hpp"
#include "s2/event_runtime.hpp"
#include "s2/motion_work.hpp"
#include "s2/npc_package.hpp"
#include "s2/particle_effects.hpp"
#include "s2/npc.hpp"
namespace shenmue::s2::areas {
#endif
#if !defined(SHENMUE_EVENT_OVERLAY) || defined(BKW0_CROWD)
#if defined(SHENMUE_EVENT_OVERLAY)
#define BKW0_PLACE_SPECTATOR(slot, yaw) { \
    index = (slot); \
    FTBL.EV_AT_SetPos(bkw0Characters[index + bkw0CrowdOffset], 0x78000000, &bkw0CrowdPositions[index]); \
    SetTrainingCharacterYaw(bkw0Characters[index + bkw0CrowdOffset], (yaw)); \
}
void Bkw0PlaceCrowd(void) {
    int index;
    BKW0_PLACE_SPECTATOR(0, 32768);
    BKW0_PLACE_SPECTATOR(1, 32768);
    BKW0_PLACE_SPECTATOR(2, 32768);
    BKW0_PLACE_SPECTATOR(3, 32768);
    BKW0_PLACE_SPECTATOR(4, 32768);
    BKW0_PLACE_SPECTATOR(5, 32768);
    BKW0_PLACE_SPECTATOR(6, 32768);
    BKW0_PLACE_SPECTATOR(7, 32768);
    BKW0_PLACE_SPECTATOR(8, 32768);
    BKW0_PLACE_SPECTATOR(9, 0);
    BKW0_PLACE_SPECTATOR(10, 0);
    BKW0_PLACE_SPECTATOR(11, 0);
    BKW0_PLACE_SPECTATOR(12, 0);
    BKW0_PLACE_SPECTATOR(13, 0);
    BKW0_PLACE_SPECTATOR(14, 0);
    BKW0_PLACE_SPECTATOR(15, 0);
    BKW0_PLACE_SPECTATOR(16, 0);
    BKW0_PLACE_SPECTATOR(17, 0);
}
#undef BKW0_PLACE_SPECTATOR
void Bkw0TrainCrowd(int includeSisters, int fixed) {
    int i;
    for (i = 0; i < 18; ++i) {
        shen_name name = bkw0Characters[i + bkw0CrowdOffset];
        if (includeSisters || (name != SHEN_NAME4('S', '0', '1', '_') && name != SHEN_NAME4('S', '0', '2', '_'))) {
            FTBL.EV_mtwkSetEnabled(FTBL.scenFindMotionwork(name), 1);
            FTBL.mtwkSetRequestedRootMode(FTBL.scenFindMotionwork(name), 1);
            FTBL.SetMotionFrameTime(FTBL.scenFindMotionwork(name), 30, 0);
            if (name == SHEN_NAME4('K', '0', '4', '_')) {
                TrainingSetMotion(SHEN_NAME4('K', '0', '4', '_'), 7951, -1, FTBL.GetRandomNumberInRange(6), -1, 1);
            } else {
                TrainingSetMotion(name, 7956, -1, FTBL.GetRandomNumberInRange(6), -1, 1);
            }
            if (fixed)
                FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(name), 71, 0, 0);
            else
                FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(name), 71, 2, 0);
        }
    }
}
void Bkw0RandomizeCrowdPractice(void) {
    Vector3 position;
    int i;
    FTBL.GetCharaPosition(BKW0_RYO, 5, &position, 0x40000000);
    for (i = 0; i < 18; ++i) {
        shen_name name = bkw0Characters[i + bkw0CrowdOffset];
        if (name != SHEN_NAME4('S', '0', '1', '_') && name != SHEN_NAME4('S', '0', '2', '_')) {
            FTBL.EV_mtwkSetEnabled(FTBL.scenFindMotionwork(name), 1);
            switch (FTBL.shenGetRandomInt32(6)) {
            case 0:
                TrainingSetMotion(name, 7944, -1, -1, -1, 1);
                break;
            case 1:
                TrainingSetMotion(name, 7945, -1, -1, -1, 1);
                break;
            case 2:
                TrainingSetMotion(name, 7946, -1, -1, -1, 1);
                break;
            case 3:
                TrainingSetMotion(name, 7947, -1, -1, -1, 1);
                break;
            case 4:
                TrainingSetMotion(name, 7948, -1, -1, -1, 1);
                break;
            case 5:
                TrainingSetMotion(name, 7949, -1, -1, -1, 1);
                break;
            }
            FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(name), &position, 0);
        }
    }
}
void Bkw0ClearCrowdLooks(void) {
    int i;
    for (i = 0; i < 18; ++i) {
        shen_name name = bkw0Characters[i + bkw0CrowdOffset];
        if (name != SHEN_NAME4('S', '0', '1', '_') && name != SHEN_NAME4('S', '0', '2', '_'))
            FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(name), 0, 0);
    }
}
void Bkw0IdleCrowd(void) {
    int i;
    for (i = 0; i < 18; ++i) {
        float initialFrame;
        shen_name name = bkw0Characters[i + bkw0CrowdOffset];
        if (name != SHEN_NAME4('S', '0', '1', '_') && name != SHEN_NAME4('S', '0', '2', '_')) {
            float frame;
            FTBL.EV_mtwkSetEnabled(FTBL.scenFindMotionwork(name), 1);
            FTBL.SetMotionFrameTime(FTBL.scenFindMotionwork(name), 30, 0);
            initialFrame = -1;
            frame = FTBL.GetRandomNumberInRange(6);
            TrainingSetMotion(name, 7950, initialFrame, frame, initialFrame, 1);
        }
    }
}
#else
void Bkw0PlaceCrowd() {
    for (std::int32_t i = 0; i < 18; ++i) {
        const shen_name character = bkw0Characters[bkw0CrowdOffset + i];
        const Vector3i rotation{0, i < 9 ? 32768 : 0, 0};
        EV_AT_SetPos(character, EventTransformFlags::World | EventTransformFlags::AllAxes, BKW0_CROWD_POSITIONS[i]);
        EV_AT_SetAngY(character, EventTransformFlags::World | EventTransformFlags::AllAxes, rotation);
    }
}
void Bkw0TrainCrowd(std::int32_t includeSisters, std::int32_t fixed) {
    for (std::int32_t i = 0; i < 18; ++i) {
        const shen_name character = bkw0Characters[bkw0CrowdOffset + i];
        if (!includeSisters && ((character.name - BKW0_S01.name) & 0xfffeffffU) == 0)
            continue;
        mtwkSetEnabled(scenFindMotionwork(character), 1);
        mtwkSetRequestedRootMode(scenFindMotionwork(character), 1);
        mtwkSetFrameTime(scenFindMotionwork(character), 30, MotionRegion::LowerBody);
        const float frame = GetRandomNumberInRange(6);
        mtwkRequestMotion(scenFindMotionwork(character), character.name == BKW0_K04.name ? 7951 : 7956, MotionRegion::LowerBody);
        mtwkSetLayerFrameRange(scenFindMotionwork(character), -1, frame, -1, MotionRegion::LowerBody);
        mtwkSetSpeed(scenFindMotionwork(character), 1, MotionRegion::LowerBody);
        mtwkSetRegionFlag(scenFindMotionwork(character), 71, fixed ? 0 : 2, MotionRegion::LowerBody);
    }
}
void Bkw0RandomizeCrowdPractice() {
    Vector3 position;
    EV_GetCharaPosition(BKW0_RYO, 5, &position, EventTransformFlags::World);
    for (std::int32_t i = 0; i < 18; ++i) {
        const shen_name character = bkw0Characters[bkw0CrowdOffset + i];
        if (((character.name - BKW0_S01.name) & 0xfffeffffU) == 0)
            continue;
        mtwkSetEnabled(scenFindMotionwork(character), 1);
        const std::int32_t motion = shenGetRandomInt32(6);
        if (motion >= 0 && motion <= 5) {
            mtwkRequestMotion(scenFindMotionwork(character), static_cast<std::uint16_t>(7944 + motion), MotionRegion::LowerBody);
            mtwkSetLayerFrameRange(scenFindMotionwork(character), -1, -1, -1, MotionRegion::LowerBody);
            mtwkSetSpeed(scenFindMotionwork(character), 1, MotionRegion::LowerBody);
        }
        mtwkUpdateWithPosition(scenFindMotionwork(character), &position, 0);
    }
}
void Bkw0IdleCrowd() {
    for (std::int32_t i = 0; i < 18; ++i) {
        const shen_name character = bkw0Characters[bkw0CrowdOffset + i];
        if (((character.name - BKW0_S01.name) & 0xfffeffffU) == 0)
            continue;
        mtwkSetEnabled(scenFindMotionwork(character), 1);
        mtwkSetFrameTime(scenFindMotionwork(character), 30, MotionRegion::LowerBody);
        const float frame = GetRandomNumberInRange(6);
        mtwkRequestMotion(scenFindMotionwork(character), 7950, MotionRegion::LowerBody);
        mtwkSetLayerFrameRange(scenFindMotionwork(character), -1, frame, -1, MotionRegion::LowerBody);
        mtwkSetSpeed(scenFindMotionwork(character), 1, MotionRegion::LowerBody);
    }
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void Bkw0PrepareThrowSequence(void *data) {
    Thr *thr = data;
    Vector3 position;
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            ThrChangeSeq(thr, 100, 1);
            break;
        case 100:
            ThrSignalParent(thr, 1);
            FTBL.EV_AT_SetPos(BKW0_RYO, 0x78000000, &bkw0ThrowPlayerPosition);
            SetTrainingCharacterYaw(BKW0_RYO, bkw0ThrowPlayerYaw);
            FTBL.EV_AT_SetPos(BKW0_LKN, 0x78000000, &bkw0ThrowOpponentPosition);
            SetTrainingCharacterYaw(BKW0_LKN, bkw0ThrowOpponentYaw);
            ThrWaitFrames(thr, 101, 1, 1);
            break;
        case 101:
            FTBL.GetCharaPosition(BKW0_RYO, 5, &position, 0x40000000);
            FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(BKW0_LKN), &position, 0);
            FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(BKW0_RYO), 5017, 0);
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
void Bkw0LookSequence(void *data) {
#if defined(SHENMUE_EVENT_OVERLAY)
    Thr *thr = data;
    shen_name actor = ThrGetUser(thr, 0), target = ThrGetUser(thr, 1);
    int *frames = ThrGetBuffer1Address(thr, 0);
    Vector3 position;
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            *frames = 1;
            ThrChangeSeq(thr, 100, 1);
            break;
        case 100:
            if (!--*frames) {
                FTBL.GetCharaPosition(target, 5, &position, 0x40000000);
                FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(actor), &position, 0);
                *frames = 10;
            }
            break;
        default:
            ThrProcess(thr);
            break;
        }
        ThrEndStep(thr);
    } while (ThrIsContinue(thr));
#else
    CompiledSequenceWork &work = *static_cast<CompiledSequenceWork *>(data);
    const shen_name character = Bkw0SequenceValue<shen_name>(work, 0x138), target = Bkw0SequenceValue<shen_name>(work, 0x140);
    work.callbackFlag = 0;
    do {
        work.continueLoop = 0;
        if (!work.mode) {
            Bkw0SequenceValue(work, 0x1d0, std::int32_t{1});
            Bkw0Advance(work, 100);
        } else if (work.mode == 100) {
            const std::int32_t frames = Bkw0SequenceValue<std::int32_t>(work, 0x1d0);
            Bkw0SequenceValue(work, 0x1d0, frames - 1);
            if (frames == 1) {
                Vector3 position;
                EV_GetCharaPosition(target, 5, &position, EventTransformFlags::World);
                mtwkUpdateWithPosition(scenFindMotionwork(character), &position, 0);
                Bkw0SequenceValue(work, 0x1d0, std::int32_t{10});
            }
        } else
            UpdateCompiledSequenceWait(&work);
    } while (work.continueLoop);
#endif
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY) || defined(BKW0_EFFECTS)
#if defined(SHENMUE_EVENT_OVERLAY)
void Bkw0ResetFinalThrowActors(Bkw0Work *work) {
    ResetTrainingAuthorCharacter(BKW0_RYO);
    ResetTrainingAuthorCharacter(BKW0_LKN);
    ResetTrainingAuthorCharacter(BKW0_BKN);
    FTBL.figpAssignModeFor(BKW0_RYO, 0);
    FTBL.figpAssignModeFor(BKW0_LKN, 0);
}
void Bkw0ResetReflectors(void) {
    RestoreTrainingCharacter(BKW0_RYO);
    RestoreTrainingCharacter(BKW0_LKN);
    RestoreTrainingCharacter(BKW0_BKN);
}
#else
void Bkw0ResetReflectors() {
    for (shen_name character : {BKW0_RYO, BKW0_LKN, BKW0_BKN}) {
        const Vector4 values{1, .3f, .3f, .3f};
        EV_SetCharaControllerFlags(character, 1, NpcCharacterControllerState::Disabled);
        EV_SetCharaControllerFlags(character, 3, NpcCharacterControllerState::Disabled);
        EV_SetCharacterAlphaEnabled(character, false);
        mtwkSetRequestedRootMode(scenFindMotionwork(character), 1);
        SetScenarioReflectorBoardValues(character, &values);
        EV_SetRefBoardParamsFor(character, 1);
    }
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
#define BKW0_SMOKE
#include "s2/areas/area_smoke_dc.h"
#undef BKW0_SMOKE
void Bkw0FreeSmoke(void) {
    int i;
    for (i = 0; i < 2; ++i)
        FTBL.FreeParticleEffect(0, bkw0Effects[i]);
}
#else
void Bkw0CreateSmoke() {
    for (std::int32_t i = 0; i < 2; ++i) {
        const Vector3 volume{.1f, 0, .1f}, velocity{0, .016f, 0}, variance{};
        const std::uint32_t effect = static_cast<std::uint32_t>(CreateSmokeEffect(BKW0_SMOKE_POSITIONS[i], volume, 40, .05f, shen_name{}, 0));
        bkw0Effects[i] = effect;
        SetSmokeEffectFadeFactor(effect, 21);
        SetSmokeEffectFalloff(effect, 110);
        SetParticleEffectColour(0, effect, 0, 144, 144, 144);
        SetParticleEffectInitialScale(0, effect, .329f);
        SetParticleEffectSize(0, effect, 1.56f, 1.41f);
        SetParticleEffectBirthRate(0, effect, .0078f);
        SetParticleEffectVelocity(0, effect, velocity, variance);
        ResumeParticleEffect(0, effect);
    }
}
#endif
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
} // namespace shenmue::s2::areas
#endif
