#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/event_queued_dc.h"
#include "s2/events/event_magic_room.h"
#include "s2/areas/area_elevator.hpp"
int ConfigureAreaElevatorLamp(int enabled);
#define SHEN_NAME(n) SHEN_NAME4(#n[0], #n[1], #n[2], #n[3])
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
static int qfixActive;
int areaQF00Reserved;
void AreaCleanup(int afternoon);
void QF00LoadAudio(int afternoon);
void QF00Mainloop(void *data);
void UpdateQF00Media(int force);
void QF00FloorChanged(Vector3 *position, unsigned int floor);
void SetQF00FloorModels(unsigned int floor);
static Vector3 floorSevenPosition0 = {223.30999755859375f, 128.8000030517578f, 178.77000427246094f};
static Vector3 floorSevenPosition1 = {223.30999755859375f, 129.6999969482422f, 178.77000427246094f};
static Vector3 floorSevenPosition2 = {223.30999755859375f, 128.8000030517578f, 177.8699951171875f};
static Vector3 floorSevenPosition3 = {223.30999755859375f, 129.6999969482422f, 177.8699951171875f};
static Vector3 floorSevenPosition6 = {188.57000732421875f, 128.8000030517578f, 146.64999389648438f};
static Vector3 floorSevenPosition7 = {188.57000732421875f, 129.6999969482422f, 146.75f};
static Vector3 floorSevenPosition8 = {188.6699981689453f, 128.8000030517578f, 147.5500030517578f};
static Vector3 floorSevenPosition9 = {188.57000732421875f, 129.6999969482422f, 147.75f};
static Vector3 floorSevenPosition4 = {222.39999389648438f, 128.8000030517578f, 179.27000427246094f};
static Vector3 floorSevenPosition5 = {222.39999389648438f, 128.8000030517578f, 177.3699951171875f};
static Vector3 floorSevenPosition10 = {190.07000732421875f, 128.8000030517578f, 146.5500030517578f};
static Vector3 floorSevenPosition11 = {188.47000122070312f, 128.8000030517578f, 148.75f};
QronFloorProp floorProps[] = {
#include "qf00_floor_props.inc"
};
static QronFloorDescriptor floorDescriptor = {QF00FloorChanged, floorProps};
static MagicRoomDescriptor rooms24[] = {
#include "qf00_rooms24.inc"
};
static MagicRoomDescriptor rooms20[] = {
#include "qf00_rooms20.inc"
};
static MagicRoomFloorGroup floors[] = {
#include "qf00_floors.inc"
};
static signed char firstMasks[] = {
#include "qf00_first_masks.inc"
};
static signed char secondMasks[] = {
#include "qf00_second_masks.inc"
};
#else
#include "s2/areas/area_qf00.hpp"
#include "s2/areas/area_elevator.hpp"
#include "s2/areas/area_elevator_lamp.hpp"
#include "s2/author.hpp"
#include "s2/camera.hpp"
#include "s2/character.hpp"
#include "s2/door.hpp"
#include "s2/event_runtime.hpp"
#include "s2/field_collision.hpp"
#include "s2/fog.hpp"
#include "s2/hlib.hpp"
#include "s2/lighting.hpp"
#include "s2/magic_room.hpp"
#include "s2/map_assets.hpp"
#include "s2/map_control.hpp"
#include "s2/npc.hpp"
#include "s2/player.hpp"
#include "s2/sound_program.hpp"

