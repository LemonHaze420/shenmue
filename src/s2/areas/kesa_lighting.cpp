#include "s2/areas/area_kesa.hpp"
#if !defined(SHENMUE_EVENT_OVERLAY)
#include "s2/areas/kesa_tables.hpp"
#include "s2/character.hpp"
#include "s2/event_runtime.hpp"
#include "s2/field_collision.hpp"
#include "s2/fog.hpp"
#include "s2/hand.hpp"
#include "s2/lighting.hpp"
#include "s2/map_assets.hpp"
#include "s2/model_component.hpp"
#include "s2/motion_work.hpp"
#include "s2/npc.hpp"
#include "s2/npc_package.hpp"
#include "s2/screen_film.hpp"
#include "s2/search.hpp"
#include <bit>
namespace shenmue::s2::areas {
namespace {
std::int32_t flickerPhase, flickerStep, endingPhase, torchHandDelay;

} // namespace

namespace {
void UpdateTorchPosition(std::uint32_t light, shen_name torch);
void ConfigureTorchHands();
void SetupCaveObjects();
} // namespace
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_KESA_TORCH_DATA)
Vector3 kesaTorchPosition = {.075f, -.033f, .046f};
Vector3i kesaTorchRotation = {61895, 0, 62805};
Vector3 kesaCaveEntryPosition = {71.6074f, 98.78f, 70.0309f};
Vector3 kesaCaveEndingPosition = {59.5759f, 100.7594f, 37.8922f};
Vector3i kesaCaveEntryRotation = {0, 57344, 0};
Vector3i kesaCaveEndingRotation = {0, 56433, 0};
static int kesaTorchHandDelay;
static float kesaTorchColour[4];
static float kesaTorchIntensity;
static float kesaTorchRange;
static float kesaTorchFalloff[2];
static float kesaTorchSpecular[3];
static int kesaTorchSpotAngle;
static int kesaTorchFlags;
static float kesaTorchDirection[3];
int kesaTorchLightEnabled;
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_KESA_FLICKER_DATA)
int kesaFlickerStep = 1820, kesaFlickerPhase = 0;
static float kesaEndingLightRange;
static int kesaEndingLightPhase;
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_KESA_TORCH_ATTACH)
void KesaAttachTorch(void) {
    FTBL.AttachScenarioCharacter(KESA_TORCH, KESA_RYO, 21, &kesaTorchPosition, &kesaTorchRotation);
    FTBL.EV_EnableCharacterDisplay(KESA_TORCH);
    FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(KESA_RYO), 0x2a41, 4);
    FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(KESA_RYO), 69, 0, 4);
    FTBL.mtwkSetSpeed(FTBL.scenFindMotionwork(KESA_RYO), .1f, 4);
    FTBL.hmdlSetFlagsFor(FTBL.ctrlGetCharaByName(KESA_RYO), 1, 0, 16);
    KesaConfigureTorchLights();
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
void KesaSetupTorch() {
    const Vector3 position{.075f, -.033f, .046f};
    const Vector3i rotation{61895, 0, 62805};
    AttachScenarioCharacter(KESA_TORCH, KESA_RYO, 21, &position, &rotation);
    EV_EnableCharacterDisplay(KESA_TORCH);
    mtwkRequestMotion(scenFindMotionwork(KESA_RYO), 0x2a41, MotionRegion::LeftArm);
    mtwkSetRegionFlag(scenFindMotionwork(KESA_RYO), 69, 0, MotionRegion::LeftArm);
    mtwkSetSpeed(scenFindMotionwork(KESA_RYO), .1f, MotionRegion::LeftArm);
    hmdlSetFlagsFor(ctrlGetScenarioChara(KESA_RYO), 1, 0, 16);
    const Vector4 colour{1, 1, .5f, .2f};
    const float falloff[]{.7f, 0};
    SetLightFlagForIndex(32, 3);
    SetLightRuntimeColour(32, colour);
    SetLightRange(32, 5);
    SetLightFalloff(32, falloff);
    SetLightEntryIndex(32, 1);
    CopyLightRuntimeEntry(13, 32);
    CopyLightRuntimeEntry(14, 32);
    SetLightEntryIndex(13, 1);
    SetLightEntryIndex(14, 1);
    SetLightEntryIndex(32, 0);
    SetLightEntryIndex(32, 0);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_KESA_TORCH_ATTACH)
