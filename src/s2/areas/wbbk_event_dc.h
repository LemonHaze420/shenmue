#ifndef SHENMUE_WBBK_EVENT_DC_H
#define SHENMUE_WBBK_EVENT_DC_H
#include "wb00_books_dc.h"
#include "s2/event_queued_dc.h"
#define BOOK_RYO SHEN_NAME4('R', 'Y', 'O', '_')
#define BOOK_TASK SHEN_NAME4('b', 'o', 'o', 'k')
#define BOOK_SAI SHEN_NAME4('S', 'A', 'I', '_')
typedef struct BookWork {
    signed char complete;
    unsigned char retained00[3];
    int entrySelection;
    signed char state;
    unsigned char retained09[7];
    int phase, frames;
    signed char carryMode, carryPhase, displayMode, variant;
    short desiredCamera, currentCamera;
    short preset;
    short reserved22;
    int idleFrames;
    int animationFrame;
    float carryDistance;
    int retained30;
    float timings[9];
    unsigned char retained58[8];
    int timingIndex;
    unsigned char retained64[328];
    int mirror;
    unsigned char retained1b0[8];
    float segmentFrame;
    float retained1bc[2], carryMinutes, dropMinutes, scaleX, scaleY;
    unsigned char retained1d4[64];
    signed char input, raised;
    signed char difficulty;
    signed char transition;
    signed char pendingQte, retained219;
    short requested, current;
    signed char side, other;
    float frame, radialOffset, previousRootX;
    int maximumFrames, commandIndex, retained234;
    float carryAnchorBlend;
    Vector3 carryAnchor;
    float playerAlpha;
    short playerFace, lastPlayerFace, companionFace, lastCompanionFace;
    short exitTicks, retained256;
} BookWork;

#include "s2/areas/area_loop_dc.h"
#define bookHandCommand ((void *)areaLoopHandPoses[11])
typedef struct BookSearchTarget {
    shen_name actor;
    unsigned flags;
    int reserved;
    Vector3 position;
    float radius;
    short yaw, yawLimit;
} BookSearchTarget;
extern BookSearchTarget bookSearchTargets[];
typedef struct BookCompanionControl {
    unsigned char retained[16];
    int frame;
    short state, side;
} BookCompanionControl;

extern HLibTaskCallback bookCompanionCallbacks[];
typedef struct BookSmokeState {
    unsigned effect, retained[2];
} BookSmokeState;

#define bookSmokeEffect bookSmoke.effect
typedef struct BookAnchors {
    shen_name initialStack, stacks[14], stack, player, camera;
} BookAnchors;
#define bookPlayerAnchor bookAnchors.player
typedef struct BookMotionPreset {
    unsigned short motion, reserved;
    float firstFrame, sideFrame, lastFrame;
    unsigned char category;
    signed char next;
    unsigned char flags, reserved19;
} BookMotionPreset;
typedef struct BookSound {
    int animation, frame, reserved;
} BookSound;
extern BookMotionPreset bookMotionPresets[];
extern BookSound bookSounds[];

#define BOOK_A092 SHEN_NAME4('a', '0', '9', '2')
#define BOOK_BASE SHEN_NAME4('b', 'a', 's', 'e')
#define BOOK_BTBA SHEN_NAME4('B', 'T', 'B', 'A')
#define BOOK_DYNAMIC SHEN_NAME4('D', 'Y', 'N', 'B')
#define BOOK_FIRST SHEN_NAME4('A', 'Z', 'O', 'U')
#define BOOK_KNK SHEN_NAME4('K', 'N', 'K', '_')
#define BOOK_KUN SHEN_NAME4('K', 'U', 'N', '_')
#define BOOK_LOG(action, id) FTBL.DebugLogToFileRemoved(action ":%c%c%c%c\n", id, (id) >> 8, (id) >> 16, (id) >> 24)
#define BOOK_MISSING(actor) FTBL.DebugLogToFileRemoved("Not Exist Chara:%c%c%c%c(book)\n", actor, actor >> 8, actor >> 16, actor >> 24)
#define BOOK_R SHEN_NAME4('R', 'Z', 'O', 'U')
#define BOOK_S SHEN_NAME4('S', 'Z', 'O', 'U')
#define BOOK_SYE SHEN_NAME4('S', 'Y', 'E', '_')
#define BOOK_T SHEN_NAME4('T', 'Z', 'O', 'U')
#define CAMERA(c) EVT_AT_SetCam(c, -1, -1, 6, 0, time)
#define CURRENT PRESET(book.current)
#define DEF definitions[authoredScene]
#define END(name, p, r)                                                                                                                                        \
    FTBL.EV_AT_SetPos(name, 0x38000000, p);                                                                                                                    \
    FTBL.EV_AT_SetAngY_0(name, 0x38000000, r, 0)
