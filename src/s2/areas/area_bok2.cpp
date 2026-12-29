#include "s2/areas/area_bok2.hpp"
#include "s2/events/event_api.h"
#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/areas/area_loop_dc.h"
#include "s2/event_queued_dc.h"
#include "s2/event_library_tail_dc.h"
#include "s2/sap_event.hpp"
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM) && !defined(SHENMUE_EVENT_BOK2_DATA)
static unsigned int itemIndex, itemId;
#endif
#if defined(SHENMUE_EVENT_BOK2_DATA)
unsigned int items[] = {3017, 3020, 3018, 3019, 3014, 0};
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
const char *itemLabels[] = {"2BTG", "2SNG", "2RHG", "2JHG", "2SKG"};
unsigned int itemIndex = 0, itemId = 0;
#else
Vector3i holdRotation = {60986, 0, 60258}, bowRotation = {56072, 364, 1638};
int handHold[] = {0, 726, 60986, 0, 64444, 63534, 0, 62624, 2730, 0, 0, 60986, 0, 0, 62442, 0, 0, 64080, 0, 546, 1820, 0, 0, 60986, 0, 0, 60804, 0, 0, 63534, 0,
    546, 1456, 0, 0, 59166, 0, 0, 64262, 0, 182, 63170, 0, 546, 1273, 0, 0, 62260, 0, 0, 62078, 0, 546, 62988, 0, 727, 1092};

const char *voices[] = {"0035C011", "0035C012", "0035A056", "0035C013", "0035A057", "0035C014", "0035C015", "0035A058"};
#endif
shen_name localBase = 0, itemModel = 0x5a41575f;

shen_name loaded[] = {npc, 0};
#endif
#else
#include "s2/camera.hpp"
#include "s2/character.hpp"
#include "s2/conversation.hpp"
#include "s2/event_characters.hpp"
#include "s2/event_queued.hpp"
#include "s2/event_runtime.hpp"
#include "s2/hand.hpp"
#include "s2/hlib.hpp"
#include "s2/inventory.hpp"
#include "s2/motion_work.hpp"
#include "s2/npc.hpp"
#include "s2/npc_package.hpp"
#include "s2/pak.hpp"
#include "s2/player.hpp"
#include "s2/sap_event.hpp"
#include "s2/screen_film.hpp"

