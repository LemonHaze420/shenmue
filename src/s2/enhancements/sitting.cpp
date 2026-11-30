#include "s2/enhancements/sitting.hpp"

#if SHENMUE_IS_PC && SHENMUE_IS_S2 && SHENMUE_ENHANCEMENT_S2_SITTING
#include "enhancements/misc_mods.hpp"
#include "s2/author.hpp"
#include "s2/character.hpp"
#include "s2/event_queued.hpp"
#include "s2/event_runtime.hpp"
#include "s2/input.hpp"
#include "s2/map_control.hpp"
#include "s2/motion.hpp"
#include "s2/motion_work.hpp"
#include "s2/npc_area_route.hpp"
#include "s2/pak.hpp"
#include "s2/pause.hpp"
#include "s2/player.hpp"
#include "s2/scenario.hpp"
#include "s2/enhancements/tai_chi.hpp"

#include <cmath>
#include <cstdio>

namespace shenmue::s2 {
namespace {
constexpr std::uint16_t motionBase = 0xc800, sitMotion = motionBase + 6, seatedMotion = motionBase + 5, standMotion = motionBase + 7;
constexpr float seatRadius = 1.4f;
enum class SittingPhase { Idle, SittingDown, Seated, StandingUp };
struct SittingState {
    Character *player{};
    NpcSeat seat{};
    Vector3 origin{};
    shen_name area{};
    std::uint32_t rootMode{};
    std::int32_t snapshot{-1};
    SittingPhase phase{};
} sitting;
std::int32_t motionBank = -1;

Vector3 RotateSeatOffset(Vector3 offset, std::int32_t yaw) {
    const float angle = static_cast<float>(yaw) * (6.2831853071795864769f / 65536.0f);
    const float sine = std::sin(angle), cosine = std::cos(angle);
    return {offset.x * cosine + offset.z * sine, 0, offset.z * cosine - offset.x * sine};
}

bool MovementRequested() {
    return IsWindowKeyPressed('W') || IsWindowKeyPressed('A') || IsWindowKeyPressed('S') || IsWindowKeyPressed('D') ||
        std::abs(static_cast<std::int32_t>(GetCurrentControlInput(INPUT_LEFT_X)) - 128) > 32 ||
        std::abs(static_cast<std::int32_t>(GetCurrentControlInput(INPUT_LEFT_Y)) - 128) > 32;
}

bool CanSit(Character *player) {
    if (!player || !g_playerRuntime.model || !mods::Enabled(mods::Id::Sitting) ||
        !(g_playerRuntime.flags & 2U) || !ryoNotBusy() || shenIsGamePaused() || IsScenarioBusy() || authGetLoaded())
        return false;
#if SHENMUE_ENHANCEMENT_MISC_MODS_CAMERA
    if (mods::FreeCameraActive())
        return false;
#endif
#if SHENMUE_ENHANCEMENT_S2_TAI_CHI
    if (IsPractisingTaiChi())
        return false;
#endif
    return true;
}

bool LoadChairMotions() {
    if (motionBank < 0) {
        char directory[32];
        std::snprintf(directory, sizeof(directory), "scene/%02d/pack", g_actNumber);
        motionBank = LoadMotionFromPackage(directory, "URNI.PKS", "0120E.MOTN", motionBase);
    }
    return motionBank >= 0 && FindLoadedMotionSequence(sitMotion) && FindLoadedMotionSequence(seatedMotion) && FindLoadedMotionSequence(standMotion);
}

void FinishSitting(bool resume) {
    Character *const player = sitting.player;
    ReleaseNpcSeat(sitting.seat);
    if (resume && player == g_playerRuntime.character && g_playerRuntime.model) {
        MotionWork *const motion = FindMotionWork(player);
        if (sitting.snapshot >= 0)
            RestoreMotionSnapshot(CHARACTER_RYO, static_cast<std::uint32_t>(sitting.snapshot));
        if (motion) {
            mtwkSetRequestedRootMode(motion, sitting.rootMode);
            mtwkRequestMotion(motion, 0xf002, MotionRegion::LowerBody);
            if (plymHasRyoBag(1))
                mtwkRequestMotion(motion, 0xf007, MotionRegion::LeftArm);
        }
        SetPlayerControlEnabled(1);
    }
    if (sitting.snapshot >= 0)
        ReleaseMotionSnapshot(static_cast<std::uint32_t>(sitting.snapshot));
    sitting.player = nullptr;
    sitting.snapshot = -1;
    sitting.phase = SittingPhase::Idle;
}

void PlaySeatMotion(MotionWork *motion, std::uint16_t animation, bool anchorEnd) {
    Vector3 root{};
    SampleNativeMotionRoot(animation, GetCharacterBoneId(sitting.player), anchorEnd ? -1.0f : 0.0f, root);
    const Vector3 offset = RotateSeatOffset(root, sitting.seat.yaw);
    sitting.origin = {sitting.seat.position.x - offset.x, sitting.seat.position.y, sitting.seat.position.z - offset.z};
    const Vector3i rotation{0, sitting.seat.yaw, 0};
    shenApplyTranslationToAll(&sitting.player->entity.node, sitting.origin);
    charaSetWorldRot(sitting.player, rotation);
    mtwkSetRootPosition(motion, sitting.origin);
    mtwkSetEntityRotation(motion, rotation);
    EVT_AT_SetMot(CHARACTER_RYO, animation, 2.0f, 1.0f, 0, 0);
}
}

bool IsSitting() {
    return sitting.player && sitting.player == g_playerRuntime.character && sitting.area == g_currentMap;
}

bool SittingHintActive() {
    if (IsSitting())
        return !shenIsGamePaused();
    Character *const player = g_playerRuntime.character;
    NpcSeat seat;
    return CanSit(player) && FindNpcSeat(GetCharacterWorldPosition(player), seatRadius, seat) &&
        GetMediatedButtonOwner(2) == BUTTON_SITTING;
}

void ResetSitting() {
    FinishSitting(false);
    sitting = {};
    if (motionBank >= 0) {
        DeleteMotion(motionBank);
        motionBank = -1;
    }
}

void UpdateSitting(Character *player) {
    if (sitting.player && (sitting.player != player || sitting.area != g_currentMap))
        FinishSitting(false);
    if (!player || player != g_playerRuntime.character || !g_playerRuntime.model || shenIsGamePaused())
        return;
    MotionWork *const motion = FindMotionWork(player);
    if (!motion)
        return;
    const bool pressed = IsSitting() ? (GetCurrentControlInput(INPUT_PRESSED) & 0x0004U) != 0 : btnCheck(BUTTON_SITTING) != 0;
    if (sitting.player) {
        if (IsScenarioBusy() || authGetLoaded()) {
            FinishSitting(false);
            return;
        }
        if (!IsNpcSeatReserved(sitting.seat)) {
            FinishSitting(true);
            return;
        }
        mtwkSetRootPosition(motion, sitting.origin);
        const std::uint16_t animation = sitting.phase == SittingPhase::SittingDown ? sitMotion :
            sitting.phase == SittingPhase::Seated ? seatedMotion : standMotion;
        const MotnSequence *const sequence = FindLoadedMotionSequence(animation);
        if (!sequence || (mtwkGetAnimationId(motion, MotionRegion::LowerBody) != animation &&
            mtwkGetQueuedAnimationId(motion, MotionRegion::LowerBody) != animation)) {
            FinishSitting(true);
            return;
        }
        const bool finished = mtwkGetAnimationId(motion, MotionRegion::LowerBody) == animation &&
            mtwkGetFrame(motion, MotionRegion::LowerBody) >= sequence->frameCount - 1.0f;
        if (sitting.phase == SittingPhase::SittingDown && finished) {
            sitting.phase = SittingPhase::Seated;
            PlaySeatMotion(motion, seatedMotion, false);
        } else if (sitting.phase == SittingPhase::Seated) {
            if (pressed || MovementRequested() || !mods::Enabled(mods::Id::Sitting)) {
                sitting.phase = SittingPhase::StandingUp;
                PlaySeatMotion(motion, standMotion, false);
            } else if (finished)
                mtwkRequestMotion(motion, seatedMotion, MotionRegion::LowerBody);
        } else if (sitting.phase == SittingPhase::StandingUp && finished) {
            Vector3 end{};
            SampleNativeMotionRoot(standMotion, GetCharacterBoneId(player), -1.0f, end);
            const Vector3 offset = RotateSeatOffset(end, sitting.seat.yaw);
            const Vector3 position{sitting.origin.x + offset.x, sitting.origin.y, sitting.origin.z + offset.z};
            shenApplyTranslationToAll(&player->entity.node, position);
            mtwkSetRootPosition(motion, position);
            FinishSitting(true);
        }
        return;
    }
    if (!CanSit(player))
        return;
    NpcSeat seat;
    if (!FindNpcSeat(GetCharacterWorldPosition(player), seatRadius, seat))
        return;
    RegisterButtonMediation(BUTTON_SITTING, nullptr, ButtonMediationShowActionHint | ButtonMediationBindA);
    if (!pressed || !LoadChairMotions() || !ReserveNpcSeat(seat))
        return;
    sitting.player = player;
    sitting.seat = seat;
    sitting.area = g_currentMap;
    sitting.rootMode = mtwkGetTrackedRootMode(motion);
    sitting.snapshot = CaptureMotionSnapshot(CHARACTER_RYO);
    if (sitting.snapshot < 0) {
        FinishSitting(false);
        return;
    }
    sitting.phase = SittingPhase::SittingDown;
    SetPlayerControlEnabled(0);
    mtwkRequestRegionDetach(motion, MotionRegion::LowerBody);
    mtwkSetRequestedRootMode(motion, 3);
    mtwkSetFrameTime(motion, 8, MotionRegion::LowerBody);
    PlaySeatMotion(motion, sitMotion, true);
}
}
#endif
