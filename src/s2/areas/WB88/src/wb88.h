#ifndef SHENMUE_S2_AREAS_WB88_SRC_WB88_H
#define SHENMUE_S2_AREAS_WB88_SRC_WB88_H
#include "s2/event_queued_dc.h"
#include "s2/event_debug_dc.h"
#include "s2/event_utility_dc.h"
typedef struct Wb88LeafWork {
    Vector3 position, direction;
    Vector3i rotation;
    int phase, step, accumulated, limit, reserved34, inside, state, delay, blur;
    float alpha;
} Wb88LeafWork;
typedef struct Wb88Work {
    HLibTask *self;
    char reserved04[12];
    Wb88LeafWork leaves[20];
    int reserved600, selected, round, caughtChain, duckTokens, duckCaught, alphaMode;
    HLibTask *moveTask;
    Vector3 delta;
    unsigned int reserved62c;
    char reserved630[8];
    int approach, entry, replay;
    float caughtHeight;
    int scene, authorFlags, currentAuthorFrame;
    unsigned int authorEffectHandle;
    HLibTaskCallback returnCallback;
    int showHelp, remainingFrames;
} Wb88Work;
extern Wb88Work wb88Work;
void Wb88AuthorMain(void *data);
void Wb88Auto5(void *data);
void Wb88SetCameraZoom(int mode);
int Wb88GetCameraZoom(void);
int Wb88GetZoomPercent(void);
void Wb88Exit(void *data);
void Wb88MainInit(void *data);
void Wb88Opening(void *data);
void Wb88MainLoop(void *data);
void Wb88CameraInitialize(void *data);
void Wb88AuthorStart(void);
void Wb88AuthorReturn(void);
void Wb88SkipOpening(void);
int Wb88PlayReplay(int index);
struct DateTime {
    signed char year, month, day;
    unsigned char week;
    signed char hour, minute, second;
    unsigned char retained;
    unsigned short flags;
};
extern shen_name wb88LeafNames[20], wb88Characters[], wb88Authors[5];
extern int wb88NoVisible, wb88VisibleState, wb88ZoomDelay;
void Wb88MoveLeaves(void *data);
void Wb88SetupRyo(void);
void Wb88SetupLeaf(int index);
void Wb88HideHelp(void *data);
void Wb88BeginAuthor(int scene, HLibTaskCallback callback);
void Wb88AbortEvent(void *data);
void Wb88MainInit2(void *data);
void Wb88Author0(void *data);
void Wb88Author1(void *data);
void Wb88Author2(void *data);
void Wb88Author3(void *data);
void Wb88Author4(void *data);
extern short wb88SavedWeather;
void Wb88PrepareAuthorCharacter(shen_name character);
void Wb88RestoreAuthorCharacter(shen_name character);
void Wb88PrepareAuthorProp(shen_name character);
void Wb88RestoreAuthorProp(shen_name character);
void Wb88HideAuthorSubjects(void);
void Wb88RestoreAuthorSubjects(int includeFourth);
void Wb88CreateAuthorLeaves(unsigned int *effect);
extern int wb88PreviousZoom, wb88ZoomPercent;
extern int wb88HandPoseCommands[52][19][3];
void Wb88PreExit2(void *data);
void Wb88InspectLeaf(int index);
void Wb88Exit2(void *data);
void Wb88SetCameraOffset(float x, float y);
int Wb88CameraControl(int mode);
void Wb88StartReplay(int replay);
enum {
#if defined(SHENMUE_TARGET_S2_DC_EU)
    WB88_EXIT_PRACTICE_ICON = 34,
    WB88_CANCEL_DUCK_ICON = 24
#else
    WB88_EXIT_PRACTICE_ICON = 153,
    WB88_CANCEL_DUCK_ICON = 154
#endif
};
typedef struct Wb88ReplayShot {
    unsigned animation;
    int next, camera;
    float begin, end;
} Wb88ReplayShot;
typedef struct Wb88Attachment {
    Vector3 position;
    Vector3i rotation;
} Wb88Attachment;
#define RYO SHEN_NAME4('R', 'Y', 'O', '_')
void Wb88UpdateZoom(void);
void Wb88StartCatch(void);
void Wb88PreExit(void *data);
int Wb88CheckEnd(void);
void Wb88InspectLeaves(void);
void Wb88UpdateBlur(void);
extern Vector3 wb88LeafOrigin;
extern Vector3i wb88LeafRotation;
#define RYO SHEN_NAME4('R', 'Y', 'O', '_')
#define RUDE SHEN_NAME4('R', 'U', 'D', 'E')
extern int wb88Misses;
int Wb88FindHit(Vector3 *point);
void Wb88StartReplay(int replay);
void Wb88AimHand(int hit, Vector3 *position);
void Wb88MissLoop(void *data);
void Wb88CatchLoop(void *data);
void Wb88Replay0(void *data);
void Wb88Replay6(void *data);
#define RYO SHEN_NAME4('R', 'Y', 'O', '_')
#define RUDE SHEN_NAME4('R', 'U', 'D', 'E')
#define DUCK SHEN_NAME4('D', 'U', 'C', 'K')
#define DUMMY SHEN_NAME4('D', 'U', 'M', 'Y')
extern Wb88ReplayShot wb88Shots[8];
extern Wb88Attachment wb88Attachments[20];
void Wb88Replay(void *data);
void Wb88AuthorCheck(void *data);
void Wb88Auto1(void *data);
void Wb88Auto2(void *data);
void Wb88Auto3(void *data);
void Wb88Auto4(void *data);
void Wb88Auto7(void *data);
#define RYO SHEN_NAME4('R', 'Y', 'O', '_')
#define RUDE SHEN_NAME4('R', 'U', 'D', 'E')
#define DUMMY SHEN_NAME4('D', 'U', 'M', 'Y')
extern Wb88ReplayShot wb88Shots[8];
void Wb88GoodVoice(unsigned replay);
void Wb88BadVoice(int replay);
#define RYO SHEN_NAME4('R', 'Y', 'O', '_')
#define DUCK SHEN_NAME4('D', 'U', 'C', 'K')
#define DUMMY SHEN_NAME4('D', 'U', 'M', 'Y')
void Wb88Auto2(void *data);
void Wb88Auto6(void *data);
void Wb88Auto7(void *data);
void Wb88Auto5A(void *data);
extern float wb88DuckFallVelocity, wb88DuckFallAcceleration;
#define RYO SHEN_NAME4('R', 'Y', 'O', '_')
#define RUDE SHEN_NAME4('R', 'U', 'D', 'E')
#define DUMMY SHEN_NAME4('D', 'U', 'M', 'Y')
void Wb88CameraUpdate(void);
#define RUDE SHEN_NAME4('R', 'U', 'D', 'E')
#define RUDE SHEN_NAME4('R', 'U', 'D', 'E')
void Wb88Main(int *source);
void Wb88AbortEvent(void *data);
void Wb88Opening(void *data);
void Wb88MainInit(void *data);
void Wb88HideHelp(void *data);
void Wb88MainInit2(void *data);
void Wb88MainLoop(void *data);
int Wb88CheckEnd(void);
void Wb88UpdateZoom(void);
void Wb88InspectLeaves(void);
void Wb88InspectLeaf(int index);
void Wb88UpdateBlur(void);
void Wb88AimHand(int hit, Vector3 *position);
void Wb88StartCatch(void);
int Wb88FindHit(Vector3 *point);
void Wb88CatchLoop(void *data);
void Wb88Replay0(void *data);
void Wb88MissLoop(void *data);
void Wb88Replay6(void *data);
void Wb88PreExit(void *data);
void Wb88PreExit2(void *data);
void Wb88Exit(void *data);
void Wb88Exit2(void *data);
void Wb88BeginAuthor(int scene, HLibTaskCallback callback);
void Wb88AuthorMain(void *data);
void Wb88AuthorStart(void);
void Wb88Author0(void *data);
void Wb88Author1(void *data);
void Wb88Author2(void *data);
void Wb88Author3(void *data);
void Wb88Author4(void *data);
void Wb88CreateAuthorLeaves(unsigned int *effect);
void Wb88AuthorReturn(void);
void Wb88HideAuthorSubjects(void);
void Wb88RestoreAuthorSubjects(int includeFourth);
void Wb88PrepareAuthorCharacter(shen_name character);
void Wb88RestoreAuthorCharacter(shen_name character);
void Wb88PrepareAuthorProp(shen_name character);
void Wb88RestoreAuthorProp(shen_name character);
void Wb88SetupRyo(void);
void Wb88SkipOpening(void);
void Wb88StartReplay(int replay);
int Wb88PlayReplay(int index);
void Wb88Replay(void *data);
void Wb88AuthorCheck(void *data);
void Wb88Auto1(void *data);
void Wb88Auto2(void *data);
void Wb88Auto3(void *data);
void Wb88Auto4(void *data);
void Wb88Auto5A(void *data);
void Wb88Auto5(void *data);
void Wb88Auto6(void *data);
void Wb88Auto7(void *data);
void Wb88GoodVoice(unsigned replay);
void Wb88BadVoice(int replay);
void Wb88SetupLeaf(int i);
void Wb88MoveLeaves(void *data);
void Wb88AttachCaughtLeaves(void);
void Wb88CameraInitialize(void *camera);
void Wb88CameraUpdate(void);
void Wb88SetCameraOffset(float x, float y);
void Wb88SetCameraZoom(int mode);
int Wb88GetCameraZoom(void);
int Wb88GetZoomPercent(void);
int Wb88CameraControl(int mode);
#endif