namespace shenmue::s2::areas {
namespace {
constexpr shen_name ryo{SHEN_NAME(RYO_)}, npc{SHEN_NAME(KNK_)}, invalid{0xffffffffU}, token{1601200499};
constexpr std::uint32_t items[]{3017, 3020, 3018, 3019, 3014, 0};
std::int32_t handRest[]{1999, 65354, 62444, 1638, 180, 63900, 546, 64719, 3365, 0, 64810, 60984, 0, 64628, 61893, 0, 0, 64261, 0, 0, 64628, 0, 0, 60074, 0, 0,
    59710, 0, 65172, 63353, 0, 0, 65354, 0, 729, 61165, 0, 65173, 58073, 0, 65172, 64444, 0, 0, 0, 0, 547, 57161, 0, 1639, 61165, 0, 64810, 64080, 64080, 182,
    0};
std::int32_t handHold[]{0, 726, 60987, 0, 64445, 63535, 0, 62624, 2730, 0, 0, 60987, 0, 0, 62442, 0, 0, 64080, 0, 546, 1820, 0, 0, 60987, 0, 0, 60805, 0, 0,
    63535, 0, 546, 1456, 0, 0, 59167, 0, 0, 64263, 0, 182, 63171, 0, 546, 1273, 0, 0, 62261, 0, 0, 62079, 0, 546, 62989, 0, 727, 1091};
std::int32_t handBow[]{0, 0, 46606, 0, 2182, 64444, 0, 0, 1456, 0, 64080, 49154, 0, 908, 44239, 0, 0, 53340, 0, 0, 0, 0, 1456, 54796, 0, 0, 43692, 0, 727,
    50974, 0, 0, 0, 0, 2912, 54797, 0, 182, 44421, 0, 1456, 50245, 0, 0, 0, 2912, 910, 51336, 726, 726, 47517, 0, 2003, 50974, 65518, 65427, 0};
const Vector3i holdRotation{60987, 0, 60258}, bowRotation{56071, 364, 1638};
shen_name itemModel{1514231647}, localBase{};
std::uint32_t itemId{}, itemIndex{};
void Initialize_Callback(void *);
void Setup_Callback(void *);
void Prepare_Callback(void *);
void Start_Callback(void *);
void Walk_Callback(void *);
void Walk2_Callback(void *);
void Walk3_Callback(void *);
void EndFade_Callback(void *);
void End_Callback(void *);
void Pose(std::int32_t side, std::int32_t *data, std::int16_t ticks) {
    ApplyCharacterHandPoseCommand(ctrlGetScenarioChara(ryo), side, reinterpret_cast<std::byte *>(data), ticks);
}
void ResetMotion(shen_name name) {
    mtwkSetRegionFlag(scenFindMotionwork(name), 71, 0, MotionRegion::LowerBody);
    mtwkSetFrameTime(scenFindMotionwork(name), 0, MotionRegion::LowerBody);
    mtwkSetRequestedRootMode(scenFindMotionwork(name), 0);
}

void Move(shen_name name, const Vector3 &pos, std::int32_t yaw) {
    mtwkSetRegionFlag(scenFindMotionwork(name), 71, 0, MotionRegion::LowerBody);
    mtwkSetRequestedRootMode(scenFindMotionwork(name), 0);
    mtwkSetFrameTime(scenFindMotionwork(name), 0, MotionRegion::LowerBody);
    EV_AT_SetPos(name, EventTransformFlags::AllAxes, pos);
    EV_AT_SetAngY(name, EventTransformFlags::AllAxes, Vector3i{0, yaw, 0});
}

void Restore();
void ItemWait_Callback(void *);
#endif

#if !defined(SHENMUE_EVENT_BOK2_DATA)
#if defined(SHENMUE_EVENT_OVERLAY)
void __attribute__((section(".text.entry"))) AreaBOK2Main(void *parameter) {
    Vector3 position;
    Vector3i rotation;
    int index;
    FTBL.SetPlayerControlEnabled(0);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.EV_FreeAuthorPak(1, "0035");
#endif
    localBase = FTBL.CreateEventCharacter(3, 0, 0);
    position.x = 335.8f;
    position.y = 126.97f;
    position.z = 268.5f;
    rotation.x = 0;
    rotation.y = 0;
    rotation.z = 0;
    FTBL.EV_AT_SetAngY_0(localBase, 0x38000000, &rotation, 0);
    FTBL.EV_AT_SetPos(localBase, 0x38000000, &position);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    {
        Vector3 offset = {.194f, .049f, -.027f};
        Vector3i angles = {0, 14199, 182};
        FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(ryo), 0, (void *)areaLoopHandPoses[12], 10);
        FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(ryo), 1, (void *)areaLoopHandPoses[12], 10);
        FTBL.EV_SetCharaControllerFlags(itemModel, 3, 0);
        FTBL.EV_SetCharaControllerFlags(ryo, 3, 0);
        FTBL.EV_DisableCharacterDisplay(itemModel);
        FTBL.EV_EnsureCharacterDraw(itemModel);
        FTBL.AttachScenarioCharacter(itemModel, ryo, 14, &offset, &angles);
    }
#else
    itemId = 0;
    itemIndex = 0;
#endif
    for (index = 0; items[index]; ++index) {
        if (!FTBL.GetItemState(items[index])) {
            itemId = items[index];
            itemIndex = index;
            break;
        }
    }
    if (!itemId) {
        Restore();
        MoveBokXYZ(ryo, 335.85f, 126.97f, BOK2_EXIT_Z, 0x8000);
        FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, "BOK2", 0, 0);
    } else {
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        Vector3 offset = {.214f, -.038f, -.043f};
        Vector3i angles = {46785, 2366, 51556};
        itemModel = (((char)itemIndex + 48) << 24) | 0x5a4157;
        FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(ryo), 1, (void *)areaLoopHandPoses[12], 10);
        FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(ryo), 0, (void *)areaLoopHandPoses[12], 10);
        FTBL.EV_SetCharaControllerFlags(itemModel, 3, 0);
        FTBL.EV_SetCharaControllerFlags(ryo, 3, 0);
        FTBL.EV_DisableCharacterDisplay(itemModel);
        FTBL.EV_EnsureCharacterDraw(itemModel);
        FTBL.AttachScenarioCharacter(itemModel, ryo, 14, &offset, &angles);
