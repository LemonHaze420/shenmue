#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/event_queued_dc.h"
#include "s2/event_utility_dc.h"
#define AREA_0500_RYO SHEN_NAME4('R', 'Y', 'O', '_')
#define AREA_0500_BOAT SHEN_NAME4('a', '1', '4', '3')
#define AREA_0500_PROP SHEN_NAME4('a', '2', '0', '9')
#define AREA_0500_SGT SHEN_NAME4('S', 'G', 'T', '_')
#define AREA_0500_MAP SHEN_NAME4('K', 'R', 'F', '1')
typedef struct Area0500Parameter {
    HLibTask *self;
    void *motion;
    short selection, state;
} Area0500Parameter;
typedef struct Area0500AuthorParameter {
    Area0500Parameter *parent;
    short frame, reserved;
} Area0500AuthorParameter;
static shen_name AREA_0500_CHARACTERS[] = {
#include "s2/areas/0500_characters.inc"
};
void Update0500(void *);
void Queue0500Author(Area0500Parameter *);
void Update0500Author(void *);
void Setup0500Environment(void);
void Cleanup0500(Area0500Parameter *);
void Prepare0500Characters(void);
void Restore0500Characters(void);
void Prepare0500Actor(shen_name);
void Restore0500Actor(shen_name);
void Prepare0500Prop(shen_name);
void Restore0500Prop(shen_name);
void Update0500Waves(void *);
#else
#include "s2/areas/area_0500.hpp"
#include "s2/areas/numeric_event.hpp"
#include "s2/author.hpp"
#include "s2/author_viewer_event.hpp"
#include "s2/camera.hpp"
#include "s2/character.hpp"
#include "s2/date_time.hpp"
#include "s2/event_runtime.hpp"
#include "s2/flag.hpp"
#include "s2/help.hpp"
#include "s2/hiki.hpp"
#include "s2/lighting.hpp"
#include "s2/map_assets.hpp"
#include "s2/map_control.hpp"
#include "s2/memo.hpp"
#include "s2/model_component.hpp"
#include "s2/motion.hpp"
#include "s2/motion_work.hpp"
#include "s2/npc.hpp"
#include "s2/npc_package.hpp"
#include "s2/pause.hpp"
#include "s2/player.hpp"
#include "s2/renderer_initialization.hpp"
#include "s2/screen_film.hpp"
#include "s2/ship_spray.hpp"
#include "s2/sound_program.hpp"
#include "s2/ui.hpp"
#include "s2/weather.hpp"
#include "s2/world_render.hpp"
#include <bit>
#endif
#include "s2/events/event_api.h"
#if !defined(SHENMUE_EVENT_OVERLAY)
namespace shenmue::s2::areas {
namespace {
void Prepare0500Character(shen_name character, bool motion) {
    FTBL.EV_EnableCharacterDisplay(character);
    EV_SetCharaControllerFlags(character, 1, NpcCharacterControllerState::Disabled);
    EV_SetCharaControllerFlags(character, 3, NpcCharacterControllerState::Disabled);
    if (motion)
        mtwkSetExtraFlag(FindMotionWork(ctrlGetScenarioChara(character)), 6, 2);
    EV_SetCharacterAlphaEnabled(character, false);
}
void Restore0500Character(shen_name character, bool motion) {
    FTBL.EV_EnableCharacterDisplay(character);
    EV_SetCharaControllerFlags(character, 1, NpcCharacterControllerState::Enabled);
    EV_SetCharaControllerFlags(character, 2, NpcCharacterControllerState::Enabled);
    EV_SetCharaControllerFlags(character, 3, NpcCharacterControllerState::Enabled);
    if (motion)
        mtwkSetExtraFlag(FindMotionWork(ctrlGetScenarioChara(character)), 6, 0);
    EV_SetCharacterAlphaEnabled(character, true);
}
} // namespace
void Initialize0500() {}

#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void __attribute__((section(".text.entry"))) AreaMain(int parameter)
#else
void Start0500(std::uintptr_t)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    HLibTask *task;
    Area0500Parameter *parent;
#endif
    FTBL.SetRenderClockAndCompassTo(1);
#if defined(SHENMUE_EVENT_OVERLAY)
    FTBL.UpdateWeatherForMinute(0, 0, 0, 0.0f);
    FTBL.UpdateWeatherForMinute(1, 0, 0, 0.0f);
    task = FTBL.HLib_EnqueueTaskWithParameter(Update0500, 4, 11, sizeof(Area0500Parameter), TASK_EVNT);
    parent = (Area0500Parameter *)FTBL.HLib_GetTaskParameter(task);
#else
    EV_UpdateWeatherForMinute(0, 0, 0, 0.0f);
    EV_UpdateWeatherForMinute(1, 0, 0, 0.0f);
    HLib::Task *const task = HLib::EnqueueTaskWithParameter(Update0500, 4, 11, sizeof(Area0500Parameter), AREA_0500_EVENT);
    Area0500Parameter *const parent = static_cast<Area0500Parameter *>(HLib::GetTaskParameter(task));
#endif
    parent->self = task;
#if defined(SHENMUE_EVENT_OVERLAY)
    if (g_currentMap != AREA_0500_MAP)
        parent->motion = FTBL.ReadMotiFromDirectory(g_actNumber, g_currentMap, "0500A.MOT");
#else
    if (g_currentMap.name != AREA_0500_MAP.name)
        parent->motion = static_cast<std::uint32_t>(ReadMotiFromDirectory(g_actNumber, g_currentMap, "0500A.MOT"));
    parent->selection = 0;
#endif
    parent->state = 0;
#if defined(SHENMUE_EVENT_OVERLAY)
    parent->selection = 0;
#endif
    FTBL.InitializeShipSpray();
    FTBL.HIKI_Enqueue();
    Setup0500Environment();
}
#if defined(SHENMUE_EVENT_OVERLAY)
void Update0500(void *data)
#else
void Update0500(void *data)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    Area0500Parameter *parent = (Area0500Parameter *)data;
#else
    Area0500Parameter *const parent = static_cast<Area0500Parameter *>(data);
