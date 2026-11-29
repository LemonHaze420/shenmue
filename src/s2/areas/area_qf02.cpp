#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/event_queued_dc.h"
#include "s2/events/event_magic_room.h"
#include "s2/areas/area_elevator.hpp"
typedef struct QronFloorProp {
    shen_name name;
    unsigned int floorMasks[4];
    int aboveEnabled, currentEnabled, belowEnabled;
    void *node;
} QronFloorProp;
typedef struct QronFloorDescriptor {
    void (*callback)(Vector3 *, unsigned int);
    QronFloorProp *props;
} QronFloorDescriptor;
int areaQF02Reserved;
void AreaCleanup(int afternoon);
void QF02LoadAudio(int afternoon);
void QF02Nullsub(void *data);
void QF02FloorChanged(Vector3 *position, unsigned int floor);
#else
#include "s2/areas/area_qf02.hpp"
#include "s2/areas/area_elevator.hpp"
#include "s2/event_runtime.hpp"
#include "s2/field_collision.hpp"
#include "s2/fog.hpp"
#include "s2/hlib.hpp"
#include "s2/lighting.hpp"
#include "s2/magic_room.hpp"
#include "s2/map_assets.hpp"
#include "s2/map_control.hpp"
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
namespace shenmue::s2::areas {
namespace {
#endif
QronFloorProp qf02FloorProps[] = {
    {SHEN_NAME4('F', '0', '0', '4'), {0, 4, 0, 0}, 0, 0, 0, 0},
    {SHEN_NAME4('F', '0', '0', '5'), {0, 10, 0, 0}, 0, 0, 0, 0},
    {SHEN_NAME4('F', '0', '0', '6'), {0, 0, 0, 0}, 0, 0, 0, 0},
    {SHEN_NAME4('F', '0', '1', '0'), {0, 2, 0, 0}, 0, 0, 0, 0},
    {SHEN_NAME4('F', '0', '1', '1'), {0, 0, 0, 0}, 0, 0, 0, 0},
    {SHEN_NAME4('F', '0', '1', '2'), {0, 12, 0, 0}, 0, 0, 0, 0},
    {SHEN_NAME4('F', '0', '1', '3'), {0, 10, 0, 0}, 0, 0, 0, 0},
    {SHEN_NAME4('F', '0', '1', '4'), {0, 4, 0, 0}, 0, 0, 0, 0},
    {SHEN_NAME4('F', '0', '1', '5'), {0, 0, 0, 0}, 0, 0, 0, 0},
    {SHEN_NAME4('R', '5', '9', '5'), {65535, 65535, 65535, 65535}, 0, 0, 0, 0},
    {0},
};
#if defined(SHENMUE_EVENT_OVERLAY)
static QronFloorDescriptor qf02FloorDescriptor = {QF02FloorChanged, qf02FloorProps};
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
static MagicRoomDescriptor rooms[] = {
#else
constexpr MagicRoomDescriptor rooms[]{
#endif
    {{{215.10000610351562f, 126.19999694824219f}, {220.5f, 126.19999694824219f}, {220.5f, 117.0f}, {215.10000610351562f, 117.0f}},
     {217.8000030517578f, 120.5999984741211f},
     {5.400000095367432f, 7.199999809265137f},
     0,
     0,
     0},
    {{{220.5f, 126.19999694824219f}, {225.89999389648438f, 126.19999694824219f}, {225.89999389648438f, 117.0f}, {220.5f, 117.0f}},
     {223.1999969482422f, 120.5999984741211f},
     {5.400000095367432f, 7.199999809265137f},
     0,
     0,
     0},
    {{{231.3000030517578f, 126.19999694824219f}, {236.6999969482422f, 126.19999694824219f}, {236.6999969482422f, 117.0f}, {231.3000030517578f, 117.0f}},
     {234.0f, 120.5999984741211f},
     {5.400000095367432f, 7.199999809265137f},
     0,
     0,
     0},
    {{{225.89999389648438f, 126.19999694824219f}, {231.3000030517578f, 126.19999694824219f}, {231.3000030517578f, 117.0f}, {225.89999389648438f, 117.0f}},
     {228.60000610351562f, 120.5999984741211f},
     {5.400000095367432f, 7.199999809265137f},
     0,
     0,
     0},
};
#if defined(SHENMUE_EVENT_OVERLAY)
static MagicRoomFloorGroup floors[] = {
#else
constexpr MagicRoomFloorGroup floors[]{
#endif
    {3, 2, {107.19999694824219f, 110.69999694824219f}, rooms},
    {4, 5, {110.80000305175781f, 114.29999542236328f}, rooms},
    {4, 9, {114.4000015258789f, 117.89999389648438f}, rooms},
    {0},
};
#if defined(SHENMUE_EVENT_OVERLAY)
void AreaMain(unsigned int parameters) {
    FTBL.SetMapControlStatusFlag(0, 0);
    ElevatorStuff();
    FTBL.SetObjectFlagByIndex(0, 0);
    FTBL.SetObjectFlagByIndex(1, 0);
    FTBL.SetObjectFlagByIndex(4, 0);
    FTBL.SetObjectFlagByIndex(5, 0);
    FTBL.AttachMapLightingPlacement(0, 0);
    FTBL.AttachMapLightingPlacement(1, 1);
    FTBL.AttachMapLightingPlacement(5, 5);
    FTBL.AttachMapLightingPlacement(5, 10);
    FTBL.AttachMapLightingPlacement(4, 15);
    FTBL.qronSetFloorDescriptor(&qf02FloorDescriptor);
    if (FTBL.EV_GetShenmueFlag(255))
        AreaCleanup(1);
    else
        AreaCleanup(0);
    FTBL.HLib_EnqueueTaskWithoutParameter(QF02Nullsub, 4, 11, TASK_EVNT);
    FTBL.MagicRoom_Enqueue_1("scene/03/stream", "ROOM.afs", floors, 61952);
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void AreaCleanup(int afternoon) {
    Vector3 position = {0, 100, 0};
    FTBL.EV_SetWeatherInstruction(15, 0);
    FTBL.EV_SetWeatherInstruction(0x780, 0);
    FTBL.EV_SetWeatherInstruction(0x1800, 0);
    FTBL.SetMapModelDataDefaultVertexShader();
    FTBL.EV_lightLoad(LIGHT_DEFAULT_DEFINITION);
    position.y = FTBL.GetQronTemporaryFloorHeight() - position.y;
    FTBL.SetLightRootPosition(&position);
    FTBL.SetMapModelSlotTransform(2, &position, 0);
    FTBL.SetMapModelSlotTransform(3, &position, 0);
    FTBL.PushGlobalLightingProgram();
    FTBL.CheckIsArgEquZero(1, 1);
    {
        Vector3 second = {0, 10.8f, 0};
        FTBL.SetMapModelSlotTransform(2, &second, 0);
    }
    {
        Vector3 third = {0, 14.4f, 0};
        FTBL.SetMapModelSlotTransform(3, &third, 0);
    }
    FTBL.SetAreaFogParams();
    QF02LoadAudio(afternoon);
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void QF02LoadAudio(int afternoon) {}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void QF02Nullsub(void *data) {}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void SetQF02FieldEnabled(shen_name name, int enabled) {
    FTBL.ToggleFlagOnFieldEntity(name, enabled);
    if ((char)name == 'R') {
        FTBL.SetDoorSubjectEnabled(name, enabled);
        if ((char)(name >> 8) == '5')
            FTBL.SetElevatorDisplayMode(name, 0, enabled);
    } else
        FTBL.SetDisplayFlagForProp(name, enabled);
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void QF02FloorChanged(Vector3 *position, unsigned int floor)
#else
void QF02FloorChanged(Vector3 *position, std::uint32_t floor)
#endif
{
    UpdateAreaElevatorBindings(position, floor);
#if !defined(SHENMUE_EVENT_OVERLAY)
    constexpr shen_name qf03{SHEN_NAME(QF03)};
    constexpr shen_name qf04{SHEN_NAME(QF04)};
    constexpr shen_name f016{SHEN_NAME(F016)};
#endif
    if (floor == 2) {
#if defined(SHENMUE_EVENT_OVERLAY)
        FTBL.flddSetPointFlagOnGrid(SHEN_NAME4('Q', 'F', '0', '3'), 0);
        FTBL.flddSetPointFlagOnGrid(SHEN_NAME4('Q', 'F', '0', '4'), 0);
    } else if (floor == 3) {
        FTBL.flddSetPointFlagOnGrid(SHEN_NAME4('Q', 'F', '0', '3'), 1);
        FTBL.flddSetPointFlagOnGrid(SHEN_NAME4('Q', 'F', '0', '4'), 0);
    } else if (floor == 4) {
        FTBL.flddSetPointFlagOnGrid(SHEN_NAME4('Q', 'F', '0', '3'), 0);
        FTBL.flddSetPointFlagOnGrid(SHEN_NAME4('Q', 'F', '0', '4'), 1);
#else
        flddSetPointFlagOnGrid(qf03, 0);
        flddSetPointFlagOnGrid(qf04, 0);
        ToggleFlagOnFieldEntity(f016, 0);
        SetDisplayFlagForProp(f016, 0);
    } else if (floor == 3 || floor == 4) {
        flddSetPointFlagOnGrid(qf03, floor == 3 ? 1 : 0);
        flddSetPointFlagOnGrid(qf04, floor == 4 ? 1 : 0);
        ToggleFlagOnFieldEntity(f016, 1);
        SetDisplayFlagForProp(f016, 1);
#endif
    }
#if defined(SHENMUE_EVENT_OVERLAY)
    if (floor == 2)
        SetQF02FieldEnabled(SHEN_NAME4('F', '0', '1', '6'), 0);
    else if (floor == 3)
        SetQF02FieldEnabled(SHEN_NAME4('F', '0', '1', '6'), 1);
    else if (floor == 4)
        SetQF02FieldEnabled(SHEN_NAME4('F', '0', '1', '6'), 1);
#endif
}
#if !defined(SHENMUE_EVENT_OVERLAY)

const QronFloorDescriptor qf02FloorDescriptor{QF02FloorChanged, qf02FloorProps};
void QF02Nullsub(void *) {}
void ApplyQF02Lighting() {
    EV_SetWeatherInstruction(0x0f, 0);
    EV_SetWeatherInstruction(0x780, 0);
    EV_SetWeatherInstruction(0x1800, 0);
    SetMapModelDataDefaultVertexShader();
    EV_lightLoad(LIGHT_DEFAULT_DEFINITION);
    Vector3 position{0.0f, GetQronTemporaryFloorHeight() - 100.0f, 0.0f};
    SetLightRootPosition(position);
    SetMapModelSlotTransform(2, &position, 0);
    SetMapModelSlotTransform(3, &position, 0);
    PushGlobalLightingProgram();
    (void)CheckIsArgEquZero(1);
    position = {0.0f, 10.800000190734863f, 0.0f};
    SetMapModelSlotTransform(2, &position, 0);
    position = {0.0f, 14.399999618530273f, 0.0f};
    SetMapModelSlotTransform(3, &position, 0);
    SetAreaFogParams();
}
} // namespace
void AreaQF02Init() {}
void AreaQF02Main(std::uint32_t) {
    SetMapControlStatusFlag(0, false);
    ElevatorStuff();
    EV_SetObjectFlagByIndex(0, 0);
    EV_SetObjectFlagByIndex(1, 0);
    EV_SetObjectFlagByIndex(4, 0);
    EV_SetObjectFlagByIndex(5, 0);
    AttachMapLightingPlacement(0, 0);
    AttachMapLightingPlacement(1, 1);
    AttachMapLightingPlacement(5, 5);
    AttachMapLightingPlacement(5, 10);
    AttachMapLightingPlacement(4, 15);
    SetQronFloorDescriptor(&qf02FloorDescriptor);
    (void)EV_GetShenmueFlag(0xff);
    ApplyQF02Lighting();
    HLib::EnqueueTaskWithoutParameter(QF02Nullsub, 4, 0x0b, 1414420037);
    QueueMagicRoom("scene/03/stream", "ROOM.afs", floors, 61952);
}
void AreaQF02Cleanup(std::int32_t, std::uint32_t) {
    ApplyQF02Lighting();
}
const GameplayAreaDefinition areaQF02GameplayDefinition{SHEN_NAME(QF02), 0, AreaQF02Init, AreaQF02Main, AreaQF02Cleanup};
} // namespace shenmue::s2::areas

#endif