#endif
        FTBL.HLib_EnqueueTaskWithoutParameter(Initialize_Callback, 4, 11, SAP_TASK);
    }
}
void MoveBokCharacter(shen_name name, const Vector3 *position, int yaw) {
    Vector3i rotation = {0, yaw, 0};
    FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(name), 71, 0, 0);
    FTBL.mtwkSetRequestedRootMode(FTBL.scenFindMotionwork(name), 0);
    FTBL.SetMotionFrameTime(FTBL.scenFindMotionwork(name), 0, 0);
    FTBL.EV_AT_SetPos(name, 0x38000000, position);
    FTBL.EV_AT_SetAngY_0(name, 0x38000000, &rotation, 0);
}
void RequestBokMotion(shen_name name, int motion) {
    FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(name), 71, 0, 0);
    FTBL.SetMotionFrameTime(FTBL.scenFindMotionwork(name), 0, 0);
    FTBL.mtwkSetRequestedRootMode(FTBL.scenFindMotionwork(name), 0);
    FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(name), motion, 0);
}
void MoveBokXYZ(shen_name name, float x, float y, float z, int yaw) {
    Vector3 position = {x, y, z};
    MoveBokCharacter(name, &position, yaw);
}
void StopBokPlayer_Callback(void *unused) {
    FTBL.mtwkSetSpeed(FTBL.scenFindMotionwork(ryo), 0, 0);
    FTBL.HLib_DestroyCurrentTask();
}
#endif

void Initialize_Callback(void *parameter) {
#if defined(SHENMUE_EVENT_OVERLAY)
    FTBL.SetLowQualityHands(FTBL.ctrlGetCharaByName(ryo));
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(ryo), 1, 1, 0);
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(ryo), 1, 0, 0);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.imgmSetHandPos(FTBL.ctrlGetCharaByName(ryo), 0, 21, &holdRotation);
#endif
    InitializeSapAuthorEvent(0, 0, loaded, Setup_Callback);
#else
    SetLowQualityHands(ctrlGetScenarioChara(ryo));
    SetHighModelXYZ(ctrlGetScenarioChara(ryo), 1, 1, 0);
    SetHighModelXYZ(ctrlGetScenarioChara(ryo), 1, 0, 0);
    ApplyCharacterHandRotation(ctrlGetScenarioChara(ryo), 0, 21, &holdRotation);
    constexpr shen_name loaded[]{npc, shen_name{0}};
    InitializeSapAuthorEvent("", 0, loaded, Setup_Callback);
#endif
}

void Setup_Callback(void *parameter) {
#if defined(SHENMUE_EVENT_OVERLAY)
    Vector3 position;
    FTBL.EV_pakUtils(PAK_TASK, PAK_LOAD_NAMED, "BOK2", 0, 0);
    FTBL.EVS_LoopCamera(1000, -1, -1);
    FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
    MoveBokXYZ(ryo, 330.8f, 126.97f, 266.38f, 41870);
    MoveBokXYZ(npc, 335.9f, 126.97f, 268.4f, 14563);
    RequestBokMotion(npc, 0xf03f);
    RequestBokMotion(ryo, 0xf005);
    FTBL.mtwkSetSpeed(FTBL.scenFindMotionwork(ryo), .9f, 0);
    FTBL.GetCharaPosition(npc, -1, &position, 0x40000000);
    position.y += 1.6f;
    FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(ryo), &position, 0);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    QueueEventMessage("カンキが技書を渡す（仮）", 1, 80);
#else
#endif
    ({ FTBL.HLib_SetCurrentTaskTo(Prepare_Callback); });
    FTBL.HLib_SetupTaskDelay(90);