#endif
    switch (parent->state) {
    case 0:
#if !defined(SHENMUE_EVENT_OVERLAY)
        WaitForNextRenderFrame(nullptr, 0);
        SetD3TRenderSettings(1);
#endif
        parent->state = 1;
        break;
    case 1:
#if defined(SHENMUE_EVENT_OVERLAY)
        if (FTBL.IsItemSelectable())
#else
        if (IsItemSelectable())
#endif
            parent->state = 2;
        else {
            FTBL.SetScreenFilmFade(15, 255, 0, 0, 0, 0, 0, 0, 0);
#if defined(SHENMUE_EVENT_OVERLAY)
            FTBL.RefreshPadTaskData(0);
            FTBL.EV_EventSetUpHelpIcon_0(0, 0);
#else
            RefreshPadTask(2, 1);
            EV_EventSetUpHelpIcon_0(0, 0);
#endif
        }
        break;
    case 2:
        FTBL.FinishLoading();
#if defined(SHENMUE_EVENT_OVERLAY)
        if (!FTBL.IsItemSelectable()) {
#else
        if (!IsItemSelectable()) {
#endif
            parent->state = 3;
#if defined(SHENMUE_EVENT_OVERLAY)
            FTBL.SetLoadingBusy();
#else
            Initialize0500();
#endif
            FTBL.ProcessAicaCommand(0xaa0, 30);
            FTBL.SetScreenFilmFade(30, 0, 0, 0, 0, 255, 0, 0, 0);
            FTBL.HLib_SetupTaskDelay(30);
        }
        break;
    case 3:
        parent->state = 4;
#if defined(SHENMUE_EVENT_OVERLAY)
        EVT_UTL_SetNPCLowQualityHands(0);
#else
        SetAreaNpcLowQualityHands(false);
#endif
        Queue_EVT_UTL_LoadNPCChara_3(AREA_0500_CHARACTERS, parent->self);
        break;
    case 4:
        Queue0500Author(parent);
        break;
    case 6:
        Cleanup0500(parent);
        break;
    }
}
#if defined(SHENMUE_EVENT_OVERLAY)
void Queue0500Author(Area0500Parameter *parent)
#else
void Queue0500Author(Area0500Parameter *parent)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    HLibTask *task = FTBL.HLib_EnqueueTaskWithParameter(Update0500Author, 4, 11, sizeof(Area0500AuthorParameter), TASK_EVNT);
    Area0500AuthorParameter *child = (Area0500AuthorParameter *)FTBL.HLib_GetTaskParameter(task);
#else
    HLib::Task *const task = HLib::EnqueueTaskWithParameter(Update0500Author, 4, 11, sizeof(Area0500AuthorParameter), AREA_0500_EVENT);
    Area0500AuthorParameter *const child = static_cast<Area0500AuthorParameter *>(HLib::GetTaskParameter(task));
    child->frame = 0;
