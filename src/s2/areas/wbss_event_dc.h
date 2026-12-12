#include "s2/events/event_dc.h"
#include "s2/event_queued_dc.h"
#include "s2/event_debug_dc.h"
#include "s2/sk_event_dc.h"
#include "s2/sap_event.hpp"
#define WBSS_RYO SHEN_NAME4('R', 'Y', 'O', '_')
#define WBSS_CLOTH SHEN_NAME4('a', '1', '4', '8')
#define WBSS_EVNT SHEN_NAME4('E', 'V', 'N', 'T')
typedef struct WbssWork {
    unsigned char finished;
    signed char kind;
    unsigned short retained02;
    int state, retained08, phase, frame;
    unsigned int smoke;
    unsigned char retained18[0x18];
    Vector3 step;
    short yawStep;
    unsigned char retained3e[6];
    int area;
    unsigned int line, retained4c;
} WbssWork;
typedef char WbssWorkSize[(sizeof(WbssWork) == 0x50) ? 1 : -1];
typedef struct WbssWallRecord {
    signed char column, row;
    int yaw, kind;
    shen_name character;
    short flag;
} WbssWallRecord;
typedef char WbssWallRecordSize[(sizeof(WbssWallRecord) == 20) ? 1 : -1];
void WbssMain(unsigned int entry);
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
void WbssPrepareWalls(void);
#else
void WbssPrepareWalls(int mode);
#endif
void WbssRandomizeWall(int index);
void WbssScenarioInit(void *data);
void WbssScenario(void *data);
void WbssBeginWipe(WbssWork *work);
void WbssFinishWipe(WbssWork *work);
void StartWarehouseLockonSequence(void);
void WarehouseLockonFirst(void *data);
void WarehouseLockonSecond(void *data);
void WbssPrepareCloth(void);
void WB01ResetFire(void);
void WB01UpdateFire(void);
void WbssAnimatedCloth(void *data);
void WbssCleanup(void);
void WbssRecordStory(int value);
void WbssSetPhase(WbssWork *work, int state);
void WB01ControllerDebug(void);
void WbssExitToWarehouse(void *data);
void WbssQueueDoor(unsigned int *timeline);
void WbssDoor(void *data);
void WbssSetWipeMode(int mode);
int WbssFindWallCell(int column, int row);
void WbssFace(void *data);
void WbssSuccessFirst(void *data);
void WbssSuccessSecond(void *data);
void WbssStartExitAuthor(void *data);
void WbssReturnToWarehouse(void *data);
extern HLibTask *wbssDoorTask;
typedef struct WbssModeState {
    int mode, ticks;
} WbssModeState;
#if WBSS_NATIVE_CORE
static WbssModeState wbssMode;
static int wbssDoorTicks, wbssDoorYaw, wbssDoorYawStep, wbssDoorIndex;
static unsigned int *wbssDoorTimeline;
static int wbssMotionIndex, wbssMotionTicks;
#else
extern int wbssDoorTicks, wbssDoorYaw, wbssDoorYawStep, wbssDoorIndex;
extern unsigned int *wbssDoorTimeline;
extern WbssModeState wbssMode;
#endif
extern WbssWallRecord wbssWalls[];
extern shen_name wbssExitCharacters[], wbssExitAuthors[];
extern const int areaLoopHandPoses[52][57];
extern unsigned int wbssRightHand[57], wbssSmoke;
typedef struct WbssScaleRecord {
    shen_name character;
    float scale;
} WbssScaleRecord;
extern WbssScaleRecord wbssScales[];
extern int fireFrame;
#if WBSS_NATIVE_LOCKON
static int warehouseLockonTicks;
#else
extern int warehouseLockonTicks;
#endif
extern unsigned int wbssMainScript[], wbssDoorStart[], wbssDoorEnd[], wbssDoorOpen[];
extern unsigned int wbssWipeScript[];

typedef struct WbssWallSelection {
    signed char area;
    unsigned char kind, previouslyWiped;
    float alpha;
} WbssWallSelection;
extern WbssWallSelection wbssSelection;
#define wbssSelectedArea wbssSelection.area
#define wbssSelectedKind wbssSelection.kind
#define wbssPreviouslyWiped wbssSelection.previouslyWiped
#define wbssWallAlpha wbssSelection.alpha
void WbssStartWipeScript(WbssWork *work);
void WbssConfigureWipeSmoke(WbssWork *work);
void WbssApplyPlayerStep(WbssWork *work);
void WbssAddWallAlpha(void *data);
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
int WbssFindWall(void);
#else
int WbssFindWall(const Vector3 *position);
#endif
int WbssAdvanceWipeMotion(void);
typedef struct WbssMotionTiming {
    int frame, direction;
} WbssMotionTiming;
extern WbssMotionTiming wbssMotionTimeline[];
#if !WBSS_NATIVE_CORE
extern int wbssMotionIndex, wbssMotionTicks;
#endif
extern signed char wbssMotionLatched, wbssPreviousMotionTick;
extern float wbssMotionFrame;
extern Vector3 wbssPreviousCloth;
extern int wbssClothAngle0, wbssClothAngle1, wbssClothAngle2, wbssClothAngle3;
extern float wbssClothMotion;
extern Vector3 wbssPreviousSmoke;
extern unsigned int wbssVoiceScript[], wbssExitScript[];
extern Vector3 wbssPreviousPlayer;
extern signed char wbssAdmission;
extern int wbssAreaIndex;
void QueueWarehouseScriptLoop(unsigned int *script);
unsigned int GetWarehouseScriptCommand(unsigned int *script);
void SetWarehouseScriptCommand(unsigned int *script, unsigned int command);
void SeekWarehouseScriptLabel(unsigned int *script, unsigned short label);
short GetWarehouseInput(short pad, short button);
int WbssWithinFacing(const Vector3 *origin, float maximumDistance, int yaw, int maximumAngle, const Vector3 *target);

static __inline__ void WbssQueueVoiceScript(WbssWork *work) {
    QueueWarehouseScriptLoop(wbssVoiceScript);
    SeekWarehouseScriptLabel(wbssVoiceScript, work->kind);
}
