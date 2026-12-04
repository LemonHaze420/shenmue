#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/areas/area_gabt.hpp"
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
#include "s2/areas/gabt_mole.hpp"
#include "s2/advice.hpp"
#include "s2/blur_figure_pose.hpp"
#include "s2/camera.hpp"
#include "s2/character.hpp"
#include "s2/conversation.hpp"
#include "s2/date_time.hpp"
#include "s2/event_queued.hpp"
#include "s2/event_runtime.hpp"
#include "s2/fog.hpp"
#include "s2/game_runtime.hpp"
#include "s2/help.hpp"
#include "s2/input.hpp"
#include "s2/lighting.hpp"
#include "s2/map_control.hpp"
#include "s2/math.hpp"
#include "s2/motion.hpp"
#include "s2/motion_work.hpp"
#include "s2/npc.hpp"
#include "s2/pause.hpp"
#include "s2/player.hpp"
#include "s2/screen_film.hpp"
#include "s2/sound_program.hpp"
#include "s2/ui.hpp"
#include "s2/world_render.hpp"
#include <algorithm>
#include <bit>
#include <cmath>
namespace shenmue::s2::areas {
namespace {
bool BeginMoleAttack(GabtMoleWork &work, std::uint32_t direction, std::uint32_t attack);
void PrepareMolePositions();
void PrepareMolePresentation();
void RetireMole(GabtMoleWork &work);
void StartMoleCamera();
void UpdateMoleCamera(const GabtMoleWork &work);
} // namespace
} // namespace shenmue::s2::areas
namespace shenmue::s2::areas {
std::int32_t gabtOutcome, gabtInputPenalty, gabtInputArmed, gabtLatchedButtons, gabtHalfwayAdvice;
float gabtPlayerEndFrame, gabtOpponentEndFrame, gabtCameraTargetHeight, gabtCameraEyeHeight;
Vector4 gabtSavedGlobalLighting;
namespace {
constexpr std::uint32_t recursiveTransform = 0x40000000U, recursivePosition = 0x78000000U;
// @verified - p: the two CheckECXequalToZero calls in the presentation producer are deliberate native no-ops.
void GabtPresentationNullsub(std::int32_t value) {
    (void)value;
}
void SetMoleMotion(shen_name character, std::uint32_t animation, std::uint32_t flags) {
    EventSetMotion motion{.cleanup = 0, .character = character, .animation = animation, .frame = 0, .speed = 1, .flags = flags, .delay = 0};
    EVT_AT_SetMot_Callback(&motion);
    GetMotionFrameCount(static_cast<std::uint16_t>(animation));
}
std::int32_t MoleDirectionIndex(std::uint32_t buttons) {
    std::int32_t index = 0;
    while (index < 5 && GABT_MOLE_DIRECTIONS[index] != buttons)
        ++index;
    return index;
}
std::uint16_t MoleFixedAngle(float angle) {
    return static_cast<std::uint16_t>(static_cast<std::int32_t>(angle * 8192.0f / 45.0f));
}
float MoleCharacterDistance() {
    Vector3 player, opponent;
    EV_GetCharaPosition(GABT_MOLE_RYO, CHARACTER_TRANSLATION_ROOT, &player, recursiveTransform);
    EV_GetCharaPosition(GABT_MOLE_GAI, CHARACTER_TRANSLATION_ROOT, &opponent, recursiveTransform);
    const float x = player.x - opponent.x, z = player.z - opponent.z;
    return std::sqrt(z * z + x * x);
}






void AdvanceMolePlay(GabtMoleWork &work) {
    work.sector = std::max(static_cast<std::int32_t>(work.orbitAngle / 36.0f), 0);
    GabtUpdateMoleOpponent(&work);
    GabtUpdateMoleReflector(&work);
    --work.ticksLeft;
    --work.remainingFrames;
    if (work.cooldown)
        --work.cooldown;
    if (work.difficulty < 1)
        work.difficulty += .00013888889f;
    if (work.waitLimit > 30)
        work.waitLimit -= .011111111f;
    if (work.ticksLeft % 16 == 0) {
        const std::int32_t phase = (work.ticksLeft / 16) % 3;
        if (phase == 0)
            CheckHelpIcon(16416, 0, CheckHelpIconOp::Set);
        else if (phase == 1)
            CheckHelpIcon(32800, 0, CheckHelpIconOp::Set);
        else if (phase == 2)
            CheckHelpIcon(4128, 0, CheckHelpIconOp::Set);
        else
            CheckHelpIcon(0, 0, CheckHelpIconOp::Set);
    } else if (work.ticksLeft % 8 == 0)
        CheckHelpIcon(32, 0, CheckHelpIconOp::Set);
}
} // namespace
// @verified - p: GABT_init_function resets the whole owner-specific global block.
void InitializeGabtMoleGlobals() {
    gabtInputPenalty = 0;
    gabtOpponentEndFrame = 0;
    gabtPlayerEndFrame = 0;
    gabtCameraTargetHeight = 0;
    gabtCameraEyeHeight = 0;
    gabtSavedGlobalLighting = {.x = 0, .y = 0, .z = 0, .w = 0};
    gabtHalfwayAdvice = 0;
    gabtOutcome = 0;
    gabtLatchedButtons = 0;
    gabtInputArmed = 0;
}








} // namespace shenmue::s2::areas
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
namespace shenmue::s2::areas {
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void QueueGabtMoleAttack(int entry) {
    HLibTask *task;
    GabtMoleWork *work;
    FTBL.SetPlayerControlEnabled(0);
    FTBL.SetScreenFilmFade(1, 0, 0, 0, 0, 255, 0, 0, 0);
    FTBL.SetIsSkySetup(0);
    FTBL.SetMapControlStatusFlag(0, 0);
    FTBL.SetMapModelDataDefaultVertexShader();
    FTBL.ReinitFogTasks(0);
    FTBL.ReinitializeLights(0);
    FTBL.EV_SetWeatherInstruction(15, 0);
    FTBL.EV_SetWeatherInstruction(0x780, 0);
    FTBL.EV_SetWeatherInstruction(0x1800, 0);
    FTBL.SetLightEntryIndex(1, 0);
    FTBL.SetLightEntryIndex(2, 0);
    FTBL.SetLightEntryIndex(3, 0);
    GabtSetSceneryVisible(GABT_SCENERY, 0);
    {
        float darkness[4] = {0, 0, 0, 0};
        FTBL.ExchangeLegacyModelColour(darkness, gabtSavedGlobalLighting);
        FTBL.UpdateGlobalLighting(darkness);
    }
    FTBL.EV_EventSetUpHelpIcon_0(90, 0);
    if (entry != 99) {
        FTBL.mtwkSetRequestedRootMode(FTBL.scenFindMotionwork(GABT_RYO), 1);
        FTBL.mtwkSetRequestedRootMode(FTBL.scenFindMotionwork(GABT_GAI), 1);
        FTBL.SetMotionFrameTime(FTBL.scenFindMotionwork(GABT_RYO), 6, 0);
        FTBL.SetMotionFrameTime(FTBL.scenFindMotionwork(GABT_GAI), 6, 0);
    }
    ResetGabtMoleInput();
    task = FTBL.HLib_EnqueueTaskWithParameter(GabtMoleCallback, 5, 11, sizeof(GabtMoleWork), GABT_TASK);
    work = FTBL.HLib_GetTaskParameter(task);
    work->entry = entry;
    FTBL.FinishLoading();
    PrepareGabtMole(task);
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
// @verified - p: MoleAttack_Enqueue2905f0; prepare2907e0. Native allocation leaves all non-written work fields untouched.
void QueueGabtMoleAttack(std::int32_t entry) {
    SetPlayerControlEnabled(0);
    SetScreenFilmFade(1, 0, 0, 0, 0, 255, 0, 0, 0);
    SetIsSkySetup(0);
    SetMapControlStatusFlag(0, 0);
    EV_SetModelDataDefaultVertexShader();
    ReinitFogTasks(0);
    EV_ReinitLights(0);
    EV_SetWeatherInstruction(15, 0);
    EV_SetWeatherInstruction(0x780, 0);
    EV_SetWeatherInstruction(0x1800, 0);
    EV_SetIndexForLightEntry(1, 0);
    EV_SetIndexForLightEntry(2, 0);
    EV_SetIndexForLightEntry(3, 0);
    EV_DisableCharacterDisplay(GABT_MOLE_SCENERY);
    EV_ToggleCharacterFlag(GABT_MOLE_SCENERY);
    const Vector4 darkness{.x = 0, .y = 0, .z = 0, .w = 0};
    ExchangeRetainedGlobalLighting(darkness, &gabtSavedGlobalLighting);
    UpdateGlobalLighting(darkness);
    EV_EventSetUpHelpIcon_0(0x5a, 0);
    if (entry != 99) {
        mtwkSetRequestedRootMode(scenFindMotionwork(GABT_MOLE_RYO), 1);
        mtwkSetRequestedRootMode(scenFindMotionwork(GABT_MOLE_GAI), 1);
        mtwkSetFrameTime(scenFindMotionwork(GABT_MOLE_RYO), 6, MotionRegion::LowerBody);
        mtwkSetFrameTime(scenFindMotionwork(GABT_MOLE_GAI), 6, MotionRegion::LowerBody);
    }
    gabtLatchedButtons = 0;
    gabtInputArmed = 1;
    HLib::Task *task = HLib::EnqueueTaskWithParameter(GabtMoleCallback, 5, 0x0b, 0x90, GABT_MOLE_TASK);
    GabtMoleWork &work = *static_cast<GabtMoleWork *>(HLib::GetTaskParameter(task));
    work.entry = entry;
    FinishLoading();
    work.task = task;
    work.state = 0;
    gabtOutcome = 0;
    gabtHalfwayAdvice = 0;
    SetGlobalState(3);
    if (work.entry == 99) {
        work.characters = Queue_EVT_AT_ReadChr(work.task, GABT_MOLE_CHARACTERS);
        EV_FreeAuthorPak(1, "0232");
        CreateEventCharacter(CharacterCreationHighModel, nullptr, GABT_MOLE_BASE);
        EV_SetNewSceneIndex();
        FinishLoading();
        shenSetClockAndCompassRenderTo(1);
    }
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
int GetGabtOutcome(void) {
    return gabtOutcome;
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void PrepareGabtMole(HLibTask *task) {
    GabtMoleWork *work = FTBL.HLib_GetTaskParameter(task);
    work->task = task;
    work->state = 0;
    work->result = 0;
    gabtOutcome = 0;
    gabtHalfwayAdvice = 0;
    if (work->entry == 99) {
        work->characters = Queue_EVT_AT_ReadChr(task, gabtMoleCharacters);
        FTBL.EV_FreeAuthorPak(1, "0232");
        FTBL.CreateEventCharacter(3, 0, GABT_BASE);
        FTBL.EV_SetNewSceneIndex();
        FTBL.FinishLoading();
        FTBL.SetRenderClockAndCompassTo(1);
        EventDebugRegister(3, RetireMole, work, 36000);
    }
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
namespace {
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void RetireMole(void *data) {
    GabtMoleWork *work = data;
    FTBL.mtwkSetRequestedRootMode(FTBL.scenFindMotionwork(GABT_RYO), 0);
    FTBL.mtwkSetRequestedRootMode(FTBL.scenFindMotionwork(GABT_GAI), 0);
    FTBL.SetMotionFrameTime(FTBL.scenFindMotionwork(GABT_RYO), 0, 0);
    FTBL.SetMotionFrameTime(FTBL.scenFindMotionwork(GABT_GAI), 0, 0);
    FTBL.figpAssignModeFor(GABT_RYO, 0);
    FTBL.figpAssignModeFor(GABT_GAI, 0);
    if (FTBL.DoesScenarioCharacterExist(GABT_REFLECTOR))
        FTBL.SetRefBoardParamsForCharaById(GABT_REFLECTOR, 1);
    FTBL.ReinitFogTasks(1);
    GabtSetSceneryVisible(GABT_SCENERY, 1);
    FTBL.ExchangeLegacyModelColour(gabtSavedGlobalLighting, 0);
    FTBL.UpdateGlobalLighting(gabtSavedGlobalLighting);
    gabtOutcome = work->result;
    FTBL.EV_HLKillOtherHierarchyTask(work->task);
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
void RetireMole(GabtMoleWork &work) {
    SetGlobalState(-1);
    mtwkSetRequestedRootMode(scenFindMotionwork(GABT_MOLE_RYO), 0);
    mtwkSetRequestedRootMode(scenFindMotionwork(GABT_MOLE_GAI), 0);
    mtwkSetFrameTime(scenFindMotionwork(GABT_MOLE_RYO), 0, MotionRegion::LowerBody);
    mtwkSetFrameTime(scenFindMotionwork(GABT_MOLE_GAI), 0, MotionRegion::LowerBody);
    figpAssignModeFor(GABT_MOLE_RYO, 0);
    figpAssignModeFor(GABT_MOLE_GAI, 0);
    if (DoesScenarioCharacterExist(GABT_MOLE_REFLECTOR))
        EV_SetRefBoardParamsFor(GABT_MOLE_REFLECTOR, 1);
    ReinitFogTasks(1);
    EV_EnableCharacterDisplay(GABT_MOLE_SCENERY);
    EV_EnsureCharacterDraw(GABT_MOLE_SCENERY);
    ExchangeRetainedGlobalLighting(gabtSavedGlobalLighting, nullptr);
    UpdateGlobalLighting(gabtSavedGlobalLighting);
    gabtOutcome = work.result;
    HLib::EV_HLKillOtherHierarchyTask(work.task);
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void GabtHalfwayAdvice(void) {
    if (!gabtHalfwayAdvice) {
        gabtHalfwayAdvice = 1;
        FTBL.QueueFightAdviceControl(19);
    }
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
} // namespace
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void GabtMoleCallback(void *data) {
    GabtMoleWork *work = data;
    switch (work->state) {
    case 0:
        work->reserved28 = 0;
        work->inputState = 0;
        work->opponentState = 0;
        work->targetDirection = 2;
        work->currentDirection = 2;
        work->previousDirection = -1;
        work->orbitAngle = 90.0f;
        work->rotationOffset = 0;
        work->orbitSign = 1;
        work->spinSign = 1;
        work->orbitSpeed = work->targetSpeed = 3.0f;
        work->radius = 1.6f;
        work->alpha = 0;
        work->alphaThreshold = 0;
        work->enemyWait = 0;
        work->previousOrbitSign = 1;
        work->difficulty = 0.5f;
        work->waitLimit = 90.0f;
        StartMoleCamera();
        PrepareMolePresentation();
        PrepareMolePositions();
        work->state = 1;
        break;
    case 1:
        GabtDetachCharacterBases();
        GabtUpdateMoleOrbit(work);
        EVT_AT_SetMot(GABT_RYO, 306, 0.0f, 1.0f, 0, 0);
        EVT_AT_SetMot(GABT_GAI, 306, 0.0f, 1.0f, 0, 0);
        FTBL.CheckHelpIcon(32, 0, 0);
        FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
        work->state = 2;
        break;
    case 2:
        if (!FTBL.filmCheckFadeTrackColour()) {
            work->remainingFrames = 5400;
            work->ticksLeft = 5400;
            work->cooldown = 0;
            work->interpolationFrames = 0;
            work->inputFrames = 0;
            work->randomSector = FTBL.shenGetRandomInt32(5);
            work->orbitSign = FTBL.shenGetRandomInt32(2);
            if (work->orbitSign == 1)
                EVT_AT_SetMot(GABT_GAI, 584, 0.0f, 1.0f, 0, 0);
            else {
                work->orbitSign = -1;
                EVT_AT_SetMot(GABT_GAI, 585, 0.0f, 1.0f, 0, 0);
            }
            FTBL.mtwkSetSpeed(FTBL.scenFindMotionwork(GABT_GAI), 0.5f, 0);
            FTBL.EV_PlayDialogue("0232B053");
            work->framesElapsed = 0;
            work->voiceIndex = 0;
            work->state = 3;
        }
        break;
    case 3: {
        int result = GabtProcessMoleInput(work);
        if (result == 1) {
            FTBL.scenCvsCtrlFree(0);
            EVT_AT_SetSound(0x900ab, 0);
            FTBL.Loop3DSoundEffect(0xb0d);
            work->result = 1;
            gabtPlayerEndFrame = FTBL.GetMotionFrame(FTBL.scenFindMotionwork(GABT_RYO), 0);
            if (gabtPlayerEndFrame < 9.0f)
                gabtPlayerEndFrame = 9.0f;
            gabtOpponentEndFrame = FTBL.GetMotionFrame(FTBL.scenFindMotionwork(GABT_GAI), 0);
            FTBL.SetScreenFilmFade(30, 0, 0, 0, 0, 255, 0, 0, 0);
            work->state = 6;
        } else {
            if (work->framesElapsed % 450 == 0) {
                switch (work->voiceIndex) {
                case 0:
                    FTBL.EV_PlayDialogue("0232B017");
                    break;
                case 1:
                    FTBL.EV_PlayDialogue("0232B018");
                    break;
                case 2:
                    FTBL.EV_PlayDialogue("0232B019");
                    break;
                case 3:
                    FTBL.EV_PlayDialogue("0232B020");
                    break;
                case 4:
                    FTBL.EV_PlayDialogue("0232B021");
                    break;
                case 5:
                    FTBL.EV_PlayDialogue("0232B022");
                    break;
                }
                if (work->voiceIndex >= 6)
                    work->voiceIndex = 0;
                else
                    ++work->voiceIndex;
            }
            if (result == -1 && (gabtInputPenalty & 1)) {
                work->remainingFrames -= 90;
                if (work->remainingFrames < 0)
                    work->remainingFrames = 0;
            }
            if (work->remainingFrames < 2700)
                GabtHalfwayAdvice();
            if (!work->remainingFrames) {
                work->result = -1;
                gabtPlayerEndFrame = 999.0f;
                gabtOpponentEndFrame = 999.0f;
                FTBL.SetScreenFilmFade(30, 0, 0, 0, 0, 255, 0, 0, 0);
                work->state = 6;
            }
        }
        work->sector = (int)(work->orbitAngle / 36.0f);
        if (work->sector < 0)
            work->sector = 0;
        GabtUpdateMoleOpponent(work);
        GabtUpdateMoleReflector(work);
        --work->ticksLeft;
        --work->remainingFrames;
        if (work->cooldown)
            --work->cooldown;
        if (work->difficulty < 1.0f)
            work->difficulty += 0.00013888889f;
        if (work->waitLimit > 30.0f)
            work->waitLimit -= 0.011111111f;
        {
            unsigned int icon = 0;
            if (work->ticksLeft % 16 == 0) {
                switch ((work->ticksLeft / 16) % 3) {
                case 0:
                    icon = 16416;
                    break;
                case 1:
                    icon = 32800;
                    break;
                case 2:
                    icon = 4128;
                    break;
                }
                FTBL.CheckHelpIcon(icon, 0, 0);
            } else if (work->ticksLeft % 8 == 0)
                FTBL.CheckHelpIcon(32, 0, 0);
        }
        break;
    }
    case 6:
        if (FTBL.GetMotionFrame(FTBL.scenFindMotionwork(GABT_RYO), 0) > gabtPlayerEndFrame)
            FTBL.mtwkSetSpeed(FTBL.scenFindMotionwork(GABT_RYO), 0.0f, 0);
        if (FTBL.GetMotionFrame(FTBL.scenFindMotionwork(GABT_GAI), 0) > gabtOpponentEndFrame)
            FTBL.mtwkSetSpeed(FTBL.scenFindMotionwork(GABT_GAI), 0.0f, 0);
        if (!FTBL.filmCheckFadeTrackColour()) {
            FTBL.ctrlStopSubtitles();
            FTBL.CheckHelpIcon(0, 0, 0);
            if (work->entry == 99)
                work->state = 0;
            else
                RetireMole(work);
            return;
        }
        break;
    }
    FTBL.SetScenarioCharacterTransparency(GABT_RYO, 0.5f);
    FTBL.SetScenarioCharacterTransparency(GABT_GAI, work->alpha);
    UpdateMoleCamera(work);
    FTBL.GetBattleDataConfig(0, SHEN_NAME4('B', 'T', 'P', 'P'));
    ++work->framesElapsed;
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
// @verified - p: MoleAttack_Callback290970, all native states and outcome lifetimes.
void GabtMoleCallback(void *data) {
    GabtMoleWork &work = *static_cast<GabtMoleWork *>(data);
    switch (work.state) {
    case 0:
        work.targetDirection = 2;
        work.reserved30 = 0;
        work.inputState = 0;
        work.opponentState = 0;
        work.alpha = 0;
        work.alphaThreshold = 0;
        work.enemyWait = 0;
        work.currentDirection = 2;
        work.previousDirection = -1;
        work.orbitAngle = 90;
        work.orbitSign = 1;
        work.spinSign = 1;
        work.targetSpeed = 3;
        work.orbitSpeed = 3;
        work.radius = 1.6f;
        work.previousOrbitSign = 1;
        work.difficulty = .5f;
        work.waitLimit = 90;
        StartMoleCamera();
        PrepareMolePresentation();
        PrepareMolePositions();
        work.state = 1;
        break;
    case 1:
        GabtDetachCharacterBases();
        GabtUpdateMoleOrbit(&work);
        EVT_AT_SetMot(GABT_MOLE_RYO, 306, 0, 1, 0, 0);
        EVT_AT_SetMot(GABT_MOLE_GAI, 306, 0, 1, 0, 0);
        CheckHelpIcon(32, 0, CheckHelpIconOp::Set);
        SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
        work.state = 2;
        break;
    case 2:
        if (!filmCheckFadeTrackColour()) {
            work.remainingFrames = 5400;
            work.cooldown = 0;
            work.inputFrames = 0;
            work.interpolationFrames = 0;
            work.ticksLeft = 5400;
            work.randomSector = shenGetRandomInt32(5);
            work.orbitSign = shenGetRandomInt32(2);
            const std::uint32_t animation = work.orbitSign == 1 ? 0x248 : 0x249;
            if (work.orbitSign != 1)
                work.orbitSign = -1;
            EVT_AT_SetMot(GABT_MOLE_GAI, animation, 0, 1, 0, 0);
            mtwkSetSpeed(scenFindMotionwork(GABT_MOLE_GAI), .5f, MotionRegion::LowerBody);
            EV_PlayDialogue("0232B053");
            work.framesElapsed = 0;
            work.voiceIndex = 0;
            work.state = 3;
        }
        break;
    case 3: {
        const std::int32_t result = GabtProcessMoleInput(&work);
        bool finish = false;
        if (result == 1) {
            scenCvsCtrlFree();
            Loop3DSoundEffect(0x900ab);
            Loop3DSoundEffect(0xb0d);
            work.result = 1;

            gabtPlayerEndFrame = mtwkGetFrame(scenFindMotionwork(GABT_MOLE_RYO), MotionRegion::LowerBody);
            if (gabtPlayerEndFrame < 9)
                gabtPlayerEndFrame = 9;
            gabtOpponentEndFrame = mtwkGetFrame(scenFindMotionwork(GABT_MOLE_GAI), MotionRegion::LowerBody);
            finish = true;
        } else {
            if (work.framesElapsed % 450 == 0) {
                constexpr const char *voices[]{"0232B017", "0232B018", "0232B019", "0232B020", "0232B021", "0232B022"};
                if (work.voiceIndex >= 0 && work.voiceIndex <= 5)
                    EV_PlayDialogue(voices[work.voiceIndex]);
                if (work.voiceIndex <= 5)
                    ++work.voiceIndex;
                else
                    work.voiceIndex = 0;
            }
            if (result == -1 && (gabtInputPenalty & 1))
                work.remainingFrames = std::max(work.remainingFrames - 90, 0);
            if (work.remainingFrames < 2700 && !gabtHalfwayAdvice) {
                gabtHalfwayAdvice = 1;
                QueueFightAdviceControl(19);
            }
            if (!work.remainingFrames) {
                work.result = -1;
                gabtPlayerEndFrame = 999;
                gabtOpponentEndFrame = 999;
                finish = true;
            }
        }
        if (finish) {
            SetScreenFilmFade(30, 0, 0, 0, 0, 255, 0, 0, 0);
            work.state = 6;
        }
        AdvanceMolePlay(work);
        break;
    }
    case 6:
        if (mtwkGetFrame(scenFindMotionwork(GABT_MOLE_RYO), MotionRegion::LowerBody) > gabtPlayerEndFrame)
            mtwkSetSpeed(scenFindMotionwork(GABT_MOLE_RYO), 0, MotionRegion::LowerBody);
        if (mtwkGetFrame(scenFindMotionwork(GABT_MOLE_GAI), MotionRegion::LowerBody) > gabtOpponentEndFrame)
            mtwkSetSpeed(scenFindMotionwork(GABT_MOLE_GAI), 0, MotionRegion::LowerBody);
        if (!filmCheckFadeTrackColour()) {
            ctrlStopSubtitles();
            CheckHelpIcon(0, 0, CheckHelpIconOp::Set);
            if (work.entry != 99) {
                RetireMole(work);
                return;
            }
            work.state = 0;
            return;
        }
        break;
    default:
        break;
    }
    SetScenarioCharacterTransparency(GABT_MOLE_RYO, .5f);
    SetScenarioCharacterTransparency(GABT_MOLE_GAI, work.alpha);
    UpdateMoleCamera(work);
    GetBattleDataConfig(0, GABT_MOLE_BUTTON);
    ++work.framesElapsed;
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
namespace {
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void StartMoleCamera(void) {
    Vector3 position;
    Vector3i rotation = {0, 0, 0};
    FTBL.camCtrlSetState(9);
    position.x = 287.7f;
    position.y = 118.1f;
    position.z = 75.8f;
    gabtCameraTargetHeight = position.y;
    FTBL.camCtrlSetTargetPosition(&position);
    position.x = 287.7f;
    position.y = 120.7f;
    position.z = 79.4f;
    gabtCameraEyeHeight = position.y;
    FTBL.camCtrlSetNextPosition(&position);
    FTBL.camCtrlSetPerspective(10922);
    FTBL.camCtrlSetNextCamRot(&rotation);
    FTBL.camCtrlToggleSmoothing(1);
    FTBL.camCtrlSetMotionScaleFactor(0.1f);
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
void StartMoleCamera() {
    using enum CameraState;
    camCtrlSetState(Event);
    gabtCameraTargetHeight = 118.1f;
    gabtCameraEyeHeight = 120.7f;
    camCtrlSetTargetPosition(Vector3{.x = 287.70001f, .y = 118.1f, .z = 75.800003f});
    camCtrlSetNextPosition(Vector3{.x = 287.70001f, .y = 120.7f, .z = 79.400002f});
    camCtrlSetPerspective(10922);
    const EulerRotation16 rotation{};
    camCtrlSetNextCamRot(&rotation);
    camCtrlToggleSmoothing(1);
    camCtrlSetMotionScaleFactor(.1f);
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void PrepareMolePresentation(void) {
    FTBL.EV_SetCharacterAlphaEnabled(GABT_RYO, 1);
    FTBL.EV_SetCharacterAlphaEnabled(GABT_GAI, 1);
    FTBL.LoadBlurModelForCharacter_0(GABT_GAI, 0, 0.7f);
    FTBL.figpAssignModeFor(GABT_GAI, 1);
    FTBL.figpSetFlagsBlendForBlur(GABT_GAI, 5, 1);
    FTBL.CheckIsArgEquZero(0, 0);
    FTBL.CheckIsArgEquZero(1, 0);
    {
        float reflector[4] = {0, 0, 0, 0};
        reflector[0] = 1;
        FTBL.SetRefBoardParamsForCharaById(GABT_GAI, 1);
        FTBL.SetScenarioReflectorBoardValues(GABT_GAI, reflector);
        reflector[1] = 0.9f;
        reflector[2] = 0.9f;
        reflector[3] = 0.9f;
        FTBL.SetRefBoardParamsForCharaById(GABT_RYO, 1);
        FTBL.SetScenarioReflectorBoardValues(GABT_RYO, reflector);
        if (FTBL.DoesScenarioCharacterExist(GABT_REFLECTOR))
            FTBL.SetRefBoardParamsForCharaById(GABT_REFLECTOR, 0);
    }
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
void PrepareMolePresentation() {
    EV_SetCharacterAlphaEnabled(GABT_MOLE_RYO, true);
    EV_SetCharacterAlphaEnabled(GABT_MOLE_GAI, true);
    LoadBlurModelForCharacter(GABT_MOLE_GAI, nullptr, .7f);
    figpAssignModeFor(GABT_MOLE_GAI, 1);
    figpSetFlagsBlendForBlur(GABT_MOLE_GAI, 5, 1);
    GabtPresentationNullsub(0);
    GabtPresentationNullsub(1);
    Vector4 reflector{.x = 1, .y = 0, .z = 0, .w = 0};
    EV_SetRefBoardParamsFor(GABT_MOLE_GAI, 1);
    SetScenarioReflectorBoardValues(GABT_MOLE_GAI, &reflector);
    reflector.y = .9f;
    reflector.z = .9f;
    reflector.w = .9f;
    EV_SetRefBoardParamsFor(GABT_MOLE_RYO, 1);
    SetScenarioReflectorBoardValues(GABT_MOLE_RYO, &reflector);
    if (DoesScenarioCharacterExist(GABT_MOLE_REFLECTOR))
        EV_SetRefBoardParamsFor(GABT_MOLE_REFLECTOR, 0);
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void PrepareMolePositions(void) {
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
    EVT_AT_SetPos(GABT_BASE, (shen_name)-1, 287.7f, 118.0f, 77.4f, 0);
    EVT_AT_SetAngY(GABT_BASE, (shen_name)-1, 180.0f, 0);
    FTBL.AT_SetLocalBaseChara(GABT_RYO, GABT_BASE);
    FTBL.AT_SetLocalBaseChara(GABT_GAI, GABT_BASE);
    EVT_AT_SetMot(GABT_RYO, 306, 0.0f, 1.0f, 0, 0);
    EVT_AT_SetPos(GABT_RYO, GABT_BASE, 0.0f, 0.0f, 0.0f, 0);
    EVT_AT_SetAngY(GABT_RYO, GABT_BASE, 180.0f, 0);
    EVT_AT_SetPos(GABT_GAI, GABT_BASE, 2.0f, 0.0f, 0.0f, 0);
    EVT_AT_SetAngY(GABT_GAI, GABT_BASE, 0.0f, 0);
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
void PrepareMolePositions() {
    for (shen_name character : {GABT_MOLE_RYO, GABT_MOLE_GAI}) {
        EV_SetCharaControllerFlags(character, UpdateHeight, NpcCharacterControllerState::Disabled);
        EV_SetCharaControllerFlags(character, ApplyGravity, NpcCharacterControllerState::Disabled);
        EV_SetCharaControllerFlags(character, UpdateHeight | ApplyGravity, NpcCharacterControllerState::Disabled);
    }
    EventSetPosition position{
        .cleanup = 0, .character = GABT_MOLE_BASE, .parent = GABT_MOLE_INVALID, .position = {.x = 287.70001f, .y = 118, .z = 77.4f}, .delay = 0};
    EVT_AT_SetPosRot(&position);
    EventSetAngle angle{.cleanup = 0, .character = GABT_MOLE_BASE, .parent = GABT_MOLE_INVALID, .degrees = 180, .delay = 0};
    EVT_AT_SetAngY_Callback(&angle);
    AT_SetLocalBaseChara(GABT_MOLE_RYO, GABT_MOLE_BASE);
    AT_SetLocalBaseChara(GABT_MOLE_GAI, GABT_MOLE_BASE);
    SetMoleMotion(GABT_MOLE_RYO, 306, 0);
    position.character = GABT_MOLE_RYO;
    position.parent = GABT_MOLE_BASE;
    position.position = {.x = 0, .y = 0, .z = 0};
    EVT_AT_SetPosRot(&position);
    angle.character = GABT_MOLE_RYO;
    angle.parent = GABT_MOLE_BASE;
    EVT_AT_SetAngY_Callback(&angle);
    position.character = GABT_MOLE_GAI;
    position.position = {.x = 2, .y = 0, .z = 0};
    EVT_AT_SetPosRot(&position);
    angle.character = GABT_MOLE_GAI;
    angle.degrees = 0;
    EVT_AT_SetAngY_Callback(&angle);
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
} // namespace
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void GabtDetachCharacterBases(void) {
    Vector3 position;
    Vector3i rotation;
    FTBL.GetCharaPosition(GABT_RYO, (shen_name)-1, &position, 0x40000000);
    FTBL.GetScenarioCharacterEulerAngles(GABT_RYO, &rotation, 0x40000000);
    FTBL.AT_SetLocalBaseChara(GABT_RYO, (shen_name)-1);
    FTBL.EV_AT_SetPos(GABT_RYO, 0x78000000, &position);
    FTBL.EV_AT_SetAngY_0(GABT_RYO, 0x78000000, &rotation, 0);
    FTBL.GetScenarioCharacterEulerAngles(GABT_GAI, &rotation, 0x40000000);
    FTBL.GetCharaPosition(GABT_GAI, (shen_name)-1, &position, 0x40000000);
    FTBL.AT_SetLocalBaseChara(GABT_GAI, (shen_name)-1);
    FTBL.EV_AT_SetPos(GABT_GAI, 0x78000000, &position);
    FTBL.EV_AT_SetAngY_0(GABT_GAI, 0x78000000, &rotation, 0);
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
// @verified - p: preserves absolute position and rotation across each native parent removal.
void GabtDetachCharacterBases() {
    Vector3 position;
    Vector3i rotation;
    EV_GetCharaPosition(GABT_MOLE_RYO, CHARACTER_TRANSLATION_ROOT, &position, recursiveTransform);
    GetScenarioCharacterEulerAngles(GABT_MOLE_RYO, &rotation, recursiveTransform);
    AT_SetLocalBaseChara(GABT_MOLE_RYO, GABT_MOLE_INVALID);
    EV_AT_SetPos(GABT_MOLE_RYO, recursivePosition, position);
    EV_AT_SetAngY(GABT_MOLE_RYO, recursivePosition, rotation);
    GetScenarioCharacterEulerAngles(GABT_MOLE_GAI, &rotation, recursiveTransform);
    EV_GetCharaPosition(GABT_MOLE_GAI, CHARACTER_TRANSLATION_ROOT, &position, recursiveTransform);
    AT_SetLocalBaseChara(GABT_MOLE_GAI, GABT_MOLE_INVALID);
    EV_AT_SetPos(GABT_MOLE_GAI, recursivePosition, position);
    EV_AT_SetAngY(GABT_MOLE_GAI, recursivePosition, rotation);
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
int GabtUpdateMoleOpponent(GabtMoleWork *work) {
    Vector3 attackPlayer, player, opponent;
    Vector3i rotation;
    float delta;
    switch (work->opponentState) {
    case 0: {
        delta = work->orbitSign * work->orbitSpeed;
        if (work->ticksLeft % 30 == 0)
            work->targetSpeed = 1.0f + FTBL.GetRandomNumberInRange(2.0f);
        if (work->orbitSpeed < work->targetSpeed)
            work->orbitSpeed += 0.5f;
        else if (work->orbitSpeed > work->targetSpeed)
            work->orbitSpeed -= 0.5f;
        work->orbitAngle += delta;
        {
            int turn = 0;
            if (work->orbitAngle <= 0.2f) {
                work->orbitAngle = 0.2f;
                turn = 1;
            } else if (work->orbitAngle >= 178.0f) {
                work->orbitAngle = 178.0f;
                turn = 1;
            }
            if (turn) {
                work->spinSign = work->orbitSign;
                if (work->ticksLeft < 3600 && (FTBL.shenGetRandomInt32(2) & 1))
                    work->opponentState = 1;
                else
                    work->opponentState = 2;
            }
        }
        if (work->rotationOffset != 0) {
            work->rotationOffset += work->spinSign * work->orbitSpeed * 5.0f;
            if (work->rotationOffset <= -360.0f || work->rotationOffset >= 360.0f)
                work->rotationOffset = 0;
        }
        work->radius += 0.05f;
        if (work->radius > 1.6f)
            work->radius = 1.6f;
        if (work->rotationOffset == 0 && work->ticksLeft < 4320 && work->ticksLeft > 1799 && work->ticksLeft % 100 == 0 &&
            FTBL.GetRandomNumberInRange(1.0f) <= work->difficulty && work->previousOrbitSign != work->orbitSign) {
            EVT_AT_SetSound(0x108ab, 3);
            work->previousOrbitSign = work->spinSign = work->orbitSign;
            work->opponentState = 1;
            break;
        }
        {
            int nearDirection = 0;
            ++work->enemyWait;
            if (work->enemyWait > (int)work->waitLimit) {
                int i;
                for (i = 0; i < 5; ++i) {
                    if (GabtIsMoleAngleAligned(work, i)) {
                        nearDirection = 1;
                        break;
                    }
                }
            } else
                nearDirection = GabtIsMoleAngleAligned(work, work->randomSector);
            if (work->enemyWait > 60 && nearDirection && work->rotationOffset == 0 && work->radius == 1.6f &&
                ((FTBL.shenGetRandomInt32(2) & 1) || work->enemyWait > (int)work->waitLimit)) {
                float speed;
                EVT_AT_SetMot(GABT_GAI, 355, 0.0f, 1.0f, 0, 0);
                speed = (work->ticksLeft - 900) / 3600.0f * 0.54999995f;
                if (speed < 0)
                    speed = 0;
                FTBL.mtwkSetSpeed(FTBL.scenFindMotionwork(GABT_GAI), speed + 0.75f, 0);
                work->randomSector = FTBL.shenGetRandomInt32(5);
                work->opponentState = 3;
            } else if (FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(GABT_GAI), 65, 1, 0)) {
                if (work->orbitSpeed < 0) {
                    EVT_AT_SetMot(GABT_GAI, 585, 0.0f, 1.0f, 0, 0);
                    FTBL.mtwkSetSpeed(FTBL.scenFindMotionwork(GABT_GAI), 0.5f, 0);
                } else {
                    EVT_AT_SetMot(GABT_GAI, 584, 0.0f, 1.0f, 0, 0);
                    FTBL.mtwkSetSpeed(FTBL.scenFindMotionwork(GABT_GAI), 0.5f, 0);
                }
            }
            break;
        }
    }
    case 1:
    case 2:
        work->rotationOffset += work->spinSign * 3.0f * 5.0f;
        if (work->rotationOffset > 180.0f || work->rotationOffset < -180.0f) {
            work->orbitSign = -work->spinSign;
            work->opponentState = 0;
        }
        break;
    case 4:
        work->rotationOffset += work->spinSign * work->orbitSpeed * 4.0f;
        if (work->rotationOffset <= -360.0f || work->rotationOffset >= 360.0f) {
            work->rotationOffset = 0;
            work->orbitSign = work->spinSign;
            work->opponentState = 0;
        }
        break;
    case 3:
        if (FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(GABT_GAI), 65, 1, 0)) {
            work->enemyWait = 0;
            FTBL.GetCharaPosition(GABT_RYO, (shen_name)-1, &attackPlayer, 0x40000000);
            FTBL.GetCharaPosition(GABT_GAI, (shen_name)-1, &player, 0x40000000);
            attackPlayer.x -= player.x;
            attackPlayer.z -= player.z;
            {
                float distance = sqrtf(attackPlayer.x * attackPlayer.x + attackPlayer.z * attackPlayer.z);
                work->radius = distance + 0.25f;
            }
            if (work->orbitAngle < 90.0f)
                work->spinSign = 1;
            else
                work->spinSign = -1;
            if (work->spinSign < 0)
                work->rotationOffset = -180.0f;
            else
                work->rotationOffset = 180.0f;
            work->orbitSpeed = 3.0f;
            if (FTBL.shenGetRandomInt32(4) & 1)
                work->opponentState = 4;
            else {
                float distance = sqrtf(attackPlayer.x * attackPlayer.x + attackPlayer.z * attackPlayer.z);
                work->radius = distance - 0.25f;
                work->rotationOffset = 0;
                work->opponentState = 0;
            }
            return 0;
        }
        break;
    case 5:
        delta = work->orbitSign * 3.0f;
        delta *= 4.0f;
        work->orbitAngle += delta;
        if (work->alpha <= work->alphaThreshold)
            work->opponentState = 0;
        break;
    }
    switch (work->opponentState) {
    case 0:
    case 1:
    case 2:
    case 4:
    case 5:
        GabtUpdateMoleOrbit(work);
        break;
    }
    FTBL.GetCharaPosition(GABT_RYO, (shen_name)-1, &player, 0x40000000);
    FTBL.GetCharaPosition(GABT_GAI, (shen_name)-1, &opponent, 0x40000000);
    {
        int yaw;
        player.x -= opponent.x;
        player.z -= opponent.z;
        yaw = FTBL.InverseFixedAtan2(player.x, player.z);
        FTBL.GetScenarioCharacterEulerAngles(GABT_GAI, &rotation, 0x40000000);
        rotation.y = yaw;
    }
    FTBL.EV_AT_SetAngY_0(GABT_GAI, 0x78000000, &rotation, 0);
    return 0;
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
// @verified - p: opponent state graph, including the float wait-limit's native signed DWORD comparison and state3 early return.
void GabtUpdateMoleOpponent(GabtMoleWork *pointer) {
    GabtMoleWork &work = *pointer;
    switch (work.opponentState) {
    case 0: {
        const float delta = work.orbitSign * work.orbitSpeed;
        if (work.ticksLeft % 30 == 0)
            work.targetSpeed = GetRandomNumberInRange(2) + 1;
        if (work.targetSpeed > work.orbitSpeed)
            work.orbitSpeed = static_cast<float>(work.orbitSpeed + .5);
        else if (work.orbitSpeed > work.targetSpeed)
            work.orbitSpeed = static_cast<float>(work.orbitSpeed - .5);
        work.orbitAngle += delta;
        if (work.orbitAngle <= .2f || work.orbitAngle >= 178) {
            work.orbitAngle = work.orbitAngle <= .2f ? .2f : 178;
            work.spinSign = work.orbitSign;
            work.opponentState = work.ticksLeft < 3600 && (shenGetRandomInt32(2) & 1) ? 1 : 2;
        }
        if (work.rotationOffset != 0) {
            work.rotationOffset += work.spinSign * work.orbitSpeed * 5;
            if (work.rotationOffset <= -360 || work.rotationOffset >= 360)
                work.rotationOffset = 0;
        }
        work.radius = std::min(work.radius + .050000001f, 1.6f);
        if (work.rotationOffset == 0 && static_cast<std::uint32_t>(work.ticksLeft - 1800) <= 0x9d7U && work.ticksLeft % 100 == 0 &&
            work.difficulty >= GetRandomNumberInRange(1) && work.previousOrbitSign != work.orbitSign) {
            EVT_AT_SetSound(0x108ab, 3);
            work.spinSign = work.orbitSign;
            work.previousOrbitSign = work.orbitSign;
            work.opponentState = 1;
            break;
        }
        ++work.enemyWait;
        bool nearDirection = false;
        const std::int32_t waitBits = std::bit_cast<std::int32_t>(work.waitLimit);
        if (work.enemyWait <= waitBits)
            nearDirection = std::fabs(GABT_MOLE_ANGLES[work.randomSector] - work.orbitAngle) < 1.5f;
        else
            for (float angle : GABT_MOLE_ANGLES)
                if (std::fabs(angle - work.orbitAngle) < 1.5f) {
                    nearDirection = true;
                    break;
                }
        if (work.enemyWait > 60 && nearDirection && work.rotationOffset == 0 && work.radius == 1.6f &&
            ((shenGetRandomInt32(2) & 1) || work.enemyWait > waitBits)) {
            EVT_AT_SetMot(GABT_MOLE_GAI, 0x163, 0, 1, 0, 0);
            const float speed = std::fmax(0.0f, (work.ticksLeft - 900) / 3600.0f * .54999995f) + .75f;
            mtwkSetSpeed(scenFindMotionwork(GABT_MOLE_GAI), speed, MotionRegion::LowerBody);
            work.randomSector = shenGetRandomInt32(5);
            work.opponentState = 3;
        } else if (mtwkSetRegionFlag(scenFindMotionwork(GABT_MOLE_GAI), 65, 1, MotionRegion::LowerBody)) {
            EVT_AT_SetMot(GABT_MOLE_GAI, work.orbitSpeed >= 0 ? 0x248 : 0x249, 0, 1, 0, 0);
            mtwkSetSpeed(scenFindMotionwork(GABT_MOLE_GAI), .5f, MotionRegion::LowerBody);
        }
        break;
    }
    case 1:
    case 2:
        work.rotationOffset += work.spinSign * 3.0f * 5;
        if (work.rotationOffset > 180 || work.rotationOffset < -180) {
            work.orbitSign = -work.spinSign;
            work.opponentState = 0;
        }
        break;
    case 3:
        if (mtwkSetRegionFlag(scenFindMotionwork(GABT_MOLE_GAI), 65, 1, MotionRegion::LowerBody)) {
            work.enemyWait = 0;
            const float distance = MoleCharacterDistance();
            work.radius = distance + .25f;
            work.spinSign = work.orbitAngle >= 90 ? -1 : 1;
            work.rotationOffset = work.spinSign >= 0 ? 180.0f : -180.0f;
            work.orbitSpeed = 3;
            if (shenGetRandomInt32(4) & 1)
                work.opponentState = 4;
            else {
                work.rotationOffset = 0;
                work.opponentState = 0;
                work.radius = distance - .25f;
            }
            return;
        }
        break;
    case 4:
        work.rotationOffset += work.spinSign * work.orbitSpeed * 4;
        if (work.rotationOffset <= -360 || work.rotationOffset >= 360) {
            work.orbitSign = work.spinSign;
            work.rotationOffset = 0;
            work.opponentState = 0;
        }
        break;
    case 5:
        work.orbitAngle += work.orbitSign * 3.0f * 4;
        if (work.alphaThreshold >= work.alpha)
            work.opponentState = 0;
        break;
    default:
        break;
    }
    if (work.opponentState >= 0 && (work.opponentState <= 2 || static_cast<std::uint32_t>(work.opponentState - 4) <= 1))
        GabtUpdateMoleOrbit(&work);
    Vector3 player, opponent;
    Vector3i rotation;
    EV_GetCharaPosition(GABT_MOLE_RYO, CHARACTER_TRANSLATION_ROOT, &player, recursiveTransform);
    EV_GetCharaPosition(GABT_MOLE_GAI, CHARACTER_TRANSLATION_ROOT, &opponent, recursiveTransform);
    const std::int32_t yaw = InverseFixedAtan2(player.x - opponent.x, player.z - opponent.z);
    GetScenarioCharacterEulerAngles(GABT_MOLE_GAI, &rotation, recursiveTransform);
    rotation.y = yaw;
    EV_AT_SetAngY(GABT_MOLE_GAI, recursivePosition, rotation);
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void GabtUpdateMoleOrbit(GabtMoleWork *work) {
    Vector3 position;
    float cosine, sine;
    FTBL.GetCharaPosition(GABT_RYO, (shen_name)-1, &position, 0x40000000);
    cosine = FTBL.CalculateFixedCosine((int)(work->orbitAngle * 8192.0f / 45.0f) & 0xffff);
    sine = -FTBL.CalculateFixedSine((int)(work->orbitAngle * 8192.0f / 45.0f) & 0xffff);
    position.x += cosine * work->radius;
    position.z += sine * work->radius;
    cosine = FTBL.CalculateFixedCosine((int)((work->orbitAngle + work->rotationOffset) * 8192.0f / 45.0f) & 0xffff);
    sine = -FTBL.CalculateFixedSine((int)((work->orbitAngle + work->rotationOffset) * 8192.0f / 45.0f) & 0xffff);
    position.x += cosine * 0.25f;
    position.z += sine * 0.25f;
    FTBL.EV_AT_SetPos(GABT_GAI, 0x78000000, &position);
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
// @verified - p
void GabtUpdateMoleOrbit(GabtMoleWork *work) {
    Vector3 position;
    EV_GetCharaPosition(GABT_MOLE_RYO, CHARACTER_TRANSLATION_ROOT, &position, recursiveTransform);
    const std::uint16_t orbit = MoleFixedAngle(work->orbitAngle), rotation = MoleFixedAngle(work->orbitAngle + work->rotationOffset);
    position.x += work->radius * cos_fixed16(orbit);
    position.z -= work->radius * sin_fixed16(static_cast<std::int16_t>(orbit));
    position.x += cos_fixed16(rotation) * .25f;
    position.z -= sin_fixed16(static_cast<std::int16_t>(rotation)) * .25f;
    EV_AT_SetPos(GABT_MOLE_GAI, recursivePosition, position);
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
int GabtProcessMoleInput(GabtMoleWork *work) {
    unsigned int input = GabtLatchMoleInput();
    unsigned int direction = input & 0xd000;
    unsigned int attack = input & 4;
    unsigned int held = FTBL.GetCurrentControlInput(0) & 0xd000;
    switch (work->inputState) {
    case 0:
        if (direction && !attack) {
            int i = 0;
            for (i = 0; i < 5; ++i) {
                if (direction == gabtMoleDirections[i])
                    break;
            }
            work->targetDirection = i;
            work->interpolationFrames = 7;
            EVT_AT_SetMot(GABT_RYO, 409, 0.0f, 1.0f, 0x40000000, 0);
            work->inputState = 1;
        } else if (BeginMoleAttack(work, held, attack))
            work->inputState = 2;
        break;
    case 1:
        if (BeginMoleAttack(work, held, attack))
            work->inputState = 2;
        else if (FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(GABT_RYO), 65, 1, 0) && !work->interpolationFrames) {
            work->currentDirection = work->targetDirection;
            EVT_AT_SetMot(GABT_RYO, 306, 0.0f, 1.0f, 0, 0);
            work->inputState = 0;
        }
        break;
    case 2:
        if (--work->inputFrames == 0) {
            work->interpolationFrames = 0;
            if (work->currentDirection != work->targetDirection)
                work->interpolationFrames = 7;
            EVT_AT_SetMot(GABT_RYO, 306, 0.0f, 1.0f, 0, 0);
            work->inputState = 3;
        } else if ((unsigned int)(work->inputFrames - 3) <= 5 && work->targetDirection == work->sector) {
            if (work->opponentState == 3 && work->ticksLeft <= 5100) {
                if (work->alpha > 0.5f)
                    return 1;
            } else if (work->opponentState != 5) {
                if (work->alpha > work->alphaThreshold) {
                    Vector3 player, opponent;
                    float distance;
                    if (work->orbitAngle < 90)
                        work->orbitSign = 1;
                    else
                        work->orbitSign = -1;
                    FTBL.GetCharaPosition(GABT_RYO, (shen_name)-1, &player, 0x40000000);
                    FTBL.GetCharaPosition(GABT_GAI, (shen_name)-1, &opponent, 0x40000000);
                    player.x -= opponent.x;
                    player.z -= opponent.z;
                    work->rotationOffset = 0;
                    distance = sqrtf(player.x * player.x + player.z * player.z);
                    work->radius = distance - 0.25f;
                    work->opponentState = 5;
                }
                return -1;
            }
        }
        break;
    case 3:
        if (!work->interpolationFrames) {
            work->currentDirection = work->targetDirection;
            work->inputState = 0;
        }
        break;
    }
    if (work->interpolationFrames) {
        Vector3i rotation = {0, 0, 0};
        if (work->currentDirection != work->targetDirection) {
            float currentAngle = gabtMoleAngles[work->currentDirection];
            float targetAngle = gabtMoleAngles[work->targetDirection];
            float currentWeight = work->interpolationFrames / 7.0f;
            float targetWeight = (7 - work->interpolationFrames) / 7.0f;
            float angle;
            currentAngle *= currentWeight;
            currentAngle += targetAngle * targetWeight;
            angle = currentAngle;
            rotation.y = ((int)(angle * 8192.0f / 45.0f) & 0xffff) - 0x4000;
            FTBL.EV_AT_SetAngY_0(GABT_RYO, 0x78000000, &rotation, 0);
        }
        --work->interpolationFrames;
    }
    return 0;
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
// @verified - p: playerinput; direction masks outside the five authored combinations are a native caller precondition.
std::int32_t GabtProcessMoleInput(GabtMoleWork *pointer) {
    GabtMoleWork &work = *pointer;
    const std::uint32_t input = GabtLatchMoleInput(), direction = input & 0xd000U, attack = input & 4U;
    const std::uint32_t held = static_cast<std::uint32_t>(GetCurrentControlInput(INPUT_HELD)) & 0xd000U;
    switch (work.inputState) {
    case 0:
        if (direction && !attack) {
            work.targetDirection = MoleDirectionIndex(direction);
            work.interpolationFrames = 7;
            SetMoleMotion(GABT_MOLE_RYO, 409, 0x40000000U);
            work.inputState = 1;
        } else if (BeginMoleAttack(work, held, attack))
            work.inputState = 2;
        break;
    case 1:
        if (BeginMoleAttack(work, held, attack))
            work.inputState = 2;
        else if (mtwkSetRegionFlag(scenFindMotionwork(GABT_MOLE_RYO), 65, 1, MotionRegion::LowerBody) && !work.interpolationFrames) {
            work.currentDirection = work.targetDirection;
            SetMoleMotion(GABT_MOLE_RYO, 306, 0);
            work.inputState = 0;
        }
        break;
    case 2:
        if (work.inputFrames-- == 1) {
            work.interpolationFrames = work.currentDirection != work.targetDirection ? 7 : 0;
            SetMoleMotion(GABT_MOLE_RYO, 306, 0);
            work.inputState = 3;
        } else if (static_cast<std::uint32_t>(work.inputFrames - 3) <= 5 && work.targetDirection == work.sector) {
            if (work.opponentState == 3 && work.ticksLeft <= 5100) {
                if (work.alpha > .5f)
                    return 1;
            } else if (work.opponentState != 5) {
                if (work.alpha > work.alphaThreshold) {
                    work.orbitSign = work.orbitAngle < 90 ? 1 : -1;
                    work.rotationOffset = 0;
                    work.radius = MoleCharacterDistance() - .25f;
                    work.opponentState = 5;
                }
                return -1;
            }
        }
        break;
    case 3:
        if (!work.interpolationFrames) {
            work.currentDirection = work.targetDirection;
            work.inputState = 0;
        }
        break;
    default:
        break;
    }
    if (work.interpolationFrames) {
        if (work.currentDirection != work.targetDirection) {
            const float angle = (7 - work.interpolationFrames) / 7.0f * GABT_MOLE_ANGLES[work.targetDirection] +
                work.interpolationFrames / 7.0f * GABT_MOLE_ANGLES[work.currentDirection];
            const Vector3i rotation{.x = 0, .y = static_cast<std::int32_t>(angle * 8192.0f / 45.0f) - 0x4000, .z = 0};
            EV_AT_SetAngY(GABT_MOLE_RYO, recursivePosition, rotation);
        }
        --work.interpolationFrames;
    }
    return 0;
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
namespace {
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
int BeginMoleAttack(GabtMoleWork *work, unsigned int direction, unsigned int attack) {
    unsigned int animation;
    Vector3i rotation = {0, 0, 0};
    if (!attack)
        return 0;
    if (work->interpolationFrames || work->inputState == 1)
        work->currentDirection = work->targetDirection;
    animation = 9479;
    if (direction) {
        int i = 0;
        for (i = 0; i < 5; ++i) {
            if (direction == gabtMoleDirections[i])
                break;
        }
        work->targetDirection = i;
        switch (i - work->currentDirection) {
        case -4:
        case 4:
            animation = 9484;
            work->currentDirection = 4 - work->currentDirection;
            break;
        case 3:
            ++work->currentDirection;
        case 2:
            animation = 9482;
            break;
        case 1:
            animation = 9480;
            break;
        case -3:
            --work->currentDirection;
        case -2:
            animation = 9483;
            break;
        case -1:
            animation = 9481;
            break;
        }
    }
    rotation.y = ((int)(gabtMoleAngles[work->currentDirection] * 8192.0f / 45.0f) & 0xffff) - 0x4000;
    FTBL.EV_AT_SetAngY_0(GABT_RYO, 0x78000000, &rotation, 0);
    EVT_AT_SetMot(GABT_RYO, animation, 0.0f, 1.0f, 0x40000000, 0);
    FTBL.mtwkSetSpeed(FTBL.scenFindMotionwork(GABT_RYO), 1.0f, 0);
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(GABT_RYO), 0, 2);
    work->inputFrames = 15;
    work->interpolationFrames = 0;
    return 1;
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
bool BeginMoleAttack(GabtMoleWork &work, std::uint32_t direction, std::uint32_t attack) {
    if (!attack)
        return false;
    if (work.interpolationFrames || work.inputState == 1)
        work.currentDirection = work.targetDirection;
    std::uint32_t animation = 9479;
    if (direction) {
        work.targetDirection = MoleDirectionIndex(direction);
        switch (work.targetDirection - work.currentDirection) {
        case -4:
        case 4:
            animation = 9484;
            work.currentDirection = 4 - work.currentDirection;
            break;
        case -3:
            --work.currentDirection;
            animation = 9483;
            break;
        case -2:
            animation = 9483;
            break;
        case -1:
            animation = 9481;
            break;
        case 1:
            animation = 9480;
            break;
        case 2:
            animation = 9482;
            break;
        case 3:
            ++work.currentDirection;
            animation = 9482;
            break;
        default:
            break;
        }
    }
    const Vector3i rotation{.x = 0, .y = static_cast<std::int32_t>(GABT_MOLE_ANGLES[work.currentDirection] * 8192.0f / 45.0f) - 0x4000, .z = 0};
    EV_AT_SetAngY(GABT_MOLE_RYO, recursivePosition, rotation);
    SetMoleMotion(GABT_MOLE_RYO, animation, 0x40000000U);
    mtwkSetSpeed(scenFindMotionwork(GABT_MOLE_RYO), 1, MotionRegion::LowerBody);
    mtwkSetExtraFlag(scenFindMotionwork(GABT_MOLE_RYO), 0, 2);
    work.inputFrames = 15;
    return true;
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
int GabtIsMoleAngleAligned(GabtMoleWork *work, int direction) {
    float difference = gabtMoleAngles[direction] - work->orbitAngle;
    if (difference < 0)
        difference = -difference;
    if (difference < 1.5f)
        return 1;
    return 0;
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
} // namespace
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void GabtUpdateMoleReflector(GabtMoleWork *work) {
    float reflector[4] = {1, 0, 0.2f, 0};
    if (work->opponentState == 3) {
        if (work->alpha > 0.7f)
            work->alpha -= 0.1f;
        else if (work->alpha < 0.6f)
            work->alpha += 0.1f;
    } else if (work->opponentState == 1) {
        if (work->alpha > 0.35f)
            work->alpha -= 0.05f;
        else if (work->alpha < 0.3f)
            work->alpha += 0.05f;
    } else {
        if (work->opponentState == 5)
            work->alpha -= 0.05f;
        else
            work->alpha -= 0.02f;
        if (work->alpha < work->alphaThreshold)
            work->alpha = work->alphaThreshold;
    }
    reflector[2] = work->alpha;
    reflector[1] = reflector[2] - 0.2f;
    if (reflector[1] < 0)
        reflector[1] = 0;
    reflector[3] = work->alpha - 0.2f;
    if (reflector[3] < 0)
        reflector[3] = 0;
    if (work->ticksLeft < 3600 && work->alphaThreshold < 0.3f && work->ticksLeft > 0 && work->ticksLeft % 20 == 0)
        work->alphaThreshold += 0.005f;
    FTBL.SetRefBoardParamsForCharaById(GABT_GAI, 1);
    FTBL.SetScenarioReflectorBoardValues(GABT_GAI, reflector);
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
// @verified - p
void GabtUpdateMoleReflector(GabtMoleWork *pointer) {
    GabtMoleWork &work = *pointer;
    if (work.opponentState == 3) {
        if (work.alpha > .69999999f)
            work.alpha -= .1f;
        else if (work.alpha < .60000002f)
            work.alpha += .1f;
    } else if (work.opponentState == 1) {
        if (work.alpha > .34999999f)
            work.alpha -= .050000001f;
        else if (work.alpha < .30000001f)
            work.alpha += .050000001f;
    } else {
        work.alpha -= work.opponentState == 5 ? .050000001f : .02f;
        if (work.alpha < work.alphaThreshold)
            work.alpha = work.alphaThreshold;
    }
    const float reflected = std::max(work.alpha - .2f, 0.0f);
    const Vector4 reflector{.x = 1, .y = reflected, .z = work.alpha, .w = reflected};
    if (work.ticksLeft < 3600 && work.alphaThreshold < .30000001f && work.ticksLeft > 0 && work.ticksLeft % 20 == 0)
        work.alphaThreshold += .0049999999f;
    EV_SetRefBoardParamsFor(GABT_MOLE_GAI, 1);
    SetScenarioReflectorBoardValues(GABT_MOLE_GAI, &reflector);
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
namespace {
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void UpdateMoleCamera(GabtMoleWork *work) {
    Vector3 position;
    if (work->ticksLeft > 4500) {
        gabtCameraEyeHeight += 0.0008888889f;
        gabtCameraTargetHeight -= 0.00022222222f;
    } else if ((work->ticksLeft / 900) & 1) {
        gabtCameraEyeHeight += 0.003111111f;
        gabtCameraTargetHeight -= 0.0013333334f;
    } else {
        gabtCameraEyeHeight -= 0.003111111f;
        gabtCameraTargetHeight += 0.0013333334f;
    }
    position.x = 287.7f;
    position.z = 79.4f;
    position.y = gabtCameraEyeHeight;
    FTBL.camCtrlSetNextPosition(&position);
    position.x = 287.7f;
    position.z = 75.8f;
    position.y = gabtCameraTargetHeight;
    FTBL.camCtrlSetTargetPosition(&position);
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
void UpdateMoleCamera(const GabtMoleWork &work) {
    if (work.ticksLeft > 4500) {
        gabtCameraEyeHeight += .0008888889f;
        gabtCameraTargetHeight -= .00022222222f;
    } else if ((work.ticksLeft / 900) & 1) {
        gabtCameraEyeHeight += .003111111f;
        gabtCameraTargetHeight -= .0013333334f;
    } else {
        gabtCameraEyeHeight -= .003111111f;
        gabtCameraTargetHeight += .0013333334f;
    }
    camCtrlSetNextPosition(Vector3{.x = 287.70001f, .y = gabtCameraEyeHeight, .z = 79.400002f});
    camCtrlSetTargetPosition(Vector3{.x = 287.70001f, .y = gabtCameraTargetHeight, .z = 75.800003f});
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void ResetGabtMoleInput(void) {
    gabtLatchedButtons = 0;
    gabtInputArmed = 1;
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
} // namespace
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
unsigned int GabtLatchMoleInput(void) {
    unsigned int buttons = FTBL.GetCurrentControlInput(7);
    buttons &= 0xf606;
    if (gabtInputArmed) {
        if (buttons && buttons != 0xf606) {
            gabtLatchedButtons = buttons;
            gabtInputArmed = 0;
            return 0;
        }
        return buttons;
    }
    if (buttons)
        gabtLatchedButtons &= FTBL.GetCurrentControlInput(0);
    buttons |= gabtLatchedButtons;
    gabtLatchedButtons = 0;
    gabtInputArmed = 1;
    return buttons;
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
// @verified - p: input capture deliberately waits for a second poll and retains the native invalid-combination admission.
std::uint32_t GabtLatchMoleInput() {
    std::uint32_t buttons = static_cast<std::uint32_t>(GetCurrentControlInput(INPUT_NEW_PRESSES)) & 0xf606U;
    if (gabtInputArmed) {
        if (buttons && buttons != 62982) {
            gabtLatchedButtons = static_cast<std::int32_t>(buttons);
            gabtInputArmed = 0;
            return 0;
        }
    } else {
        const std::uint32_t held = buttons ? static_cast<std::uint32_t>(GetCurrentControlInput(INPUT_HELD)) & gabtLatchedButtons : gabtLatchedButtons;
        buttons |= held;
        gabtLatchedButtons = 0;
        gabtInputArmed = 1;
    }
    return buttons;
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void GabtSetSceneryVisible(shen_name character, int visible) {
    if (visible) {
        FTBL.EV_EnableCharacterDisplay(character);
        FTBL.EV_EnsureCharacterDraw(character);
    } else {
        FTBL.EV_DisableCharacterDisplay(character);
        FTBL.EV_ToggleCharacterFlag(character);
    }
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
} // namespace shenmue::s2::areas
#endif
