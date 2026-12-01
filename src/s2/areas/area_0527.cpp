#include "s2/areas/area_0527.hpp"
#if !defined(SHENMUE_EVENT_OVERLAY)
#include "s2/input.hpp"
#include "s2/author_viewer_event.hpp"
#include "s2/areas/numeric_event.hpp"
#include "s2/author.hpp"
#include "s2/game_runtime.hpp"
#include "s2/character.hpp"
#include "s2/event_queued.hpp"
#include "s2/event_runtime.hpp"
#include "s2/field_collision.hpp"
#include "s2/map_control.hpp"
#include "s2/matrix_stack.hpp"
#include "s2/maze.hpp"
#include "s2/motion_work.hpp"
#include "s2/player.hpp"
#include "s2/screen_film.hpp"
#include "s2/ui.hpp"
#include "s2/npc.hpp"
#include <bit>
#include <limits>

namespace shenmue::s2::areas {
namespace {
std::int32_t debug0527;
Matrix4x4 placement0527;
MotionWork *Motion0527(shen_name character) {
    return FindMotionWork(ctrlGetScenarioChara(character));
}
void Set0527Placement(const Area0527Request &request) {
    Matrix4x4_PushActiveTransform();
    Matrix4x4::preTranslate(request.position.x, request.position.y, request.position.z);
    const std::int16_t angle = static_cast<std::int16_t>(request.yaw <= 32768U ? request.yaw : 0U - request.yaw);
    ApplyShearToPrePassMatrix(sin_fixed16(static_cast<std::int16_t>(request.yaw)), sin_fixed16(static_cast<std::int16_t>(16384 - angle)));
    placement0527 = workTransformMatrix;
    Author_SetPlacementMatrix(&placement0527);
    Matrix4x4::Pop(1);
}
bool FadeAfter0527(std::int32_t author) {
    switch (author) {
    case 2:
    case 6:
    case 9:
    case 11:
    case 23:
    case 24:
    case 32:
        return false;
    default:
        return true;
    }
}
void Show0527Choice(std::int32_t author) {
    EVT_AT_KsIcon_Enqueue(-1, static_cast<std::int16_t>(author == 9 ? 69 : 398), static_cast<std::int16_t>(author == 9 ? 68 : 399), -1, 10800, 65535, 2, 0);
}
void Restore0527CharacterMotion(shen_name character, std::uint16_t animation, const Area0527Request &request) {
    MotionWork *const motion = Motion0527(character);
    Vector3i rotation{};
    GetScenarioCharacterEulerAngles(character, &rotation, EventTransformFlags::World | EventTransformFlags::MotionYaw);
    Vector3 sampledPosition{};
    Vector3i startRotation{};
    SampleNativeMotionRootAndRotation(mtwkGetAnimationId(motion, MotionRegion::LowerBody), mtwkGetRigBoneId(motion), 0.0f, &sampledPosition, &startRotation);
    const float frame = mtwkGetFrame(motion, MotionRegion::LowerBody);
    Vector3i endRotation{};
    SampleNativeMotionRootAndRotation(mtwkGetAnimationId(motion, MotionRegion::LowerBody), mtwkGetRigBoneId(motion), frame, &sampledPosition, &endRotation);
    Vector3 position{};
    EV_GetCharaPosition(character, CHARACTER_TRANSLATION_ROOT, &position, EventTransformFlags::World);
    mtwkRequestMotion(motion, animation, MotionRegion::LowerBody);
    const float height = position.y;
    position.y = 100.0f;
    position.y = shenFindIntersectionWithScene(position, frame);
    if (position.y == -std::numeric_limits<float>::max())
        position.y = height;
    rotation = Vector3i{0, static_cast<std::int32_t>(static_cast<std::uint32_t>(endRotation.y) + request.yaw - static_cast<std::uint32_t>(startRotation.y)), 0};
    EV_AT_SetPos(character, EventTransformFlags::World | EventTransformFlags::AllAxes, position);
    EV_AT_SetAngY(character, EventTransformFlags::World | EventTransformFlags::AllAxes, rotation, nullptr);
    mtwkSetExtraFlag(motion, 17, 0);
    mtwkSetRegionFlag(motion, 71, 0, MotionRegion::LowerBody);
}
} // namespace
void Initialize0527() {
    debug0527 = 0;
    placement0527 = Matrix4x4{};
}
#else
shen_name AREA_0527_CHARACTERS[] = {AREA_0527_SIN, 0xffffffffU};
shen_name AREA_0527_PROPS[] = {SHEN_NAME4('a', '7', '7', '8'), SHEN_NAME4('a', '7', '8', '4'), SHEN_NAME4('a', '7', '8', '6'), SHEN_NAME4('a', '7', '8', '8'),
    SHEN_NAME4('a', '7', '9', '0'), SHEN_NAME4('a', '7', '9', '2'), SHEN_NAME4('a', '7', '9', '4'), SHEN_NAME4('a', '7', '3', '8'),
    SHEN_NAME4('a', '7', '4', '0'), SHEN_NAME4('a', '7', '4', '2'), SHEN_NAME4('a', '7', '4', '4'), SHEN_NAME4('a', '7', '4', '6'),
    SHEN_NAME4('a', '7', '4', '8'), SHEN_NAME4('a', '7', '5', '0'), SHEN_NAME4('a', '7', '5', '2'), SHEN_NAME4('a', '7', '5', '4'),
    SHEN_NAME4('a', '7', '5', '6'), SHEN_NAME4('a', '7', '5', '8'), SHEN_NAME4('a', '7', '6', '0'), SHEN_NAME4('a', '7', '6', '2'),
    SHEN_NAME4('a', '7', '6', '4'), SHEN_NAME4('a', '7', '6', '6'), SHEN_NAME4('a', '7', '6', '8'), SHEN_NAME4('a', '7', '7', '0'),
    SHEN_NAME4('a', '7', '7', '2'), SHEN_NAME4('a', '7', '7', '4'), SHEN_NAME4('a', '7', '7', '6'), SHEN_NAME4('a', '7', '8', '0'),
    SHEN_NAME4('a', '7', '8', '2'), SHEN_NAME4('a', '7', '3', '6'), 0xffffffffU};
shen_name AREA_0527_AUTHORS[] = {SHEN_NAME4('A', 'T', '0', '0'), SHEN_NAME4('A', 'T', '0', '1'), SHEN_NAME4('A', 'T', '0', '2'), SHEN_NAME4('A', 'T', '0', '3'),
    SHEN_NAME4('A', 'T', '0', '4'), SHEN_NAME4('A', 'T', '0', '5'), SHEN_NAME4('A', 'T', '0', '6'), SHEN_NAME4('A', 'T', '0', '7'),
    SHEN_NAME4('A', 'T', '0', '8'), SHEN_NAME4('A', 'T', '0', '9'), SHEN_NAME4('A', 'T', '0', 'A'), SHEN_NAME4('A', 'T', '0', 'B'),
    SHEN_NAME4('A', 'T', '0', 'C'), SHEN_NAME4('A', 'T', '0', 'D'), SHEN_NAME4('A', 'T', '0', 'E'), SHEN_NAME4('A', 'T', '0', 'F'),
    SHEN_NAME4('A', 'T', '0', 'G'), SHEN_NAME4('A', 'T', '0', 'H'), SHEN_NAME4('A', 'T', '0', 'I'), SHEN_NAME4('A', 'T', '0', 'J'),
    SHEN_NAME4('A', 'T', '0', 'K'), SHEN_NAME4('A', 'T', '0', 'L'), SHEN_NAME4('A', 'T', '0', 'M'), SHEN_NAME4('A', 'T', '0', 'N'),
    SHEN_NAME4('A', 'T', '0', 'O'), SHEN_NAME4('A', 'T', '0', 'P'), SHEN_NAME4('A', 'T', '0', 'Q'), SHEN_NAME4('A', 'T', '0', 'R'),
    SHEN_NAME4('A', 'T', '0', 'S'), SHEN_NAME4('A', 'T', '0', 'T'), SHEN_NAME4('A', 'T', '0', 'U'), SHEN_NAME4('A', 'T', '0', 'V'),
    SHEN_NAME4('A', 'T', '0', 'W')};
static int debug0527;
float placement0527[16];
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void __attribute__((section(".text.entry"))) Start0527(int argument)
#else
void Start0527(std::uintptr_t argument)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    HLibTask *task;
    Area0527Parameter *parent;
    Area0527Request *request = (Area0527Request *)argument;
    FTBL.DebugLogToFileRemoved("come auth\n");
    task = FTBL.HLib_EnqueueTaskWithParameter(Update0527, 4, 11, sizeof(Area0527Parameter), TASK_EVNT);
    parent = (Area0527Parameter *)FTBL.HLib_GetTaskParameter(task);
    parent->self = task;
    parent->state = 1;
    debug0527 = 0;
    parent->request = request;
    parent->author = request->author;
    FTBL.DebugLogToFileRemoved("%8.3f %8.3f %8.3f\n", request->position.x, request->position.y, request->position.z);
#else
    HLib::Task *const task = HLib::EnqueueTaskWithParameter(Update0527, 4, 11, sizeof(Area0527Parameter), AREA_0527_EVENT);
    Area0527Parameter *const parent = static_cast<Area0527Parameter *>(HLib::GetTaskParameter(task));
    debug0527 = 0;
    parent->self = task;
    parent->state = 1;
    parent->request = reinterpret_cast<Area0527Request *>(argument);
    parent->author = parent->request->author;
    parent->choiceCompleted = 0;
#endif
}

