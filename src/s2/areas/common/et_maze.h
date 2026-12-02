#ifndef SHENMUE_S2_AREAS_COMMON_ET_MAZE_H
#define SHENMUE_S2_AREAS_COMMON_ET_MAZE_H

#ifndef SHENMUE_MAZE_EVENT_AREA
#define SHENMUE_MAZE_EVENT_AREA 2
#endif
#if SHENMUE_MAZE_EVENT_AREA == 1
#define MAZE_EVENT_NAME "KMZ1"
#define MAZE_EVENT_COUNT 4
#define MAZE_FOREST_EXIT_INDEX 3
#define MAZE_TIMEOVER_FLAG 1113
#elif SHENMUE_MAZE_EVENT_AREA == 3
#define MAZE_EVENT_NAME "KMZ3"
#define MAZE_EVENT_COUNT 13
#define MAZE_FOREST_EXIT_INDEX 12
#define MAZE_TIMEOVER_FLAG 1109
#elif SHENMUE_MAZE_EVENT_AREA == 4
#define MAZE_EVENT_NAME "KMZ4"
#define MAZE_EVENT_COUNT 10
#define MAZE_FOREST_EXIT_INDEX 9
#define MAZE_TIMEOVER_FLAG 1111
#else
#define MAZE_EVENT_NAME "KMZ2"
#define MAZE_EVENT_COUNT 1
#define MAZE_FOREST_EXIT_INDEX 0
#define MAZE_TIMEOVER_FLAG 1108
#endif

#include "s2/event_queued_dc.h"
#include "s2/event_utility_dc.h"
#define RYO SHEN_NAME4('R', 'Y', 'O', '_')
#define SIN SHEN_NAME4('S', 'I', 'N', '_')
#define TASK_BOMB SHEN_NAME4('b', 'o', 'm', 'S')
#define TASK_NAVI SHEN_NAME4('n', 'a', 'v', '!')
typedef struct MazeEventParameters {
    int state;
    Vector3 position;
    unsigned int yaw;
} MazeEventParameters;
typedef struct MazeAreaEvent {
    int marker;
    float radius;
    int flag;
    void (*setup)(void);
    HLibTaskCallback callback;
} MazeAreaEvent;
extern MazeEventParameters parameters;
typedef struct MazeEventControl {
    int forceEvent;
#if SHENMUE_MAZE_EVENT_AREA == 1
    int debugEnabled;
#elif SHENMUE_MAZE_EVENT_AREA == 3 || SHENMUE_MAZE_EVENT_AREA == 4
    int reserved04;
#else
    int reserved04[2];
#endif
} MazeEventControl;
extern MazeEventControl mazeEventControl;
#if SHENMUE_MAZE_EVENT_AREA != 2
extern shen_name characters[];
#else
extern const shen_name characters[];
#endif
void UpdatePlayerFlags(void);
int TryChangePosition(void);
void ChangePositionCallback(void *data);
void CompanionPatchCallback(void *data);
void AssignMazeEvent(int state, float x, float y, float z, unsigned int yaw, int unit);
void IntroSetupCallback(void *data);
void IntroExitCallback(void *data);
void FollowSetupCallback(void *data);
void FollowExitCallback(void *data);
void CollapseSetupCallback(void *data);
void CollapseExitCallback(void *data);
void LeaveForestCallback(void *data);
void StartMazeEvents(const int *resume);
void NavigationCallback(void *data);
void EventBombCallback(void *data);
int CheckAreaEvent(void);
void RestoreActor(shen_name character, Vector3 *position, const Vector3i *rotation);
void RestorePlayerControl(void);
void AssignEventParameters(int state, float x, float y, float z, unsigned int yaw);
int CheckTimeOver(void);
void TimeOverLockcheckCallback(void *data);
void TimeOverSetupCallback(void *data);
void TimeOverExitCallback(void *data);
void TimeOverTo552ECallback(void *data);
void TimeOverToForest4Callback(void *data);
void AfterQteSetupCallback(void *data);
void AfterQteExitCallback(void *data);
void EnterForest3Callback(void *data);
extern MazeAreaEvent areaEvents[];
void StartCallback(void *data);
void StartWaitCallback(void *data);
void AdmitRiverLeftCallback(void);
void AdmitRiverRightCallback(void);
void AdmitCollapseCallback(void);
void RestartAtMorningCallback(void *data);
void BranchSetupCallback(void *data);
void BranchChoiceCallback(void *data);
void BranchExitCallback(void *data);
void BranchExit2Callback(void *data);
void FlowerSetupCallback(void *data);
void FlowerExitCallback(void *data);
void SpiderRightSetupCallback(void *data);
void SpiderLeftSetupCallback(void *data);
void SpiderExitCallback(void *data);
void CollapseAfterAuthorCallback(void *data);
void SpringBranchSetupCallback(void *data);
void SpringBranchExitCallback(void *data);
void SpringSetupCallback(void *data);
void SpringExitCallback(void *data);
void CheckCollapseCallback(void *data);
void SpringCollapseSetupCallback(void *data);
void SpringContinueSetupCallback(void *data);
void Herb1SetupCallback(void *data);
void Herb1ExitCallback(void *data);
void Herb2SetupCallback(void *data);
void Herb2ExitCallback(void *data);
void EnterForest6Callback(void *data);
extern unsigned int areaFlags;

#if SHENMUE_MAZE_EVENT_AREA == 4
void StartSetupCallback(void *data);
void StartExitCallback(void *data);
void Branch1SetupCallback(void *data);
void Branch1ChoiceCallback(void *data);
void Branch1ExitCallback(void *data);
void Branch1Exit2Callback(void *data);
void DandelionInitCallback(void *data);
void DandelionLoopCallback(void *data);
void DandelionWakeCallback(void *data);
void DandelionSetupCallback(void *data);
void DandelionExitCallback(void *data);
void DandelionKillCallback(void *data);
void CottonLeftSetupCallback(void *data);
void CottonRightSetupCallback(void *data);
void CottonExitCallback(void *data);
void Branch2SetupCallback(void *data);
void Branch2ChoiceCallback(void *data);
void Branch2ExitCallback(void *data);
void Branch2Exit2Callback(void *data);
void WaterfallSetupCallback(void *data);
void WaterfallExitCallback(void *data);
void LastAuthorRouteSetupCallback(void *data);
void LastAuthorSetupCallback(void *data);
void LastAuthorExitCallback(void *data);
void FinishLastAuthorCallback(void);
typedef struct DandelionParticle {
    Vector3 position;
    Vector3i rotation;
    Vector3 velocity;
    int reserved36, rotationIncrement, reserved44;
    Vector3 acceleration;
    int field60, reserved64, angleZ, angleX, angleY, state;
} DandelionParticle;
#endif

#endif