#include "s2/events/event_api.h"
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
namespace shenmue::s2::areas {
namespace {
std::int32_t qfixActive{};
constexpr MagicRoomDescriptor rooms24[]{
#include "qf00_rooms24.inc"
};
constexpr MagicRoomDescriptor rooms20[]{
#include "qf00_rooms20.inc"
};
constexpr MagicRoomFloorGroup floors[]{
#include "qf00_floors.inc"
};
QronFloorProp floorProps[]{
#include "qf00_floor_props.inc"
};
constexpr std::uint8_t firstMasks[]{
#include "qf00_first_masks.inc"
};
constexpr std::uint8_t secondMasks[]{
#include "qf00_second_masks.inc"
};
constexpr Vector3 floorSevenPositions[]{
    {223.30999755859375f, 128.8000030517578f, 178.77000427246094f},
    {223.30999755859375f, 128.8000030517578f, 177.8699951171875f},
    {223.30999755859375f, 129.6999969482422f, 177.8699951171875f},
    {222.39999389648438f, 128.8000030517578f, 179.27000427246094f},
    {222.39999389648438f, 128.8000030517578f, 177.3699951171875f},
    {188.57000732421875f, 128.8000030517578f, 146.64999389648438f},
    {188.57000732421875f, 129.6999969482422f, 146.75f},
    {188.6699981689453f, 128.8000030517578f, 147.5500030517578f},
    {188.57000732421875f, 129.6999969482422f, 147.75f},
    {190.07000732421875f, 128.8000030517578f, 146.5500030517578f},
    {188.47000122070312f, 128.8000030517578f, 148.75f},
};
constexpr const Vector3 *floorSevenPositionPointers[]{
    floorSevenPositions,     &qf00FloorFbx2Placement.position, floorSevenPositions + 1, floorSevenPositions + 2,
    floorSevenPositions + 3, floorSevenPositions + 4,          floorSevenPositions + 5, floorSevenPositions + 6,
    floorSevenPositions + 7, floorSevenPositions + 8,          floorSevenPositions + 9, floorSevenPositions + 10,
};

constexpr shen_name floorSevenCharacters[]{
    SHEN_NAME(FBX1), SHEN_NAME(FBX2), SHEN_NAME(FBX3), SHEN_NAME(FBX4), SHEN_NAME(DRM1), SHEN_NAME(DRM2),
    SHEN_NAME(FBX5), SHEN_NAME(FBX6), SHEN_NAME(FBX7), SHEN_NAME(FBX8), SHEN_NAME(DRM3), SHEN_NAME(DRM4),
};

extern const QronFloorDescriptor floorDescriptor;

void ApplyQF00Lighting();
void QF00Mainloop(void *);
void SetQF00FloorModel(shen_name name, std::int32_t enabled);
void QF00FloorChanged(Vector3 *position, std::uint32_t floor);
void SetQF00FloorModels(std::uint32_t floor);
void UpdateQF00Media(std::int32_t force);

} // namespace
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void AreaMain(unsigned int parameters)
#else
void AreaQF00Main(std::uint32_t)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    FTBL.SetMapControlStatusFlag(0, 0);
#else
    SetMapControlStatusFlag(0, false);
#endif
    ElevatorStuff();
#if defined(SHENMUE_EVENT_OVERLAY)
    FTBL.SetObjectFlagByIndex(0, 0);
    FTBL.SetObjectFlagByIndex(1, 0);
    FTBL.SetObjectFlagByIndex(2, 0);
    FTBL.SetObjectFlagByIndex(3, 0);
    FTBL.SetObjectFlagByIndex(4, 0);
    FTBL.SetObjectFlagByIndex(5, 0);
    FTBL.SetObjectFlagByIndex(6, 0);
    FTBL.SetObjectFlagByIndex(7, 0);
    FTBL.AttachMapLightingPlacement(0, 0);
    FTBL.AttachMapLightingPlacement(1, 1);
    FTBL.AttachMapLightingPlacement(5, 2);
    FTBL.AttachMapLightingPlacement(7, 3);
    FTBL.AttachMapLightingPlacement(6, 5);
    FTBL.AttachMapLightingPlacement(6, 10);
    FTBL.AttachMapLightingPlacement(2, 15);
    FTBL.AttachMapLightingPlacement(5, 11);
    FTBL.qronSetFloorDescriptor(&floorDescriptor);
    if (FTBL.EV_GetShenmueFlag(255))
        AreaCleanup(1);
    else
        AreaCleanup(0);
#else
    for (std::int32_t index = 0; index != 8; ++index)
        EV_SetObjectFlagByIndex(index, 0);
    AttachMapLightingPlacement(0, 0);
    AttachMapLightingPlacement(1, 1);
    AttachMapLightingPlacement(5, 2);
    AttachMapLightingPlacement(7, 3);
    AttachMapLightingPlacement(6, 5);
    AttachMapLightingPlacement(6, 10);
    AttachMapLightingPlacement(2, 15);
    AttachMapLightingPlacement(5, 11);
    SetQronFloorDescriptor(&floorDescriptor);
    (void)EV_GetShenmueFlag(0xff);
    ApplyQF00Lighting();
#endif
    UpdateQF00Media(1);
#if defined(SHENMUE_EVENT_OVERLAY)
    FTBL.HLib_EnqueueTaskWithoutParameter(QF00Mainloop, 4, 11, TASK_EVNT);
    FTBL.MagicRoom_Enqueue_1("scene/03/stream", "ROOM.afs", floors, 61440);
    {
        Vector3 firstScale = {1, 1, 1}, secondScale = {.8f, 1, .8f}, position = {236.1f, 136, 148.2f};
        Vector3i rotation = {0, 7281, 0};
        FTBL.SetScenarioCharacterRadius(SHEN_NAME4('B', 'R', 'G', '1'), 20);
        FTBL.SetRefBoardParamsForCharaById(SHEN_NAME4('B', 'R', 'G', '1'), 1);
        FTBL.mtwkSetMotionworkScale3(SHEN_NAME4('B', 'R', 'G', '1'), &firstScale);
        if (FTBL.EV_GetPlayerFlag(11, 641)) {
            FTBL.EV_AT_SetPos(SHEN_NAME4('B', 'R', 'G', '1'), 0x78000000, &position);
            FTBL.EV_AT_SetAngY_0(SHEN_NAME4('B', 'R', 'G', '1'), 0x78000000, &rotation, 0);
        }
        FTBL.SetScenarioCharacterRadius(SHEN_NAME4('B', 'R', 'G', '2'), 20);
        FTBL.SetRefBoardParamsForCharaById(SHEN_NAME4('B', 'R', 'G', '2'), 1);
        FTBL.mtwkSetMotionworkScale3(SHEN_NAME4('B', 'R', 'G', '2'), &secondScale);
#else
    HLib::EnqueueTaskWithoutParameter(QF00Mainloop, 4, 0x0b, 1414420037);
    QueueMagicRoom("scene/03/stream", "ROOM.afs", floors, 61440);
    constexpr shen_name brg1{SHEN_NAME(BRG1)}, brg2{SHEN_NAME(BRG2)};
    constexpr Vector3 firstScale{1.0f, 1.0f, 1.0f}, secondScale{0.800000011920929f, 1.0f, 0.800000011920929f};
    SetScenarioCharacterRadius(brg1, 20.0f);
    EV_SetRefBoardParamsFor(brg1, 1);
    mtwkSetMotionworkScale3(brg1, &firstScale);
    if (EV_GetPlayerFlag(PlayerFlagReadMode::Internal, 641)) {
        EV_AT_SetPos(brg1, EventTransformFlags::World | EventTransformFlags::AllAxes, Vector3{236.10000610351562f, 136.0f, 148.1999969482422f});
        EV_AT_SetAngY(brg1, EventTransformFlags::World | EventTransformFlags::AllAxes, Vector3i{0, 7281, 0}, nullptr);
#endif
    }
#if !defined(SHENMUE_EVENT_OVERLAY)
    SetScenarioCharacterRadius(brg2, 20.0f);
    EV_SetRefBoardParamsFor(brg2, 1);
    mtwkSetMotionworkScale3(brg2, &secondScale);
#endif
}
#if !defined(SHENMUE_EVENT_OVERLAY)
namespace {
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void AreaCleanup(int afternoon)
#else
void ApplyQF00Lighting()
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    Vector3 position = {0, 100, 0};
    FTBL.EV_SetWeatherInstruction(15, 0);
#else
    FTBL.EV_SetWeatherInstruction(0x0f, 0);
#endif
    FTBL.EV_SetWeatherInstruction(0x780, 0);
    FTBL.EV_SetWeatherInstruction(0x1800, 0);
#if defined(SHENMUE_EVENT_OVERLAY)
    FTBL.SetMapModelDataDefaultVertexShader();
    {
        Vector3 lower = {0, -3.6f, 0};
        FTBL.SetMapModelSlotTransform(3, &lower, 0);
        FTBL.SetOccupancyForThisFieldSegment(SHEN_NAME4('Q', 'F', '0', 'Z'), &lower, 0);
        FTBL.EV_lightLoad(SHEN_NAME4('0', '0', '0', '2'));
        FTBL.SetLightRootPosition(&lower);
        FTBL.AssignLightProgram(3);
    }
    FTBL.EV_lightLoad(LIGHT_DEFAULT_DEFINITION);
    position.y = FTBL.GetQronTemporaryFloorHeight() - position.y;
    FTBL.SetLightRootPosition(&position);
    ConfigureAreaElevatorLamp(1);
    FTBL.AssignLightProgram(0);
    FTBL.AssignLightProgram(1);
    FTBL.SetPropSlotTransform(15, &position, 0);
    FTBL.AssignLightProgram(2);
    {
        Vector3 second = position;
        second.y -= 3.6f;
        FTBL.SetPropSlotTransform(15, &second, 0);
    }
    FTBL.AssignLightProgram(5);
    FTBL.AssignLightProgram(6);
    FTBL.AssignLightProgram(7);
    FTBL.SetupLightConfig();
    FTBL.CheckIsArgEquZero(1, 1);
#else
    SetMapModelDataDefaultVertexShader();
    Vector3 position{0.0f, -3.5999999046325684f, 0.0f};
    SetMapModelSlotTransform(3, &position, 0);
    SetOccupancyForThisFieldSegment(SHEN_NAME(QF0Z), &position, 0);
    EV_lightLoad(SHEN_NAME(0002));
    SetLightRootPosition(position);
    AssignLightProgram(3);
    EV_lightLoad(LIGHT_DEFAULT_DEFINITION);
    position.y = GetQronTemporaryFloorHeight() - 100.0f;
    SetLightRootPosition(position);
    ConfigureAreaElevatorLamp();
    AssignLightProgram(0);
    AssignLightProgram(1);
    SetMapLightingPlacementPosition(&position, 15);
    SetMapLightingPlacementRotation(0, 15);
    AssignLightProgram(2);
    position.y -= 3.5999999046325684f;
    SetMapLightingPlacementPosition(&position, 15);
    SetMapLightingPlacementRotation(0, 15);
    AssignLightProgram(5);
    AssignLightProgram(6);
    AssignLightProgram(7);
    SetupLightConfig();
    (void)CheckIsArgEquZero(1);
#endif
    FTBL.SetAreaFogParams();
#if defined(SHENMUE_EVENT_OVERLAY)
    QF00LoadAudio(afternoon);
#endif
}
#if defined(SHENMUE_EVENT_OVERLAY)
void QF00LoadAudio(int afternoon) {}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void QF00Mainloop(void *data)
#else
void QF00Mainloop(void *)
#endif
{
    UpdateQF00Media(0);
}
#if defined(SHENMUE_EVENT_OVERLAY)
void SetQF00FloorModel(shen_name name, int enabled)
#else
void SetQF00FloorModel(shen_name name, std::int32_t enabled)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    FTBL.ToggleFlagOnFieldEntity(name, enabled);
    if ((char)name == 'R') {
        FTBL.SetDoorSubjectEnabled(name, enabled);
        if ((char)(name >> 8) == '5')
            FTBL.SetElevatorDisplayMode(name, 0, enabled);
    } else
        FTBL.SetDisplayFlagForProp(name, enabled);
#else
    ToggleFlagOnFieldEntity(name, enabled);
    SetDisplayFlagForProp(name, enabled);
#endif
}
#if defined(SHENMUE_EVENT_OVERLAY)
void QF00FloorChanged(Vector3 *position, unsigned int floor)
#else
void QF00FloorChanged(Vector3 *position, std::uint32_t floor)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    Vector3 lower;
#endif
    UpdateAreaElevatorBindings(position, floor);
    SetQF00FloorModels(floor);