void Update0527(void *data) {
#if defined(SHENMUE_EVENT_OVERLAY)
    Area0527Parameter *parent = (Area0527Parameter *)data;
    switch (parent->state) {
    case 1:
        Queue0527Author(parent);
        break;
    case 3:
        Cleanup0527(parent);
        break;
    }
#else
    Area0527Parameter *const parent = static_cast<Area0527Parameter *>(data);
    if (parent->state == 1)
        Queue0527Author(parent);
    else if (parent->state == 3)
        Cleanup0527(parent);
#endif
}

void Queue0527Author(Area0527Parameter *parent) {
#if defined(SHENMUE_EVENT_OVERLAY)
    HLibTask *task = FTBL.HLib_EnqueueTaskWithParameter(Update0527Author, 4, 11, sizeof(Area0527AuthorParameter), TASK_EVNT);
    Area0527AuthorParameter *child = (Area0527AuthorParameter *)FTBL.HLib_GetTaskParameter(task);
    child->parent = parent;
    child->frame = 0;
    FTBL.CopyMotionTransition(FTBL.scenFindMotionwork(AREA_0527_SIN), 0, 0, 1, 0);
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(AREA_0527_SIN), 17, 0);
    FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(AREA_0527_SIN), 71, 0, 0);
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(AREA_0527_SIN), 13, 0);
    switch (parent->author) {
    case 2:
    case 9:
    case 11:
    case 12:
    case 14:
    case 15:
    case 23:
    case 24:
    case 25:
        FTBL.EV_authSceneCtrl(-8);
        break;
    default:
        FTBL.EV_authSceneCtrl(-7);
    }
    FTBL.EV_authSceneCtrl(-11);
    FTBL.EV_authSceneCtrl(AREA_0527_AUTHORS[parent->author]);
    switch (child->parent->author) {
    case 9:
        child->choiceFrame = FTBL.EV_authSceneCtrl(-5) - 31;
        break;
    case 2:
        child->choiceFrame = FTBL.EV_authSceneCtrl(-5) - 16;
        break;
    case 23:
        child->choiceFrame = FTBL.EV_authSceneCtrl(-5) - 31;
        break;
    case 6:
        child->choiceFrame = 950;
        break;
    }
    FTBL.SetScreenFilmFade(15, 255, 0, 0, 0, 0, 0, 0, 0);
    FTBL.matrix_stack_Matrix4x4_Push(0);
    FTBL.matrix_stack_UnitCurrentMatrix();
    FTBL.matrix_stack_TranslateVector(&parent->request->position);
    FTBL.Matrix4x4_RotateAroundY_Wrapper(parent->request->yaw);
    FTBL.Matrix4x4_GetTransformMatrix(&placement0527);
    FTBL.Author_SetPlacementMatrix(&placement0527);
    FTBL.PopCurrentMatrix(0);
    parent->state = 2;