void KesaSetLight(void *data) {
    Vector3 position = {.07f, 0, .03f};
    Vector3i rotation = {62624, 0, 62988};
    Vector3 otherPosition = {.08f, 0, -.02f};
    Vector3i otherRotation = {364, 0, 14196};
    Vector3i zeroRotation;
    if (FTBL.EV_GetPlayerFlag(11, 1757)) {
        FTBL.mtwkSetSpeed(FTBL.scenFindMotionwork(KESA_RYO), .1f, 4);
        if (FTBL.DoesScenarioCharacterExist(KESA_SHENHUA)) {
            if (FTBL.GetMotionAnimationId(FTBL.scenFindMotionwork(KESA_SHENHUA), 4) != 0x2a41) {
                FTBL.SetNpcRouteUpdatePaused(KESA_SHENHUA, 1);
                FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(KESA_SHENHUA), 0x2a41, 4);
                FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(KESA_SHENHUA), 69, 0, 4);
                zeroRotation.x = zeroRotation.y = zeroRotation.z = 0;
                FTBL.EV_AT_SetAngY_0(KESA_COMPANION_TORCH, 0x38000000, &zeroRotation, 0);
                FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(KESA_SHENHUA), 0, 0, 0);
                FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(KESA_SHENHUA), 0, 1, 0);
                FTBL.hmdlSetFlagsFor(FTBL.ctrlGetCharaByName(KESA_SHENHUA), 1, 3, 16);
                FTBL.hmdlSetFlagsFor(FTBL.ctrlGetCharaByName(KESA_SHENHUA), 0, 0, 16);
                kesaTorchHandDelay = 5;
                if (FTBL.EV_GetShenmueFlag(732)) {
                    FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(KESA_SHENHUA), 0x9505, 3);
                    FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(KESA_SHENHUA), 69, 0, 3);
                    FTBL.hmdlSetFlagsFor(FTBL.ctrlGetCharaByName(KESA_SHENHUA), 0, 2, 16);
                }
            }
            FTBL.mtwkSetSpeed(FTBL.scenFindMotionwork(KESA_SHENHUA), .1f, 4);
            if (kesaTorchHandDelay >= 0)
                --kesaTorchHandDelay;
            if (kesaTorchHandDelay == 0) {
                FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(KESA_SHENHUA), 0, 0, 0);
                FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(KESA_SHENHUA), 0, 1, 0);
                FTBL.hmdlSetFlagsFor(FTBL.ctrlGetCharaByName(KESA_SHENHUA), 1, 3, 16);
                if (FTBL.EV_GetShenmueFlag(732))
                    FTBL.hmdlSetFlagsFor(FTBL.ctrlGetCharaByName(KESA_SHENHUA), 0, 0, 16);
                else
                    FTBL.hmdlSetFlagsFor(FTBL.ctrlGetCharaByName(KESA_SHENHUA), 0, 2, 16);
            }
            FTBL.TransformScenarioMotionBonePose(KESA_SHENHUA, 21, &position, &rotation);
            FTBL.EV_AT_SetPos(KESA_COMPANION_TORCH, 0x78000000, &position);
            FTBL.EV_AT_SetAngY_0(KESA_COMPANION_TORCH, 0x78000000, &rotation, 0);
            FTBL.EV_EnableCharacterDisplay(KESA_COMPANION_TORCH);
            if (FTBL.EV_GetShenmueFlag(732)) {
                FTBL.TransformScenarioMotionBonePose(KESA_SHENHUA, 14, &otherPosition, &otherRotation);
                FTBL.EV_AT_SetPos(SHEN_NAME4('a', '6', '3', '6'), 0x78000000, &otherPosition);
                FTBL.EV_AT_SetAngY_0(SHEN_NAME4('a', '6', '3', '6'), 0x78000000, &otherRotation, 0);
                FTBL.EV_EnableCharacterDisplay(SHEN_NAME4('a', '6', '3', '6'));
            }
        } else {
            Vector3 zeroPosition = {0, 0, 0};
            FTBL.EV_AT_SetPos(KESA_COMPANION_TORCH, 0x78000000, &zeroPosition);
            if (FTBL.EV_GetShenmueFlag(732))
                FTBL.EV_AT_SetPos(SHEN_NAME4('a', '6', '3', '6'), 0x78000000, &zeroPosition);
        }
        KesaUpdateTorchLights(13, 14);
    }
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
void KesaSetLight(void *) {
    if (!EV_GetPlayerFlag(PlayerFlagReadMode::Internal, 1757))
        return;
    mtwkSetSpeed(scenFindMotionwork(KESA_RYO), .1f, MotionRegion::LeftArm);
    if (DoesScenarioCharacterExist(KESA_SHENHUA)) {
        if (mtwkGetAnimationId(scenFindMotionwork(KESA_SHENHUA), MotionRegion::LeftArm) != 0x2a41) {
            SetNpcRouteControlHold(KESA_SHENHUA, 1);
            mtwkRequestMotion(scenFindMotionwork(KESA_SHENHUA), 0x2a41, MotionRegion::LeftArm);
            mtwkSetRegionFlag(scenFindMotionwork(KESA_SHENHUA), 69, 0, MotionRegion::LeftArm);
            EV_AT_SetAngY(KESA_COMPANION_TORCH, EventTransformFlags::AllAxes, {0, 0, 0});
            ConfigureTorchHands();
            hmdlSetFlagsFor(ctrlGetScenarioChara(KESA_SHENHUA), 0, 0, 16);
            torchHandDelay = 5;
            if (EV_GetShenmueFlag(732)) {
                mtwkRequestMotion(scenFindMotionwork(KESA_SHENHUA), 0x9505, MotionRegion::RightArm);
                mtwkSetRegionFlag(scenFindMotionwork(KESA_SHENHUA), 69, 0, MotionRegion::RightArm);
                hmdlSetFlagsFor(ctrlGetScenarioChara(KESA_SHENHUA), 0, 2, 16);
            }
        }
        mtwkSetSpeed(scenFindMotionwork(KESA_SHENHUA), .1f, MotionRegion::LeftArm);
        if (torchHandDelay >= 0 && --torchHandDelay == 0) {
            ConfigureTorchHands();
            hmdlSetFlagsFor(ctrlGetScenarioChara(KESA_SHENHUA), 0, EV_GetShenmueFlag(732) ? 0 : 2, 16);
        }
        Vector3 position{.07f, 0, .03f};
        Vector3i rotation{62624, 0, 62988};
        TransformScenarioMotionBonePose(KESA_SHENHUA, 21, &position, &rotation);
        EV_AT_SetPos(KESA_COMPANION_TORCH, EventTransformFlags::World | EventTransformFlags::AllAxes, position);
        EV_AT_SetAngY(KESA_COMPANION_TORCH, EventTransformFlags::World | EventTransformFlags::AllAxes, rotation);
        EV_EnableCharacterDisplay(KESA_COMPANION_TORCH);
        if (EV_GetShenmueFlag(732)) {
            position = {.08f, 0, -.02f};
            rotation = {364, 0, 14196};
            TransformScenarioMotionBonePose(KESA_SHENHUA, 14, &position, &rotation);
            EV_AT_SetPos(SHEN_NAME(a636), EventTransformFlags::World | EventTransformFlags::AllAxes, position);
            EV_AT_SetAngY(SHEN_NAME(a636), EventTransformFlags::World | EventTransformFlags::AllAxes, rotation);
            EV_EnableCharacterDisplay(SHEN_NAME(a636));
        }
    } else {
        EV_AT_SetPos(KESA_COMPANION_TORCH, EventTransformFlags::World | EventTransformFlags::AllAxes, {0, 0, 0});
        if (EV_GetShenmueFlag(732))
            EV_AT_SetPos(SHEN_NAME(a636), EventTransformFlags::World | EventTransformFlags::AllAxes, {0, 0, 0});
    }
    KesaUpdateTorchLights(13, 14);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_KESA_LIGHTING)