#else
    EV_pakUtils(PakCategory::Task, PakTaskOp::LoadNamed, reinterpret_cast<std::uintptr_t>("BOK2"), 0);
    EVS_LoopCamera(1000, invalid, invalid);
    SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
    Move(ryo, Vector3{330.8f, 126.97f, 266.38f}, 41870);
    Move(npc, Vector3{335.9f, 126.97f, 268.4f}, 14563);
    ResetMotion(npc);
    mtwkRequestMotion(scenFindMotionwork(npc), 0xf03f, MotionRegion::LowerBody);
    ResetMotion(ryo);
    mtwkRequestMotion(scenFindMotionwork(ryo), 0xf005, MotionRegion::LowerBody);
    mtwkSetSpeed(scenFindMotionwork(ryo), .9f, MotionRegion::LowerBody);
    Vector3 position;
    EV_GetCharaPosition(npc, CHARACTER_TRANSLATION_ROOT, &position, EventTransformFlags::TurnMotion);
    position.y += 1.6f;
    mtwkUpdateWithPosition(scenFindMotionwork(ryo), &position, 0);
    HLib::SetCurrentTaskTo(Prepare_Callback);
    HLib::SetupTaskDelay(90);
#endif
}

void Prepare_Callback(void *parameter) {
#if defined(SHENMUE_EVENT_OVERLAY)

    FTBL.EV_pakUtils(PAK_TASK, PAK_LOAD_NAMED, "BOK2", 0, 0);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.EVS_LoopCamera(1001, localBase, localBase);
#endif
    FTBL.EV_EnableCharacterDisplay(itemModel);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(ryo), 0, handHold, 10);
#endif
    FTBL.AT_SetLocalBaseChara(ryo, localBase);
    FTBL.AT_SetLocalBaseChara(npc, localBase);
    MoveBokXYZ(ryo, 0, 0, .8f, 0);
    MoveBokXYZ(npc, 0, 0, -.8f, 0x8000);
    RequestBokMotion(npc, BOK2_PREPARE_MOTION);
    RequestBokMotion(ryo, BOK2_PREPARE_MOTION);
    FTBL.mtwkSetSpeed(FTBL.scenFindMotionwork(ryo), 1, 0);
    FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(ryo), 0, 0);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    QueueEventMessage("良く頑張ってくれたな。", 0, 80);
    QueueEventMessage("これを後の修行に役立ててくれ。", 100, 80);
#else
    BokDialogue(0, 0);
#endif
    ({ FTBL.HLib_SetCurrentTaskTo(Start_Callback); });
    FTBL.HLib_SetupTaskDelay(BOK2_PREPARE_DELAY);

#else
    EV_pakUtils(PakCategory::Task, PakTaskOp::LoadNamed, reinterpret_cast<std::uintptr_t>("BOK2"), 0);
    EV_EnableCharacterDisplay(itemModel);
    Pose(0, handHold, 10);
    AT_SetLocalBaseChara(ryo, localBase);
    AT_SetLocalBaseChara(npc, localBase);
    Move(ryo, Vector3{0, 0, .8f}, 0);
    Move(npc, Vector3{0, 0, -.8f}, 0x8000);
    ResetMotion(npc);
    mtwkRequestMotion(scenFindMotionwork(npc), 0x1897, MotionRegion::LowerBody);
    ResetMotion(ryo);
    mtwkRequestMotion(scenFindMotionwork(ryo), 0x1897, MotionRegion::LowerBody);
    mtwkSetSpeed(scenFindMotionwork(ryo), 1, MotionRegion::LowerBody);
    mtwkUpdateWithPosition(scenFindMotionwork(ryo), nullptr, 0);
    EVT_AT_SetCam(1001, localBase, localBase, 0, 6, 0);
    constexpr const char *voices[]{"0035C011", "0035C012", "0035A056", "0035C013", "0035A057", "0035C014", "0035C015",
        "0035A058"}; // @text 0035C011 EN: "You're doing what Master Tao\ninstructed you to do." | JA: "老師の言うとおり、\nやっているようだな。" ; 0035C012 EN: "That is a good sign." | JA: "良い心がけだ。" ; 0035A056 EN: "Yes." | JA: "はい…" ; 0035C013 EN: "Here." | JA: "これを。" ; 0035A057 EN: "What is this?" | JA: "これは？" ; 0035C014 EN: "A book of moves." | JA: "技書だ。" ; 0035C015 EN: "Use it to practice." | JA: "…修行の励みにしなさい。" ; 0035A058 EN: "Thank you." | JA: "ありがとうございます。"
    constexpr int frames[]{0, 102, 154, 185, 217, 248, 292, 479};
    for (int i = 0; i < 8; ++i)
        EVT_AT_SetVoice(voices[i], 1, frames[i]);
    HLib::SetCurrentTaskTo(Start_Callback);
    HLib::SetupTaskDelay(185);