#else
    HLib::Task *const task = HLib::EnqueueTaskWithParameter(Update0527Author, 4, 11, sizeof(Area0527AuthorParameter), AREA_0527_EVENT);
    Area0527AuthorParameter *const child = static_cast<Area0527AuthorParameter *>(HLib::GetTaskParameter(task));
    child->parent = parent;
    child->frame = 0;
    MotionWork *const motion = Motion0527(AREA_0527_SIN);
    mtwkCopyTransition(motion, nullptr, 0, 1, 0);
    mtwkSetExtraFlag(motion, 17, 0);
    mtwkSetRegionFlag(motion, 71, 0, MotionRegion::LowerBody);
    mtwkSetExtraFlag(motion, 13, 0);
    switch (parent->author) {
    case 2:
    case 9:
    case 11:
    case 12:
    case 14:
    case 15:
    case 23:
    case 24:
    case 25:
        EV_authSceneCtrl(AuthSceneCtrl::HideFilmBars);
        break;
    default:
        EV_authSceneCtrl(AuthSceneCtrl::ShowFilmBars);
        break;
    }
    EV_authSceneCtrl(AuthSceneCtrl::DisallowSkipAuthor);
    EV_authSceneCtrl(static_cast<AuthSceneCtrl>(AREA_0527_AUTHORS[parent->author].name));
    if (parent->author == 2)
        child->choiceFrame = static_cast<std::int16_t>(EV_authSceneCtrl(AuthSceneCtrl::GetFramesRemaining) - 16);
    else if (parent->author == 6)
        child->choiceFrame = 950;
    else if (parent->author == 9 || parent->author == 23)
        child->choiceFrame = static_cast<std::int16_t>(EV_authSceneCtrl(AuthSceneCtrl::GetFramesRemaining) - 31);
    if (parent->author == 26) {
        SetScreenFilmFade(0, 0, 0, 0, 0, 255, 0, 0, 0);
        HLib::Task *const fadeTask = HLib::EnqueueTaskWithParameter(EVT_AT_MenCtrl_Callback, 6, 11, sizeof(EventFilmControl), AREA_0527_EVENT);
        RegisterEventTask(fadeTask);
        EventFilmControl *const film = static_cast<EventFilmControl *>(HLib::GetTaskParameter(fadeTask));
        *film = EventFilmControl{1, 15, 255, 0, 0, 0, 0, 0, 0, 0, 10.0f};
    } else
        SetScreenFilmFade(15, 255, 0, 0, 0, 0, 0, 0, 0);
    Set0527Placement(*parent->request);
    parent->state = 2;