#if defined(SHENMUE_EVENT_OVERLAY)
    lower = *position;
    lower.y -= 3.6f;
    FTBL.SetPropSlotTransform(15, &lower, 0);
    if (floor - 1 < 9 || floor - 14 < 26) {
        FTBL.EV_SetMapLightingPlacementEnabled(1, 1);
        FTBL.EV_SetMapLightingPlacementEnabled(15, 1);
        FTBL.SetObjectFlagByIndex(3, 0);
        FTBL.flddSetPointFlagOnGrid(SHEN_NAME4('0', '0', '0', '0'), 1);
        FTBL.flddSetPointFlagOnGrid(SHEN_NAME4('Q', 'F', '0', 'X'), 1);
        FTBL.flddSetPointFlagOnGrid(SHEN_NAME4('Q', 'F', '0', 'Z'), 0);
        FTBL.SetMapFieldDepthSlotEnabled(1, 1);
        SetQF00FloorModel(SHEN_NAME4('R', '1', '1', '0'), 1);
        SetQF00FloorModel(SHEN_NAME4('R', '1', '0', '9'), 1);
        SetQF00FloorModel(SHEN_NAME4('R', '1', '2', '4'), 1);
        SetQF00FloorModel(SHEN_NAME4('R', '1', '4', '0'), 0);
    } else if (floor - 10 < 4) {
        FTBL.EV_SetMapLightingPlacementEnabled(1, 0);
        if (floor == 10)
            FTBL.EV_SetMapLightingPlacementEnabled(15, 1);
        else
            FTBL.EV_SetMapLightingPlacementEnabled(15, 0);
        FTBL.SetObjectFlagByIndex(3, 1);
        FTBL.flddSetPointFlagOnGrid(SHEN_NAME4('0', '0', '0', '0'), 1);
        FTBL.flddSetPointFlagOnGrid(SHEN_NAME4('Q', 'F', '0', 'X'), 0);
        FTBL.flddSetPointFlagOnGrid(SHEN_NAME4('Q', 'F', '0', 'Z'), 1);
        FTBL.SetMapFieldDepthSlotEnabled(0, 1);
        SetQF00FloorModel(SHEN_NAME4('R', '1', '1', '0'), 0);
        SetQF00FloorModel(SHEN_NAME4('R', '1', '0', '9'), 0);
        SetQF00FloorModel(SHEN_NAME4('R', '1', '2', '4'), 1);
        SetQF00FloorModel(SHEN_NAME4('R', '1', '4', '0'), 0);
#else
    Vector3 lower = *position;
    lower.y += -3.5999999046325684f;
    SetMapLightingPlacementPosition(&lower, 15);
    SetMapLightingPlacementRotation(0, 15);
    std::int32_t enabled;
    if (floor - 1 <= 8 || floor - 14 <= 25) {
        SetMapLightingPlacementEnabled(1, 1);
        SetMapLightingPlacementEnabled(1, 15);
        EV_SetObjectFlagByIndex(3, 0);
        flddSetPointFlagOnGrid(SHEN_NAME(0000), 1);
        flddSetPointFlagOnGrid(SHEN_NAME(QF0X), 1);
        flddSetPointFlagOnGrid(SHEN_NAME(QF0Z), 0);
        SetMapFieldDepthSlotEnabled(1, 1);
        ToggleFlagOnFieldEntity(SHEN_NAME(R110), 1);
        SetDoorSubjectEnabled(SHEN_NAME(R110), 1);
        ToggleFlagOnFieldEntity(SHEN_NAME(R109), 1);
        enabled = 1;
    } else {
        if (floor - 10 > 3)
            return;
        SetMapLightingPlacementEnabled(0, 1);
        SetMapLightingPlacementEnabled(floor == 10, 15);
        EV_SetObjectFlagByIndex(3, 1);
        flddSetPointFlagOnGrid(SHEN_NAME(0000), 1);
        flddSetPointFlagOnGrid(SHEN_NAME(QF0X), 0);
        flddSetPointFlagOnGrid(SHEN_NAME(QF0Z), 1);
        SetMapFieldDepthSlotEnabled(0, 1);
        ToggleFlagOnFieldEntity(SHEN_NAME(R110), 0);
        SetDoorSubjectEnabled(SHEN_NAME(R110), 0);
        ToggleFlagOnFieldEntity(SHEN_NAME(R109), 0);
        enabled = 0;
#endif
    }
#if !defined(SHENMUE_EVENT_OVERLAY)
    SetDoorSubjectEnabled(SHEN_NAME(R109), enabled);
    ToggleFlagOnFieldEntity(SHEN_NAME(R124), 1);
    SetDoorSubjectEnabled(SHEN_NAME(R124), 1);
    ToggleFlagOnFieldEntity(SHEN_NAME(R140), 0);
    SetDoorSubjectEnabled(SHEN_NAME(R140), 0);
#endif
}
#if !defined(SHENMUE_EVENT_OVERLAY)
const QronFloorDescriptor floorDescriptor{QF00FloorChanged, floorProps};
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void SetQF00FloorModels(unsigned int floor)
#else
void SetQF00FloorModels(std::uint32_t floor)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    int index;
    if (floor - 1 < 40) {
        for (index = 0; index < 6; index++) {
            int n = index + 16;
            int ones = n % 10 + 48;
            int tens = n / 10 + 48;
            SetQF00FloorModel((((unsigned int)ones << 24) | ((unsigned char)tens << 16) | 0x3046), firstMasks[index + (40 - floor) * 6]);
        }
        for (index = 0; index < 24; index++) {
            int n = index + 23;
            int ones = n % 10 + 48;
            int tens = n / 10 + 48;
            SetQF00FloorModel((((unsigned int)ones << 24) | ((unsigned char)tens << 16) | 0x3046), secondMasks[index + (40 - floor) * 24]);
        }
        if (floor == 5) {
            SetQF00FloorModel(SHEN_NAME4('F', '0', '7', '5'), 1);
            SetQF00FloorModel(SHEN_NAME4('F', '0', '7', '6'), 1);
            SetQF00FloorModel(SHEN_NAME4('F', '0', '7', '7'), 1);
        } else {
            SetQF00FloorModel(SHEN_NAME4('F', '0', '7', '5'), 0);
            SetQF00FloorModel(SHEN_NAME4('F', '0', '7', '6'), 0);
            SetQF00FloorModel(SHEN_NAME4('F', '0', '7', '7'), 0);
        }
        if (floor == 7) {
            SetQF00FloorModel(SHEN_NAME4('F', '0', '6', '0'), 1);
            SetQF00FloorModel(SHEN_NAME4('F', '0', '6', '1'), 1);
        } else {
            SetQF00FloorModel(SHEN_NAME4('F', '0', '6', '0'), 0);
            SetQF00FloorModel(SHEN_NAME4('F', '0', '6', '1'), 0);
        }
        if (floor != 17)
            SetQF00FloorModel(SHEN_NAME4('F', '0', '7', '8'), 1);
        else
            SetQF00FloorModel(SHEN_NAME4('F', '0', '7', '8'), 0);
        if (floor == 18)
            SetQF00FloorModel(SHEN_NAME4('F', '0', '8', '0'), 1);
        else
            SetQF00FloorModel(SHEN_NAME4('F', '0', '8', '0'), 0);
        if (floor - 7 < 2) {
            FTBL.EV_AT_SetPos(SHEN_NAME4('F', 'B', 'X', '1'), 0x78000000, &floorSevenPosition0);
            FTBL.EV_AT_SetPos(SHEN_NAME4('F', 'B', 'X', '2'), 0x78000000, &floorSevenPosition1);
            FTBL.EV_AT_SetPos(SHEN_NAME4('F', 'B', 'X', '3'), 0x78000000, &floorSevenPosition2);
            FTBL.EV_AT_SetPos(SHEN_NAME4('F', 'B', 'X', '4'), 0x78000000, &floorSevenPosition3);
            FTBL.EV_AT_SetPos(SHEN_NAME4('D', 'R', 'M', '1'), 0x78000000, &floorSevenPosition4);
            FTBL.EV_AT_SetPos(SHEN_NAME4('D', 'R', 'M', '2'), 0x78000000, &floorSevenPosition5);
            FTBL.EV_AT_SetPos(SHEN_NAME4('F', 'B', 'X', '5'), 0x78000000, &floorSevenPosition6);
            FTBL.EV_AT_SetPos(SHEN_NAME4('F', 'B', 'X', '6'), 0x78000000, &floorSevenPosition7);
            FTBL.EV_AT_SetPos(SHEN_NAME4('F', 'B', 'X', '7'), 0x78000000, &floorSevenPosition8);
            FTBL.EV_AT_SetPos(SHEN_NAME4('F', 'B', 'X', '8'), 0x78000000, &floorSevenPosition9);
            FTBL.EV_AT_SetPos(SHEN_NAME4('D', 'R', 'M', '3'), 0x78000000, &floorSevenPosition10);
            FTBL.EV_AT_SetPos(SHEN_NAME4('D', 'R', 'M', '4'), 0x78000000, &floorSevenPosition11);
            FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(SHEN_NAME4('F', 'B', 'X', '1')), 0);
            FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(SHEN_NAME4('F', 'B', 'X', '2')), 0);
            FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(SHEN_NAME4('F', 'B', 'X', '3')), 0);
            FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(SHEN_NAME4('F', 'B', 'X', '4')), 0);
            FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(SHEN_NAME4('F', 'B', 'X', '5')), 0);
            FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(SHEN_NAME4('F', 'B', 'X', '6')), 0);
            FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(SHEN_NAME4('F', 'B', 'X', '7')), 0);
            FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(SHEN_NAME4('F', 'B', 'X', '8')), 0);
            FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(SHEN_NAME4('D', 'R', 'M', '1')), 0);
            FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(SHEN_NAME4('D', 'R', 'M', '2')), 0);
            FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(SHEN_NAME4('D', 'R', 'M', '3')), 0);
            FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(SHEN_NAME4('D', 'R', 'M', '4')), 0);
            FTBL.EV_EnableCharacterDisplay(SHEN_NAME4('F', 'B', 'X', '1'));
            FTBL.EV_EnableCharacterDisplay(SHEN_NAME4('F', 'B', 'X', '2'));
            FTBL.EV_EnableCharacterDisplay(SHEN_NAME4('F', 'B', 'X', '3'));
            FTBL.EV_EnableCharacterDisplay(SHEN_NAME4('F', 'B', 'X', '4'));
            FTBL.EV_EnableCharacterDisplay(SHEN_NAME4('D', 'R', 'M', '1'));
            FTBL.EV_EnableCharacterDisplay(SHEN_NAME4('D', 'R', 'M', '2'));
            FTBL.EV_EnableCharacterDisplay(SHEN_NAME4('F', 'B', 'X', '5'));
            FTBL.EV_EnableCharacterDisplay(SHEN_NAME4('F', 'B', 'X', '6'));
            FTBL.EV_EnableCharacterDisplay(SHEN_NAME4('F', 'B', 'X', '7'));
            FTBL.EV_EnableCharacterDisplay(SHEN_NAME4('F', 'B', 'X', '8'));
            FTBL.EV_EnableCharacterDisplay(SHEN_NAME4('D', 'R', 'M', '3'));
            FTBL.EV_EnableCharacterDisplay(SHEN_NAME4('D', 'R', 'M', '4'));
        } else {
            FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('F', 'B', 'X', '1'));
            FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('F', 'B', 'X', '2'));
            FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('F', 'B', 'X', '3'));
            FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('F', 'B', 'X', '4'));
            FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('D', 'R', 'M', '1'));
            FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('D', 'R', 'M', '2'));
            FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('F', 'B', 'X', '5'));
            FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('F', 'B', 'X', '6'));
            FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('F', 'B', 'X', '7'));
            FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('F', 'B', 'X', '8'));
            FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('D', 'R', 'M', '3'));
            FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('D', 'R', 'M', '4'));
        }