#endif
}

void ItemWait_Callback(void *parameter) {
    FTBL.AddInventoryItem(itemId, 1, 1);
    FTBL.HLib_DestroyCurrentTask();
}

void Start_Callback(void *parameter) {
#if defined(SHENMUE_EVENT_OVERLAY)
    FTBL.EV_pakUtils(PAK_TASK, PAK_LOAD_NAMED, "BOK2", 0, 0);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.EVS_LoopCamera(1002, localBase, localBase);
    MoveBokXYZ(ryo, 0, 0, .8f, 0);
    MoveBokXYZ(npc, 0, 0, -.8f, 0x8000);
    RequestBokMotion(npc, 0x2b81);
    RequestBokMotion(ryo, 0x2b84);
    FTBL.mtwkSetRegionEvalTime(FTBL.scenFindMotionwork(npc), 28, 0);
    FTBL.mtwkSetRegionEvalTime(FTBL.scenFindMotionwork(ryo), 80, 0);
    FTBL.mtwkSetSpeed(FTBL.scenFindMotionwork(ryo), 1, 0);
    QueueEventMessage("ありがとうございます。", 60, 80);
    FTBL.HLib_SetCurrentTaskTo(Walk3_Callback);
    FTBL.HLib_SetupTimedTask(FTBL.HLib_EnqueueTaskWithoutParameter(ItemWait_Callback, 4, 11, SAP_TASK), 120);
#else
    MoveBokXYZ(ryo, 0, 0, .8f, 0);
    MoveBokXYZ(npc, 0, 0, -.8f, 0x8000);
    FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(npc), 0x18ab, 0);
    FTBL.mtwkSetRegionEvalTime(FTBL.scenFindMotionwork(npc), 28, 0);
    FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(npc), 71, 0, 0);
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(npc), 17, 0);
    FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(ryo), 0x18ac, 0);
    FTBL.mtwkSetRegionEvalTime(FTBL.scenFindMotionwork(ryo), 80, 0);
    FTBL.mtwkSetSpeed(FTBL.scenFindMotionwork(ryo), 1, 0);
    FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(ryo), 71, 0, 0);
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(ryo), 17, 0);
    FTBL.EVS_LoopCamera(1002, localBase, localBase);
    SHENMUE_EVENT_BOUNDARY();
    ({ FTBL.HLib_SetCurrentTaskTo(Walk_Callback); });
    FTBL.HLib_SetupTaskDelay(126);
    SHENMUE_EVENT_BOUNDARY();
    FTBL.HLib_SetupTimedTask(FTBL.HLib_EnqueueTaskWithoutParameter(ItemWait_Callback, 4, 11, SAP_TASK), 120);
#endif

#else
    EV_pakUtils(PakCategory::Task, PakTaskOp::LoadNamed, reinterpret_cast<std::uintptr_t>("BOK2"), 0);
    Move(ryo, Vector3{0, 0, .8f}, 0);
    Move(npc, Vector3{0, 0, -.8f}, 0x8000);
    mtwkRequestMotion(scenFindMotionwork(npc), 0x18ab, MotionRegion::LowerBody);
    mtwkSetRegionEvalTime(scenFindMotionwork(npc), 28, MotionRegion::LowerBody);
    mtwkSetRegionFlag(scenFindMotionwork(npc), 71, 0, MotionRegion::LowerBody);
    mtwkSetExtraFlag(scenFindMotionwork(npc), 17, 0);
    mtwkRequestMotion(scenFindMotionwork(ryo), 0x18ac, MotionRegion::LowerBody);
    mtwkSetRegionEvalTime(scenFindMotionwork(ryo), 80, MotionRegion::LowerBody);
    mtwkSetSpeed(scenFindMotionwork(ryo), 1, MotionRegion::LowerBody);
    mtwkSetRegionFlag(scenFindMotionwork(ryo), 71, 0, MotionRegion::LowerBody);
    mtwkSetExtraFlag(scenFindMotionwork(ryo), 17, 0);
    EVS_LoopCamera(1002, localBase, localBase);
    HLib::SetCurrentTaskTo(Walk_Callback);
    HLib::SetupTaskDelay(126);
    HLib::Task *task = HLib::EnqueueTaskWithoutParameter(ItemWait_Callback, 4, 0x0b, static_cast<std::int32_t>(token.name));
    HLib::SetupTimedTask(task, 120);