#endif
    child->parent = parent;
#if defined(SHENMUE_EVENT_OVERLAY)
    child->frame = 0;
#endif
    FTBL.EV_LoadCutsceneFromCurrentScene("0500A000");
    FTBL.SetObjectFlagByIndex(5, 1);
    FTBL.SetObjectFlagByIndex(6, 1);
    FTBL.SetWeatherUpdateEnabledTo(1);
    FTBL.SetIsSkySetup(1);
    FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
    FTBL.EV_spmBeginSampleExecute(0);
#if defined(SHENMUE_EVENT_OVERLAY)
    FTBL.EV_authSceneCtrl(parent->selection);
#else
    EV_authSceneCtrl(static_cast<AuthSceneCtrl>(parent->selection));
#endif
    parent->state = 5;
}
#if defined(SHENMUE_EVENT_OVERLAY)
void Update0500Author(void *data)
#else
void Update0500Author(void *data)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    Area0500AuthorParameter *child = (Area0500AuthorParameter *)data;
    Vector3 position;
    Vector3 offset = {0, 0, 13.5f};
    Vector3i rotation;
    FTBL.GetCharaPosition(AREA_0500_BOAT, 0xffffffff, &position, 0);
    FTBL.GetScenarioCharacterEulerAngles(AREA_0500_BOAT, &rotation, 0);
    rotation.y += 32768;
    FTBL.EventFunction862(&offset);
    offset.z = 2;
    FTBL.EventFunction866(&offset);
    position.y = .2f;
    FTBL.AssignShipSprayPosition(&position);
    FTBL.AssignShipSprayYaw(rotation.y);
    FTBL.AssignHikiPosition(&position);
    FTBL.AssignHikiRotation(rotation.y);
    child->frame = FTBL.EV_authSceneCtrl(-6);
#else
    Area0500AuthorParameter *const child = static_cast<Area0500AuthorParameter *>(data);
    Vector3 position{};
    Vector3i rotation{};
    EV_GetCharaPosition(AREA_0500_BOAT, CHARACTER_TRANSLATION_ROOT, &position, EventTransformFlags::Local);
    GetScenarioCharacterEulerAngles(AREA_0500_BOAT, &rotation, EventTransformFlags::Local);
    rotation.y += 0x8000;
    AssignShipSprayLocalPosition(Vector3{0.0f, 0.0f, 13.5f});
    AssignHikiLocalPosition(Vector3{0.0f, 0.0f, 2.0f});
    position.y = 0.2f;
    AssignShipSprayPosition(position);
    AssignShipSprayYaw(rotation.y);
    AssignHikiPosition(position);
    AssignHikiRotation(rotation.y);
    child->frame = static_cast<std::int16_t>(EV_authSceneCtrl(AuthSceneCtrl::GetCurrentFrame));
#endif
    switch (child->frame) {
    case 0:
        Prepare0500Characters();
#if defined(SHENMUE_EVENT_OVERLAY)
        FTBL.camCtrlSetFarDistance(517.0f);
        FTBL.camCtrlSetNearDistance(517.0f);
#else
        camCtrlSetFarDistance(517.0f);
        camCtrlSetNearDistance(517.0f);
#endif
        break;
    case 1141:
#if defined(SHENMUE_EVENT_OVERLAY)
        FTBL.EV_lightLoad(SHEN_NAME4('l', '0', '0', '2'));
#else
        EV_lightLoad(AREA_0500_LIGHT);
#endif
        FTBL.SetIsSkySetup(0);
#if defined(SHENMUE_EVENT_OVERLAY)
        FTBL.SetClothFlag(FTBL.ctrlGetCharaByName(AREA_0500_SGT), 4, 1);
        FTBL.camCtrlSetFarDistance(700.0f);
        FTBL.camCtrlSetNearDistance(700.0f);
#else
        SetClothFlag(ctrlGetScenarioChara(AREA_0500_SGT), 4, 1);
        camCtrlSetFarDistance(700.0f);
        camCtrlSetNearDistance(700.0f);
#endif
        break;
    case 1650:
        FTBL.ReinitializeLights(1);
        FTBL.SetLightFlagForIndex(0, 2);
        FTBL.SetLightEntryIndex(0, 1);
        FTBL.SetIsSkySetup(1);
#if defined(SHENMUE_EVENT_OVERLAY)
        FTBL.SetClothFlag(FTBL.ctrlGetCharaByName(AREA_0500_SGT), 4, 0);
#else
        SetClothFlag(ctrlGetScenarioChara(AREA_0500_SGT), 4, 0);
#endif
        break;
    }
