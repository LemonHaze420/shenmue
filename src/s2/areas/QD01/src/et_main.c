#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/areas/common/et_street_watch.h"
#include "s2/events/event_magic_room.h"
static MagicRoomDescriptor roomDescriptors[] = {
    {{{172.10000610351562f, 86.4000015258789f}, {172.10000610351562f, 81.0f}, {162.89999389648438f, 81.0f}, {162.89999389648438f, 86.4000015258789f}},
        {166.5f, 83.69999694824219f}, {5.400000095367432f, 7.199999809265137f}, 16385, 0, 0},
    {{{172.10000610351562f, 81.0f}, {172.10000610351562f, 75.5999984741211f}, {162.89999389648438f, 75.5999984741211f}, {162.89999389648438f, 81.0f}},
        {166.5f, 78.30000305175781f}, {5.400000095367432f, 7.199999809265137f}, 16385, 0, 0},
    {{{171.6999969482422f, 75.5999984741211f}, {171.6999969482422f, 81.0f}, {180.89999389648438f, 81.0f}, {180.89999389648438f, 75.5999984741211f}},
        {177.3000030517578f, 78.30000305175781f}, {5.400000095367432f, 7.199999809265137f}, 49151, 0, 0},
    {{{171.6999969482422f, 81.0f}, {171.6999969482422f, 86.4000015258789f}, {180.89999389648438f, 86.4000015258789f}, {180.89999389648438f, 81.0f}},
        {177.3000030517578f, 83.69999694824219f}, {5.400000095367432f, 7.199999809265137f}, 49151, 0, 0},
};
static MagicRoomFloorGroup roomGroups[] = {
    {4, 63, {100.0f, 103.30000305175781f}, roomDescriptors},
    {0, 0, {0.0f, 0.0f}, 0},
};
int areaQD01Reserved;
void AreaCleanup(int night);
void LoadAreaSceneSound(int night);
void MainCallback(void *data);
void AreaMain(unsigned int parameters) {
    EventDateTime date;
    FTBL.SetMapControlStatusFlag(0, 0);
    FTBL.GetCurrentDateTime((DateTime *)&date);
    if (FTBL.EV_GetShenmueFlag(255))
        AreaCleanup(1);
    else
        AreaCleanup(0);
    QueueStreetWatch(parameters);
    FTBL.HLib_EnqueueTaskWithoutParameter(MainCallback, 4, 11, TASK_EVNT);
    FTBL.MagicRoom_Enqueue_1("scene/03/stream", "ROOM.afs", roomGroups, 0xd000);
}
void AreaCleanup(int night) {
    FTBL.EV_SetWeatherInstruction(12, 0);
    FTBL.EV_SetWeatherInstruction(0x780, 0);
    FTBL.SetMapModelDataDefaultVertexShader();
    FTBL.EV_lightLoad(LIGHT_DEFAULT_DEFINITION);
    FTBL.PushGlobalLightingProgram();
    FTBL.CheckIsArgEquZero(1, 1);
    FTBL.SetAreaFogParams();
    LoadAreaSceneSound(night);
    FTBL.SetDefaultVSByIndex(5);
    FTBL.AssignLightParams(1, 5);
}
void LoadAreaSceneSound(int night) {
}
void MainCallback(void *data) {
}

#endif