#endif
}

void Update0527Author(void *data) {
#if defined(SHENMUE_EVENT_OVERLAY)
    Area0527AuthorParameter *child = (Area0527AuthorParameter *)data;
    Vector3 position, sampledPosition;
    Vector3i rotation, endRotation;

    child->frame = FTBL.EV_authSceneCtrl(-6);
    if (child->frame == 0)
        Prepare0527Characters();
    if (child->parent->author == 1) {
        if ((unsigned short)(child->frame - 850) < 229) {
            if (FTBL.SetPlayerGameFlags(4, -1))
                FTBL.SetPlayerGameFlags(4, 0);
        } else if (!FTBL.SetPlayerGameFlags(4, -1)) {
            FTBL.SetPlayerGameFlags(4, 1);
            FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('a', '0', '1', '6'));
        }
    }
    if (child->choiceFrame == child->frame && child->parent->author == 2) {
        FTBL.EV_authSceneCtrl(-2);
        EVT_AT_KsIcon_Enqueue(65535, 398, 399, 65535, 10800, 65535, 2, 0);
        FTBL.HLib_SetCurrentTaskTo(Wait0527Choice);
    }
    if (child->choiceFrame == child->frame && child->parent->author == 9) {
        FTBL.EV_authSceneCtrl(-2);
        EVT_AT_KsIcon_Enqueue(65535, 69, 68, 65535, 10800, 65535, 2, 0);
        FTBL.HLib_SetCurrentTaskTo(Wait0527Choice);
    }
    if (child->choiceFrame == child->frame && child->parent->author == 23) {
        FTBL.EV_authSceneCtrl(-2);
        EVT_AT_KsIcon_Enqueue(65535, 398, 399, 65535, 10800, 65535, 2, 0);
        FTBL.HLib_SetCurrentTaskTo(Wait0527Choice);
    }
    if (child->choiceFrame == child->frame && child->parent->author == 6)
        FTBL.e0527_EVT_Auth_UpdateGameDateTime(0);
    if (FTBL.EVT_GetControllerInput(2, 1) & 0x80) {
        if (debug0527)
            debug0527 = 0;
        else
            debug0527 = 1;
    }
    if (FTBL.EVT_GetControllerInput(2, 0) & 0x4000)
        child->parent->request->position.x -= .1f;
    if (FTBL.EVT_GetControllerInput(2, 0) & 0x8000)
        child->parent->request->position.x += .1f;
    if (FTBL.EVT_GetControllerInput(2, 0) & 0x1000)
        child->parent->request->position.z -= .1f;
    if (FTBL.EVT_GetControllerInput(2, 0) & 0x2000)
        child->parent->request->position.z += .1f;
    if ((FTBL.EVT_GetControllerInput(2, 0) >> 10) & 1)
        child->parent->request->yaw -= 182;
    if ((FTBL.EVT_GetControllerInput(2, 0) >> 9) & 1)
        child->parent->request->yaw += 182;
    if (FTBL.EVT_GetControllerInput(2, 0) & 4)
        FTBL.EV_authSceneCtrl(-2);
    if (FTBL.EVT_GetControllerInput(2, 0) & 2)
        FTBL.EV_authSceneCtrl(-3);
    if (debug0527) {
        FTBL.SetDebugScreenTextPosition(30, 21);
        FTBL.DebugLogToScreen("AA:%6.3f", (int)child->parent->request->yaw / 182.04445f);
        FTBL.SetDebugScreenTextPosition(30, 22);
        FTBL.DebugLogToScreen("AX:%6.3f", child->parent->request->position.x);
        FTBL.SetDebugScreenTextPosition(30, 23);
        FTBL.DebugLogToScreen("AZ:%6.3f", child->parent->request->position.z);
    }
    FTBL.matrix_stack_Matrix4x4_Push(0);
    FTBL.matrix_stack_UnitCurrentMatrix();
    FTBL.matrix_stack_TranslateVector(&child->parent->request->position);
    FTBL.Matrix4x4_RotateAroundY_Wrapper(child->parent->request->yaw);
    FTBL.Matrix4x4_GetTransformMatrix(&placement0527);
    FTBL.Author_SetPlacementMatrix(&placement0527);
    FTBL.PopCurrentMatrix(0);
    {
        int loaded = FTBL.EV_authSceneCtrl(-1);
        if (!loaded) {
            FTBL.SetScreenFilmFade(0, 0, 0, 0, 0, 255, 0, 0, 0);
            FTBL.SetPlayerGameFlags(4, 1);
            FTBL.GetScenarioCharacterEulerAngles(AREA_0527_RYO, &rotation, 0x42000000);
            FTBL.DebugLogToFileRemoved("RYO Angle %6.3f\n", rotation.y / 182.04445f);
            FTBL.SampleNativeMotionRootAndRotation(FTBL.GetMotionAnimationId(FTBL.scenFindMotionwork(AREA_0527_RYO), 0),
                FTBL.GetMotionRigBoneId(FTBL.scenFindMotionwork(AREA_0527_RYO)), 0.0f, &sampledPosition, &rotation);
            FTBL.SampleNativeMotionRootAndRotation(FTBL.GetMotionAnimationId(FTBL.scenFindMotionwork(AREA_0527_RYO), 0),
                FTBL.GetMotionRigBoneId(FTBL.scenFindMotionwork(AREA_0527_RYO)), FTBL.GetMotionFrame(FTBL.scenFindMotionwork(AREA_0527_RYO), 0),
                &sampledPosition, &endRotation);
            FTBL.GetCharaPosition(AREA_0527_RYO, -1, &position, 0x40000000);
            FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(AREA_0527_RYO), 0xf003, 0);
            position.y = 100.0f;
            position.y = FTBL.shenFindIntersectionWithScene(&position);
            rotation.x = 0;
            rotation.y = child->parent->request->yaw + endRotation.y - rotation.y;
            rotation.z = 0;
            FTBL.DebugLogToFileRemoved("RYO Angle %6.3f\n", rotation.y / 182.04445f);
            FTBL.EV_AT_SetPos(AREA_0527_RYO, 0x78000000, &position);
            FTBL.EV_AT_SetAngY_0(AREA_0527_RYO, 0x78000000, &rotation, 0);
            FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(AREA_0527_RYO), 17, 0);
            FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(AREA_0527_RYO), 71, 0, 0);
            FTBL.SampleNativeMotionRootAndRotation(FTBL.GetMotionAnimationId(FTBL.scenFindMotionwork(AREA_0527_SIN), 0),
                FTBL.GetMotionRigBoneId(FTBL.scenFindMotionwork(AREA_0527_SIN)), 0.0f, &sampledPosition, &rotation);
            FTBL.SampleNativeMotionRootAndRotation(FTBL.GetMotionAnimationId(FTBL.scenFindMotionwork(AREA_0527_SIN), 0),
                FTBL.GetMotionRigBoneId(FTBL.scenFindMotionwork(AREA_0527_SIN)), FTBL.GetMotionFrame(FTBL.scenFindMotionwork(AREA_0527_SIN), 0),
                &sampledPosition, &endRotation);
            FTBL.GetCharaPosition(AREA_0527_SIN, -1, &position, 0x40000000);
            FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(AREA_0527_SIN), 0x9503, 0);
            position.y = 100.0f;
            position.y = FTBL.shenFindIntersectionWithScene(&position);
            rotation.x = 0;
            rotation.y = child->parent->request->yaw + endRotation.y - rotation.y;
            rotation.z = 0;
            FTBL.EV_AT_SetPos(AREA_0527_SIN, 0x78000000, &position);
            FTBL.EV_AT_SetAngY_0(AREA_0527_SIN, 0x78000000, &rotation, 0);
            FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(AREA_0527_SIN), 17, 0);
            FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(AREA_0527_SIN), 71, 0, 0);
            Restore0527Characters();
            child->parent->state = 3;
            FTBL.HLib_DestroyCurrentEventTask();
        }
    }