void KesaSetupTorch(void) {
    KesaAttachTorch();
    KesaCreateTorchEffect();
    KesaResetLightTask();
    FTBL.HLib_EnqueueTaskWithoutParameter(KesaSetLight, 6, 11, SHEN_NAME4('l', 'g', 'h', 't'));
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_KESA_LIGHTING)
void KesaSetupLighting(void) {
    FTBL.EV_SetWeatherInstruction(0x780, 0);
    FTBL.EV_SetWeatherInstruction(12, 0);
    FTBL.AssignLightParams(1, 11);
    FTBL.SetMapModelDataDefaultVertexShader();
    FTBL.EV_lightLoad(SHEN_NAME4('0', '0', '0', '0'));
    FTBL.AssignLightProgram(7);
    FTBL.AssignLightProgram(8);
    FTBL.AssignLightProgram(12);
    FTBL.AssignLightProgram(13);
    FTBL.EV_lightLoad(SHEN_NAME4('0', '0', '0', '2'));
    FTBL.AssignLightProgram(10);
    if (FTBL.EV_GetShenmueFlag(690)) {
        FTBL.EV_AT_SetPos(SHEN_NAME4('a', 'a', '8', '5'), 0x38000000, &kesaCaveEndingPosition);
        FTBL.EV_AT_SetAngY_0(SHEN_NAME4('a', 'a', '8', '5'), 0x38000000, &kesaCaveEndingRotation, 0);
        FTBL.EV_lightLoad(SHEN_NAME4('0', '0', '0', '0'));
        FTBL.SetObjectFlagByIndex(0, 0);
        FTBL.SetObjectFlagByIndex(1, 0);
        FTBL.SetObjectFlagByIndex(2, 0);
        FTBL.SetObjectFlagByIndex(3, 0);
        FTBL.SetObjectFlagByIndex(4, 0);
        FTBL.SetObjectFlagByIndex(5, 1);
        FTBL.SetObjectFlagByIndex(6, 0);
        FTBL.SetObjectFlagByIndex(7, 1);
        FTBL.SetObjectFlagByIndex(8, 1);
        FTBL.SetObjectFlagByIndex(9, 0);
        FTBL.SetObjectFlagByIndex(10, 0);
        FTBL.SetObjectFlagByIndex(11, 0);
        FTBL.SetObjectFlagByIndex(12, 1);
        FTBL.SetObjectFlagByIndex(13, 1);
        FTBL.SetObjectFlagByIndex(14, 0);
        FTBL.SetObjectFlagByIndex(15, 0);
        FTBL.SetObjectFlagByIndex(16, 1);
    } else {
        FTBL.EV_AT_SetPos(SHEN_NAME4('a', 'a', '8', '5'), 0x38000000, &kesaCaveEntryPosition);
        FTBL.EV_AT_SetAngY_0(SHEN_NAME4('a', 'a', '8', '5'), 0x38000000, &kesaCaveEntryRotation, 0);
        FTBL.SetObjectFlagByIndex(0, 0);
        FTBL.SetObjectFlagByIndex(1, 0);
        FTBL.SetObjectFlagByIndex(2, 0);
        FTBL.SetObjectFlagByIndex(3, 0);
        FTBL.SetObjectFlagByIndex(4, 0);
        FTBL.SetObjectFlagByIndex(5, 0);
        FTBL.SetObjectFlagByIndex(6, 0);
        FTBL.SetObjectFlagByIndex(7, 0);
        FTBL.SetObjectFlagByIndex(8, 0);
        FTBL.SetObjectFlagByIndex(9, 1);
        FTBL.SetObjectFlagByIndex(10, 1);
        FTBL.SetObjectFlagByIndex(11, 1);
        FTBL.SetObjectFlagByIndex(12, 0);
        FTBL.SetObjectFlagByIndex(13, 0);
        FTBL.SetObjectFlagByIndex(14, 0);
        FTBL.SetObjectFlagByIndex(15, 1);
        FTBL.SetObjectFlagByIndex(16, 0);
        FTBL.SetLightEntryIndex(33, 1);
        if (FTBL.EV_GetShenmueFlag(462)) {
            FTBL.SetLightEntryIndex(45, 1);
            FTBL.SetLightEntryIndex(46, 1);
        }
    }
    FTBL.SetFogRed(20.0f);
    FTBL.SetFogGreen(100.0f);
    FTBL.SetFogBlue(.5f);
    FTBL.SetFogDistance(0xffb9d3dfU);
    FTBL.ReinitFogTasks(1);
    KesaSetupCaveObjects();
    KesaAttachTorch();
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
void KesaSetupLighting() {
    EV_SetWeatherInstruction(0x780, 0);
    EV_SetWeatherInstruction(12, 0);
    EV_AssignLightParams(1, 6);
    EV_SetModelDataDefaultVertexShader();
    EV_lightLoad(SHEN_NAME(0000));
    for (auto index : {7U, 8U, 12U, 13U})
        AssignLightProgram(index);
    EV_lightLoad(SHEN_NAME(0002));
    AssignLightProgram(10);
    if (EV_GetShenmueFlag(690)) {
        const CrossParameters parameters = cachedCrossParameters;
        UploadCrossParams(parameters);
        EV_AT_SetPos(SHEN_NAME(aa85), EventTransformFlags::AllAxes, {59.5759f, 100.7594f, 37.8922f});
        EV_AT_SetAngY(SHEN_NAME(aa85), EventTransformFlags::AllAxes, {0, 56433, 0});
        EV_lightLoad(SHEN_NAME(0000));
        constexpr std::uint8_t flags[]{0, 0, 0, 0, 0, 1, 0, 1, 1, 0, 0, 0, 1, 1, 0, 0, 1};
        for (std::int32_t index = 0; index < 17; ++index)
            EV_SetObjectFlagByIndex(index, flags[index]);
        for (std::uint32_t index = 1; index <= 12; ++index)
            SetLightEntryIndex(index, kesaEarlyLightIndexes[index - 1]);
        for (std::uint32_t index = 16; index <= 96; ++index)
            SetLightEntryIndex(index, kesaRoomLightIndexes[index - 16]);
    } else {
        const GlowParameters parameters = cachedGlowParameters;
        UploadGlowParams(parameters);
        EV_AT_SetPos(SHEN_NAME(aa85), EventTransformFlags::AllAxes, {71.6074f, 98.78f, 70.0309f});
        EV_AT_SetAngY(SHEN_NAME(aa85), EventTransformFlags::AllAxes, {0, 57344, 0});
        constexpr std::uint8_t flags[]{0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 0, 0, 0, 1, 0};
        for (std::int32_t index = 0; index < 17; ++index)
            EV_SetObjectFlagByIndex(index, flags[index]);
        SetLightEntryIndex(33, 1);
        if (EV_GetShenmueFlag(462)) {
            SetLightEntryIndex(45, 1);
            SetLightEntryIndex(46, 1);
        }
    }
    SetFogRed(20);
    SetFogGreen(100);
    SetFogBlue(.5f);
    SetFogDistance(0xffb9d3dfU);
    ReinitFogTasks(1);
    SetupCaveObjects();
    KesaSetupTorch();
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_KESA_LIGHTING)
void KesaSetupCaveObjects(void) {
    Vector3 position;
    Vector3i rotation;
    Vector3 attachPosition;
    Vector3i attachRotation;
    FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('a', '6', '3', '6'));
    FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('a', 'a', '3', '3'));
    FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('a', '7', '0', '4'));
    FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('a', 'a', '3', '6'));
    FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('a', 'a', '3', '9'));
    FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('a', 'a', '7', '5'));
    FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('T', 'A', 'M', 'A'));
    FTBL.EV_EnableCharacterDisplay(SHEN_NAME4('a', 'a', '8', '5'));
    FTBL.ToggleFlagOnFieldEntity(SHEN_NAME4('a', 'a', '3', '6'), 0);
    FTBL.srchSetTargetEnabled(SHEN_NAME4('M', 'A', '0', '1'), 0);
    if (FTBL.EV_GetShenmueFlag(690)) {
        FTBL.EV_EnableCharacterDisplay(SHEN_NAME4('a', 'a', '3', '3'));
        FTBL.EV_EnableCharacterDisplay(SHEN_NAME4('a', '7', '0', '4'));
        FTBL.EV_EnableCharacterDisplay(SHEN_NAME4('a', 'a', '3', '6'));
        FTBL.EV_EnableCharacterDisplay(SHEN_NAME4('a', 'a', '7', '5'));
        FTBL.EV_EnableCharacterDisplay(SHEN_NAME4('T', 'A', 'M', 'A'));
        position.x = position.y = position.z = 1.01f;
        FTBL.mtwkSetMotionworkScale3(SHEN_NAME4('T', 'A', 'M', 'A'), &position);
        FTBL.EV_SetPlayerFlag(12, 2228, 0);
        if (FTBL.EV_GetPlayerFlag(11, 436)) {
            position.x = 115.7349f;
            position.y = 106.585f;
            position.z = -14.9312f;
            rotation.x = 49152;
            rotation.y = 32768;
            rotation.z = 16384;
            FTBL.EV_AT_SetPos(SHEN_NAME4('a', 'a', '3', '9'), 0x78000000, &position);
            FTBL.EV_AT_SetAngY_0(SHEN_NAME4('a', 'a', '3', '9'), 0x38000000, &rotation, 0);
            FTBL.EV_EnableCharacterDisplay(SHEN_NAME4('a', 'a', '3', '9'));
            position.x = 125.7248f;
            position.y = 104.72f;
            position.z = 3.8757f;
            rotation.x = rotation.z = 0;
            rotation.y = 38021;
            FTBL.EV_AT_SetPos(SHEN_NAME4('a', 'a', '3', '6'), 0x78000000, &position);
            FTBL.EV_AT_SetAngY_0(SHEN_NAME4('a', 'a', '3', '6'), 0x38000000, &rotation, 0);
            FTBL.ToggleFlagOnFieldEntity(SHEN_NAME4('a', 'a', '3', '6'), 1);
            FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('a', 'a', '7', '5'));
            FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('a', 'a', '3', '3'));
            FTBL.srchSetTargetEnabled(SHEN_NAME4('M', 'A', '0', '1'), 1);
        }
        if (FTBL.EV_GetShenmueFlag(227)) {
            attachPosition.x = .12f;
            attachPosition.y = .27f;
            attachPosition.z = -.005f;
            attachRotation.x = 32768;
            attachRotation.y = 0;
            attachRotation.z = 49152;
            FTBL.AttachScenarioCharacter(SHEN_NAME4('a', 'a', '7', '5'), KESA_RYO, 14, &attachPosition, &attachRotation);
            FTBL.EV_EnableCharacterDisplay(SHEN_NAME4('T', 'A', 'M', 'A'));
            FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('a', 'a', '3', '3'));
        }
    } else {
        if (FTBL.EV_GetPlayerFlag(11, 1207)) {
            position.x = 50.4894f;
            position.y = 95.9601f;
            position.z = 114.1168f;
            FTBL.EV_AT_SetPos(SHEN_NAME4('a', '6', '3', '6'), 0x78000000, &position);
            FTBL.EV_EnableCharacterDisplay(SHEN_NAME4('a', '6', '3', '6'));
        }
        FTBL.EV_SetPlayerFlag(12, 2228, 1);
    }
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
namespace {
void SetupCaveObjects() {
    constexpr shen_name aa33{SHEN_NAME(aa33)}, a704{SHEN_NAME(a704)}, aa36{SHEN_NAME(aa36)}, aa39{SHEN_NAME(aa39)}, aa75{SHEN_NAME(aa75)},
        tama{SHEN_NAME(TAMA)}, aa85{SHEN_NAME(aa85)}, a636{SHEN_NAME(a636)};
    for (shen_name name : {a636, aa33, a704, aa36, aa39, aa75, tama})
        EV_DisableCharacterDisplay(name);
    EV_EnableCharacterDisplay(aa85);
    ToggleFlagOnFieldEntity(aa36, 0);
    srchSetTargetEnabled(SHEN_NAME(MA01), 0);
    if (EV_GetShenmueFlag(690)) {
        for (shen_name name : {aa33, a704, aa36, aa75, tama})
            EV_EnableCharacterDisplay(name);
        EV_SetCharacterScale(tama, {1.01f, 1.01f, 1.01f});
        EV_SetPlayerFlag(PlayerFlagWriteMode::Internal, 2228, 0);
        if (EV_GetPlayerFlag(PlayerFlagReadMode::Internal, 436)) {
            EV_AT_SetPos(aa39, EventTransformFlags::World | EventTransformFlags::AllAxes, {115.7349f, 106.585f, -14.9312f});
            EV_AT_SetAngY(aa39, EventTransformFlags::AllAxes, {49152, 32768, 16384});
            EV_EnableCharacterDisplay(aa39);
            EV_AT_SetPos(aa36, EventTransformFlags::World | EventTransformFlags::AllAxes, {125.7248f, 104.72f, 3.8757f});
            EV_AT_SetAngY(aa36, EventTransformFlags::AllAxes, {0, 38021, 0});
            ToggleFlagOnFieldEntity(aa36, 1);
            EV_DisableCharacterDisplay(aa75);
            EV_DisableCharacterDisplay(aa33);
            srchSetTargetEnabled(SHEN_NAME(MA01), 1);
        }
        if (EV_GetShenmueFlag(227)) {
            const Vector3 position{.12f, .27f, -.005f};
            const Vector3i rotation{32768, 0, 49152};
            AttachScenarioCharacter(aa75, KESA_RYO, 14, &position, &rotation);
            EV_EnableCharacterDisplay(tama);
            EV_DisableCharacterDisplay(aa33);
        }
    } else {
        if (EV_GetPlayerFlag(PlayerFlagReadMode::Internal, 1207)) {
            EV_AT_SetPos(a636, EventTransformFlags::World | EventTransformFlags::AllAxes, {50.4894f, 95.9601f, 114.1168f});
            EV_EnableCharacterDisplay(a636);
        }
        EV_SetPlayerFlag(PlayerFlagWriteMode::Internal, 2228, 1);
    }
}
} // namespace
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_KESA_LIGHTING)
void KesaResetLightTask(void) {
    KesaLightNullsub();
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_KESA_LIGHTING)
void KesaLightNullsub(void) {
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_KESA_LIGHTING)
void KesaConfigureTorchLights(void) {
    kesaTorchColour[0] = 1;
    kesaTorchColour[1] = 1;
    kesaTorchColour[2] = .5f;
    kesaTorchColour[3] = .2f;
    kesaTorchIntensity = .8f;
    kesaTorchRange = 5;
    kesaTorchFalloff[0] = .7f;
    kesaTorchFalloff[1] = 0;
    kesaTorchSpecular[0] = .75f;
    kesaTorchSpecular[1] = .6f;
    kesaTorchSpecular[2] = kesaTorchSpecular[1];
    kesaTorchSpotAngle = 0;
    kesaTorchLightEnabled = 0;
    kesaTorchDirection[0] = 0;
    kesaTorchDirection[1] = 0;
    kesaTorchDirection[2] = 0;
    FTBL.SetLightFlagForIndex(32, 3);
    FTBL.SetLightRuntimeColour(32, kesaTorchColour);
    FTBL.SetLightRange(32, kesaTorchRange);
    FTBL.SetLightFalloff(32, kesaTorchFalloff);
    FTBL.SetLightEntryIndex(32, 1);
    FTBL.CopyLightRuntimeEntry(13, 32);
    FTBL.CopyLightRuntimeEntry(14, 32);
    FTBL.SetLightEntryIndex(13, 1);
    FTBL.SetLightEntryIndex(14, 1);
    FTBL.SetLightEntryIndex(32, 0);
    FTBL.SetLightEntryIndex(32, 0);
    kesaTorchFlags = 0;
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_KESA_TORCH_LIGHTS)
void KesaUpdateTorchLights(short playerLight, short companionLight) {
    Vector3 root, position;
    Vector3i rotation;
    if (playerLight != -1) {
        position.x = -.01f;
        position.y = .35f;
        position.z = -.013f;
        FTBL.GetCharaPosition(KESA_TORCH, 0xffffffffU, &root, 0x40000000);
        FTBL.GetScenarioCharacterEulerAngles(KESA_TORCH, &rotation, 0x40000000);
        FTBL.ApplyScenarioTranslationAndRotation(&root, &rotation, &position);
        FTBL.SetLightRuntimePosition(playerLight, &position);
        FTBL.EventFunction852(playerLight);
    }
    if (companionLight != -1) {
        position.x = -.01f;
        position.y = .35f;
        position.z = -.013f;
        FTBL.GetCharaPosition(KESA_COMPANION_TORCH, 0xffffffffU, &root, 0x40000000);
        FTBL.GetScenarioCharacterEulerAngles(KESA_COMPANION_TORCH, &rotation, 0x40000000);
        FTBL.ApplyScenarioTranslationAndRotation(&root, &rotation, &position);
        FTBL.SetLightRuntimePosition(companionLight, &position);
        FTBL.EventFunction852(companionLight);
    }
    KesaFlickerLights(playerLight, companionLight);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_KESA_TORCH_LIGHTS)
