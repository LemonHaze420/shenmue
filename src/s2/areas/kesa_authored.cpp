#include "s2/areas/area_kesa.hpp"
#if !defined(SHENMUE_EVENT_OVERLAY)
#include "s2/areas/kesa_tables.hpp"
#include "s2/author.hpp"
#include "s2/camera.hpp"
#include "s2/character.hpp"
#include "s2/conversation.hpp"
#include "s2/event_characters.hpp"
#include "s2/event_runtime.hpp"
#include "s2/fog.hpp"
#include "s2/input.hpp"
#include "s2/lighting.hpp"
#include "s2/map_assets.hpp"
#include "s2/model_component.hpp"
#include "s2/motion_work.hpp"
#include "s2/npc.hpp"
#include "s2/npc_package.hpp"
#include "s2/pak.hpp"
#include "s2/particle_effects.hpp"
#include "s2/scene_data.hpp"
#include "s2/screen_film.hpp"
#include "s2/sound_program.hpp"
#include "s2/ui.hpp"
#include "s2/weather.hpp"
#include "s2/world_render.hpp"
#include <bit>
namespace shenmue::s2::areas {
namespace {
float openingWidth, openingHeight, openingLight, preparationAlpha, preparationLight, endingLightEnvelope, endingFog;
std::int32_t preparationPart, preparationWait, endingLight;
constexpr shen_name swordGlow{SHEN_NAME(a956)}, halo{SHEN_NAME(HLGT)}, specular{SHEN_NAME(SPEC)}, effectThree{SHEN_NAME(EFF3)}, sword{SHEN_NAME(TAMA)};
constexpr Vector3 firePositions[]{{136.17f, 106.64f, -10.8f}, {139.3f, 109.75f, -11.3f}, {134.07f, 107.19f, -13.497f}, {132.267f, 107.99f, -15.31f},
    {129.535f, 108.8f, -17.116f}, {125.854f, 108.26f, -17.91f}, {121.573f, 107.77f, -18.812f}, {117.73f, 110.28f, -19.855f}};

} // namespace

namespace {
void SetTorchFlag(std::int32_t value);
void Black();
void Reveal();
void ApplyPart(shen_name character, std::uint16_t part, Vector3 &position, Vector3i *rotation, EventCharacterPartTransformMode mode);
void ActivateEndingInstance(std::int32_t index);
} // namespace
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_KESA_OPENING_DATA)
Vector3 kesaOpeningEndPosition = {68, 97, 88.7f};
Vector3i kesaOpeningEndRotation = {0, 0, 0};
Vector3 kesaCaveEndPosition = {66, 100.68f, 34};
Vector3i kesaCaveEndRotation = {0, 54614, 0};
static float kesaOpeningWidth;
static float kesaOpeningHeight;
static float kesaOpeningLight;
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_KESA_PREPARATION_DATA)
Vector3i kesaPreparationRotation = {0, 0, 0};
Vector3 kesaPreparationZero = {0, 0, 0};
Vector3 kesaHiddenTorchPosition = {0, -1000, 0};
Vector3 kesaVisibleSpecularScale = {1, 1, 1};
Vector3 kesaHiddenSpecularScale = {0, 0, 0};
static float kesaPreparationAlpha;
static float kesaPreparationLight;
static int kesaPreparationWait;
static int kesaPreparationPart;
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_KESA_ENDING_DATA)
int kesaEndingLight = 0;
float kesaEndingFog = .25f;
static float kesaEndingLightEnvelope;
static float kesaEndingLightOffset;
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_KESA_DISCOVERY)
void KesaSwordDiscoveryLoop(void *data) {
    int frame;
    KesaUpdateTorchLights((short)kesaAuthors[4].playerLight, (short)kesaAuthors[4].companionLight);
    frame = FTBL.EV_authSceneCtrl(-6);
    switch (frame) {
    case 290:
    case 1571:
    case 2451:
        FTBL.EV_SetPlayerFlag(12, 2228, 1);
        break;
    case 1361:
    case 2400:
    case 3021:
        FTBL.EV_SetPlayerFlag(12, 2228, 0);
        break;
    }
    if (!FTBL.EV_authSceneCtrl(-1)) {
        FTBL.SetScreenFilmFade(0, 255, 0, 0, 0, 255, 0, 0, 0);
        FTBL.EV_stepSetFlags(510, 0);
        KesaFinishAuthor();
    }
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
void KesaSwordDiscoveryLoop(void *) {
    const auto frame = static_cast<std::int32_t>(EV_authSceneCtrl(AuthSceneCtrl::GetCurrentFrame));
    KesaUpdateAuthorPostEffects(frame);
    KesaUpdateTorchLights(kesaAuthors[4].playerLight, kesaAuthors[4].companionLight);
    switch (frame) {
    case 0:
    case 2550:
        camCtrlResetClipDistances();
        break;
    case 290:
    case 1571:
    case 2451:
        SetTorchFlag(1);
        break;
    case 1361:
    case 2400:
    case 3021:
        SetTorchFlag(0);
        break;
    case 1450:
        camCtrlSetClipDistances(.01f, 2200);
        break;
    default:
        break;
    }
    if (!EV_authSceneCtrl(AuthSceneCtrl::IsLoaded)) {
        camCtrlResetClipDistances();
        SetTorchFlag(0);
        Black();
        EV_stepSetFlags(0, 510);
        KesaFinishAuthor();
    }
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_KESA_PREPARATION)
void KesaSwordPreparationLoop(void *data) {
    int frame = FTBL.EV_authSceneCtrl(-6);
    switch (frame) {
    case 1:
        FTBL.EV_AT_SetPos(KESA_TORCH, 0x78000000, &kesaHiddenTorchPosition);
        FTBL.EV_EnableCharacterDisplay(SHEN_NAME4('a', 'a', '7', '5'));
        FTBL.EV_EnableCharacterDisplay(SHEN_NAME4('a', 'a', '3', '6'));
        FTBL.EV_EnableCharacterDisplay(SHEN_NAME4('E', 'F', 'F', '3'));
        FTBL.EV_EnsureCharacterDraw(SHEN_NAME4('E', 'F', 'F', '3'));
        FTBL.EV_EnsureCharacterDraw(SHEN_NAME4('a', '9', '5', '6'));
        FTBL.EV_EnsureCharacterDraw(SHEN_NAME4('H', 'L', 'G', 'T'));
        FTBL.EV_DisableCharacterDisplay(KESA_TORCH);
        FTBL.SetScenarioCharacterTransparency(SHEN_NAME4('E', 'F', 'F', '3'), 0.0f);
        FTBL.SetScenarioCharacterTransparency(SHEN_NAME4('a', '9', '5', '6'), 0.0f);
        FTBL.SetScenarioCharacterTransparency(SHEN_NAME4('H', 'L', 'G', 'T'), 0.0f);
        FTBL.AT_SetLocalBaseChara(SHEN_NAME4('S', 'P', 'E', 'C'), SHEN_NAME4('a', 'a', '3', '9'));
        FTBL.EV_AT_SetPos(SHEN_NAME4('S', 'P', 'E', 'C'), 0x38000000, &kesaPreparationZero);
        FTBL.EV_AT_SetAngY_0(SHEN_NAME4('S', 'P', 'E', 'C'), 0x38000000, &kesaPreparationRotation, 0);
        FTBL.EV_EnableCharacterDisplay(SHEN_NAME4('S', 'P', 'E', 'C'));
        for (kesaPreparationPart = 152; kesaPreparationPart < 160; ++kesaPreparationPart) {
            FTBL.scenApplyPosOrRotToChildId(SHEN_NAME4('S', 'P', 'E', 'C'), kesaPreparationPart, &kesaPreparationZero, 0, 3);
        }
        kesaPreparationPart = 152;
        kesaPreparationAlpha = 0;
        kesaPreparationWait = 10800;
        FTBL.EV_SetPlayerFlag(12, 2228, 1);
        break;
    case 240:
        FTBL.SetIsSkySetup(0);
        break;
    case 435:
        FTBL.SetIsSkySetup(1);
        break;
    case 831:
        FTBL.EV_SetPlayerFlag(12, 2228, 1);
        break;
    case 1000:
        FTBL.EV_authSceneCtrl(-2);
        FTBL.GetBattleDataConfig(0, SHEN_NAME4('B', 'T', 'S', 'D'));
        FTBL.CheckHelpIcon(0x100000, 0, 3);
        if (FTBL.GetBattleDataConfig(2, SHEN_NAME4('B', 'T', 'S', 'D')) || --kesaPreparationWait <= 0)
            FTBL.EV_authSceneCtrl(-3);
        break;
    case 1520:
        kesaPreparationAlpha = 1.0f;
    case 1521 ... 1525:
        FTBL.SetScenarioCharacterTransparency(SHEN_NAME4('E', 'F', 'F', '3'), kesaPreparationAlpha);
        kesaPreparationRotation.y = 5461;
        FTBL.scenApplyPosOrRotToChildId(SHEN_NAME4('E', 'F', 'F', '3'), 152, &kesaPreparationZero, &kesaPreparationRotation, 1);
        kesaPreparationRotation.y = 60075;
        FTBL.scenApplyPosOrRotToChildId(SHEN_NAME4('E', 'F', 'F', '3'), 153, &kesaPreparationZero, &kesaPreparationRotation, 1);
        kesaPreparationAlpha -= .17f;
        break;
    case 1528:
        FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('E', 'F', 'F', '3'));
        FTBL.EV_ToggleCharacterFlag(SHEN_NAME4('E', 'F', 'F', '3'));
        kesaPreparationAlpha = 0;
        break;
    case 1700:
        FTBL.EV_EnableCharacterDisplay(SHEN_NAME4('a', '9', '5', '6'));
        FTBL.EV_EnableCharacterDisplay(SHEN_NAME4('H', 'L', 'G', 'T'));
        FTBL.SetScenarioCharacterTransparency(SHEN_NAME4('a', '9', '5', '6'), kesaPreparationAlpha);
        FTBL.SetScenarioCharacterTransparency(SHEN_NAME4('H', 'L', 'G', 'T'), kesaPreparationAlpha);
        FTBL.SetLightSceneIntensity(3, 0.0f);
        break;
    case 1710:
        FTBL.SetNewWindPhaseAndSpeed(16384, .5f);
        break;
    case 1730:
        FTBL.SetScenarioCharacterTransparency(SHEN_NAME4('a', '9', '5', '6'), 1.0f);
        FTBL.SetScenarioCharacterTransparency(SHEN_NAME4('H', 'L', 'G', 'T'), 1.0f);
        FTBL.SetLightSceneIntensity(3, 1.5f);
        kesaPreparationAlpha = 1.0f;
        kesaPreparationLight = 1.5f;
        break;
    case 1750:
        KesaInitializeEnergyBall(180, 1);
        break;
    case 1930:
        FTBL.SetScenarioCharacterTransparency(SHEN_NAME4('T', 'A', 'M', 'A'), 1.0f);
        break;
    case 1935:
        FTBL.SetNewWindPhaseAndSpeed(16384, 0.0f);
        FTBL.SetClothFlag(FTBL.ctrlGetCharaByName(KESA_SHENHUA), 16, 1);
        break;
    case 1945:
        FTBL.SetLightSceneIntensity(3, 0.0f);
        break;
    case 746:
    case 2341:
        FTBL.EV_SetPlayerFlag(12, 2228, 0);
        break;
    case 2702:
        FTBL.EV_SetPlayerFlag(12, 2228, 1);
        break;
    }
    if ((unsigned int)(frame - 941) < 8) {
        if ((unsigned int)(kesaPreparationPart - 152) < 8)
            FTBL.scenApplyPosOrRotToChildId(SHEN_NAME4('S', 'P', 'E', 'C'), kesaPreparationPart, &kesaHiddenSpecularScale, 0, 3);
        ++kesaPreparationPart;
        if ((unsigned int)(kesaPreparationPart - 152) < 8)
            FTBL.scenApplyPosOrRotToChildId(SHEN_NAME4('S', 'P', 'E', 'C'), kesaPreparationPart, &kesaVisibleSpecularScale, 0, 3);
        if (frame == 945)
            FTBL.scenApplyPosOrRotToChildId(SHEN_NAME4('S', 'P', 'E', 'C'), 159, &kesaVisibleSpecularScale, 0, 3);
    }
    if ((unsigned int)(frame - 945) < 4) {
        kesaPreparationAlpha += .25f;
        FTBL.SetScenarioCharacterTransparency(SHEN_NAME4('S', 'P', 'E', 'C'), kesaPreparationAlpha);
    }
    if ((unsigned int)(frame - 949) < 3) {
        kesaPreparationAlpha -= .33333334f;
        FTBL.SetScenarioCharacterTransparency(SHEN_NAME4('S', 'P', 'E', 'C'), kesaPreparationAlpha);
    }
    if (frame == 952)
        FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('S', 'P', 'E', 'C'));
    if ((unsigned int)(frame - 1710) < 20) {
        kesaPreparationLight = 1.5f * kesaPreparationAlpha;
        FTBL.SetScenarioCharacterTransparency(SHEN_NAME4('a', '9', '5', '6'), kesaPreparationAlpha);
        FTBL.SetScenarioCharacterTransparency(SHEN_NAME4('H', 'L', 'G', 'T'), kesaPreparationAlpha);
        FTBL.SetLightSceneIntensity(3, kesaPreparationLight);
        kesaPreparationAlpha += .05f;
    }
    if ((unsigned int)(frame - 1875) < 50) {
        kesaPreparationAlpha -= .02f;
        FTBL.SetScenarioCharacterTransparency(SHEN_NAME4('a', '9', '5', '6'), kesaPreparationAlpha);
        FTBL.SetScenarioCharacterTransparency(SHEN_NAME4('H', 'L', 'G', 'T'), kesaPreparationAlpha);
    }
    if ((unsigned int)(frame - 1925) < 20) {
        kesaPreparationLight -= .075f;
        FTBL.SetLightSceneIntensity(3, kesaPreparationLight);
    }
    KesaUpdateTorchLights(-1, (short)kesaAuthors[5].companionLight);
    ((void (*)(unsigned int, float))FTBL.SetFireAlpha)(kesaTorchEffect, 0.0f);
    if (!FTBL.EV_authSceneCtrl(-1)) {
        FTBL.SetNewWindPhaseAndSpeed(16384, 0.0f);
        FTBL.SetClothFlag(FTBL.ctrlGetCharaByName(KESA_SHENHUA), 16, 1);
        FTBL.SetScenarioCharacterTransparency(SHEN_NAME4('T', 'A', 'M', 'A'), 1.0f);
        FTBL.SetScreenFilmFade(0, 255, 0, 0, 0, 255, 0, 0, 0);
        FTBL.EV_stepSetFlags(227, 0);
        FTBL.EV_SetPlayerFlag(12, 2196, 1);
        KesaFinishAuthor();
    }
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
void KesaSwordPreparationLoop(void *) {
    const auto frame = static_cast<std::int32_t>(EV_authSceneCtrl(AuthSceneCtrl::GetCurrentFrame));
    KesaUpdateAuthorPostEffects(frame);
    Vector3 zero{0, 0, 0};
    Vector3i rotation{0, 0, 0};
    switch (frame) {
    case 1:
        EV_AT_SetPos(KESA_TORCH, EventTransformFlags::World | EventTransformFlags::AllAxes, {0, -1000, 0});
        EV_EnableCharacterDisplay(SHEN_NAME(aa75));
        EV_EnableCharacterDisplay(SHEN_NAME(aa36));
        EV_EnableCharacterDisplay(effectThree);
        EV_EnsureCharacterDraw(effectThree);
        EV_EnsureCharacterDraw(swordGlow);
        EV_EnsureCharacterDraw(halo);
        EV_DisableCharacterDisplay(KESA_TORCH);
        SetScenarioCharacterTransparency(effectThree, 0);
        SetScenarioCharacterTransparency(swordGlow, 0);
        SetScenarioCharacterTransparency(halo, 0);
        AT_SetLocalBaseChara(specular, SHEN_NAME(aa39));
        EV_AT_SetPos(specular, EventTransformFlags::AllAxes, zero);
        EV_AT_SetAngY(specular, EventTransformFlags::AllAxes, rotation);
        EV_EnableCharacterDisplay(specular);
        preparationPart = 152;
        while (preparationPart <= 159)
            ApplyPart(specular, static_cast<std::uint16_t>(preparationPart++), zero, nullptr, EventCharacterPartTransformMode::Set);
        preparationPart = 152;
        preparationAlpha = 0;
        preparationWait = 10800;
        SetTorchFlag(1);
        break;
    case 240:
        SetIsSkySetup(0);
        break;
    case 435:
        SetIsSkySetup(1);
        break;
    case 746:
    case 2341:
        SetTorchFlag(0);
        break;
    case 831:
    case 2702:
        SetTorchFlag(1);
        break;
    case 1000:
        EV_authSceneCtrl(AuthSceneCtrl::SetAuthorStopped);
        GetBattleDataConfig(0, SHEN_NAME(BTSD));
        CheckHelpIcon(0x100000, 0, CheckHelpIconOp::FrameOverlay);
        if (GetBattleDataConfig(2, SHEN_NAME(BTSD)) || --preparationWait <= 0)
            EV_authSceneCtrl(AuthSceneCtrl::ResetAuthorStopped);
        break;
    case 1520:
        preparationAlpha = 1;
        break;
    case 1528:
        EV_DisableCharacterDisplay(effectThree);
        EV_ToggleCharacterFlag(effectThree);
        preparationAlpha = 0;
        break;
    case 1700:
        EV_EnableCharacterDisplay(swordGlow);
        EV_EnableCharacterDisplay(halo);
        SetScenarioCharacterTransparency(swordGlow, preparationAlpha);
        SetScenarioCharacterTransparency(halo, preparationAlpha);
        SetLightSceneIntensity(3, preparationLight);
        break;
    case 1710:
        SetNewWindPhaseAndSpeed(16384, .5f);
        break;
    case 1730:
        SetScenarioCharacterTransparency(swordGlow, 1);
        SetScenarioCharacterTransparency(halo, 1);
        SetLightSceneIntensity(3, 1.5f);
        preparationAlpha = 1;
        preparationLight = 1.5f;
        break;
    case 1750:
        kesaEnergyDuration = 180;
        KesaInitializeEnergyBall(1);
        HLib::EnqueueTaskWithoutParameter(KesaEnergyBallRiseLoop, 6, 0x0b, static_cast<std::int32_t>(SHEN_NAME(engy)));
        break;
    case 1930:
        SetScenarioCharacterTransparency(sword, 1);
        break;
    case 1935:
        SetNewWindPhaseAndSpeed(16384, 0);
        SetClothFlag(ctrlGetScenarioChara(KESA_SHENHUA), 16, 1);
        break;
    case 1945:
        SetLightSceneIntensity(3, preparationLight);
        break;
    default:
        break;
    }
    if (frame >= 1520 && frame <= 1525) {
        SetScenarioCharacterTransparency(effectThree, preparationAlpha);
        rotation.z = 5461;
        ApplyPart(effectThree, 152, zero, &rotation, EventCharacterPartTransformMode::Relative);
        rotation.z = 60075;
        ApplyPart(effectThree, 153, zero, &rotation, EventCharacterPartTransformMode::Relative);
        preparationAlpha -= .17f;
    }
    if (static_cast<std::uint32_t>(frame - 941) <= 7) {
        Vector3 leave{-1, -1, -1}, one{1, 1, 1};
        if (static_cast<std::uint32_t>(preparationPart - 152) <= 7)
            ApplyPart(specular, static_cast<std::uint16_t>(preparationPart), leave, nullptr, EventCharacterPartTransformMode::Set);
        ++preparationPart;
        if (static_cast<std::uint32_t>(preparationPart - 152) <= 7)
            ApplyPart(specular, static_cast<std::uint16_t>(preparationPart), one, nullptr, EventCharacterPartTransformMode::Set);
        if (frame == 945)
            ApplyPart(specular, 159, one, nullptr, EventCharacterPartTransformMode::Set);
    }
    if (frame >= 945 && frame < 949) {
        preparationAlpha += .25f;
        SetScenarioCharacterTransparency(specular, preparationAlpha);
    }
    if (frame >= 949 && frame < 952) {
        preparationAlpha -= .33333334f;
        SetScenarioCharacterTransparency(specular, preparationAlpha);
    }
    if (frame == 952)
        EV_DisableCharacterDisplay(specular);
    else {
        if (static_cast<std::uint32_t>(frame - 1710) <= 19) {
            preparationLight = preparationAlpha * 1.5f;
            SetScenarioCharacterTransparency(swordGlow, preparationAlpha);
            SetScenarioCharacterTransparency(halo, preparationAlpha);
            SetLightSceneIntensity(3, preparationLight);
            preparationAlpha += .05f;
        }
        if (frame >= 1875 && frame < 1925) {
            preparationAlpha -= .02f;
            SetScenarioCharacterTransparency(swordGlow, preparationAlpha);
            SetScenarioCharacterTransparency(halo, preparationAlpha);
        } else if (frame >= 1925 && frame < 1945) {
            preparationLight -= .075f;
            SetLightSceneIntensity(3, preparationLight);
        }
    }
    KesaUpdateTorchLights(0xffffffffU, kesaAuthors[5].companionLight);
    SetFireAlpha(kesaTorchEffect, 0);
    if (!EV_authSceneCtrl(AuthSceneCtrl::IsLoaded)) {
        SetNewWindPhaseAndSpeed(16384, 0);
        SetClothFlag(ctrlGetScenarioChara(KESA_SHENHUA), 16, 1);
        SetScenarioCharacterTransparency(sword, 1);
        Black();
        EV_stepSetFlags(0, 227);
        EV_SetPlayerFlag(PlayerFlagWriteMode::Internal, 2196, 1);
        KesaFinishAuthor();
    }
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_KESA_PREPARE_ENDING)
void KesaPrepareEnding(void *data) {
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, (void *)"MPK01", 0, 0);
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, (void *)"AUTHOR5", 0, 0);
    FTBL.npcLockUnlock(KESA_SHENHUA);
    FTBL.npcFree(KESA_SHENHUA);
    FTBL.EV_ResetFreeTalkFlags();
    FTBL.AttachFireEffect(kesaTorchEffect, 0, 0, 0.0f);
    FTBL.SuspendParticleEffect(4, kesaTorchEffect);
    FTBL.FreeParticleEffect(4, kesaTorchEffect);
    kesaTorchEffect = -1;
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_LOAD, FTBL.Filepath_Gen(FILEPATH_SCENE_DIRECTORY), (int)"AUTHOR6", 0);
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FINISH_LOADING, 0, 0, 0);
    FTBL.CheckWarmStartNpcRoute(KESA_SHENHUA);
    FTBL.ForceLoadNpc(KESA_SHENHUA);
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FINISH_LOADING, 0, 0, 0);
    KesaPrepareCharacter(KESA_SHENHUA);
    KesaCreateTorchEffect();
    ++kesaAuthorSelection;
    KesaParseLights(SHEN_NAME4('5', '1', '6', '1'));
    FTBL.SetLightEntryIndex(13, 0);
    FTBL.SetLightEntryIndex(14, 0);
    FTBL.EV_LoadCutsceneFromCurrentScene("0516A010");
    FTBL.EV_authSceneCtrl(-11);
    FTBL.EV_authSceneCtrl(SHEN_NAME4('5', '1', '6', '1'));
    FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
    ((void (*)(void))KesaEndingLoop)();
    FTBL.HLib_SetCurrentTaskTo(KesaEndingLoop);
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
void KesaPrepareEnding(void *) {
    EV_pakUtils(PakCategory::Package, PakPackageOp::Free, reinterpret_cast<std::uintptr_t>("MPK01"), 0);
    EV_pakUtils(PakCategory::Package, PakPackageOp::Free, reinterpret_cast<std::uintptr_t>("AUTHOR5"), 0);
    EV_npcLockUnlock(KESA_SHENHUA);
    EV_npcFree(KESA_SHENHUA);
    EV_ResetFreeTalkFlags();
    AttachFireEffect(kesaTorchEffect, shen_name{0}, 0, 0);
    SuspendParticleEffect(4, kesaTorchEffect);
    FreeParticleEffect(4, kesaTorchEffect);
    kesaTorchEffect = -1;
    EV_pakUtils(PakCategory::Package, PakPackageOp::Load, reinterpret_cast<std::uintptr_t>(Filepath_Gen(FilepathGenMode::SceneDirectory)),
        reinterpret_cast<std::uintptr_t>("AUTHOR6"));
    EV_pakUtils(PakCategory::Package, PakPackageOp::FinishLoading, 0, 0);
    EV_CheckWarmStartNpcRoute(KESA_SHENHUA);
    EV_ForceLoadNpc(KESA_SHENHUA);
    EV_pakUtils(PakCategory::Package, PakPackageOp::FinishLoading, 0, 0);
    EV_EnableCharacterDisplay(KESA_SHENHUA);
    EV_SetCharaControllerFlags(KESA_SHENHUA, 1, NpcCharacterControllerState::Disabled);
    EV_SetCharaControllerFlags(KESA_SHENHUA, 3, NpcCharacterControllerState::Disabled);
    mtwkSetExtraFlag(scenFindMotionwork(KESA_SHENHUA), 6, 2);
    EV_SetCharacterAlphaEnabled(KESA_SHENHUA, false);
    SetScenarioCharacterRadius(KESA_SHENHUA, 10);
    KesaCreateTorchEffect();
    ++kesaAuthorSelection;
    KesaParseLights(SHEN_NAME(5161));
    SetLightEntryIndex(13, 0);
    SetLightEntryIndex(14, 0);
    EV_LoadCutsceneFromCurrentScene("0516A010");
    EV_authSceneCtrl(AuthSceneCtrl::DisallowSkipAuthor);
    EV_authSceneCtrl(static_cast<AuthSceneCtrl>(SHEN_NAME(5161)));
    Reveal();
    KesaEndingLoop(nullptr);
    HLib::SetCurrentTaskTo(KesaEndingLoop);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_KESA_ENDING)