#if defined(SHENMUE_EVENT_OVERLAY)
    if (!FTBL.EV_authSceneCtrl(-1)) {
#else
    if (!EV_authSceneCtrl(AuthSceneCtrl::IsLoaded)) {
#endif
        Restore0500Characters();
        child->parent->state = 6;
        FTBL.SetScreenFilmFade(0, 0, 0, 0, 0, 255, 0, 0, 0);
        FTBL.HLib_DestroyCurrentTask();
    }
}
#if defined(SHENMUE_EVENT_OVERLAY)
void Setup0500Environment(void)
#else
void Setup0500Environment()
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    EventDateTime date;
    FTBL.GetCurrentDateTime((DateTime *)&date);
#else
    DateTime date{};
    shenGetCurrentDateTime(date);
#endif
    date.hour = 8;
    date.minute = 0;
#if defined(SHENMUE_EVENT_OVERLAY)
    FTBL.Shenmue_SetCurrentDateTimeTo((DateTime *)&date);
    FTBL.SetNewWindPhaseAndSpeed(4096, .2f);
#else
    SetCurrentDateTimeTo(date);
    FTBL.SetNewWindPhaseAndSpeed(4096, 0.2f);
#endif
    FTBL.SetWeatherUpdateEnabledTo(0);
    FTBL.SetIsSkySetup(0);
    FTBL.EV_SetPlayerFlag(12, 1437, 1);
    FTBL.SetScreenFilmFade(0, 0, 0, 0, 0, 255, 0, 0, 0);
    FTBL.SetPlayerControlEnabled(0);
    FTBL.SetObjectFlagByIndex(5, 0);
    FTBL.SetObjectFlagByIndex(6, 0);
    FTBL.EV_DisableCharacterDisplay(AREA_0500_BOAT);
    FTBL.EV_DisableCharacterDisplay(AREA_0500_PROP);
    FTBL.EV_DisableCharacterDisplay(AREA_0500_RYO);
    FTBL.ReinitializeLights(1);
    FTBL.SetLightFlagForIndex(0, 2);
    FTBL.SetLightEntryIndex(0, 1);
    FTBL.EV_FreeAuthorPak(1, "0500");
#if defined(SHENMUE_EVENT_OVERLAY)
    FTBL.SetMapModelEnabled(0, 0);
    FTBL.HLib_EnqueueTaskWithoutParameter(Update0500Waves, 3, 2, SHEN_NAME4('w', 'a', 'v', 'e'));
#else
    SetMapModelCommandRoutingEnabled(0, 0);
    HLib::EnqueueTaskWithoutParameter(Update0500Waves, 3, 2, static_cast<std::int32_t>(AREA_0500_WAVE.name));
#endif
}
#if defined(SHENMUE_EVENT_OVERLAY)
void Cleanup0500(Area0500Parameter *parent)
#else
void Cleanup0500(Area0500Parameter *parent)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    EventDateTime date;
    EVT_UTL_FreeNPCChara(AREA_0500_CHARACTERS);
#else
    for (const shen_name character : AREA_0500_CHARACTERS) {
        if (character.name == 0xffffffffU)
            break;
        if (DoesScenarioCharacterExist(character)) {
            EV_npcLockUnlock(character);
            EV_npcFree(character);
        }
    }
#endif
    FTBL.EV_FreeAuthorPak(0, "0500");
#if defined(SHENMUE_EVENT_OVERLAY)
    FTBL.DeleteMotion(parent->motion);
#else
    DeleteMotion(std::bit_cast<std::int32_t>(parent->motion));
    EV_CleanupMapControlTask();
#endif
    FTBL.HLib_DestroyTask(parent->self);
#if defined(SHENMUE_EVENT_OVERLAY)
    FTBL.GetCurrentDateTime((DateTime *)&date);
#else
    DateTime date{};
    shenGetCurrentDateTime(date);
#endif
    date.hour = 8;
    date.minute = 30;
#if defined(SHENMUE_EVENT_OVERLAY)
    FTBL.Shenmue_SetCurrentDateTimeTo((DateTime *)&date);
    if (g_currentMap != AREA_0500_MAP)
        FTBL.EV_scenQueueLoad(g_actNumber, g_currentMap, g_entryPoint);
    else
        FTBL.EV_scenQueueLoad(g_actNumber, SHEN_NAME4('K', 'R', 'H', '1'), 0);