#else
    if (floor - 1 > 39)
        return;
    const std::uint8_t *first = firstMasks + (40 - floor) * 6;
    for (std::int32_t index = 16; index != 22; ++index)
        SetQF00FloorModel(shen_name{make_shen_name('F', '0', static_cast<char>('0' + index / 10), static_cast<char>('0' + index % 10))}, first[index - 16]);
    const std::uint8_t *second = secondMasks + (40 - floor) * 24;
    for (std::int32_t index = 23; index != 47; ++index)
        SetQF00FloorModel(shen_name{make_shen_name('F', '0', static_cast<char>('0' + index / 10), static_cast<char>('0' + index % 10))}, second[index - 23]);
    SetQF00FloorModel(SHEN_NAME(F075), floor == 5);
    SetQF00FloorModel(SHEN_NAME(F076), floor == 5);
    SetQF00FloorModel(SHEN_NAME(F077), floor == 5);
    SetQF00FloorModel(SHEN_NAME(F006), floor == 7);
    SetQF00FloorModel(SHEN_NAME(F016), floor == 7);
    SetQF00FloorModel(SHEN_NAME(F078), floor != 17);
    SetQF00FloorModel(SHEN_NAME(F080), floor == 18);
    if (floor - 7 > 1) {
        for (shen_name name : floorSevenCharacters)
            DisableScenarioCharacterDisplay(name);
        return;
#endif
    }