#define FOCUS() ((shen_name(*)(int))FTBL.srchGetTargetName)(0)
#define HELD held[shuffled[i]]
#define PLACEMENT bookStacks[bookStackIndex]
#define PLACE_PART(a, i, p, r) FTBL.scenApplyPosOrRotToChildId(a, i + 152, p, r, 0)
#define PRESET(i) bookMotionPresets[i]
#define RANDOM(n) FTBL.shenGetRandomInt32(n)
#define RYO_MOTION FTBL.scenFindMotionwork(BOOK_RYO)
#define SAI_MOTION FTBL.scenFindMotionwork(BOOK_SAI)
#define STACK bookAnchors.stacks[bookStackIndex]
#define VOICE(s, d)                                                                                                                                            \
    EVT_AT_SetVoice(s, time);                                                                                                                                  \
    time += d
#define WIDTH(i) bookTypes[bookStackTypes[bookStackIndex][i]].width
typedef struct BookAuthoredDefinition {
    shen_name scene;
    const char *actors;
    int reserved;
    const char *sound;
    signed char track, flags;
    short other;
} BookAuthoredDefinition;
typedef struct BookCompanionPlacement {
    Vector3 p;
    int yaw;
    Vector3 to;
    int endYaw;
} BookCompanionPlacement;
typedef struct BookDropPlacement {
    Vector3 p;
    Vector3i r;
} BookDropPlacement;
typedef struct BookHeldPlacement {
    Vector3 p;
    shen_name actor;
    unsigned char type;
    unsigned char reserved[3];
} BookHeldPlacement;
typedef struct BookModelType {
    const char *name;
    float width;
} BookModelType;
typedef struct BookPoseKey {
    Vector3 position;
    int yaw;
} BookPoseKey;
typedef struct BookPutGroup {
    signed char group, count;
} BookPutGroup;
typedef struct BookRoundPlacement {
    Vector3 p;
    int yaw;
} BookRoundPlacement;
typedef struct BookSmooth {
    Vector3 from, to;
    int fromAngle[3], toAngle[3];
    shen_name actor;
    int frame, duration, flags;
} BookSmooth;
typedef struct BookStackPlacement {
    Vector3 p;
    float label;
    int yaw;
} BookStackPlacement;
extern BookAuthoredDefinition definitions[];
extern BookCompanionPlacement companionPlacements[];

extern BookHeldPlacement held[];
extern BookModelType bookTypes[];
extern BookPutGroup groups[];
extern BookRoundPlacement rounds[];

extern BookStackPlacement bookStacks[];

extern float bookCarryThresholds[];
extern int authoredScene;
extern int bookItems[];

extern int leftHand[19][3], rightHand[19][3];

extern shen_name putNames[];