#else
    SetCurrentDateTimeTo(date);
    EV_scenQueueLoad(g_actNumber, g_currentMap.name == AREA_0500_MAP.name ? AREA_0500_RETURN : g_currentMap,
                     g_currentMap.name == AREA_0500_MAP.name ? 0 : g_entryPoint);
#endif
}
#if defined(SHENMUE_EVENT_OVERLAY)
void Prepare0500Characters(void)
#else
void Prepare0500Characters()
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    int i;
    Prepare0500Actor(AREA_0500_RYO);
    Prepare0500Prop(AREA_0500_BOAT);
    Prepare0500Prop(AREA_0500_PROP);
    for (i = 0; AREA_0500_CHARACTERS[i] != 0xffffffff; i++)
        Prepare0500Actor(AREA_0500_CHARACTERS[i]);
#else
    Prepare0500Character(AREA_0500_RYO, true);
    Prepare0500Character(AREA_0500_BOAT, false);
    Prepare0500Character(AREA_0500_PROP, false);
    for (const shen_name character : AREA_0500_CHARACTERS) {
        if (character.name == 0xffffffffU)
            break;
        Prepare0500Character(character, true);
    }
#endif
}
#if defined(SHENMUE_EVENT_OVERLAY)
void Restore0500Characters(void)
#else
void Restore0500Characters()
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    int i;
    Restore0500Actor(AREA_0500_RYO);
    Restore0500Prop(AREA_0500_BOAT);
    Restore0500Prop(AREA_0500_PROP);
    for (i = 0; AREA_0500_CHARACTERS[i] != 0xffffffff; i++)
        Restore0500Actor(AREA_0500_CHARACTERS[i]);
#else
    EnableCharDisplayAndSetMotionworkData(AREA_0500_RYO);
    Restore0500Character(AREA_0500_BOAT, false);
    Restore0500Character(AREA_0500_PROP, false);
    for (const shen_name character : AREA_0500_CHARACTERS) {
        if (character.name == 0xffffffffU)
            break;
        Restore0500Character(character, true);
    }
#endif
}
#if defined(SHENMUE_EVENT_OVERLAY)
void Prepare0500Actor(shen_name character) {
    FTBL.EV_EnableCharacterDisplay(character);
    FTBL.EV_SetCharaControllerFlags(character, 1, 0);
    FTBL.EV_SetCharaControllerFlags(character, 3, 0);
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(character), 6, 2);
    FTBL.EV_SetCharacterAlphaEnabled(character, 0);
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void Restore0500Actor(shen_name character) {
    FTBL.EV_EnableCharacterDisplay(character);
    {
        FTBL.EV_SetCharaControllerFlags(character, 1, 1);
        FTBL.EV_SetCharaControllerFlags(character, 2, 1);
        FTBL.EV_SetCharaControllerFlags(character, 3, 1);
    }
    SHENMUE_EVENT_BOUNDARY();
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(character), 6, 0);
    FTBL.EV_SetCharacterAlphaEnabled(character, 1);
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void Prepare0500Prop(shen_name prop) {
    FTBL.EV_EnableCharacterDisplay(prop);
    FTBL.EV_SetCharaControllerFlags(prop, 1, 0);
    FTBL.EV_SetCharaControllerFlags(prop, 3, 0);
    FTBL.EV_SetCharacterAlphaEnabled(prop, 0);
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void Restore0500Prop(shen_name prop) {
    FTBL.EV_EnableCharacterDisplay(prop);
    {
        FTBL.EV_SetCharaControllerFlags(prop, 1, 1);
        FTBL.EV_SetCharaControllerFlags(prop, 2, 1);
        FTBL.EV_SetCharaControllerFlags(prop, 3, 1);
    }
    SHENMUE_EVENT_BOUNDARY();
    FTBL.EV_SetCharacterAlphaEnabled(prop, 1);
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void Update0500Waves(void *data)
#else
void Update0500Waves(void *)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    FTBL.nlSetTexanimUV(0, .008f);
    FTBL.RecursiveApplyTexAnimUVs(FTBL.GetMapModelRoot(1));
#else
    SetTextureAnimationUV(0.0f, 0.008f);
    ApplyTextureAnimationResource(1);
#endif
}
#if !defined(SHENMUE_EVENT_OVERLAY)

const ScriptAreaDefinition area0500ScriptDefinition{AREA_0500, 0, Initialize0500, Start0500};
} // namespace shenmue::s2::areas

#endif