#endif
}

#if !defined(SHENMUE_EVENT_OVERLAY) || !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
void Walk_Callback(void *parameter) {
#if defined(SHENMUE_EVENT_OVERLAY)

    FTBL.DebugLogToFileRemoved("RYO_STOP\n");
    FTBL.mtwkSetSpeed(FTBL.scenFindMotionwork(ryo), 0, 0);
    FTBL.EVS_LoopCamera(1004, localBase, localBase);
    ({ FTBL.HLib_SetCurrentTaskTo(Walk2_Callback); });
    FTBL.HLib_SetupTaskDelay(60);

#else
    mtwkSetSpeed(scenFindMotionwork(ryo), 0, MotionRegion::LowerBody);
    EVS_LoopCamera(1004, localBase, localBase);
    HLib::SetCurrentTaskTo(Walk2_Callback);
    HLib::SetupTaskDelay(60);
#endif
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY) || !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
void Walk2_Callback(void *parameter) {
#if defined(SHENMUE_EVENT_OVERLAY)

    FTBL.DebugLogToFileRemoved("RYO_PLAY\n");
    RequestBokMotion(ryo, 0x18aa);
    FTBL.mtwkSetSpeed(FTBL.scenFindMotionwork(ryo), 1, 0);
    FTBL.EVS_LoopCamera(1005, localBase, localBase);
    FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(ryo), 1, (void *)areaLoopHandPoses[18], 30);
    FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(ryo), 0, (void *)areaLoopHandPoses[12], 30);
    FTBL.imgmSetHandPos(FTBL.ctrlGetCharaByName(ryo), 0, 21, &bowRotation);
    FTBL.HLib_SetCurrentTaskTo(Walk3_Callback);

#else
    ResetMotion(ryo);
    mtwkRequestMotion(scenFindMotionwork(ryo), 0x18aa, MotionRegion::LowerBody);
    mtwkSetSpeed(scenFindMotionwork(ryo), 1, MotionRegion::LowerBody);
    EVS_LoopCamera(1005, localBase, localBase);
    Pose(1, handBow, 30);
    Pose(0, handRest, 30);
    ApplyCharacterHandRotation(ctrlGetScenarioChara(ryo), 0, 21, &bowRotation);
    HLib::SetCurrentTaskTo(Walk3_Callback);
#endif
}
#endif

void Walk3_Callback(void *parameter) {
#if defined(SHENMUE_EVENT_OVERLAY)

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    if (FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(ryo), 65, 1, 0)) {
        Vector3i rotation = {0, 0x8000, 0};
        FTBL.EVS_LoopCamera(1003, localBase, localBase);
        FTBL.EV_DisableCharacterDisplay(itemModel);
        FTBL.EV_AT_SetAngY_0(ryo, 0x38000000, &rotation, 0);
        RequestBokMotion(ryo, 0xf005);
        FTBL.mtwkSetSpeed(FTBL.scenFindMotionwork(ryo), .9f, 0);
        FTBL.HLib_SetCurrentTaskTo(EndFade_Callback);
        FTBL.HLib_SetupTaskDelay(100);
#else
    Vector3i rotation;
    if (FTBL.GetMotionFrame(FTBL.scenFindMotionwork(ryo), 0) > 50) {
        FTBL.EV_DisableCharacterDisplay(itemModel);
        FTBL.EV_EnsureCharacterDraw(itemModel);
    }
    if (FTBL.GetMotionFrame(FTBL.scenFindMotionwork(ryo), 0) > 325) {
        rotation.x = 0;
        rotation.y = 0x8000;
        rotation.z = 0;
        EVT_AT_SetCam(1006, localBase, localBase, 6, 0, 0);
        FTBL.EV_DisableCharacterDisplay(itemModel);
        FTBL.EV_AT_SetAngY_0(ryo, 0x38000000, &rotation, 0);
        FTBL.mtwkSetRequestedRootMode(FTBL.scenFindMotionwork(ryo), 1);
        FTBL.SetMotionFrameTime(FTBL.scenFindMotionwork(ryo), 20, 0);
        FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(ryo), 1, (void *)areaLoopHandPoses[12], 0);
        RequestBokMotion(ryo, 0xf005);
        FTBL.mtwkSetSpeed(FTBL.scenFindMotionwork(ryo), .9f, 0);
        ({ FTBL.HLib_SetCurrentTaskTo(EndFade_Callback); });
        FTBL.HLib_SetupTaskDelay(100);
        SHENMUE_EVENT_BOUNDARY();
        FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(ryo), 0, 0, 0);
        FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(ryo), 0, 1, 0);