#else
    Area0527AuthorParameter *const child = static_cast<Area0527AuthorParameter *>(data);
    Area0527Parameter *const parent = child->parent;
    child->frame = static_cast<std::int16_t>(EV_authSceneCtrl(AuthSceneCtrl::GetCurrentFrame));
    if (child->frame == 0)
        Prepare0527Characters();
    if (parent->author == 1) {
        const bool enabled = SetPlayerGameFlags(PlayerGameFlagMode::Bit5, reinterpret_cast<void *>(~std::uintptr_t{})) != 0;
        if (static_cast<std::uint32_t>(static_cast<std::int32_t>(child->frame) - 850) <= 228U) {
            if (enabled)
                SetPlayerGameFlags(PlayerGameFlagMode::Bit5, nullptr);
        } else if (!enabled) {
            SetPlayerGameFlags(PlayerGameFlagMode::Bit5, reinterpret_cast<void *>(std::uintptr_t{1}));
            EV_DisableCharacterDisplay(AREA_0527_CHOICE_PROP);
        }
    }
    if (child->choiceFrame == child->frame && (parent->author == 2 || parent->author == 9 || parent->author == 23)) {
        EV_authSceneCtrl(AuthSceneCtrl::SetAuthorStopped);
        Show0527Choice(parent->author);
        HLib::SetCurrentTaskTo(Wait0527Choice);
    }
    if (child->choiceFrame == child->frame && parent->author == 6)
        SetMazeHourAnimationFrame(0);
    if (EVT_GetControllerInput(2, INPUT_PRESSED) & 0x80U)
        debug0527 = debug0527 == 0;
    if (EVT_GetControllerInput(2, INPUT_HELD) & PAD_LEFT)
        parent->request->position.x -= 0.1f;
    if (EVT_GetControllerInput(2, INPUT_HELD) & PAD_RIGHT)
        parent->request->position.x += 0.1f;
    if (EVT_GetControllerInput(2, INPUT_HELD) & PAD_UP)
        parent->request->position.z -= 0.1f;
    if (EVT_GetControllerInput(2, INPUT_HELD) & PAD_DOWN)
        parent->request->position.z += 0.1f;
    if (EVT_GetControllerInput(2, INPUT_HELD) & 0x400U)
        parent->request->yaw -= 182;
    if (EVT_GetControllerInput(2, INPUT_HELD) & 0x200U)
        parent->request->yaw += 182;
    if (EVT_GetControllerInput(2, INPUT_HELD) & 0x4U)
        EV_authSceneCtrl(AuthSceneCtrl::SetAuthorStopped);
    if (EVT_GetControllerInput(2, INPUT_HELD) & 0x2U)
        EV_authSceneCtrl(AuthSceneCtrl::ResetAuthorStopped);
    if (debug0527) {
        EV_set_debug_text_pos(30, 21);
        EV_debug_log_to_screen("AA:%6.3f", parent->request->yaw / 182.04445f);
        EV_set_debug_text_pos(30, 22);
        EV_debug_log_to_screen("AX:%6.3f", parent->request->position.x);
        EV_set_debug_text_pos(30, 23);
        EV_debug_log_to_screen("AZ:%6.3f", parent->request->position.z);
    }
    Set0527Placement(*parent->request);
    if (!EV_authSceneCtrl(AuthSceneCtrl::IsLoaded)) {
        Restore0527Motions(child);
        return;
    }
    if (authGetFinished() && !parent->choiceCompleted && (parent->author == 2 || parent->author == 9 || parent->author == 23)) {
        EV_authSceneCtrl(AuthSceneCtrl::SetAuthorStopped);
        Show0527Choice(parent->author);
        HLib::SetCurrentTaskTo(Finish0527Choice);
    }
