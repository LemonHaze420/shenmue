#include "s2/areas/area_9kan.hpp"
#if !defined(SHENMUE_EVENT_OVERLAY)
#include "s2/author.hpp"
#include "s2/battle_qte.hpp"
#include "s2/camera.hpp"
#include "s2/door.hpp"
#include "s2/event_queued.hpp"
#include "s2/event_runtime.hpp"
#include "s2/map_control.hpp"
#include "s2/input.hpp"
#include "s2/lighting.hpp"
#include "s2/load_title.hpp"
#include "s2/map_assets.hpp"
#include "s2/motion.hpp"
#include "s2/npc.hpp"
#include "s2/npc_package.hpp"
#include "s2/pak.hpp"
#include "s2/pause.hpp"
#include "s2/player.hpp"
#include "s2/scene_data.hpp"
#include "s2/screen_film.hpp"
#include "s2/search.hpp"
#include "s2/sound_program.hpp"
#include "s2/ui.hpp"
#include <cstring>

namespace shenmue::s2::areas {
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
HLib::Task *nineKanOpenDoorTask, *nineKanBurstDoorTask, *nineKanEntryDoorTask, *nineKanCloseDoorTask;
HLib::Task *nineKanAuxiliaryTask, *nineKanOpenBoxTask, *nineKanCloseBoxTask;
std::int32_t nineKanSoundCounter;
namespace {
void NineKanAuthoredControlNullsub() {
}
void RestoreClosedDoors() {
    EVT_AT_SetAngY(NINE_KAN_LEFT_DOOR, NINE_KAN_DUMMY, 0, 0);
    EVT_AT_SetAngY(NINE_KAN_RIGHT_DOOR, NINE_KAN_DUMMY, 180, 0);
}
bool AuthoredFinished(NineKanWork &work, std::int32_t retry) {
    if (authGetFinished() || (retry > 0 && HasPressedCancel())) {
        work.countdown = 0;
        EV_CleanupMapControlTask();
        NineKanCleanupTasks();
    }
    if (work.countdown) {
        --work.countdown;
        return false;
    }
    return true;
}
} // namespace
void Area9KANInit() {
    nineKanSoundCounter = 0;
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_AREA_9KAN_PART == 3
#if defined(SHENMUE_EVENT_OVERLAY)
void __attribute__((section(".text.entry"))) Area9KANMain(unsigned int argument)
#else
void Area9KANMain(std::uintptr_t argument)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    HLibTask *task;
    NineKanWork *work;
    Vector3 origin;
    Vector3i rotation;
    FTBL.SetPlayerControlEnabled(0);
    FTBL.EV_pakUtils(PAK_TASK, PAK_SET_CURRENT_NAMED, "9KAN", 0, 0);
    FTBL.EV_pakUtils(PAK_TASK, PAK_LOAD_NAMED, "9KAN", 0, 0);
    FTBL.EV_FreeAuthorPak(1, "0237");
    task = FTBL.HLib_EnqueueTaskWithParameter((HLibTaskCallback)NineKanLoop, 4, 11, sizeof(NineKanWork), NINE_KAN_TASK);
    work = FTBL.HLib_GetTaskParameter(task);
    __builtin_memset(work, 0, sizeof(NineKanWork));
    work->task = task;
    switch (argument) {
    case 0:
        Queue_EVT_UTL_LoadNPCChara_3(nineKanFirstCharacters, work->task);
        work->state = 1;
        break;
    case 1:
        Queue_EVT_UTL_LoadNPCChara_3(nineKanRepeatCharacters, work->task);
        work->state = 4;
        break;
    default:
        FTBL.EventAssertNullsub("./src/et_9KAN.c", 0x501);
        break;
    }
    origin = (Vector3){237.60001f, 114.4f, 56.700001f};
    rotation = (Vector3i){0, 0, 0};
    FTBL.EV_AT_SetPos(NINE_KAN_DUMMY, 0x78000000, &origin);
    FTBL.EV_AT_SetAngY_0(NINE_KAN_DUMMY, 0x78000000, &rotation, 0);

#else
    SetPlayerControlEnabled(0);
    EV_pakUtils(PakCategory::Task, PakTaskOp::SetCurrentNamed, reinterpret_cast<std::uintptr_t>("9KAN"), 0);
    EV_pakUtils(PakCategory::Task, PakTaskOp::LoadNamed, reinterpret_cast<std::uintptr_t>("9KAN"), 0);
    EV_FreeAuthorPak(1, "0237");
    HLib::Task *const task = HLib::EnqueueTaskWithParameter(NineKanLoop, 4, 0x0b, sizeof(NineKanWork), NINE_KAN_TASK);
    NineKanWork *const work = static_cast<NineKanWork *>(HLib::GetTaskParameter(task));
    nineKanOpenDoorTask = nullptr;
    nineKanBurstDoorTask = nullptr;
    nineKanEntryDoorTask = nullptr;
    nineKanCloseDoorTask = nullptr;
    std::memset(reinterpret_cast<std::byte *>(work) + 8, 0, sizeof(NineKanWork) - 8);
    work->task = task;
    nineKanAuxiliaryTask = nullptr;
    nineKanOpenBoxTask = nullptr;
    nineKanCloseBoxTask = nullptr;
    const std::uint32_t entry = static_cast<std::uint32_t>(argument);
    if (entry == 0) {
        Queue_EVT_UTL_LoadNPCChara_3(NINE_KAN_FIRST_CHARACTERS, task);
        work->state = 1;
    } else if (entry == 1) {
        Queue_EVT_UTL_LoadNPCChara_3(NINE_KAN_REPEAT_CHARACTERS, task);
        work->state = 4;
    }
    EV_AT_SetPos(NINE_KAN_DUMMY, EventTransformFlags::World | EventTransformFlags::AllAxes, NINE_KAN_ORIGIN);
    EV_AT_SetAngY(NINE_KAN_DUMMY, EventTransformFlags::World | EventTransformFlags::AllAxes, NINE_KAN_ROTATION);

#endif
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_AREA_9KAN_PART == 1
#if defined(SHENMUE_EVENT_OVERLAY)
shen_name nineKanFirstCharacters[5] = {NINE_KAN_REN, NINE_KAN_TGY, NINE_KAN_CHO, NINE_KAN_YUA, NINE_KAN_INVALID};
shen_name nineKanRepeatCharacters[2] = {NINE_KAN_REN, NINE_KAN_INVALID};
shen_name nineKanSearchTargets[13] = {SHEN_NAME4('M', 'A', '0', '9'), SHEN_NAME4('M', 'A', '1', '0'), SHEN_NAME4('M', 'A', '0', '7'),
    SHEN_NAME4('M', 'A', '0', '6'), SHEN_NAME4('M', 'A', '0', '8'), SHEN_NAME4('M', 'A', '0', '3'), SHEN_NAME4('M', 'A', '0', '4'),
    SHEN_NAME4('M', 'A', '0', '5'), SHEN_NAME4('M', 'A', '1', '1'), SHEN_NAME4('M', 'A', '0', '2'), SHEN_NAME4('M', '1', '1', '3'), NINE_KAN_PROP, 0};
int nineKanSoundCounter = 0;
int nineKanShelfParts[2] = {152, -1};
Vector3i nineKanHandRotation = {0, 61350, 63898};
int nineKanLeftHandPose[19][3] = {{0, 726, 63534}, {0, 0, 65354}, {0, 62624, 3822}, {0, 0, 60258}, {0, 0, 60986}, {0, 0, 65172}, {0, 546, 1820}, {0, 0, 58802},
    {0, 0, 64262}, {0, 0, 0}, {0, 546, 1456}, {0, 0, 57710}, {0, 0, 64627}, {0, 0, 546}, {0, 546, 909}, {0, 0, 52978}, {0, 0, 56800}, {0, 0, 59348},
    {0, 546, 1092}};
int nineKanRightHandPose[19][3] = {{0, 726, 63534}, {0, 63898, 0}, {0, 62624, 3822}, {0, 0, 60258}, {0, 0, 61168}, {0, 0, 64080}, {0, 546, 1820}, {0, 0, 58802},
    {0, 0, 62988}, {0, 0, 63716}, {0, 546, 1456}, {0, 0, 56436}, {0, 0, 56072}, {0, 0, 59166}, {0, 546, 909}, {0, 0, 52978}, {0, 0, 56800}, {0, 0, 59348},
    {0, 546, 1092}};
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void NineKanVoiceCallback(char *voice) {
    FTBL.EV_PlayDialogue(voice);
    FTBL.HLib_DestroyCurrentTask();
}
void NineKanVoice(const char *voice, int delay) {
    if (delay) {
        HLibTask *task = FTBL.HLib_EnqueueTaskWithParameter((HLibTaskCallback)NineKanVoiceCallback, 4, 11, 32, NINE_KAN_TASK);
        strcpy(FTBL.HLib_GetTaskParameter(task), voice);
        FTBL.HLib_SetupTimedTask(task, delay);
    } else
        FTBL.EV_PlayDialogue(voice);
}
void NineKanDisableSearchTargets(void) {
    int i;
    for (i = 0; nineKanSearchTargets[i]; i++)
        FTBL.srchSetTargetEnabled(nineKanSearchTargets[i], 0);
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void NineKanSetAuthoredControl(int enabled)
#else
void NineKanSetAuthoredControl(std::int32_t enabled)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    int i;
    if (enabled) {
        FTBL.SetLoadingBusy();
        FTBL.SetRenderClockAndCompassTo(1);
        do {
            FTBL.EV_SetCharaControllerFlags(NINE_KAN_RYO, 2, 0);
            FTBL.EV_SetCharaControllerFlags(NINE_KAN_RYO, 3, 0);
        } while (0);
        FTBL.SetRefBoardParamsForCharaById(NINE_KAN_RYO, 1);
        FTBL.EV_SetCharacterAlphaEnabled(NINE_KAN_RYO, 0);
        for (i = 0; nineKanFirstCharacters[i] != NINE_KAN_INVALID; i++) {
            do {
                FTBL.EV_SetCharaControllerFlags(nineKanFirstCharacters[i], 2, 0);
                FTBL.EV_SetCharaControllerFlags(nineKanFirstCharacters[i], 3, 0);
            } while (0);
            FTBL.EV_SetCharacterAlphaEnabled(nineKanFirstCharacters[i], 0);
        }
    } else {
        FTBL.FinishLoading();
        FTBL.SetRenderClockAndCompassTo(0);
        do {
            FTBL.EV_SetCharaControllerFlags(NINE_KAN_RYO, 2, 1);
            FTBL.EV_SetCharaControllerFlags(NINE_KAN_RYO, 3, 1);
        } while (0);
        FTBL.SetRefBoardParamsForCharaById(NINE_KAN_RYO, 0);
        FTBL.EV_SetCharacterAlphaEnabled(NINE_KAN_RYO, 1);
        for (i = 0; nineKanFirstCharacters[i] != NINE_KAN_INVALID; i++) {
            do {
                FTBL.EV_SetCharaControllerFlags(nineKanFirstCharacters[i], 2, 1);
                FTBL.EV_SetCharaControllerFlags(nineKanFirstCharacters[i], 3, 1);
            } while (0);
            FTBL.EV_SetCharacterAlphaEnabled(nineKanFirstCharacters[i], 1);
        }
    }

#else
    if (enabled)
        NineKanAuthoredControlNullsub();
    else
        FinishLoading();
    shenSetClockAndCompassRenderTo(enabled ? 1 : 0);
    const NpcCharacterControllerState state = enabled ? NpcCharacterControllerState::Disabled : NpcCharacterControllerState::Enabled;
    EV_SetCharaControllerFlags(NINE_KAN_RYO, ApplyGravity, state);
    EV_SetCharaControllerFlags(NINE_KAN_RYO, UpdateHeight | ApplyGravity, state);
    EV_SetRefBoardParamsFor(NINE_KAN_RYO, enabled ? 1 : 0);
    EV_SetCharacterAlphaEnabled(NINE_KAN_RYO, !enabled);
    for (const shen_name *character = NINE_KAN_FIRST_CHARACTERS; character->name != NINE_KAN_INVALID.name; ++character) {
        EV_SetCharaControllerFlags(*character, ApplyGravity, state);
        EV_SetCharaControllerFlags(*character, UpdateHeight | ApplyGravity, state);
        EV_SetCharacterAlphaEnabled(*character, !enabled);
    }

#endif
}
#if defined(SHENMUE_EVENT_OVERLAY)
int NineKanAtIntroductionPoint(void)
#else
bool NineKanAtIntroductionPoint()
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    Vector3 player;
    Vector3 origin = {237.60001f, 114.4f, 56.700001f};
    Vector3i rotation = {0, 0, 0};
    Vector3 point = {2.9f, 0, 7.07f};
    float x, z;
    FTBL.GetCharaPosition(NINE_KAN_RYO, 0xffffffff, &player, 0x40000000);
    FTBL.ApplyScenarioTranslationAndRotation(&origin, &rotation, &point);
    x = point.x - player.x;
    z = point.z - player.z;
    if (x * x + z * z < 6.25f)
        return 1;
    return 0;

#else
    Vector3 point{.x = 2.9f, .y = 0, .z = 7.07f}, player;
    EV_GetCharaPosition(NINE_KAN_RYO, CHARACTER_TRANSLATION_ROOT, &player, EventTransformFlags::World);
    scenApplyTransRot(&NINE_KAN_ORIGIN, &NINE_KAN_ROTATION, &point);
    const float x = point.x - player.x, z = point.z - player.z;
    return x * x + z * z < 6.25f;

#endif
}
#if defined(SHENMUE_EVENT_OVERLAY)
int NineKanChooseHidingPlace(void)
#else
std::int32_t NineKanChooseHidingPlace()
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    Vector3 player;
    Vector3 origin = {237.60001f, 114.4f, 56.700001f};
    Vector3i rotation = {0, 0, 0};
    NineKanHidingPlace places[4] = {{12, {4.1f, 0, 4.1f}, 1.6f}, {13, {3.4f, 0, 8.36f}, 1.3f}, {14, {11.15f, 0, 10.7f}, 1.2f}, {15, {0, 0, 0}, 0}};
    NineKanHidingPlace *place;
    FTBL.GetCharaPosition(NINE_KAN_RYO, 0xffffffff, &player, 0x40000000);
    for (place = places; place->state != 15; place++) {
        float x, z;
        FTBL.ApplyScenarioTranslationAndRotation(&origin, &rotation, &place->position);
        x = place->position.x - player.x;
        z = place->position.z - player.z;
        if (x * x + z * z < place->radius * place->radius)
            return place->state;
    }
    return 15;

#else
    Vector3 player;
    EV_GetCharaPosition(NINE_KAN_RYO, CHARACTER_TRANSLATION_ROOT, &player, EventTransformFlags::World);
    for (const NineKanHidingPlace *place = NINE_KAN_HIDING_PLACES; place->state != 17; ++place) {
        Vector3 point = place->position;
        scenApplyTransRot(&NINE_KAN_ORIGIN, &NINE_KAN_ROTATION, &point);
        const float x = point.x - player.x, z = point.z - player.z;
        if (place->radius * place->radius > x * x + z * z)
            return place->state;
    }
    return 17;

#endif
}
void NineKanPlayTinyMotion(void *data) {
#if defined(SHENMUE_EVENT_OVERLAY)
    NineKanTinyMotion *work = data;
    FTBL.ConfigureScenarioNodeMotion(work->character, work->motion, 0, 32767, 0, 1, 0);
    FTBL.ConfigureScenarioNodeMotion(work->character, 0, -1, -1, -1, 32767, 4);
    FTBL.HLib_DestroyCurrentTask();

#else
    const NineKanTinyMotion &work = *static_cast<NineKanTinyMotion *>(data);
    ConfigureScenarioNodeMotion(work.character, work.motion, 0, 32767, 0, 1, 0);
    ConfigureScenarioNodeMotion(work.character, 0, -1, -1, -1, 32767, 4);
    HLib::DestroyCurrentTask();

#endif
}
#if defined(SHENMUE_EVENT_OVERLAY)
void NineKanQueueTinyMotion(shen_name character, unsigned int motion, int delay) {
    HLibTask *task = FTBL.HLib_EnqueueTaskWithParameter(NineKanPlayTinyMotion, 4, 11, 8, NINE_KAN_TASK);
    NineKanTinyMotion *work;
    FTBL.HLib_SetupTimedTask(task, delay);
    work = FTBL.HLib_GetTaskParameter(task);
    work->character = character;
    work->motion = motion;
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void NineKanOpenDoor(int *frame)
#else
void NineKanOpenDoor(void *data)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    if ((*frame)-- > 1) {
        EVT_AT_SetAngY(NINE_KAN_LEFT_DOOR, NINE_KAN_LEFT_DOOR, -5, 0);
        EVT_AT_SetAngY(NINE_KAN_RIGHT_DOOR, NINE_KAN_RIGHT_DOOR, 5, 0);
    } else
        FTBL.HLib_DestroyCurrentTask();

#else
    std::int32_t &frames = *static_cast<std::int32_t *>(data);
    if (frames-- <= 1) {
        nineKanOpenDoorTask = nullptr;
        HLib::DestroyCurrentTask();
    } else {
        EVT_AT_SetAngY(NINE_KAN_LEFT_DOOR, NINE_KAN_LEFT_DOOR, -5, 0);
        EVT_AT_SetAngY(NINE_KAN_RIGHT_DOOR, NINE_KAN_RIGHT_DOOR, 5, 0);
    }

#endif
}
#if defined(SHENMUE_EVENT_OVERLAY)
void NineKanQueueOpenDoor(int delay)
#else
void NineKanQueueOpenDoor()
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    HLibTask *task = FTBL.HLib_EnqueueTaskWithParameter((HLibTaskCallback)NineKanOpenDoor, 4, 11, 4, NINE_KAN_TASK);
    EVT_AT_SetAngY(NINE_KAN_LEFT_DOOR, NINE_KAN_DUMMY, 0, delay);
    EVT_AT_SetAngY(NINE_KAN_RIGHT_DOOR, NINE_KAN_DUMMY, 180, delay);
    FTBL.HLib_SetupTimedTask(task, delay + 1);
    *(int *)FTBL.HLib_GetTaskParameter(task) = 19;