#endif
    }
#else
    if (mtwkGetFrame(scenFindMotionwork(ryo), MotionRegion::LowerBody) > 50) {
        EV_DisableCharacterDisplay(itemModel);
        EV_EnsureCharacterDraw(itemModel);
    }
    if (mtwkGetFrame(scenFindMotionwork(ryo), MotionRegion::LowerBody) <= 325)
        return;
    EVT_AT_SetCam(1006, localBase, localBase, 0, 6, 0);
    EV_DisableCharacterDisplay(itemModel);
    EV_AT_SetAngY(ryo, EventTransformFlags::AllAxes, Vector3i{0, 0x8000, 0});
    mtwkSetRequestedRootMode(scenFindMotionwork(ryo), 1);
    mtwkSetFrameTime(scenFindMotionwork(ryo), 20, MotionRegion::LowerBody);
    Pose(1, handRest, 0);
    ResetMotion(ryo);
    mtwkRequestMotion(scenFindMotionwork(ryo), 0xf005, MotionRegion::LowerBody);
    mtwkSetSpeed(scenFindMotionwork(ryo), .9f, MotionRegion::LowerBody);
    HLib::SetCurrentTaskTo(EndFade_Callback);
    HLib::SetupTaskDelay(100);
    SetHighModelXYZ(ctrlGetScenarioChara(ryo), 0, 0, 0);
    SetHighModelXYZ(ctrlGetScenarioChara(ryo), 0, 1, 0);
#endif
}

void EndFade_Callback(void *parameter) {
    FTBL.SetScreenFilmFade(30, 0, 0, 0, 0, 255, 0, 0, 0);
#if defined(SHENMUE_EVENT_OVERLAY)
    ({ FTBL.HLib_SetCurrentTaskTo(End_Callback); });
#else
    FTBL.HLib_SetCurrentTaskTo(End_Callback);
#endif
    FTBL.HLib_SetupTaskDelay(30);
}

void End_Callback(void *parameter) {
    Restore();
    FTBL.AT_SetLocalBaseChara(npc, invalid);
    FTBL.AT_SetLocalBaseChara(ryo, invalid);
#if defined(SHENMUE_EVENT_OVERLAY)
    MoveBokXYZ(ryo, 335.85f, 126.97f, BOK2_EXIT_Z, 0x8000);
    ReleaseSapAuthorEvent();
#else
    Move(ryo, Vector3{335.85f, 126.97f, 275.56f}, 0x8000);
    if (sapEventData.packageName[0])
        EV_pakUtils(PakCategory::Package, PakPackageOp::Free, reinterpret_cast<std::uintptr_t>(sapEventData.packageName), 0);
    for (auto *name = sapEventData.characters; name->name; ++name) {
        EV_npcFree(*name);
        EV_npcLockUnlock(*name);
    }
    if (sapEventData.authorBank[0])
        EV_FreeAuthorPak(0, sapEventData.authorBank);
#endif
    FTBL.HLib_DestroyCurrentTask();
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, "BOK2", 0, 0);
}