#endif
}

void Wait0527Choice(void *data) {
#if defined(SHENMUE_EVENT_OVERLAY)
    if (!FTBL.GetShouldRenderIcons(2)) {
        FTBL.EV_authSceneCtrl(-3);
        FTBL.HLib_SetCurrentTaskTo(Update0527Author);
    }
#else
    Area0527AuthorParameter *const child = static_cast<Area0527AuthorParameter *>(data);
    if (!GetShouldRenderIcons(RenderIconSlot::ActionSelector)) {
        EV_authSceneCtrl(AuthSceneCtrl::ResetAuthorStopped);
        HLib::SetCurrentTaskTo(Update0527Author);
        child->parent->choiceCompleted = 1;
    }
#endif
}

void Cleanup0527(Area0527Parameter *parent) {
#if defined(SHENMUE_EVENT_OVERLAY)
    parent->request->author = -1;
    switch (parent->author) {
    case 2:
    case 6:
    case 9:
    case 11:
    case 23:
    case 24:
    case 32:
        break;
    default:
        FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
    }
    FTBL.HLib_DestroyTask(parent->self);
#else
    parent->request->author = -1;
    if (FadeAfter0527(parent->author))
        SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
    EV_CleanupMapControlTask();
    HLib::DestroyTask(parent->self);
#endif
}