#else
    nineKanOpenDoorTask = HLib::EnqueueTaskWithParameter(NineKanOpenDoor, 4, 0x0b, 4, NINE_KAN_TASK);
    EVT_AT_SetAngY(NINE_KAN_LEFT_DOOR, NINE_KAN_DUMMY, 0, 661);
    EVT_AT_SetAngY(NINE_KAN_RIGHT_DOOR, NINE_KAN_DUMMY, 180, 661);
    HLib::SetupTimedTask(nineKanOpenDoorTask, 662);
    *static_cast<std::int32_t *>(HLib::GetTaskParameter(nineKanOpenDoorTask)) = 19;

#endif
}
#if defined(SHENMUE_EVENT_OVERLAY)
void NineKanCloseDoor(int *frame)
#else
void NineKanCloseDoor(void *data)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    if ((*frame)-- > 1) {
        EVT_AT_SetAngY(NINE_KAN_LEFT_DOOR, NINE_KAN_LEFT_DOOR, 3, 0);
        EVT_AT_SetAngY(NINE_KAN_RIGHT_DOOR, NINE_KAN_RIGHT_DOOR, -3, 0);
    } else {
        EVT_AT_SetAngY(NINE_KAN_LEFT_DOOR, NINE_KAN_DUMMY, 0, 0);
        EVT_AT_SetAngY(NINE_KAN_RIGHT_DOOR, NINE_KAN_DUMMY, 180, 0);
        FTBL.HLib_DestroyCurrentTask();
    }