void KesaEndingLoop(void *data) {
    Vector3 position;
    int frame = FTBL.EV_authSceneCtrl(-6);
    switch (frame) {
    case 0:
        KesaInitializeEndingFire();
        FTBL.ResumeParticleEffect(4, kesaFireEffect1);
        FTBL.SetFirePosition(kesaFireEffect1, 1, &kesaEndingFirePositions[0]);
        FTBL.SetFireInstanceSize(kesaFireEffect1, 1, .98039216f, 1.5294118f);
        KesaResetSparkHandles();
        FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('R', 'U', 'B', 'Y'));
        FTBL.SetLightSceneIntensity(4, 0.0f);
        FTBL.SetLightSceneIntensity(5, 0.0f);
        FTBL.SetLightSceneIntensity(6, 0.0f);
        FTBL.SetLightSceneIntensity(7, 0.0f);
        kesaEndingLightOffset = -1.0f;
        FTBL.EV_SetPlayerFlag(12, 2228, 1);
        break;
    case 179:
        KesaQueueFireGrowth(kesaSideFireEffects[0], 1);
        KesaQueueSpark(0, &kesaEndingFirePositions[1], 8, 0, 1);
        kesaEndingLight = 4;
        kesaEndingLightEnvelope = 0;
        break;
    case 384:
        KesaQueueFireGrowth(kesaSideFireEffects[1], 2);
        KesaQueueSpark(0, &kesaEndingFirePositions[2], 8, 0, 1);
        kesaEndingLight = 5;
        kesaEndingLightEnvelope = 0;
        break;
    case 420:
        FTBL.ResumeParticleEffect(4, kesaFireEffect1);
        FTBL.SuspendParticleEffect(4, kesaSideFireEffects[0]);
        FTBL.SuspendParticleEffect(4, kesaSideFireEffects[1]);
        FTBL.SetFirePosition(kesaFireEffect1, 2, &kesaEndingFirePositions[1]);
        FTBL.SetFirePosition(kesaFireEffect1, 3, &kesaEndingFirePositions[2]);
        FTBL.SetFirePosition(kesaFireEffect1, 4, &kesaEndingFirePositions[3]);
        FTBL.SetFirePosition(kesaFireEffect1, 5, &kesaEndingFirePositions[4]);
        FTBL.SetFireInstanceSize(kesaFireEffect1, 2, .98039216f, 1.5294118f);
        FTBL.SetFireInstanceSize(kesaFireEffect1, 3, .98039216f, 1.5294118f);
        FTBL.SetFireInstanceSize(kesaFireEffect1, 4, .98039216f, 1.5294118f);
        FTBL.SetFireInstanceSize(kesaFireEffect1, 5, .98039216f, 1.5294118f);
        break;
    case 684:
        KesaQueueFireGrowth(kesaSideFireEffects[0], 6);
        KesaQueueSpark(0, &kesaEndingFirePositions[6], 8, 0, 1);
        kesaEndingLight = 6;
        kesaEndingLightEnvelope = 0;
        break;
    case 820:
        FTBL.SuspendParticleEffect(4, kesaFireEffect0);
        FTBL.SuspendParticleEffect(4, kesaSideFireEffects[0]);
        FTBL.SetFirePosition(kesaFireEffect1, 6, &kesaEndingFirePositions[5]);
        FTBL.SetFireInstanceSize(kesaFireEffect1, 6, .98039216f, 1.5294118f);
        break;
    case 855:
        KesaQueueFireGrowth(kesaSideFireEffects[0], 7);
        KesaQueueSpark(0, &kesaEndingFirePositions[7], 8, 0, 1);
        kesaEndingLight = 7;
        kesaEndingLightEnvelope = 0;
        break;
    case 930:
        FTBL.SuspendParticleEffect(4, kesaSideFireEffects[0]);
        FTBL.SetFirePosition(kesaFireEffect1, 7, &kesaEndingFirePositions[6]);
        FTBL.SetFirePosition(kesaFireEffect1, 8, &kesaEndingFirePositions[7]);
        FTBL.SetFireInstanceSize(kesaFireEffect1, 7, .98039216f, 1.5294118f);
        FTBL.SetFireInstanceSize(kesaFireEffect1, 8, .98039216f, 1.5294118f);
        break;
    case 1000:
        FTBL.EV_EnableCharacterDisplay(SHEN_NAME4('R', 'U', 'B', 'Y'));
        break;
    case 2568:
        FTBL.SetMapModelGridCullingEnabled(0, 5);
        FTBL.SetMapModelGridCullingEnabled(0, 7);
        FTBL.SetMapModelGridCullingEnabled(0, 13);
        FTBL.SetMapModelGridCullingEnabled(0, 14);
        break;
    case 2808:
        FTBL.SuspendParticleEffect(4, kesaTorchEffect);
        FTBL.SetMapModelGridCullingEnabled(1, 5);
        FTBL.SetMapModelGridCullingEnabled(1, 7);
        FTBL.SetMapModelGridCullingEnabled(1, 13);
        FTBL.SetMapModelGridCullingEnabled(1, 14);
        break;
    case 3028:
        FTBL.ResumeParticleEffect(4, kesaTorchEffect);
        break;
    case 3428:
        ((void (*)(unsigned int, int, const Vector3 *))FTBL.SetFirePosition)(kesaTorchEffect, 9, 0);
        break;
    case 3793:
        FTBL.SetFirePosition(kesaTorchEffect, 9, &position);
        FTBL.AttachFireInstance(kesaTorchEffect, 9, KESA_COMPANION_TORCH, 152, .1f);
        FTBL.EV_SetPlayerFlag(12, 2228, 1);
        break;
    case 1446:
    case 4138:
        FTBL.EV_SetPlayerFlag(12, 2228, 0);
        break;
    case 4773:
        FTBL.SuspendParticleEffect(4, kesaTorchEffect);
        FTBL.SetFirePosition(kesaTorchEffect, 9, 0);
        FTBL.SetLightEntryIndex(2, 0);
        break;
    case 5060:
        FTBL.AttachFireEffect(kesaTorchEffect, KESA_COMPANION_TORCH, 152, .1f);
        FTBL.ResumeParticleEffect(4, kesaTorchEffect);
        break;
    }
    FTBL.SetScenarioCharacterTransparency(
        SHEN_NAME4('R', 'U', 'B', 'Y'), FTBL.CalculateFixedSine((unsigned short)(((frame * 4.0f) * 8192) / 45)) * .25f + .25f);
    if (kesaEndingLight) {
        kesaEndingLightEnvelope += .05f;
        FTBL.SetLightSceneIntensity(kesaEndingLight, kesaEndingLightEnvelope > 1.0f ? 1.0f : kesaEndingLightEnvelope);
        if (kesaEndingLightEnvelope >= 1)
            kesaEndingLight = 0;
    }
    if ((unsigned int)(frame - 4774) < 632) {
        kesaEndingFog += .0011867088f;
        FTBL.SetFogBlue(kesaEndingFog);
        FTBL.ReinitFogTasks(1);
    } else if (frame == 5406) {
        kesaEndingFog = 1;
        FTBL.SetFogBlue(1.0f);
    }
    FTBL.GetCharaPosition(SHEN_NAME4('a', '2', '9', '2'), 0xffffffffU, &position, 0);
    FTBL.SetParticleEffectPosition(4, kesaFireEffect0, &position, &position);
    KesaUpdateTorchLights((short)kesaAuthors[7].playerLight, (short)kesaAuthors[7].companionLight);
    if (!FTBL.EV_authSceneCtrl(-1)) {
        FTBL.SetScreenFilmFade(0, 255, 0, 0, 0, 255, 0, 0, 0);
        FTBL.EV_stepSetFlags(228, 0);
        KesaFinishAuthor();
    }
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
void KesaEndingLoop(void *) {
    const auto frame = static_cast<std::int32_t>(EV_authSceneCtrl(AuthSceneCtrl::GetCurrentFrame));
    KesaUpdateAuthorPostEffects(frame);
    switch (frame) {
    case 0:
        ResetAuthorAudioState();
        if (IsAuthorMultichannelAudioEnabled())
            InitializeAuthorMultichannelAudio();
        if (IsAuthorMultichannelAudioEnabled() && IsAuthorMultichannelAudioActive()) {
            SetSamplePlaybackSuppressed(1);
            SetAuthorStreamingAudioEnabled(0);
            StartAuthorMultichannelAudio(0);
        }
        KesaInitializeEndingFire();
        ResumeParticleEffect(4, kesaFireEffects[1]);
        ActivateEndingInstance(1);
        KesaResetSparkHandles();
        EV_DisableCharacterDisplay(SHEN_NAME(RUBY));
        for (auto index : {4U, 5U, 6U, 7U})
            SetLightSceneIntensity(index, 0);
        SetTorchFlag(1);
        break;
    case 1:
    case 655:
        EV_SetObjectFlagByIndex(6, 0);
        break;
    case 179:
        KesaQueueFireGrowth(kesaFireEffects[2], 1);
        KesaQueueSpark(firePositions[1], 8, 1);
        endingLight = 4;
        endingLightEnvelope = 0;
        break;
    case 384:
        KesaQueueFireGrowth(kesaFireEffects[3], 2);
        KesaQueueSpark(firePositions[2], 8, 1);
        endingLight = 5;
        endingLightEnvelope = 0;
        break;
    case 400:
    case 715:
        EV_SetObjectFlagByIndex(6, 1);
        break;
    case 420:
        ResumeParticleEffect(4, kesaFireEffects[1]);
        SuspendParticleEffect(4, kesaFireEffects[2]);
        SuspendParticleEffect(4, kesaFireEffects[3]);
        for (std::int32_t index = 2; index < 6; ++index)
            SetFirePosition(kesaFireEffects[1], index, &firePositions[index - 1]);
        for (std::int32_t index = 2; index < 6; ++index)
            SetFireInstanceSize(kesaFireEffects[1], index, .98039216f, 1.5294118f);
        break;
    case 684:
        KesaQueueFireGrowth(kesaFireEffects[2], 6);
        KesaQueueSpark(firePositions[6], 8, 1);
        endingLight = 6;
        endingLightEnvelope = 0;
        break;
    case 820:
        SuspendParticleEffect(4, kesaFireEffects[0]);
        SuspendParticleEffect(4, kesaFireEffects[2]);
        SetFirePosition(kesaFireEffects[1], 6, &firePositions[5]);
        SetFireInstanceSize(kesaFireEffects[1], 6, .98039216f, 1.5294118f);
        break;
    case 855:
        KesaQueueFireGrowth(kesaFireEffects[2], 7);
        KesaQueueSpark(firePositions[7], 8, 1);
        endingLight = 7;
        endingLightEnvelope = 0;
        break;
    case 930:
        SuspendParticleEffect(4, kesaFireEffects[2]);
        for (std::int32_t index = 7; index < 9; ++index)
            SetFirePosition(kesaFireEffects[1], index, &firePositions[index - 1]);
        for (std::int32_t index = 7; index < 9; ++index)
            SetFireInstanceSize(kesaFireEffects[1], index, .98039216f, 1.5294118f);
        break;
    case 1000:
        EV_EnableCharacterDisplay(SHEN_NAME(RUBY));
        break;
    case 1446:
    case 4138:
        SetTorchFlag(0);
        break;
    case 2568:
        for (auto index : {5, 7, 13, 14})
            SetMapModelGridCullingEnabled(0, index);
        break;
    case 2808:
        SuspendParticleEffect(4, kesaTorchEffect);
        for (auto index : {5, 7, 13, 14})
            SetMapModelGridCullingEnabled(1, index);
        break;
    case 3028:
        ResumeParticleEffect(4, kesaTorchEffect);
        break;
    case 3428:
        SetFirePosition(kesaTorchEffect, 9, nullptr);
        break;
    case 3793: {
        const Vector3 zero{0, 0, 0};
        SetFirePosition(kesaTorchEffect, 9, &zero);
        AttachFireInstance(kesaTorchEffect, 9, KESA_COMPANION_TORCH, 152, std::bit_cast<std::int32_t>(.1f));
        SetTorchFlag(1);
        break;
    }
    case 4773:
        SuspendParticleEffect(4, kesaTorchEffect);
        SetFirePosition(kesaTorchEffect, 9, nullptr);
        SetLightEntryIndex(2, 0);
        break;
    case 5060:
        AttachFireEffect(kesaTorchEffect, KESA_COMPANION_TORCH, 152, .1f);
        ResumeParticleEffect(4, kesaTorchEffect);
        break;
    default:
        break;
    }
    const float wave = sin_fixed16(static_cast<std::int16_t>(((frame * 4.0f) * 8192) / 45));
    SetScenarioCharacterTransparency(SHEN_NAME(RUBY), wave * .25f + .25f);
    if (endingLight) {
        endingLightEnvelope += .05f;
        SetLightSceneIntensity(endingLight, endingLightEnvelope);
        if (endingLightEnvelope >= 1)
            endingLight = 0;
    }
    if (static_cast<std::uint32_t>(frame - 4774) <= 631) {
        endingFog += .0011867088f;
        SetFogBlue(endingFog);
        ReinitFogTasks(1);
    } else if (frame == 5406) {
        endingFog = 1;
        SetFogBlue(1);
    }
    Vector3 position;
    EV_GetCharaPosition(SHEN_NAME(a292), CHARACTER_TRANSLATION_ROOT, &position, EventTransformFlags::Local);
    SetParticleEffectPosition(4, kesaFireEffects[0], &position, &position);
    KesaUpdateTorchLights(kesaAuthors[7].playerLight, kesaAuthors[7].companionLight);
    if (!EV_authSceneCtrl(AuthSceneCtrl::IsLoaded)) {
        Black();
        EV_stepSetFlags(0, 228);
        KesaFinishAuthor();
    }
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_KESA_OPENING)
void KesaOpeningTorchLoop(void *data) {
    int frame = FTBL.EV_authSceneCtrl(-6);
    KesaUpdateTorchLights(1, 2);
    switch (frame) {
    case 1:
        kesaOpeningWidth = 0;
        kesaOpeningHeight = 0;
        kesaOpeningLight = 0;
        KesaCreateOpeningFire();
        FTBL.SetLightSceneIntensity(3, kesaOpeningLight);
        FTBL.SetParticleEffectSize(4, kesaFireEffect5, kesaOpeningWidth, kesaOpeningHeight);
        FTBL.SuspendParticleEffect(4, kesaFireEffect5);
        FTBL.EV_EnableCharacterDisplay(SHEN_NAME4('a', '6', '3', '6'));
        break;
    case 410:
    case 876:
        FTBL.SuspendParticleEffect(4, kesaFireEffect5);
        break;
    case 766:
        FTBL.ResumeParticleEffect(4, kesaFireEffect5);
        break;
    }
    if ((unsigned int)(frame - 100) < 20) {
        if (frame < 110)
            kesaOpeningWidth += .04f;
        kesaOpeningHeight += .035f;
        FTBL.SetParticleEffectSize(4, kesaFireEffect5, kesaOpeningWidth, kesaOpeningHeight);
        FTBL.ResumeParticleEffect(4, kesaFireEffect5);
    }
    if ((unsigned int)(frame - 110) < 20) {
        kesaOpeningLight += .025f;
        FTBL.SetLightSceneIntensity(3, kesaOpeningLight);
    }
    if (!FTBL.EV_authSceneCtrl(-1)) {
        FTBL.SuspendParticleEffect(4, kesaFireEffect5);
        FTBL.SetMapModelDataDefaultVertexShader();
        FTBL.EV_lightLoad(SHEN_NAME4('5', '1', '4', '1'));
        FTBL.EV_authSceneCtrl(SHEN_NAME4('5', '1', '4', '1'));
        FTBL.SetLightEntryIndex(13, 0);
        FTBL.SetLightEntryIndex(14, 0);
        FTBL.EV_LoadAudio("0514A000", 1);
        FTBL.EV_spmBeginSampleExecute(0);
        FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
        FTBL.HLib_SetCurrentTaskTo(KesaOpeningWalkLoop);
    }
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
void KesaOpeningTorchLoop(void *) {
    const auto frame = static_cast<std::int32_t>(EV_authSceneCtrl(AuthSceneCtrl::GetCurrentFrame));
    KesaUpdateTorchLights(1, 2);
    if (frame == 1) {
        openingWidth = openingHeight = openingLight = 0;
        const Vector3 position{53.98f, 96.2f, 117.3f};
        auto &effect = kesaFireEffects[5];
        effect = static_cast<std::int32_t>(CreateFireEffect(position, .2f, .5f, 0, 0));
        SetFirePalette(effect, kesaFirePalette.data());
        SetFireFalloff(effect, 3.14f, 4.94f, .78f);
        SetFireFalloffScalar(effect, -.15f);
        SetParticleEffectSize(4, effect, 0, 0);
        SetParticleEffectPosition(4, effect, &position, &position);
        ResumeParticleEffect(4, effect);
        SetLightSceneIntensity(3, openingLight);
        SetParticleEffectSize(4, effect, openingWidth, openingHeight);
        SuspendParticleEffect(4, effect);
        EV_EnableCharacterDisplay(SHEN_NAME(a636));
    } else {
        if (frame == 410 || frame == 876)
            SuspendParticleEffect(4, kesaFireEffects[5]);
        else if (frame == 766) {
            ResumeParticleEffect(4, kesaFireEffects[5]);
        }
        if (frame != 766) {
            if (static_cast<std::uint32_t>(frame - 100) <= 19) {
                if (frame < 110)
                    openingWidth += .04f;
                openingHeight += .035f;
                SetParticleEffectSize(4, kesaFireEffects[5], openingWidth, openingHeight);
                ResumeParticleEffect(4, kesaFireEffects[5]);
            }
            if (static_cast<std::uint32_t>(frame - 110) <= 19) {
                openingLight += .025f;
                SetLightSceneIntensity(3, openingLight);
            }
        }
    }
    if (!EV_authSceneCtrl(AuthSceneCtrl::IsLoaded)) {
        SuspendParticleEffect(4, kesaFireEffects[5]);
        EV_SetModelDataDefaultVertexShader();
        EV_lightLoad(SHEN_NAME(5141));
        EV_authSceneCtrl(static_cast<AuthSceneCtrl>(SHEN_NAME(5141)));
        SetLightEntryIndex(13, 0);
        SetLightEntryIndex(14, 0);
        EV_LoadAudio("0514A000", 1);
        EV_spmBeginSampleExecute();
        Reveal();
        HLib::SetCurrentTaskTo(KesaOpeningWalkLoop);
    }
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_KESA_OPENING)
void KesaOpeningWalkLoop(void *data) {
    KesaUpdateTorchLights(1, 2);
    if (!FTBL.EV_authSceneCtrl(-1)) {
        FTBL.SetScreenFilmFade(0, 255, 0, 0, 0, 255, 0, 0, 0);
        FTBL.EV_AT_SetPos(KESA_RYO, 0x38000000, &kesaOpeningEndPosition);
        FTBL.EV_AT_SetAngY_0(KESA_RYO, 0x38000000, &kesaOpeningEndRotation, 0);
        FTBL.EV_stepSetFlags(732, 0);
        KesaFinishAuthor();
    }
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
void KesaOpeningWalkLoop(void *) {
    KesaUpdateTorchLights(1, 2);
    if (!EV_authSceneCtrl(AuthSceneCtrl::IsLoaded)) {
        Black();
        EV_AT_SetPos(KESA_RYO, EventTransformFlags::AllAxes, {68, 97, 88.7f});
        EV_AT_SetAngY(KESA_RYO, EventTransformFlags::AllAxes, {-1, -1, -1});
        EV_stepSetFlags(0, 732);
        KesaFinishAuthor();
    }
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_KESA_OPENING)
void KesaTransitionWalkLoop(void *data) {
    KesaUpdateTorchLights(1, 2);
    if (!FTBL.EV_authSceneCtrl(-1)) {
        FTBL.EV_SetPlayerFlag(12, 2228, 0);
        ++kesaAuthorSelection;
        KesaParseLights(SHEN_NAME4('5', '3', '8', '0'));
        FTBL.EV_LoadCutsceneFromCurrentScene(kesaAuthors[kesaAuthorSelection].cutscene);
        --kesaAuthorSelection;
        FTBL.EV_FreeAuthorPak(1, "0538");
        FTBL.EV_stepSetFlags(462, 0);
        FTBL.EV_authSceneCtrl(-11);
        FTBL.EV_authSceneCtrl(SHEN_NAME4('5', '3', '8', '0'));
        FTBL.SetLightEntryIndex(13, 0);
        FTBL.SetLightEntryIndex(14, 0);
        FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
        FTBL.HLib_SetCurrentTaskTo(KesaCaveWalkLoop);
    }
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
void KesaTransitionWalkLoop(void *) {
    KesaUpdateAuthorPostEffects(static_cast<std::int32_t>(EV_authSceneCtrl(AuthSceneCtrl::GetCurrentFrame)));
    KesaUpdateTorchLights(1, 2);
    if (!EV_authSceneCtrl(AuthSceneCtrl::IsLoaded)) {
        SetTorchFlag(0);
        ++kesaAuthorSelection;
        KesaParseLights(SHEN_NAME(5380));
        EV_LoadCutsceneFromCurrentScene(kesaAuthors[kesaAuthorSelection].cutscene);
        --kesaAuthorSelection;
        EV_FreeAuthorPak(1, "0538");
        EV_stepSetFlags(0, 462);
        EV_authSceneCtrl(static_cast<AuthSceneCtrl>(SHEN_NAME(5380)));
        SetLightEntryIndex(13, 0);
        SetLightEntryIndex(14, 0);
        Reveal();
        HLib::SetCurrentTaskTo(KesaCaveWalkLoop);
    }
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_KESA_OPENING)
void KesaCaveWalkLoop(void *data) {
    KesaUpdateTorchLights(1, 2);
    if (!FTBL.EV_authSceneCtrl(-1)) {
        FTBL.SetScreenFilmFade(0, 255, 0, 0, 0, 255, 0, 0, 0);
        FTBL.EV_AT_SetPos(KESA_RYO, 0x38000000, &kesaCaveEndPosition);
        FTBL.EV_AT_SetAngY_0(KESA_RYO, 0x38000000, &kesaCaveEndRotation, 0);
        FTBL.EV_FreeAuthorPak(0, "0538");
        FTBL.EV_stepSetFlags(463, 0);
        KesaFinishAuthor();
    } else {
        switch (FTBL.EV_authSceneCtrl(-6)) {
        case 857:
            FTBL.SetMapModelEnabled(0, 7);
            break;
        case 877:
            FTBL.SetMapModelEnabled(1, 7);
            break;
        }
    }
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
void KesaCaveWalkLoop(void *) {
    const auto frame = static_cast<std::int32_t>(EV_authSceneCtrl(AuthSceneCtrl::GetCurrentFrame));
    KesaUpdateAuthorPostEffects(frame);
    KesaUpdateTorchLights(1, 2);
    if (!EV_authSceneCtrl(AuthSceneCtrl::IsLoaded)) {
        Black();
        EV_AT_SetPos(KESA_RYO, EventTransformFlags::AllAxes, {66, 100.68f, 34});
        EV_AT_SetAngY(KESA_RYO, EventTransformFlags::AllAxes, {0, 54614, 0});
        EV_FreeAuthorPak(0, "0538");
        EV_stepSetFlags(0, 463);
        KesaFinishAuthor();
    } else if (frame == 857)
        SetMapModelCommandRoutingEnabled(0, 7);
    else if (frame == 877)
        SetMapModelCommandRoutingEnabled(1, 7);
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
namespace {
void SetTorchFlag(std::int32_t value) {
    EV_SetPlayerFlag(PlayerFlagWriteMode::Internal, 2228, value);
}
} // namespace
namespace {
void Black() {
    SetScreenFilmFade(0, 255, 0, 0, 0, 255, 0, 0, 0);
}
} // namespace
namespace {
void Reveal() {
    SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
}
} // namespace
namespace {
void ApplyPart(shen_name character, std::uint16_t part, Vector3 &position, Vector3i *rotation, EventCharacterPartTransformMode mode) {
    EV_scenApplyPosOrRotToPartOf(character, part, &position, rotation, mode);
}
} // namespace
namespace {
void ActivateEndingInstance(std::int32_t index) {
    SetFirePosition(kesaFireEffects[1], index, &firePositions[index - 1]);
    SetFireInstanceSize(kesaFireEffects[1], index, .98039216f, 1.5294118f);
}
} // namespace
void KesaResetAuthoredState() {
    openingWidth = openingHeight = openingLight = preparationAlpha = preparationLight = endingLightEnvelope = 0;
    preparationPart = preparationWait = endingLight = 0;
    endingFog = .25f;
}
} // namespace shenmue::s2::areas
#endif