void KesaFlickerLights(int playerLight, int companionLight) {
    float wave = FTBL.CalculateFixedSine(kesaFlickerPhase), intensity;
    if (FTBL.EV_GetPlayerFlag(11, 1757))
        intensity = wave * .05f + .7f;
    else
        intensity = wave * .075f + .725f;
    kesaFlickerPhase += kesaFlickerStep;
    if (kesaFlickerPhase > 65535) {
        kesaFlickerStep = FTBL.shenGetRandomInt32(2048) + 2048;
        kesaFlickerPhase = 0;
    }
    if (playerLight != -1)
        FTBL.SetLightSceneIntensity(playerLight, intensity);
    if (companionLight != -1)
        FTBL.SetLightSceneIntensity(companionLight, intensity);
    if (kesaAuthorSelection == 7) {
        kesaEndingLightRange = FTBL.CalculateFixedSine(kesaEndingLightPhase) * .5f + 8 - .5f;
        kesaEndingLightPhase += 1820;
        FTBL.SetLightRange(9, kesaEndingLightRange);
        FTBL.SetLightRange(10, kesaEndingLightRange);
        FTBL.SetLightSceneIntensity(3, intensity);
        FTBL.SetLightSceneIntensity(8, intensity);
        {
            float glowIntensity = wave * .05f + .7f;
            FTBL.SetLightSceneIntensity(9, glowIntensity);
            FTBL.SetLightSceneIntensity(10, glowIntensity);
        }
    }
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
void KesaUpdateTorchLights(std::uint32_t playerLight, std::uint32_t companionLight) {
    UpdateTorchPosition(playerLight, KESA_TORCH);
    UpdateTorchPosition(companionLight, KESA_COMPANION_TORCH);
    const float wave = sin_fixed16(static_cast<std::int16_t>(flickerPhase));
    const float intensity = EV_GetPlayerFlag(PlayerFlagReadMode::Internal, 1757) ? wave * .05f + .7f : wave * .075f + .725f;
    flickerPhase += flickerStep;
    if (flickerPhase > 65535) {
        flickerPhase = 0;
        flickerStep = shenGetRandomInt32(2048) + 2048;
    }
    if (playerLight != 0xffffffffU)
        SetLightSceneIntensity(playerLight, intensity);
    if (companionLight != 0xffffffffU)
        SetLightSceneIntensity(companionLight, intensity);
    if (kesaAuthorSelection == 7) {
        const float range = (sin_fixed16(static_cast<std::int16_t>(endingPhase)) * .5f + 8) - .5f;
        endingPhase += 1820;
        SetLightRange(9, range);
        SetLightRange(10, range);
        SetLightSceneIntensity(3, intensity);
        SetLightSceneIntensity(8, intensity);
        SetLightSceneIntensity(9, wave * .05f + .7f);
        SetLightSceneIntensity(10, wave * .05f + .7f);
    }
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
namespace {
void UpdateTorchPosition(std::uint32_t light, shen_name torch) {
    if (light == 0xffffffffU)
        return;
    Vector3 root, position{-.01f, .35f, -.013f};
    Vector3i rotation;
    EV_GetCharaPosition(torch, CHARACTER_TRANSLATION_ROOT, &root, EventTransformFlags::World);
    GetScenarioCharacterEulerAngles(torch, &rotation, EventTransformFlags::World);
    scenApplyTransRot(&root, &rotation, &position);
    SetLightRuntimePosition(light, position);
    PrioritizeLight(static_cast<std::int16_t>(light));
}
} // namespace
namespace {
void ConfigureTorchHands() {
    auto *character = ctrlGetScenarioChara(KESA_SHENHUA);
    SetHighModelXYZ(character, 0, 0, 0);
    SetHighModelXYZ(ctrlGetScenarioChara(KESA_SHENHUA), 0, 1, 0);
    hmdlSetFlagsFor(ctrlGetScenarioChara(KESA_SHENHUA), 1, 3, 16);
}
} // namespace
void KesaResetTorchLightState() {
    flickerPhase = 0;
    flickerStep = 1820;
    endingPhase = 0;
    torchHandDelay = 0;
}
} // namespace shenmue::s2::areas
#endif