#else
    std::int32_t &frames = *static_cast<std::int32_t *>(data);
    if (frames-- <= 1) {
        EVT_AT_SetAngY(NINE_KAN_LEFT_DOOR, NINE_KAN_DUMMY, 0, 0);
        EVT_AT_SetAngY(NINE_KAN_RIGHT_DOOR, NINE_KAN_DUMMY, 180, 0);
        nineKanCloseDoorTask = nullptr;
        HLib::DestroyCurrentTask();
    } else {
        EVT_AT_SetAngY(NINE_KAN_LEFT_DOOR, NINE_KAN_LEFT_DOOR, 3, 0);
        EVT_AT_SetAngY(NINE_KAN_RIGHT_DOOR, NINE_KAN_RIGHT_DOOR, -3, 0);
    }

#endif
}
#if defined(SHENMUE_EVENT_OVERLAY)
void NineKanQueueCloseDoor(int delay)
#else
void NineKanQueueCloseDoor()
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    HLibTask *task = FTBL.HLib_EnqueueTaskWithParameter((HLibTaskCallback)NineKanCloseDoor, 4, 11, 4, NINE_KAN_TASK);
    EVT_AT_SetAngY(NINE_KAN_LEFT_DOOR, NINE_KAN_DUMMY, 315, delay);
    EVT_AT_SetAngY(NINE_KAN_RIGHT_DOOR, NINE_KAN_DUMMY, 215, delay);
    FTBL.HLib_SetupTimedTask(task, delay + 1);
    *(int *)FTBL.HLib_GetTaskParameter(task) = 15;