void Prepare0527Characters() {
#if defined(SHENMUE_EVENT_OVERLAY)
    int i;
    Prepare0527Character(AREA_0527_RYO);
    Prepare0527Character(AREA_0527_SIN);
    for (i = 0; AREA_0527_PROPS[i] != 0xffffffffU; i++)
        Prepare0527Prop(AREA_0527_PROPS[i]);
#else
    Prepare0527Character(AREA_0527_RYO);
    Prepare0527Character(AREA_0527_SIN);
    for (const shen_name prop : AREA_0527_PROPS) {
        if (prop.name == 0xffffffffU)
            break;
        EV_EnableCharacterDisplay(prop);
        EV_SetCharaControllerFlags(prop, 1, NpcCharacterControllerState::Disabled);
        EV_SetCharaControllerFlags(prop, 3, NpcCharacterControllerState::Disabled);
        EV_SetCharacterAlphaEnabled(prop, false);
    }
#endif
}

void Restore0527Characters() {
#if defined(SHENMUE_EVENT_OVERLAY)
    int i;
    Restore0527Actor(AREA_0527_RYO);
    Restore0527Actor(AREA_0527_SIN);
    for (i = 0; AREA_0527_PROPS[i] != 0xffffffffU; i++)
        Restore0527Prop(AREA_0527_PROPS[i]);
    FTBL.SetPlayerGameFlags(4, 1);
#else
    EnableCharDisplayAndSetMotionworkData(AREA_0527_RYO);
    EnableCharDisplayAndSetMotionworkData(AREA_0527_SIN);
    for (const shen_name prop : AREA_0527_PROPS) {
        if (prop.name == 0xffffffffU)
            break;
        EV_EnableCharacterDisplay(prop);
        EV_SetCharaControllerFlags(prop, 1, NpcCharacterControllerState::Enabled);
        EV_SetCharaControllerFlags(prop, 2, NpcCharacterControllerState::Enabled);
        EV_SetCharaControllerFlags(prop, 3, NpcCharacterControllerState::Enabled);
        EV_SetCharacterAlphaEnabled(prop, true);
    }
    SetPlayerGameFlags(PlayerGameFlagMode::Bit5, reinterpret_cast<void *>(std::uintptr_t{1}));
#endif
}