extern BookPoseKey *bookInitialCarryTracks[];
void EnterBookArea(shen_name arg);
void BookBurn(void);
void BookStartCallback(void *data);
void SelectBookStoryVariant(void);
void BookScenarioInitializeCallback(void *data);
void SetBookCompanionPose(Vector3 *position, int yaw);
void TransitionBookCompanion(Vector3 *position, int yaw);
void SelectBookCompanionSide(int side);
void BookCompanionChangeSide(void *data);
void BookCompanionIdle(void *data);
void BookCompanionWaitCopy(void *data);
void BookCompanionControlCallback(void *data);
void UpdateBookGame(void *data);
unsigned SampleBookCarryTrack(BookPoseKey *track, Vector3 *p, float frame, int now);
void InitializeBookCarryState(void);
void BookUnusedCallback(void);
void BeginBookCarry(void);
void UpdateBookCarry(void);
int CheckBookCarryQte(void);
void BeginDroppedBooks(void);
void UpdateBookDrop(void);
void FadeInBookScreen(void *data);
Vector3 *SampleBookRoot(int preset, float frame);
int IsBookMotionComplete(short preset);
void UpdateBookCarryLoop(void);
void ResetBookCarryTrack(void);
void PositionBookCarrier(Vector3 *p, int yaw);
void SelectBookCarryInput(void);
int AdvanceBookCarryMotion(void);
void ChangeBookCarryMotion(int preset, signed char transition);
void ResetBookBase(void);
void ChangeBookEventState(int state);
void StartBookAnimation(int frame);
void StartBookCarryQte(int type);
unsigned AdvanceBookQteCommand(void);
void StackBooks(int count);
void CreatePlacedBookStack(int index, float x, float z);
void UpdatePlacedBookStack(int index, int mode);
void HideBookStack(void);
void MoveBookActor(shen_name actor, Vector3 *from, int *fromAngle, Vector3 *to, int *toAngle, int duration, int flags);
void BookSmoothMovementCallback(void *data);
int InterpolateBookAngle(int from, int to, float amount);
float InterpolateBookPosition(float from, float to, float amount);
void CopyBookPlayerAnchor(shen_name actor);
void SetBookPlayerCamera(int camera);
void CleanupBookWork(void);
void CreateBookSmoke(void);
void BookSmokeStartCallback(void *data);
void QueueBookSmoke(Vector3 *position, float amount, int frames);
void BookQteLoadingBusyNullsub(void);
int CheckBookTimeLimit(void);
int IsBookTargetFacing(Vector3 *position, float distance, int yaw, int range, Vector3 *target);
void BookFadeCallback(void *data);
void PrepareBookAuthoredActor(shen_name actor);
void HideBookActor(shen_name actor);
void StartBookCarryMotion(void);
void SetBookPlayerSpeed(float speed);
void ResetBookMotionLayers(void);
void BookLeaveShelf(void);
void UpdateBookCompanionPosition(void);
void PositionBookBase(void);
void BookPickupCameraCallback(void *data);
void BookPickUpStack(void);
void ResetBookRound(void);
void FinishBookRound(void);
void BookIntroduction(void);
void BookIdleInput(void);
void BookPlayerAlphaCallback(void *data);
void SetBookActorPose(shen_name actor, Vector3 *position, int yaw);
void PlaceBookActor(shen_name actor, float x, float y, float z, int yaw);
void SetBookActorMotion(shen_name actor, int motion);
void UpdateBookResult(int mode, int count);
float BookQteBound(int type, int stack);
unsigned RandomizeBookQteCommands(int type);
unsigned SelectBookQteCommands(int type, int pattern);
void BookMotionSoundCallback(void *data);
void AddBookMinutes(int minutes);
void BookFaceLooksCallback(void *data);
int MissingBookItem(void);
void UpdateBookProgress(void);
void QueueBookAuthoredScene(int scene);
void BookAuthoredPreCallback(void *data);
void BookAuthoredCallback(void *data);
int CompleteBookAuthoredScene(void);
shen_name ReadBookName(const char *p);
void SetBookRouteFlags(int on);
void BookRouteNull(void);
void BookRouteEnd(void);
int PlayBookVoice(int sequence, int books);
extern int bookStoryVariant;
extern BookPoseKey *bookContinuationCarryTracks[];

extern shen_name bookCreated[256];
extern int bookCreatedCount;
extern BookAnchors bookAnchors;
extern BookSmokeState bookSmoke;
extern BookSmooth movement;
extern BookPoseKey *bookCarryTrack;
extern int bookRound;
extern int bookStackIndex;
extern BookWork book;
extern BookCompanionControl companion;
extern signed char bookStackTypes[14][20];
extern shen_name bookPlaced[14];
extern shen_name authoredActors[10];
extern char bookEnabled[14];
extern Vector3 bookCompanionTarget;
extern unsigned char bookQteCommands[5];
extern unsigned bookRecords[100][3];
extern unsigned bookValues[100];
#endif