#else
    nineKanCloseDoorTask = HLib::EnqueueTaskWithParameter(NineKanCloseDoor, 4, 0x0b, 4, NINE_KAN_TASK);
    EVT_AT_SetAngY(NINE_KAN_LEFT_DOOR, NINE_KAN_DUMMY, 315, 75);
    EVT_AT_SetAngY(NINE_KAN_RIGHT_DOOR, NINE_KAN_DUMMY, 215, 75);
    HLib::SetupTimedTask(nineKanCloseDoorTask, 76);
    *static_cast<std::int32_t *>(HLib::GetTaskParameter(nineKanCloseDoorTask)) = 15;

#endif
}
#if defined(SHENMUE_EVENT_OVERLAY)
void NineKanBurstDoor(int *frame)
#else
void NineKanBurstDoor(void *data)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    float steps[21] = {1, 1, 1.5f, 1.5f, 2, 2, 3, 3, 3.5f, 3.5f, 4.5f, 4.5f, 5.5f, 5.5f, 6.5f, 6.5f, 7, 7, 7, 7, 7};
    if (*frame < 21) {
        EVT_AT_SetAngY(NINE_KAN_LEFT_DOOR, NINE_KAN_LEFT_DOOR, -steps[*frame], 0);
        EVT_AT_SetAngY(NINE_KAN_RIGHT_DOOR, NINE_KAN_RIGHT_DOOR, steps[*frame], 0);
        (*frame)++;
    } else {
        EVT_AT_SetAngY(NINE_KAN_LEFT_DOOR, NINE_KAN_DUMMY, -90, 0);
        EVT_AT_SetAngY(NINE_KAN_RIGHT_DOOR, NINE_KAN_DUMMY, 270, 0);
        FTBL.HLib_DestroyCurrentTask();
    }

#else
    std::int32_t &frame = *static_cast<std::int32_t *>(data);
    if (frame >= 21) {
        EVT_AT_SetAngY(NINE_KAN_LEFT_DOOR, NINE_KAN_DUMMY, NINE_KAN_LEFT_FINAL, 0);
        EVT_AT_SetAngY(NINE_KAN_RIGHT_DOOR, NINE_KAN_DUMMY, NINE_KAN_RIGHT_FINAL, 0);
        nineKanBurstDoorTask = nullptr;
        HLib::DestroyCurrentTask();
    } else {
        EVT_AT_SetAngY(NINE_KAN_LEFT_DOOR, NINE_KAN_LEFT_DOOR, -NINE_KAN_DOOR_STEPS[frame], 0);
        EVT_AT_SetAngY(NINE_KAN_RIGHT_DOOR, NINE_KAN_RIGHT_DOOR, NINE_KAN_DOOR_STEPS[frame], 0);
        ++frame;
    }

#endif
}
#if defined(SHENMUE_EVENT_OVERLAY)
void NineKanQueueBurstDoor(int delay) {
    HLibTask *task = FTBL.HLib_EnqueueTaskWithParameter((HLibTaskCallback)NineKanBurstDoor, 4, 11, 4, NINE_KAN_TASK);
    if (delay > 0)
        FTBL.HLib_SetupTimedTask(task, delay);
    *(int *)FTBL.HLib_GetTaskParameter(task) = 0;
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void NineKanEntryDoor(void *data)
#else
void NineKanEntryDoor(void *)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    FTBL.doorPlayRigidMotion(NINE_KAN_DOOR, 0xf0ab, 0, 1);
    FTBL.HLib_DestroyCurrentTask();

#else
    doorPlayRigidMotion(NINE_KAN_DOOR, 0xf0ab, 0, 1);
    nineKanEntryDoorTask = nullptr;
    HLib::DestroyCurrentTask();

#endif
}
#if defined(SHENMUE_EVENT_OVERLAY)
void NineKanQueueEntryDoor(int delay) {
    HLibTask *task = FTBL.HLib_EnqueueTaskWithoutParameter(NineKanEntryDoor, 4, 11, NINE_KAN_TASK);
    FTBL.HLib_SetupTimedTask(task, delay);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void NineKanTogyuSound(void *data)
#else
void NineKanTogyuSound(void *)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    if (nineKanSoundCounter < 1) {
        FTBL.Loop3DSoundEffect(0x776);
        nineKanSoundCounter = 48;
    } else
        --nineKanSoundCounter;

#else
    if (nineKanSoundCounter >= 1)
        --nineKanSoundCounter;
    else {
        Loop3DSoundEffect(0x776);
        nineKanSoundCounter = 48;
    }

#endif
}
#if defined(SHENMUE_EVENT_OVERLAY)
void NineKanBeginTogyuSound(NineKanWork *work) {
    work->soundTask = FTBL.HLib_EnqueueTaskWithoutParameter(NineKanTogyuSound, 4, 11, NINE_KAN_SOUND_TASK);
    nineKanSoundCounter = 48;
    FTBL.Loop3DSoundEffect(0x776);
}
void NineKanEndTogyuSound(NineKanWork *work) {
    if (work->soundTask) {
        FTBL.HLib_DestroyTask(work->soundTask);
        work->soundTask = 0;
    }
}
#endif

#endif

#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_AREA_9KAN_PART == 2
#if defined(SHENMUE_EVENT_OVERLAY)
void NineKanOpenBox(int *frame)
#else
void NineKanOpenBox(void *data)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    Vector3 position = {0, 0, 0};
    Vector3i rotation = {-1820, 0, 0};
    FTBL.scenApplyPosOrRotToChildId(NINE_KAN_BOX, 152, &position, &rotation, 1);
    if (--*frame < 0)
        FTBL.HLib_DestroyCurrentTask();

#else
    Vector3 position{};
    Vector3i rotation{.x = -1820, .y = 0, .z = 0};
    EV_scenApplyPosOrRotToPartOf(NINE_KAN_BOX, 152, &position, &rotation, EventCharacterPartTransformMode::Relative);
    if (--*static_cast<std::int32_t *>(data) < 0) {
        nineKanOpenBoxTask = nullptr;
        HLib::DestroyCurrentTask();
    }