void Prepare0527Character(shen_name character) {
#if defined(SHENMUE_EVENT_OVERLAY)
    FTBL.EV_EnableCharacterDisplay(character);
    FTBL.EV_SetCharaControllerFlags(character, 3, 0);
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(character), 6, 2);
    FTBL.EV_SetCharacterAlphaEnabled(character, 0);
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(character), 17, 0);
    FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(character), 71, 0, 0);
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(character), 13, 0);
#else
    EV_EnableCharacterDisplay(character);
    EV_SetCharaControllerFlags(character, 3, NpcCharacterControllerState::Disabled);
    MotionWork *const motion = Motion0527(character);
    mtwkSetExtraFlag(motion, 6, 2);
    EV_SetCharacterAlphaEnabled(character, false);
    mtwkSetExtraFlag(motion, 17, 0);
    mtwkSetRegionFlag(motion, 71, 0, MotionRegion::LowerBody);
    mtwkSetExtraFlag(motion, 13, 0);
#endif
}

#if defined(SHENMUE_EVENT_OVERLAY)
void Restore0527Actor(shen_name character) {
    FTBL.EV_EnableCharacterDisplay(character);
    FTBL.EV_SetCharaControllerFlags(character, 1, 1);
    FTBL.EV_SetCharaControllerFlags(character, 2, 1);
    FTBL.EV_SetCharaControllerFlags(character, 3, 1);
    SHENMUE_EVENT_BOUNDARY();
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(character), 6, 0);
    FTBL.EV_SetCharacterAlphaEnabled(character, 1);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void Prepare0527Prop(shen_name character) {
    FTBL.EV_EnableCharacterDisplay(character);
    FTBL.EV_SetCharaControllerFlags(character, 1, 0);
    FTBL.EV_SetCharaControllerFlags(character, 3, 0);
    FTBL.EV_SetCharacterAlphaEnabled(character, 0);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void Restore0527Prop(shen_name character) {
    FTBL.EV_EnableCharacterDisplay(character);
    FTBL.EV_SetCharaControllerFlags(character, 1, 1);
    FTBL.EV_SetCharaControllerFlags(character, 2, 1);
    FTBL.EV_SetCharaControllerFlags(character, 3, 1);
    SHENMUE_EVENT_BOUNDARY();
    FTBL.EV_SetCharacterAlphaEnabled(character, 1);
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
void Finish0527Choice(void *data) {
    Area0527AuthorParameter *const child = static_cast<Area0527AuthorParameter *>(data);
    if (!GetShouldRenderIcons(RenderIconSlot::ActionSelector)) {
        Author_RequestAbort();
        child->parent->choiceCompleted = 1;
        Restore0527Motions(child);
    }
}
void Restore0527Motions(Area0527AuthorParameter *child) {
    SetScreenFilmFade(0, 0, 0, 0, 0, 255, 0, 0, 0);
    SetPlayerGameFlags(PlayerGameFlagMode::Bit5, reinterpret_cast<void *>(std::uintptr_t{1}));
    Restore0527CharacterMotion(AREA_0527_RYO, 0xf003, *child->parent->request);
    Restore0527CharacterMotion(AREA_0527_SIN, 0x9503, *child->parent->request);
    Restore0527Characters();
    child->parent->state = 3;
    HLib::DestroyCurrentTask();
}
const ScriptAreaDefinition area0527ScriptDefinition{AREA_0527, 0, Initialize0527, Start0527};
} // namespace shenmue::s2::areas
#endif
