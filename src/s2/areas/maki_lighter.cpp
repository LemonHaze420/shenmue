#include "s2/areas/area_maki.hpp"
#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_MAKI_LIGHTER_DATA)
static float makiLighterColour[4];
static float makiLighterRetained;
static float makiLighterRange, makiLighterFalloff[2];
static Vector3 makiLighterOffset;
static int makiLighterReserved0, makiLighterPhase, makiLighterReserved1;
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
#include "s2/areas/area_maki.hpp"
#include "s2/character.hpp"
#include "s2/event_runtime.hpp"
#include "s2/event_characters.hpp"
#include "s2/lighting.hpp"
#include "s2/math.hpp"
#include "s2/npc.hpp"

namespace shenmue::s2::areas {
Vector4 makiLighterColour;
Vector3 makiLighterParameters, makiLighterOffset;
std::int32_t makiLighterPhase;

#endif
#if defined(SHENMUE_EVENT_OVERLAY)
#if defined(SHENMUE_MAKI_QUEUE_LIGHTER)
HLibTask *QueueMakiLighterLight(void) {
    Vector3 position = {.128f, .046f, -.024f};
    Vector3i rotation = {61440, 14927, 57344};
    float reflector[4] = {1, 1, .5f, .2f};
    HLibTask *task;
    makiLighterReserved1 = 0;
    task = FTBL.HLib_EnqueueTaskWithoutParameter(MakiLighterLightCallback, 4, 11, MAKI_LIGHT_TASK);
    FTBL.AttachScenarioCharacter(MAKI_LIGHTER, MAKI_RYO, 14, &position, &rotation);
    FTBL.EV_EnableCharacterDisplay(MAKI_LIGHTER);
    makiLighterColour[0] = 1;
    makiLighterColour[1] = 1;
    makiLighterColour[2] = .5f;
    makiLighterColour[3] = .2f;
    makiLighterRetained = .8f;
    makiLighterRange = 4.5f;
    makiLighterFalloff[0] = .61f;
    makiLighterFalloff[1] = 0;
    makiLighterOffset.x = 0;
    makiLighterOffset.y = .2f;
    makiLighterOffset.z = .6f;
    makiLighterReserved0 = 0;
    makiLighterPhase = 0;
    FTBL.SetScenarioReflectorBoardValues(MAKI_RYO, reflector);
    FTBL.SetRefBoardParamsForCharaById(MAKI_RYO, 1);
    return task;
}
#endif
#else
HLib::Task *QueueMakiLighterLight() {
    const Vector3 position{.x = 0.12800001f, .y = 0.046f, .z = -0.024f};
    const Vector3i rotation{.x = 61440, .y = 14927, .z = 57344};
    const Vector4 reflector = MAKI_LIGHT_COLOUR;
    HLib::Task *task = HLib::EnqueueTaskWithoutParameter(MakiLighterLightCallback, 4, 0x0b, static_cast<std::int32_t>(MAKI_LIGHT_TASK.name));
    AttachScenarioCharacter(MAKI_LIGHTER, MAKI_RYO, 14, &position, &rotation);
    EV_EnableCharacterDisplay(MAKI_LIGHTER);
    makiLighterColour = MAKI_LIGHT_COLOUR;
    makiLighterParameters.z = 0.0f;
    makiLighterParameters.x = 4.5f;
    makiLighterParameters.y = 0.61000001f;
    makiLighterOffset.z = 0.60000002f;
    makiLighterOffset.y = 0.2f;
    makiLighterOffset.x = 0.0f;
    makiLighterPhase = 0;
    SetScenarioReflectorBoardValues(MAKI_RYO, &reflector);
    EV_SetRefBoardParamsFor(MAKI_RYO, 1);
    return task;
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
#if defined(SHENMUE_MAKI_LIGHTER_LIGHT_CALLBACK)
void MakiLighterLightCallback(void *data) {
    Vector3 lightPosition, offset;
    Vector3i rotation;
    float intensity = FTBL.CalculateFixedSine(makiLighterPhase) * .05f + .92f;
    makiLighterPhase += 0x2000;
    FTBL.GetCharaPosition(MAKI_LIGHTER, -1, &lightPosition, 0x40000000);
    FTBL.GetScenarioCharacterEulerAngles(MAKI_RYO, &rotation, 0x40000000);
    offset = makiLighterOffset;
    FTBL.ApplyScenarioTranslationAndRotation(0, &rotation, &offset);
    lightPosition.x += offset.x;
    lightPosition.y += offset.y;
    lightPosition.z += offset.z;
    FTBL.SetLightFlagForIndex(14, 3);
    FTBL.SetLightRuntimeColour(14, makiLighterColour);
    FTBL.SetLightSceneIntensity(14, intensity);
    FTBL.SetLightRange(14, makiLighterRange);
    FTBL.SetLightFalloff(14, &makiLighterFalloff[0]);
    FTBL.SetLightRuntimePosition(14, &lightPosition);
    FTBL.SetLightEntryIndex(14, 1);
}
#endif
#else
void MakiLighterLightCallback(void *) {
    Vector3 lightPosition;
    Vector3i rotation;
    const float intensity = sin_fixed16(static_cast<std::int16_t>(makiLighterPhase)) * 0.05f + 0.92000002f;
    makiLighterPhase = static_cast<std::int32_t>(static_cast<std::uint32_t>(makiLighterPhase) + 0x2000U);
    EV_GetCharaPosition(MAKI_LIGHTER, CHARACTER_TRANSLATION_ROOT, &lightPosition, EventTransformFlags::World);
    GetScenarioCharacterEulerAngles(MAKI_RYO, &rotation, EventTransformFlags::World);
    Vector3 offset = makiLighterOffset;
    scenApplyTransRot(nullptr, &rotation, &offset);
    lightPosition.x += offset.x;
    lightPosition.y += offset.y;
    lightPosition.z += offset.z;
    SetLightFlagForIndex(14, 3);
    SetLightRuntimeColour(14, makiLighterColour);
    SetLightSceneIntensity(14, intensity);
    SetLightRange(14, makiLighterParameters.x);
    SetLightFalloff(14, &makiLighterParameters.y);
    SetLightRuntimePosition(14, lightPosition);
    SetLightEntryIndex(14, 1);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
#if defined(SHENMUE_MAKI_SET_LOCAL_BASE_CALLBACK)
void MakiSetLocalBaseCallback(void *data) {
    MakiLocalBaseWork *work = data;
    FTBL.AT_SetLocalBaseChara(work->character, work->base);
    if (work->cleanup)
        FTBL.HLib_DestroyCurrentTask();
}
#endif
#else
void MakiSetLocalBaseCallback(void *data) {
    const MakiLocalBaseWork &work = *static_cast<MakiLocalBaseWork *>(data);
    AT_SetLocalBaseChara(work.character, work.base);
    if (work.cleanup)
        HLib::DestroyCurrentTask();
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)

} // namespace shenmue::s2::areas

#endif
#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_MAKI_CLEANUP_LIGHTER)
void MakiCleanupLighter(void) {
    FTBL.ResetScenarioCharacterAttachment(MAKI_LIGHTER);
    FTBL.EV_DisableCharacterDisplay(MAKI_LIGHTER);
    FTBL.SetLightEntryIndex(14, 0);
}
#endif