#endif
}
#if defined(SHENMUE_EVENT_OVERLAY)
void NineKanQueueOpenBox(int delay) {
    HLibTask *task = FTBL.HLib_EnqueueTaskWithParameter((HLibTaskCallback)NineKanOpenBox, 4, 11, 4, NINE_KAN_TASK);
    FTBL.HLib_SetupTimedTask(task, delay);
    *(int *)FTBL.HLib_GetTaskParameter(task) = 15;
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void NineKanCloseBox(int *frame)
#else
void NineKanCloseBox(void *data)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    Vector3 position = {0, 0, 0};
    Vector3i rotation = {1820, 0, 0};
    FTBL.scenApplyPosOrRotToChildId(NINE_KAN_BOX, 152, &position, &rotation, 1);
    if (--*frame < 0)
        FTBL.HLib_DestroyCurrentTask();

#else
    Vector3 position{};
    Vector3i rotation{.x = 1820, .y = 0, .z = 0};
    EV_scenApplyPosOrRotToPartOf(NINE_KAN_BOX, 152, &position, &rotation, EventCharacterPartTransformMode::Relative);
    if (--*static_cast<std::int32_t *>(data) < 0) {
        nineKanCloseBoxTask = nullptr;
        HLib::DestroyCurrentTask();
    }

#endif
}
#if defined(SHENMUE_EVENT_OVERLAY)
void NineKanQueueCloseBox(int delay) {
    HLibTask *task = FTBL.HLib_EnqueueTaskWithParameter((HLibTaskCallback)NineKanCloseBox, 4, 11, 4, NINE_KAN_TASK);
    FTBL.HLib_SetupTimedTask(task, delay);
    *(int *)FTBL.HLib_GetTaskParameter(task) = 15;
}
#endif

