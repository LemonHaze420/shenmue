#include "s2/areas/area_chaw.hpp"
#if !defined(SHENMUE_EVENT_OVERLAY)
#include "s2/author.hpp"
#include "s2/camera.hpp"
#include "s2/character.hpp"
#include "s2/conversation.hpp"
#include "s2/door.hpp"
#include "s2/event_characters.hpp"
#include "s2/event_runtime.hpp"
#include "s2/flag.hpp"
#include "s2/help.hpp"
#include "s2/hlib.hpp"
#include "s2/inventory.hpp"
#include "s2/motion_work.hpp"
#include "s2/pak.hpp"
#include "s2/particle_effects.hpp"
#include "s2/screen_film.hpp"
#include "s2/snapshot.hpp"
#include "s2/sound_program.hpp"
#include "s2/ui.hpp"
namespace shenmue::s2 {

#endif

#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_AREA_CHAW_PART == 1
#if defined(SHENMUE_EVENT_OVERLAY)
void ChawPreLectureCallback(void *data) {
    ChawEventWork *work = (ChawEventWork *)data;
    FTBL.SetRenderClockAndCompassTo(1);
    FTBL.EV_LoadAudio("0038E000", 0);
    FTBL.EV_spmBeginSampleExecute(0);
    FTBL.SetDoorSubjectEnabled(0x33303152, 0);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    EventDebugCheck(3, 4);
#endif
    FTBL.AT_SetLocalBaseChara(CHAW_RYO, 0xffffffff);
    FTBL.AT_SetLocalBaseChara(0x5f6c6274, 0x45534142);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.EV_AT_SetPos(0x5f6c6274, 0x38000000, (Vector3 *)&chawLectureTablePosition);
    FTBL.EV_AT_SetAngY_0(0x5f6c6274, 0x38000000, (Vector3i *)&chawLectureTableRotation, 0);
#else
    FTBL.EV_AT_SetPos(0x5f6c6274, 0x38000000, (Vector3 *)(&chawLectureTablePosition));
    FTBL.EV_AT_SetAngY_0(0x5f6c6274, 0x38000000, (Vector3i *)(&chawLectureTableRotation), 0);
#endif
    FTBL.AT_SetLocalBaseChara(0x5f6c6274, 0xffffffff);
    FTBL.EV_EnableCharacterDisplay(0x5f6c6274);
    FTBL.EV_authSceneCtrl(0x3143454c);
    FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
    FTBL.HLib_SetCurrentTaskTo(ChawPreLectureAuthorCallback);
    work->helpFlags = 32;
    work->lectureLoaded = 1;
}
#else
void ChawPreLectureCallback(void *data) {
    ChawEventWork *work = static_cast<ChawEventWork *>(data);
    shenSetClockAndCompassRenderTo(1);
    EV_LoadAudio("0038E000", 0);
    EV_spmBeginSampleExecute();
    SetDoorSubjectEnabled(SHEN_NAME(R103), 0);
    AT_SetLocalBaseChara(CHAW_RYO, CHAW_INVALID);
    const shen_name table{SHEN_NAME(tbl_)};
    AT_SetLocalBaseChara(table, CHAW_BASE);
    EV_AT_SetPos(table, EventTransformFlags::AllAxes, {0.008f, 0, 0.15f});
    EV_AT_SetAngY(table, EventTransformFlags::AllAxes, {});
    AT_SetLocalBaseChara(table, CHAW_INVALID);
    EV_EnableCharacterDisplay(table);
    EV_authSceneCtrl(static_cast<AuthSceneCtrl>(SHEN_NAME(LEC1)));
    SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
    HLib::SetCurrentTaskTo(ChawPreLectureAuthorCallback);
    work->helpFlags = 32;
    work->lectureLoaded = 1;
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void ChawPreLectureAuthorCallback(void *data) {
    if (FTBL.EV_authSceneCtrl(-1) == 0) {
        FTBL.SetDoorSubjectEnabled(0x33303152, 1);
        FTBL.EV_authSceneCtrl(0x3243454c);
        FTBL.HLib_SetCurrentTaskTo(ChawStartLectureCallback);
    }
}
#else
void ChawPreLectureAuthorCallback(void *) {
    if (!EV_authSceneCtrl(AuthSceneCtrl::IsLoaded)) {
        SetDoorSubjectEnabled(SHEN_NAME(R103), 1);
        EV_authSceneCtrl(static_cast<AuthSceneCtrl>(SHEN_NAME(LEC2)));
        HLib::SetCurrentTaskTo(ChawStartLectureCallback);
    }
    if (GetCurrentAuthorId().name == SHEN_NAME(LEC1)) {
        const std::int32_t frame = static_cast<std::int32_t>(EV_authSceneCtrl(AuthSceneCtrl::GetCurrentFrame));
        if (frame == 1)
            snapSetDesc(1);
        else if (frame == 322)
            snapSetDesc(0);
    }
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void ChawStartLectureCallback(void *data) {
    ChawEventWork *work = (ChawEventWork *)data;
    if (FTBL.EV_authSceneCtrl(-1) == 0) {
        FTBL.EV_DisableCharacterDisplay(0x38353061);
        FTBL.EV_DisableCharacterDisplay(0x39353061);
        FTBL.EV_DisableCharacterDisplay(0x30363061);
        FTBL.EV_DisableCharacterDisplay(0x31363061);
        work->lecturePhase = 1;
        work->lectureWord = 0;
        FTBL.HLib_SetCurrentTaskTo(ChawInitCallback);
    }
}
#else
void ChawStartLectureCallback(void *data) {
    if (!EV_authSceneCtrl(AuthSceneCtrl::IsLoaded)) {
        for (shen_name cup : CHAW_AUTHOR_CUPS)
            EV_DisableCharacterDisplay(cup);
        ChawEventWork *work = static_cast<ChawEventWork *>(data);
        work->lecturePhase = 1;
        work->lectureWord = 0;
        HLib::SetCurrentTaskTo(ChawInitCallback);
    }
}
#endif

#endif

#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_AREA_CHAW_PART == 2
#if defined(SHENMUE_EVENT_OVERLAY)
int ChawLectureAllowsInput(ChawEventWork *work) {
    if (FTBL.cvsHasValidConverseData(0) || chawSerifDelay)
        return 0;
    switch (work->lecturePhase) {
    case 1:
        ChawAdvanceLecture(work, 2);
        return 0;
    case 2:
        return ChawCheckLectureSelection(work, 4);
    case 4:
        return ChawCheckLectureMovement(work, 6);
    case 6:
        return ChawCheckLectureSelection(work, 8);
    case 8:
        return ChawCheckLectureMovement(work, 10);
    case 10:
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        FTBL.HLib_SetCurrentTaskTo(ChawEndLectureCallback);
        work->lecturePhase = 11;
        return 0;
#else
        if (!FTBL.IsModeBitActive(1)) {
            FTBL.HLib_SetCurrentTaskTo(ChawEndLectureCallback);
            work->lecturePhase = 11;
            return 0;
        }
        return 1;
#endif
    case 0:
        SHENMUE_EVENT_USE(0);
        return 1;
    default:
        return 1;
    }
}
#else
bool ChawLectureAllowsInput(ChawEventWork *work) {
    if (cvsHasValidConverseData(nullptr) || chawSerifDelay)
        return false;
    switch (work->lecturePhase) {
    case 1:
        ChawAdvanceLecture(work, 2);
        return false;
    case 2:
        return ChawCheckLectureSelection(work, 4);
    case 4:
        return ChawCheckLectureMovement(work, 6);
    case 6:
        return ChawCheckLectureSelection(work, 8);
    case 8:
        return ChawCheckLectureMovement(work, 10);
    case 10:
        if (!IsModeBitActive(1)) {
            HLib::SetCurrentTaskTo(ChawEndLectureCallback);
            work->lecturePhase = 11;
            return false;
        }
        return true;
    default:
        return true;
    }
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void ChawEndLectureCallback(void *data) {
    ChawEventWork *work = (ChawEventWork *)data;
    Vector3 exitPosition;
    Vector3i exitRotation;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    DateTime currentDate;
#endif
    DateTime date;
    Vector3 position;
    Vector3 offset;
    Vector3i rotation;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.GetCurrentDateTime(&currentDate);
    if (22 < currentDate.hour) {
        currentDate.hour = 22;
        currentDate.minute = 59;
        FTBL.Shenmue_SetCurrentDateTimeTo(&currentDate);
    }
#endif
    switch (work->lecturePhase) {
    case 11:
        if (FTBL.cvsHasValidConverseData(0) == 0) {
            ChawSetupChoice(1);
            work->lecturePhase = 12;
        }
        break;
    case 12:
        if (FTBL.GetShouldRenderIcons(2) == 0) {
            if (FTBL.shenGetCtrlSpeakIconFlag() != 149) {
                FTBL.EV_PlayDialogue("0038B045");
            }
            work->lecturePhase = 13;
        }
        break;
    case 13:
        if (FTBL.cvsHasValidConverseData(0) == 0) {
            FTBL.EV_EventSetUpHelpIcon_0(0, 0);
            FTBL.CheckHelpIcon(0, 0, 0);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            FTBL.SetLoadingBusy();
#endif
            FTBL.EV_DisableCharacterDisplay(0x31616863);
            FTBL.EV_DisableCharacterDisplay(0x32616863);
            FTBL.EV_DisableCharacterDisplay(0x33616863);
            FTBL.EV_DisableCharacterDisplay(0x34616863);
            FTBL.EV_EnableCharacterDisplay(0x38353061);
            FTBL.EV_EnableCharacterDisplay(0x39353061);
            FTBL.EV_EnableCharacterDisplay(0x30363061);
            FTBL.EV_EnableCharacterDisplay(0x31363061);
            FTBL.EV_DisableCharacterDisplay(0x31646e68);
            ChawRestoreLighting(work);
            FTBL.EV_authSceneCtrl(0x3343454c);
            chawSmoke = ChawCreateLectureSmoke();
            work->lecturePhase = 14;
        }
        break;
    case 14:
        if (FTBL.EV_authSceneCtrl(-1) == 0) {
            if (FTBL.EV_GetPlayerFlag(11, 97) == 0) {
                FTBL.GetCurrentDateTime(&date);
                date.hour = 23;
                date.minute = 0;
                FTBL.Shenmue_SetCurrentDateTimeTo(&date);
            }
            FTBL.SuspendParticleEffect(0, chawSmoke);
            FTBL.FreeParticleEffect(0, chawSmoke);
            FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, "LECTURE", 0, 0);
            exitPosition.x = 59.6f;
            exitPosition.y = 103.4f;
            exitPosition.z = 308.7f;
            exitRotation.x = 0;
            exitRotation.y = 0xe000;
            exitRotation.z = 0;
            FTBL.EV_AT_SetPos(CHAW_RYO, 0x78000000, &exitPosition);
            FTBL.EV_AT_SetAngY_0(CHAW_RYO, 0x78000000, &exitRotation, 0);
            FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(CHAW_RYO), 0xf003, 0);
            FTBL.camCtrlSetState(0);
            FTBL.camCtrlSetFovTransitionTo(1);
            FTBL.SetRenderClockAndCompassTo(0);
            work->state = 1;
            FTBL.EV_stepSetFlags(48, 0);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            FTBL.RemoveInventoryItem(14, 1);
            FTBL.AddInventoryItem(41, 1, 0);
#endif
            FTBL.HLib_SetCurrentTaskTo(ChawFinishCallback);
        } else {
            if (FTBL.EV_authSceneCtrl(-6) < 0x137) {
                offset.x = 0.22f;
                offset.y = 0.066f;
                offset.z = -0.004f;
                FTBL.GetCharaPosition(0x37323161, 0xffffffff, &position, 0x40000000);
                FTBL.GetScenarioCharacterEulerAngles(0x37323161, &rotation, 0x40000000);
            } else {
                offset.x = 0.0f;
                offset.y = 0.1f;
                offset.z = 0.0f;
                FTBL.GetCharaPosition(0x39353061, 0xffffffff, &position, 0x40000000);
                FTBL.GetScenarioCharacterEulerAngles(0x39353061, &rotation, 0x40000000);
            }
            FTBL.ApplyScenarioTranslationAndRotation(&position, &rotation, &offset);
            FTBL.SetParticleEffectPosition(0, chawSmoke, &offset, (Vector3 *)(&chawSmokeVelocity));
        }
    }
}
#else
void ChawEndLectureCallback(void *data) {
    using enum CameraState;
    ChawEventWork *work = static_cast<ChawEventWork *>(data);
    switch (work->lecturePhase) {
    case 11:
        if (!cvsHasValidConverseData(nullptr)) {
            ChawSetupChoice(1);
            work->lecturePhase = 12;
        }
        break;
    case 12:
        if (!GetShouldRenderIcons(RenderIconSlot::ActionSelector)) {
            if (shenGetCtrlSpeakIconFlag() != 149)
                EV_PlayDialogue("0038B045");
            work->lecturePhase = 13;
        }
        break;
    case 13:
        if (!cvsHasValidConverseData(nullptr)) {
            EV_EventSetUpHelpIcon_0(0, 0);
            CheckHelpIcon(0, 0, CheckHelpIconOp::Set);
            nullsub();
            SetScreenFilmFade(30, 0, 0, 0, 0, 255, 0, 0, 0);
            HLib::SetupTaskDelay(30);
            work->lecturePhase = 15;
        }
        break;
    case 15:
        for (shen_name cup : work->cups)
            EV_DisableCharacterDisplay(cup);
        for (shen_name cup : CHAW_AUTHOR_CUPS)
            EV_EnableCharacterDisplay(cup);
        EV_DisableCharacterDisplay(CHAW_HAND);
        ChawRestoreLighting(work);
        EV_authSceneCtrl(static_cast<AuthSceneCtrl>(SHEN_NAME(LEC3)));
        chawSmoke = ChawCreateLectureSmoke();
        work->lecturePhase = 14;
        break;
    case 14:
        if (EV_authSceneCtrl(AuthSceneCtrl::IsLoaded)) {
            const bool after = EV_authSceneCtrl(AuthSceneCtrl::GetCurrentFrame) >= 311;
            const shen_name source{after ? SHEN_NAME(a059) : SHEN_NAME(a127)};
            Vector3 point = after ? Vector3{0, 0.1f, 0} : Vector3{0.22f, 0.066f, -0.004f};
            Vector3 position;
            Vector3i rotation;
            EV_GetCharaPosition(source, CHARACTER_TRANSLATION_ROOT, &position, EventTransformFlags::World);
            GetScenarioCharacterEulerAngles(source, &rotation, EventTransformFlags::World);
            scenApplyTransRot(&position, &rotation, &point);
            const Vector3 zero{};
            SetParticleEffectPosition(0, chawSmoke, &point, &zero);
        } else {
            if (!EV_GetPlayerFlag(static_cast<PlayerFlagReadMode>(3), 97)) {
                DateTime date;
                shenGetCurrentDateTime(date);
                date.hour = 23;
                date.minute = 0;
                SetCurrentDateTimeTo(date);
            }
            SuspendParticleEffect(0, chawSmoke);
            FreeParticleEffect(0, chawSmoke);
            EV_pakUtils(PakCategory::Package, PakPackageOp::Free, reinterpret_cast<std::uintptr_t>("LECTURE"), 0);
            EV_AT_SetPos(CHAW_RYO, EventTransformFlags::World | EventTransformFlags::AllAxes, {59.6f, 103.4f, 308.7f});
            EV_AT_SetAngY(CHAW_RYO, EventTransformFlags::World | EventTransformFlags::AllAxes, {0, 57344, 0});
            mtwkRequestMotion(scenFindMotionwork(CHAW_RYO), 0xf003, MotionRegion::LowerBody);
            camCtrlSetState(Init);
            camCtrlSetFovTransitionTo(true);
            shenSetClockAndCompassRenderTo(0);
            work->state = 1;
            EV_stepSetFlags(0, 48);
            RemoveInventoryItem(14, 1);
            AddInventoryItem(41, 1, 0);
            HLib::SetCurrentTaskTo(ChawFinishCallback);
        }
        break;
    default:
        break;
    }
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
unsigned int ChawCreateLectureSmoke(void) {
    Vector3 position = {0, 0, 0}, volume = {0, 0, 0}, variance = {0, 0, 0}, velocity;
    unsigned effect;
    velocity.x = 0.0f;
    velocity.y = 0.009803922f;
    velocity.z = 0.0f;
    effect = FTBL.CreateSmokeEffect(&position, &volume, 50, 0.08f, 0, 0);
    FTBL.SetSmokeEffectFadeFactor(effect, 8);
    FTBL.SetSmokeEffectFalloff(effect, 255);
    FTBL.SetParticleEffectColour(0, effect, 0, 193, 193, 191);
    FTBL.SetParticleEffectInitialScale(0, effect, 0.35686275f);
    FTBL.SetParticleEffectSize(0, effect, 0.39215687f, 0.43137255f);
    FTBL.SetParticleEffectBirthRate(0, effect, 0.052941177f);
    FTBL.SetParticleEffectVelocity(0, effect, &velocity, &variance);
    FTBL.ResumeParticleEffect(0, effect);
    return effect;
}
#else
std::uint32_t ChawCreateLectureSmoke() {
    const Vector3 zero{};
    const std::uint32_t smoke = static_cast<std::uint32_t>(CreateSmokeEffect(zero, zero, 50, 0.08f, shen_name{}, 0));
    SetSmokeEffectFadeFactor(smoke, 8);
    SetSmokeEffectFalloff(smoke, 255);
    SetParticleEffectColour(0, smoke, 0, 193, 193, 191);
    SetParticleEffectInitialScale(0, smoke, 0.35686275362968445f);
    SetParticleEffectSize(0, smoke, 0.3921568691730499f, 0.4313725531101227f);
    SetParticleEffectBirthRate(0, smoke, 0.052941177040338516f);
    SetParticleEffectVelocity(0, smoke, {0, 0.00980392155f, 0}, zero);
    ResumeParticleEffect(0, smoke);
    return smoke;
}
#endif

#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
} // namespace shenmue::s2
#endif