#if !defined(SHENMUE_EVENT_OVERLAY)
    for (std::size_t index = 0; index != 12; ++index)
        EV_AT_SetPos(floorSevenCharacters[index], EventTransformFlags::World | EventTransformFlags::AllAxes, *floorSevenPositionPointers[index]);
    constexpr std::size_t pluralOrder[]{0, 1, 2, 3, 6, 7, 8, 9, 4, 5, 10, 11};
    for (std::size_t index : pluralOrder)
        SetPluralControlFor(ctrlGetCharaByName(floorSevenCharacters[index]), 0);
    for (shen_name name : floorSevenCharacters)
        EnableScenarioCharacterDisplay(name);
#endif
}
#if defined(SHENMUE_EVENT_OVERLAY)
void UpdateQF00Media(int force)
#else
void UpdateQF00Media(std::int32_t force)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    struct {
        int first, second;
    } first, second;
    int active;
    while ((active = FTBL.drGetCurrentAuthorId() == SHEN_NAME4('Q', 'F', 'I', 'X')), force || (!FTBL.plymIsSearchBlocked() && (active ^ qfixActive))) {
        if (active) {
            do {
                first.first = 1;
                first.second = 0;
                FTBL.camCtrlUtil(17, (int)&first);
            } while (0);
            FTBL.EV_LoadCutsceneFromCurrentScene("QFIX");
            FTBL.EV_LoadAudio("QFIX_000", 0);
        } else {
            do {
                second.first = 0;
                second.second = 0;
                FTBL.camCtrlUtil(17, (int)&second);
            } while (0);
            FTBL.EV_EnableCharacterDisplay(SHEN_NAME4('R', 'Y', 'O', '_'));
            FTBL.EV_LoadCutsceneFromCurrentScene("QF00");
            FTBL.EV_LoadAudio("QF00_000", 0);
        }
        qfixActive = active;
        break;
#else
    const std::int32_t active = GetCurrentAuthorId().name == SHEN_NAME(QFIX);
    if (!force && (plymIsSearchBlocked() || !(active ^ qfixActive)))
        return;
    CameraUtilityParameters parameters{.first = static_cast<std::uint32_t>(active), .second = 0};
    camCtrlUtil(CameraUtilityMode::ForceSearchCam, reinterpret_cast<std::intptr_t>(&parameters));
    if (active) {
        FTBL.EV_LoadCutsceneFromCurrentScene("QFIX");
        FTBL.EV_LoadAudio("QFIX_000", 0);
    } else {
        EnableScenarioCharacterDisplay(SHEN_NAME(RYO_));
        FTBL.EV_LoadCutsceneFromCurrentScene("QF00");
        FTBL.EV_LoadAudio("QF00_000", 0);
#endif
    }
#if !defined(SHENMUE_EVENT_OVERLAY)
    qfixActive = active;
#endif
}
#if !defined(SHENMUE_EVENT_OVERLAY)
} // namespace
void AreaQF00Init() {
    qfixActive = 0;
}

void AreaQF00Cleanup(std::int32_t, std::uint32_t) {
    ApplyQF00Lighting();
}
const GameplayAreaDefinition areaQF00GameplayDefinition{SHEN_NAME(QF00), 0, AreaQF00Init, AreaQF00Main, AreaQF00Cleanup};
} // namespace shenmue::s2::areas

#endif