#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
void NineKanCleanupTasks() {
    if (nineKanOpenDoorTask)
        HLib::DestroyTaskInternal(nineKanOpenDoorTask);
    if (nineKanBurstDoorTask)
        HLib::DestroyTaskInternal(nineKanBurstDoorTask);
    if (nineKanEntryDoorTask)
        HLib::DestroyTaskInternal(nineKanEntryDoorTask);
    if (nineKanCloseDoorTask)
        HLib::DestroyTaskInternal(nineKanCloseDoorTask);
    if (nineKanAuxiliaryTask)
        HLib::DestroyTaskInternal(nineKanAuxiliaryTask);
    if (nineKanOpenBoxTask)
        HLib::DestroyTaskInternal(nineKanOpenBoxTask);
    if (nineKanCloseBoxTask)
        HLib::DestroyTaskInternal(nineKanCloseBoxTask);
    nineKanOpenDoorTask = nullptr;
    nineKanBurstDoorTask = nullptr;
    nineKanEntryDoorTask = nullptr;
    nineKanCloseDoorTask = nullptr;
    nineKanAuxiliaryTask = nullptr;
    nineKanOpenBoxTask = nullptr;
    nineKanCloseBoxTask = nullptr;
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_AREA_9KAN_PART == 3
#if defined(SHENMUE_EVENT_OVERLAY)
void NineKanLoop(NineKanWork *work)
#else
void NineKanLoop(void *data)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    EventDateTime introDate, currentDate, searchStartDate, searchDate;
    int introCamera[2], repeatCamera[2];
    unsigned int seconds;
    int searchCamera[2];
    unsigned int searchSeconds;
    switch (work->state) {
    case 1:
        FTBL.camCtrlSetFovTransitionTo(1);
        FTBL.camCtrlSetState(0);
        NineKanInitialPlacement();
        NineKanSetAuthoredControl(0);
        do {
            introCamera[0] = 1;
            introCamera[1] = 0;
            FTBL.camCtrlUtil(0x11, (int)introCamera);
        } while (0);
        FTBL.SetScreenFilmFade(0x1e, 0xff, 0, 0, 0, 0, 0, 0, 0);
        FTBL.HLib_SetupTaskDelay(0x1e);
        FTBL.ClaimDoor(0x31343152, 0x5f4f5952);
        FTBL.ClaimDoor(0x31343152, 0x5f594754);
        work->state = 2;
        break;
    default:
        return;
    case 2:
        FTBL.SetPlayerControlEnabled(1);
        FTBL.EV_setHoldStatesFlags(0);
        FTBL.EV_SetCanDoAreaJumpTo(0);
        FTBL.UnknownCharaFunc(0x5f4f4843);
        FTBL.UnknownCharaFunc(0x5f415559);
        FTBL.EV_SetCharaControllerFlags(0x5f4e4552, 0xc, 1);
        FTBL.EV_SetCharaControllerFlags(0x5f415559, 0xc, 1);
        FTBL.EV_SetCharaControllerFlags(0x5f4f4843, 0xc, 1);
        FTBL.GetCurrentDateTime((DateTime *)&introDate);
        FTBL.Shenmue_ComputeSecondsSince1980((DateTime *)&introDate, &work->deadline);
        work->deadline = work->deadline + 0xe10;
        work->state = 3;
        break;
    case 4:
        NineKanSetAuthoredControl(1);
        NineKanRepeatBox();
        work->state = 5;
        break;
    case 5:
        FTBL.camCtrlSetFovTransitionTo(1);
        FTBL.camCtrlSetState(0);
        NineKanRepeatFinish();
        NineKanSetAuthoredControl(0);
        do {
            repeatCamera[0] = 1;
            repeatCamera[1] = 0;
            FTBL.camCtrlUtil(0x11, (int)repeatCamera);
        } while (0);
        FTBL.SetScreenFilmFade(0x1e, 0xff, 0, 0, 0, 0, 0, 0, 0);
        FTBL.HLib_SetupTaskDelay(0x1e);
        work->state = 6;
        break;
    case 6:
        FTBL.SetPlayerControlEnabled(1);
        FTBL.EV_SetCanDoAreaJumpTo(0);
        FTBL.UnknownCharaFunc(0x5f4f4843);
        FTBL.UnknownCharaFunc(0x5f415559);
        FTBL.HLib_MarkCurrentTaskForCleanup();
        FTBL.DebugLogToFileRemoved("-=-=-=-=-=-= DEAD -=-=-=-=-=\n");
        break;
    case 3:
        FTBL.GetCurrentDateTime((DateTime *)&currentDate);
        FTBL.Shenmue_ComputeSecondsSince1980((DateTime *)&currentDate, &seconds);
        if (NineKanAtIntroductionPoint() || work->deadline < seconds) {
            if (FTBL.srchHasActiveLockonTarget())
                FTBL.srchReset();
            if (FTBL.ryoNotBusy()) {
                FTBL.SetPlayerControlEnabled(0);
                FTBL.EV_stepSetFlags(0x117, 0);
                FTBL.SetScreenFilmFade(30, 0, 0, 0, 0, 255, 0, 0, 0);
                FTBL.spmFadeOut(0);
                work->state = 7;
            }
        }
        break;
    case 7:
        if (FTBL.filmCheckFadeTrackColour())
            return;
        {
            EVT_UTL_FreeNPCChara(&nineKanRepeatCharacters[0]);
            FTBL.CheckWarmStartNpcRoute(nineKanRepeatCharacters[0]);
            FTBL.ForceLoadNpc(nineKanRepeatCharacters[0]);
            FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FINISH_LOADING, (void *)0x0, 0, 0);
            EnableAuthoredCharacterFlagsAndDisplay(nineKanRepeatCharacters[0]);
            FTBL.srchSetLookMode();
            FTBL.SetDisplayFlagForProp(0x3431454d, 0);
            NineKanSetAuthoredControl(1);
            FTBL.EV_EnableCharacterDisplay(0x5f4f5952);
            FTBL.EV_DisableCharacterDisplay(0x5f594754);
            FTBL.EV_DisableCharacterDisplay(0x4e414b51);
            FTBL.EV_EnableCharacterDisplay(0x36333361);
            FTBL.GetCurrentDateTime((DateTime *)&work->date);
            FTBL.EV_lightLoad(0x3130306c);
            FTBL.PushGlobalLightingProgram();
            if (work->introRetry != 0) {
                FTBL.EV_authSceneCtrl(0x30333041);
            } else {
                FTBL.EV_authSceneCtrl(0x30323041);
            }
            FTBL.EV_LoadCutsceneFromCurrentScene("0237A000.smp");
            FTBL.EV_LoadAudio("0237A000", 1);
            FTBL.EV_spmBeginSampleExecute(0);
            FTBL.SetScreenFilmFade(0x1e, 0xff, 0, 0, 0, 0, 0, 0, 0);
            work->state = 8;
        }
        break;
    case 8:
        if (FTBL.EV_authSceneCtrl(-1) == 0) {
            FTBL.EV_EnableCharacterDisplay(0x4e414b51);
            FTBL.EV_DisableCharacterDisplay(0x36333361);
            FTBL.ExecuteCleanupFuncForAreaWithCachedScene();
            work->state = 9;
        }
        break;
    case 9:
        NineKanBeginTogyuSound(work);
        NineKanBeginSearch();
        work->state = 10;
        break;
    case 10:
        do {
            FTBL.ClaimDoor(0x31343152, 0x5f4f5952);
            FTBL.ClaimDoor(0x31343152, 0x5f594754);
        } while (0);
        FTBL.SetPlayerControlEnabled(1);
        FTBL.EV_SetCanDoAreaJumpTo(0);
        NineKanSetAuthoredControl(0);
        do {
            searchCamera[0] = 0;
            searchCamera[1] = 0;
            FTBL.camCtrlUtil(0x11, (int)(searchCamera));
        } while (0);
        FTBL.camCtrlSetFovTransitionTo(1);
        FTBL.camCtrlSetState(0);
        NineKanDisableSearchTargets();
        FTBL.srchClearTarget(2);
        FTBL.UnknownCharaFunc(0x5f4e4552);
        FTBL.UnknownCharaFunc(0x5f4f4843);
        FTBL.UnknownCharaFunc(0x5f415559);
        EVT_AT_SetPos(NINE_KAN_TGY, NINE_KAN_INVALID, 0, 0, 0, 0);
        EVT_AT_SetAngY(NINE_KAN_TGY, NINE_KAN_INVALID, 0, 0);
        FTBL.GetCurrentDateTime((DateTime *)&searchStartDate);
        FTBL.Shenmue_ComputeSecondsSince1980((DateTime *)&searchStartDate, &work->deadline);
        work->deadline = work->deadline + 200;
        work->state = 0xb;
        break;
    case 0xb: {
        int state = NineKanChooseHidingPlace();
        FTBL.GetCurrentDateTime((DateTime *)&searchDate);
        FTBL.Shenmue_ComputeSecondsSince1980((DateTime *)&searchDate, &searchSeconds);
        if ((state != 0xf) || (work->deadline < searchSeconds)) {
            if (FTBL.srchHasActiveLockonTarget()) {
                FTBL.srchReset();
            }
            if (FTBL.ryoNotBusy()) {
                FTBL.SetPlayerControlEnabled(0);
                NineKanSetAuthoredControl(1);
                work->state = state;
            }
        }
        break;
    }
    case 0xf:
        FTBL.srchSetLookMode();
        FTBL.SetDisplayFlagForProp(0x3431454d, 0);
        FTBL.EV_LoadAudio("0237A000", 1);
        FTBL.EV_spmBeginSampleExecute(0);
        FTBL.Shenmue_SetCurrentDateTimeTo((DateTime *)&work->date);
        NineKanEndTogyuSound(work);
        NineKanSearchFailure();
        work->introRetry = 1;
        work->state = 7;
        break;
    case 0xc:
    case 0xd:
    case 0xe:
        FTBL.srchSetLookMode();
        FTBL.SetDisplayFlagForProp(0x3431454d, 0);
        NineKanEnterHidingPlace(work->state);
        work->state = 0x10;
        break;
    case 0x10:
        FTBL.EV_LoadAudio("0237A000", 1);
        FTBL.EV_spmBeginSampleExecute(0);
        FTBL.GetCurrentDateTime((DateTime *)&work->date);
        NineKanEndTogyuSound(work);
        NineKanTogyuSearch();
        work->state = 0x11;
        break;
    case 0x11: {
        int retry = work->comboRetry;
        if (retry > 2)
            retry = 2;
        FTBL.qteBattleUtil(8, 8, 6, 4 * retry + 24, 0);
        FTBL.qteBattleUtil(9, 1, 0x100, 0, 0);
        FTBL.qteBattleUtil(10, 0, 0, 0, 0);
        FTBL.qteBattleUtil(1, 0, 0, 0, 0);
        FTBL.qteBattleUtil(0, 0, 0, 0, 0);
        FTBL.qteBattleUtil(2, 0, 0, 0, 0);
        FTBL.qteBattleUtil(3, 0, 0, 0, 0);
        work->state = 0x12;
        break;
    }
    case 0x12:
        if (FTBL.qteBattleUtil(4, 0, 0, 0, 0)) {
            FTBL.qteBattleUtil(5, 0, 0, 0, 0);
            if (FTBL.qteBattleUtil(6, 0, 0, 0, 0) == 2) {
                work->state = 0x13;
            } else {
                work->state = 0x14;
                work->comboRetry = work->comboRetry + 1;
            }
        }
        break;
    case 0x13:
        NineKanComboSuccess();
        work->state = 0x15;
        break;
    case 0x14:
        NineKanComboFailure();
        FTBL.Shenmue_SetCurrentDateTimeTo((DateTime *)&work->date);
        work->state = 0x10;
        break;
    case 0x15: {
        int retry;
        EVT_AT_SetCam(0x1b62, 0x594d4144, 0x594d4144, 0, 0, 0);
        retry = work->promptRetry;
        if (retry > 2)
            retry = 2;
        FTBL.SetShowQteFlagForButtonType(4, (short)(4 * retry + 16), 0);
        work->state = 0x16;
        break;
    }
    case 0x16:
        if (FTBL.GetShouldRenderIcons(3) == 0) {
            if ((FTBL.GetCurrentQteStatus() & 0xfff) == 4) {
                work->state = 0x17;
            } else {
                work->state = 0x18;
                work->promptRetry = work->promptRetry + 1;
            }
        }
        break;
    case 0x17:
        NineKanShelfSuccess();
        work->state = 0x19;
        break;
    case 0x18:
        NineKanShelfFailure();
        FTBL.Shenmue_SetCurrentDateTimeTo((DateTime *)&work->date);
        work->state = 0x10;
        break;
    case 0x19:
        NineKanEscape();
        work->state = 0x1a;
        break;
    case 0x1a:
        FTBL.GetCurrentDateTime((DateTime *)&work->date);
        if ('\a' < (work->date).hour) {
            ++work->date.day;
        }
        (work->date).hour = '\b';
        (work->date).minute = 0;
        (work->date).second = 0;
        FTBL.Shenmue_SetCurrentDateTimeTo((DateTime *)&work->date);
        FTBL.Queue_ST_LoadTitleFadeIn(0x5941444e);
        FTBL.EV_stepSetFlags(0x143, 0);
        FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, "9KAN", 0, 0);
        FTBL.scenFreeEvent("9KAN.EV3");
        FTBL.EV_scenQueueLoad(g_actNumber, 0x30343230, 0);
        FTBL.HLib_MarkCurrentTaskForCleanup();
    }

