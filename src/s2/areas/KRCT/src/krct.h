#ifndef SHENMUE_S2_AREAS_KRCT_SRC_KRCT_H
#define SHENMUE_S2_AREAS_KRCT_SRC_KRCT_H
#include "s2/event_queued_dc.h"
#include "s2/event_utility_dc.h"
#include "s2/areas/area_loop_dc.h"

#define KRCT_RYO SHEN_NAME4('R', 'Y', 'O', '_')
#define KRCT_SHENHUA SHEN_NAME4('S', 'I', 'N', '_')
#define KRCT_M01 SHEN_NAME4('M', '0', '1', '_')
#define KRCT_HOUSE SHEN_NAME4('a', '0', '1', '6')
#define KRCT_PHOTO SHEN_NAME4('a', '4', '3', '6')
#define KRCT_REST_HAND_POSE 27

typedef void (*KrctSceneControl)(int enabled);
typedef struct KrctRequest {
    int state;
    KrctSceneControl scene, objects, character, lighting;
} KrctRequest;
typedef struct KrctGlobals {
    HLibTask *task;
    KrctSceneControl scene;
    int state, resumeState, authorSelection, reserved14, reserved18, reserved1c, admitted;
    KrctSceneControl objects, character;
    int trigger;
    KrctSceneControl lighting;
} KrctGlobals;
typedef struct KrctAuthorWork {
    HLibTask *task;
    int reserved04, selection;
    short state, reserved0e, reserved10, reserved12;
    int *result;
} KrctAuthorWork;
typedef struct KrctAuthorLoopWork {
    KrctAuthorWork *parent;
    short frame;
    char reserved06[2];
} KrctAuthorLoopWork;
typedef void (*KrctPrepare)(int selection);
typedef void (*KrctAction)(KrctAuthorWork *work);

extern KrctGlobals krct;
extern int krctAlternateSound;
extern shen_name krctCharacters[];
extern Vector3 krctHousePosition, krctShenhuaReturn, krctPlayerReturn, krctRyoSeatPosition, krctShenhuaSeatPosition;
extern Vector3i krctHouseRotation, krctReturnAngle, krctPlayerReturnAngle, krctRyoSeatRotation, krctShenhuaSeatRotation;
extern KrctPrepare krctPrepare[16];
extern KrctAction krctBegin[16], krctFinish[16];
extern shen_name krctAuthorNames[16];
extern shen_name krctMorningCharacters[];
extern shen_name krctWindObjects[];
extern unsigned int krctFire, krctHandFire;
extern float krctFireHeight;
extern int krctFirePhase, krctFirePhaseStep, krctFireTicks;
extern unsigned short krctFirePalette[16];

void AreaMain(KrctRequest *request) __attribute__((section(".text.entry")));
void DrawKrctCharacterInfo(void);
void KrctMainLoop(void *data);
void KrctConfigureRestoredParty(void);
void KrctRestoreHighModels(void *data);
void KrctConfigureSeatedParty(void);
void KrctSetScene(int enabled);
void KrctSetObjects(int enabled);
void KrctSetLighting(int enabled);
void KrctSetCharacters(int enabled);

void BeginFirstConversation(KrctAuthorWork *work);
void FirstConversationLoop(void *data);
void PrepareFirstConversation(int selection);
void FinishFirstConversation(KrctAuthorWork *work);
void ConfigureFirstCharacters(void);
void RestoreFirstCharacters(void);

void BeginPhotoConversation(KrctAuthorWork *work);
void PhotoConversationLoop(void *data);
void PhotoConversationResume(void *data);
void PreparePhotoConversation(int selection);
void FinishPhotoConversation(KrctAuthorWork *work);
void ConfigurePhotoCharacters(int selection);
void RestorePhotoCharacters(int selection);

void BeginReturnConversation(KrctAuthorWork *work);
void ReturnConversationLoop(void *data);
void PrepareNullsub(int selection);
void FinishReturnConversation(KrctAuthorWork *work);
void SuspendParty(void);
void RestoreParty(void);

void BeginTorchConversation(KrctAuthorWork *work);
void TorchConversationLoop(void *data);
void PrepareTorchConversation(int selection);
void FinishTorchConversation(KrctAuthorWork *work);
void ConfigureTorchCharacters(void);
void RestoreTorchCharacters(void);

void BeginLateConversation(KrctAuthorWork *work);
void LateConversationLoop(void *data);
void LateConversationResume(void *data);
void PrepareLateConversation(int selection);
void FinishLateConversation(KrctAuthorWork *work);
void ConfigureLateCharacters(void);
void RestoreLateCharacters(void);

void BeginBranchConversation(KrctAuthorWork *work);
void BranchConversationLoop(void *data);
void PrepareBranchConversation(int selection);
void FinishBranchConversation(KrctAuthorWork *work);
void ConfigureBranchCharacters(void);
void RestoreBranchCharacters(void);

void BeginMorningConversation(KrctAuthorWork *work);
void MorningConversationLoop(void *data);
void PrepareMorningConversation(int selection);
void FinishMorningConversation(KrctAuthorWork *work);
void ConfigureMorningCharacters(void);
void RestoreMorningCharacters(void);

void BeginWindConversation(KrctAuthorWork *work);
void WindConversationLoop(void *data);
void PrepareWindConversation(int selection);
void FinishWindConversation(KrctAuthorWork *work);
void ConfigureWindCharacters(void);
void RestoreWindCharacters(void);

void QueueKrctAuthor(int *result);
void KrctAuthorMain(void *data);
void SuspendCharacter(shen_name character);
void RestoreCharacter(shen_name character);
void SuspendProp(shen_name character);
void RestoreProp(shen_name character);
#endif