void Restore() {
    FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
    FTBL.camCtrlSetFovTransitionTo(1);
    FTBL.camCtrlSetState(0);
#if defined(SHENMUE_EVENT_OVERLAY)
    RestoreSapAuthorCharacter(ryo);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(ryo), 0, 0, 0);
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(ryo), 0, 1, 0);
#endif
#else
    EV_SetCharaControllerFlags(ryo, 1, NpcCharacterControllerState::Enabled);
    EV_SetCharacterAlphaEnabled(ryo, true);
    EV_SetCharaControllerFlags(ryo, 2, NpcCharacterControllerState::Enabled);
    EV_SetCharaControllerFlags(ryo, 3, NpcCharacterControllerState::Enabled);
    SetHighModelXYZ(ctrlGetScenarioChara(ryo), 0, 0, 0);
    SetHighModelXYZ(ctrlGetScenarioChara(ryo), 0, 1, 0);
#endif
    FTBL.SetPlayerControlEnabled(1);
    FTBL.EV_NPC_NewLoadSw_0(1);
#if defined(SHENMUE_EVENT_OVERLAY)
    FTBL.SetScenarioCharacterKillMode(localBase, 1);
#else
    SetCharaKill(localBase, 1);
#endif
#if !defined(SHENMUE_EVENT_OVERLAY) || !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.EV_FreeAuthorPak(0, "0035");
#endif
}

#if defined(SHENMUE_EVENT_OVERLAY)
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
int BokDialogue(int phase, int unused) {
    int time = 0;
    if (phase == 0) {
        EVT_AT_SetCam(1001, localBase, localBase, 6, 0, 0);
        EVT_AT_SetVoice(voices[0], time);
        time += 102;
        EVT_AT_SetVoice(voices[1], time);
        time += 52;
        EVT_AT_SetVoice(voices[2], time);
        time += 31;
        EVT_AT_SetVoice(voices[3], time);
        time += 32;
        EVT_AT_SetVoice(voices[4], time);
        time += 31;
        EVT_AT_SetVoice(voices[5], time);
        time += 44;
        EVT_AT_SetVoice(voices[6], time);
        time += 187;
        EVT_AT_SetVoice(voices[7], time);
        time += 48;
    }
    return time;
}
#endif
#else
} // namespace
void AreaBOK2Init() {
    itemModel = shen_name{1514231647};
    localBase = shen_name{};
    itemId = 0;
    itemIndex = 0;
}
void AreaBOK2Main(std::uintptr_t) {
    SetPlayerControlEnabled(0);
    EV_FreeAuthorPak(1, "0035");
    localBase = CreateEventCharacter(CharacterCreationHighModel, nullptr, shen_name{});
    EV_AT_SetAngY(localBase, EventTransformFlags::AllAxes, Vector3i{});
    EV_AT_SetPos(localBase, EventTransformFlags::AllAxes, Vector3{335.8f, 126.97f, 268.5f});
    itemId = 0;
    itemIndex = 0;
    std::uint32_t index = 0;
    while (items[index] && GetItemState(items[index]))
        ++index;
    if (items[index]) {
        itemIndex = index;
        itemId = items[index];
    }
    if (itemId) {
        itemModel = shen_name{((itemIndex + 48) << 24) | 0x5a4157};
        Pose(1, handRest, 10);
        Pose(0, handRest, 10);
        EV_SetCharaControllerFlags(itemModel, 3, NpcCharacterControllerState::Disabled);
        EV_SetCharaControllerFlags(ryo, 3, NpcCharacterControllerState::Disabled);
        EV_DisableCharacterDisplay(itemModel);
        EV_EnsureCharacterDraw(itemModel);
        const Vector3 offset{.214f, -.038f, -.043f};
        const Vector3i rotation{46785, 2366, 51556};
        AttachScenarioCharacter(itemModel, ryo, 14, &offset, &rotation);
        HLib::EnqueueTaskWithoutParameter(Initialize_Callback, 4, 0x0b, static_cast<std::int32_t>(token.name));
    } else {
        Restore();
        Move(ryo, Vector3{335.85f, 126.97f, 275.56f}, 0x8000);
        EV_pakUtils(PakCategory::Package, PakPackageOp::Free, reinterpret_cast<std::uintptr_t>("BOK2"), 0);
    }
}
const ScriptAreaDefinition areaBOK2ScriptDefinition{.areaId = SHEN_NAME(BOK2), .field04 = 0, .init = AreaBOK2Init, .main = AreaBOK2Main};
} // namespace shenmue::s2::areas
#endif
#endif