#else
    using enum CameraState;
    NineKanWork &work = *static_cast<NineKanWork *>(data);
    DateTime now;
    CameraUtilityParameters camera;
    switch (work.state) {
    case 1:
        camCtrlSetFovTransitionTo(true);
        camCtrlSetState(Init);
        NineKanInitialPlacement();
        NineKanSetAuthoredControl(0);
        camera = {.first = 1, .second = 0};
        camCtrlUtil(CameraUtilityMode::ForceSearchCam, reinterpret_cast<std::intptr_t>(&camera));
        SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
        HLib::SetupTaskDelay(30);
        ClaimDoor(NINE_KAN_DOOR, NINE_KAN_RYO);
        ClaimDoor(NINE_KAN_DOOR, NINE_KAN_TGY);
        work.state = 2;
        return;
    case 2:
        SetPlayerControlEnabled(1);
        EV_setHoldStatesFlags(0);
        EV_SetCanDoAreaJumpTo(0);
        EV_npcUnknownFunc(NINE_KAN_CHO);
        EV_npcUnknownFunc(NINE_KAN_YUA);
        EV_SetCharaControllerFlags(NINE_KAN_REN, 12, NpcCharacterControllerState::Enabled);
        EV_SetCharaControllerFlags(NINE_KAN_YUA, 12, NpcCharacterControllerState::Enabled);
        EV_SetCharaControllerFlags(NINE_KAN_CHO, 12, NpcCharacterControllerState::Enabled);
        shenGetCurrentDateTime(now);
        work.deadline = static_cast<std::uint32_t>(ComputeSecondsSince1980(now)) + 3600;
        work.state = 3;
        return;
    case 3:
        shenGetCurrentDateTime(now);
        if (NineKanAtIntroductionPoint() || work.deadline < static_cast<std::uint32_t>(ComputeSecondsSince1980(now))) {
            if (srchHasActiveLockonTarget())
                srchReset();
            if (ryoNotBusy()) {
                SetPlayerControlEnabled(0);
                EV_stepSetFlags(0, 0x117);
                SetScreenFilmFade(30, 0, 0, 0, 0, 255, 0, 0, 0);
                spmFadeOut();
                work.state = 8;
            }
        }
        return;
    case 4:
        NineKanSetAuthoredControl(1);
        work.countdown = NineKanRepeatBox();
        work.state = 5;
        [[fallthrough]];
    case 5:
        if (work.countdown)
            --work.countdown;
        else
            work.state = 6;
        return;
    case 6:
        camCtrlSetFovTransitionTo(true);
        camCtrlSetState(Init);
        NineKanRepeatFinish();
        NineKanSetAuthoredControl(0);
        camera = {.first = 1, .second = 0};
        camCtrlUtil(CameraUtilityMode::ForceSearchCam, reinterpret_cast<std::intptr_t>(&camera));
        SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
        HLib::SetupTaskDelay(30);
        work.state = 7;
        return;
    case 7:
        SetPlayerControlEnabled(1);
        EV_SetCanDoAreaJumpTo(0);
        EV_npcUnknownFunc(NINE_KAN_CHO);
        EV_npcUnknownFunc(NINE_KAN_YUA);
        EV_CleanupMapControlTask();
        HLib::MarkCurrentTaskForCleanup();
        return;
    case 8:
        if (filmCheckFadeTrackColour())
            return;
        for (const shen_name *name = NINE_KAN_REPEAT_CHARACTERS; name->name != NINE_KAN_INVALID.name; ++name)
            if (DoesScenarioCharacterExist(*name)) {
                EV_npcLockUnlock(*name);
                EV_npcFree(*name);
            }
        EV_CheckWarmStartNpcRoute(NINE_KAN_REN);
        EV_ForceLoadNpc(NINE_KAN_REN);
        EV_pakUtils(PakCategory::Package, PakPackageOp::FinishLoading, 0, 0);
        EnableAuthoredCharacterFlagsAndDisplay(NINE_KAN_REN);
        srchSetLookMode();
        SetDisplayFlagForProp(NINE_KAN_PROP, 0);
        NineKanSetAuthoredControl(1);
        EV_EnableCharacterDisplay(NINE_KAN_RYO);
        EV_DisableCharacterDisplay(NINE_KAN_TGY);
        EV_DisableCharacterDisplay(NINE_KAN_BIRD);
        EV_EnableCharacterDisplay(NINE_KAN_AUTHOR_BIRD);
        shenGetCurrentDateTime(work.date);
        EV_lightLoad(NINE_KAN_LIGHT);
        PushGlobalLightingProgram();
        EV_authSceneCtrl(static_cast<AuthSceneCtrl>((work.introRetry ? NINE_KAN_RETRY_INTRO : NINE_KAN_INTRO).name));
        EV_LoadCutsceneFromCurrentScene("0237A000.smp");
        EV_LoadAudio("0237A000", 1);
        EV_spmBeginSampleExecute();
        SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
        work.state = 9;
        return;
    case 9:
        if (!EV_authSceneCtrl(AuthSceneCtrl::IsLoaded)) {
            EV_EnableCharacterDisplay(NINE_KAN_BIRD);
            EV_DisableCharacterDisplay(NINE_KAN_AUTHOR_BIRD);
            ExecuteCleanupFuncForAreaWithCachedScene();
            work.state = 10;
        }
        return;
    case 10:
        work.soundTask = HLib::EnqueueTaskWithoutParameter(NineKanTogyuSound, 4, 0x0b, static_cast<std::int32_t>(NINE_KAN_SOUND_TASK.name));
        nineKanSoundCounter = 48;
        Loop3DSoundEffect(0x776);
        work.countdown = NineKanBeginSearch();
        work.state = 11;
        return;
    case 11:
        if (AuthoredFinished(work, work.introRetry))
            work.state = 12;
        return;
    case 12:
        ClaimDoor(NINE_KAN_DOOR, NINE_KAN_RYO);
        ClaimDoor(NINE_KAN_DOOR, NINE_KAN_TGY);
        SetPlayerControlEnabled(1);
        EV_SetCanDoAreaJumpTo(0);
        NineKanSetAuthoredControl(0);
        camera = {.first = 0, .second = 0};
        camCtrlUtil(CameraUtilityMode::ForceSearchCam, reinterpret_cast<std::intptr_t>(&camera));
        camCtrlSetFovTransitionTo(true);
        camCtrlSetState(Init);
        for (const shen_name *name = NINE_KAN_SEARCH_TARGETS; name->name; ++name)
            srchSetTargetEnabled(*name, 0);
        srchClearTarget(2);
        EV_npcUnknownFunc(NINE_KAN_REN);
        EV_npcUnknownFunc(NINE_KAN_CHO);
        EV_npcUnknownFunc(NINE_KAN_YUA);
        EVT_AT_SetPos(NINE_KAN_TGY, NINE_KAN_INVALID, {}, 0);
        EVT_AT_SetAngY(NINE_KAN_TGY, NINE_KAN_INVALID, 0, 0);
        shenGetCurrentDateTime(now);
        work.deadline = static_cast<std::uint32_t>(ComputeSecondsSince1980(now)) + 200;
        work.state = 13;
        return;
    case 13: {
        const std::int32_t state = NineKanChooseHidingPlace();
        shenGetCurrentDateTime(now);
        if (state != 17 || work.deadline < static_cast<std::uint32_t>(ComputeSecondsSince1980(now))) {
            if (srchHasActiveLockonTarget())
                srchReset();
            if (ryoNotBusy()) {
                SetPlayerControlEnabled(0);
                NineKanSetAuthoredControl(1);
                work.state = state;
            }
        }
        return;
    }
    case 14:
    case 15:
    case 16:
        srchSetLookMode();
        SetDisplayFlagForProp(NINE_KAN_PROP, 0);
        NineKanEnterHidingPlace(work.state);
        work.state = 19;
        return;
    case 17:
        srchSetLookMode();
        SetDisplayFlagForProp(NINE_KAN_PROP, 0);
        EV_LoadAudio("0237A000", 1);
        EV_spmBeginSampleExecute();
        SetCurrentDateTimeTo(work.date);
        if (work.soundTask) {
            HLib::DestroyTask(work.soundTask);
            work.soundTask = nullptr;
        }
        work.countdown = NineKanSearchFailure();
        work.state = 18;
        return;
    case 18:
        if (AuthoredFinished(work, work.introRetry)) {
            work.introRetry = 1;
            work.state = 8;
        }
        return;
    case 19:
        EV_LoadAudio("0237A000", 1);
        EV_spmBeginSampleExecute();
        shenGetCurrentDateTime(work.date);
        if (work.soundTask) {
            HLib::DestroyTask(work.soundTask);
            work.soundTask = nullptr;
        }
        work.countdown = NineKanTogyuSearch();
        work.state = 20;
        return;
    case 20:
        if (work.countdown)
            --work.countdown;
        else
            work.state = 21;
        return;
    case 21:
        qteBattleUtil(BattleQteMode::SetWait, 8, 6, 4 * (work.comboRetry > 2 ? 2 : work.comboRetry) + 24);
        qteBattleUtil(BattleQteMode::SetFirstCommands, 1, 256);
        qteBattleUtil(BattleQteMode::SetLastCommands);
        qteBattleUtil(BattleQteMode::ResetStates);
        qteBattleUtil(BattleQteMode::Load);
        qteBattleUtil(BattleQteMode::Queue);
        qteBattleUtil(BattleQteMode::Start);
        work.state = 22;
        return;
    case 22:
        if (qteBattleUtil(BattleQteMode::GetResult)) {
            qteBattleUtil(BattleQteMode::RetireAndFree);
            work.state = qteBattleUtil(BattleQteMode::GetCompletedCount) != 2 ? 24 : 23;
        }
        return;
    case 23:
        NineKanComboSuccess();
        work.state = 26;
        return;
    case 24:
        work.countdown = NineKanComboFailure();
        work.state = 25;
        return;
    case 25:
        if (AuthoredFinished(work, work.comboRetry)) {
            SetCurrentDateTimeTo(work.date);
            work.state = 19;
            RestoreClosedDoors();
            ++work.comboRetry;
        }
        return;
    case 26:
        EVT_AT_SetCam(7010, NINE_KAN_DUMMY, NINE_KAN_DUMMY, 0, 0, 0);
        SetShowQteFlag(4, static_cast<std::int16_t>(4 * ((work.promptRetry > 2 ? 2 : work.promptRetry) + 4)), 0);
        work.state = 27;
        return;
    case 27:
        if (!GetShouldRenderIcons(RenderIconSlot::Qte))
            work.state = (EV_GetCurrentQteStatus() & 0xfff) != 4 ? 29 : 28;
        return;
    case 28:
        NineKanShelfSuccess();
        work.state = 31;
        return;
    case 29:
        work.countdown = NineKanShelfFailure();
        work.state = 30;
        return;
    case 30:
        if (AuthoredFinished(work, work.promptRetry)) {
            RestoreClosedDoors();
            SetCurrentDateTimeTo(work.date);
            ++work.promptRetry;
            work.state = 19;
        }
        return;
    case 31:
        NineKanEscape();
        work.state = 32;
        return;
    case 32:
        shenGetCurrentDateTime(work.date);
        if (work.date.hour > 7)
            ++work.date.day;
        work.date.hour = 8;
        work.date.minute = 0;
        work.date.second = 0;
        SetCurrentDateTimeTo(work.date);
        Queue_ST_LoadTitleFadeIn(NINE_KAN_NEXT_DAY);
        EV_stepSetFlags(0, 0x143);
        EV_pakUtils(PakCategory::Package, PakPackageOp::Free, reinterpret_cast<std::uintptr_t>("9KAN"), 0);
        scenFreeEvent("9KAN.EV3");
        EV_scenQueueLoad(g_actNumber, NINE_KAN_DESTINATION, 0);
        EV_CleanupMapControlTask();
        HLib::MarkCurrentTaskForCleanup();
        return;
    default:
        return;
    }

#endif
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
const ScriptAreaDefinition area9KANScriptDefinition{.areaId = AREA_9KAN, .field04 = 0, .init = Area9KANInit, .main = Area9KANMain};
} // namespace shenmue::s2::areas
#endif
