#ifndef SHENMUE_KSHT_EVENT_DC_H
#define SHENMUE_KSHT_EVENT_DC_H
#include "s2/event_queued_dc.h"
#define KSHT_RYO SHEN_NAME4('R', 'Y', 'O', '_')
#define KSHT_SIN SHEN_NAME4('S', 'I', 'N', '_')
#define KSHT_DUMMY SHEN_NAME4('D', 'U', 'M', 'Y')
#define KSHT_TASK SHEN_NAME4('k', 's', 'h', 'T')
#define KSHT_INVALID ((shen_name)-1)

typedef struct KshtAuthorController {
    HLibTask *task;
    unsigned reserved;
    int selection;
    short state, other;
    float savedFarDistance;
    int *result;
} KshtAuthorController;
typedef struct KshtAuthorLoop {
    KshtAuthorController *parent;
    short frame;
} KshtAuthorLoop;
extern shen_name kshtCompanionList[], kshtGuestList[], kshtParentList[], kshtCompanionAndChildList[], kshtAuthorIds[];
extern KshtAuthorController kshtAuthorController;

typedef struct KshtScene {
    int selection, phase, delay;
    HLibTask *task;
    int retained[2];
    int author;
} KshtScene;
extern KshtScene scene;

struct DateTime {
    signed char year, month, day;
    unsigned char week;
    signed char hour, minute, second;
    unsigned char retained;
    unsigned short flags;
};

typedef struct KshtTalk {
    int phase, next, selection;
    int retained[4];
    int indicator;
} KshtTalk;
extern KshtTalk talk;
extern shen_name freeTalkList[];

extern unsigned int kshtLeafEffect, kshtBreathEffects[2];

extern void (*setup[])(void);
extern void (*producer[])(KshtAuthorController *);
extern void (*exitAuthor[])(KshtAuthorController *);
extern int kshtAuthorMapLighting[2];
typedef struct KshtDrawingLoop {
    KshtAuthorController *parent;
    short frame;
    float skyAlpha, propAlpha, sceneAlpha;
} KshtDrawingLoop;

extern int kshtRabbitDropCount;

extern shen_name kshtTalkActors[];
typedef struct KshtEyeRequest {
    int cleanup;
    shen_name character;
    float frames, right, left;
    int delay;
} KshtEyeRequest;
extern Vector3 playerPos, companionPos, playerAttachPos, companionAttachPos;
extern Vector3i playerAng, companionAng, playerAttachAng, companionAttachAng;

typedef struct KshtPose {
    Vector3 position;
    Vector3i rotation;
    float time;
    int motion;
} KshtPose;
extern KshtPose poses[];
extern int kshtCameraIds[];
#define POSE(i) poses[scene.selection * 3 + i]

typedef struct {
    int frames;
    char text[80];
} KshtSubtitleRecord;
typedef struct {
    HLibTask *task;
    int read, write, count, active, countdown;
    int messages[16], delays[16];
} KshtSubtitleState;
extern KshtSubtitleRecord subtitles[];
extern KshtSubtitleState subtitleState;

extern HLibTaskCallback talkCallbacks[];
void EVT_UTL_FreeNPCChara(shen_name *actors);
HLibTask *Queue_EVT_UTL_LoadNPCChara_3(shen_name *, HLibTask *);
void StartKsht(int state);
void StartKshtSubtitles();
void QueueKshtSerif(int message, int delay);
void KshtSubtitleCallback(void *data);
void KshtStartTalk(void *data);
void SetupKshtConversationPose(void);
void SetupKshtPlayerPose(void);
void KshtEyeCallback(void *data);
void QueueKshtEye(shen_name actor, float frame, float right, float left, int delay);
void StartKshtZodiacConversation(void *data);
void WaitKshtZodiac(void *data);
void StartKshtWeatherConversation(void *data);
void WaitKshtWeather(void *data);
void StartKshtNamesConversation(void *data);
void WaitKshtNames(void *data);
void StartKshtBadFeelingConversation(void *data);
void WaitKshtBadFeeling(void *data);
void StartKshtDreamConversation(void *data);
void WaitKshtDream(void *data);
void StartKshtDestinyConversation(void *data);
void WaitKshtDestiny(void *data);
void KshtPrepareShortConversation(void *data);
void KshtWaitShortConversation(void *data);
void KshtPrepareHelp(void *data);
void KshtWaitHelp(void *data);
void KshtPrepareInstructions(void *data);
void KshtWaitInstructions(void *data);
void KshtPrepareFinalConversation(void *data);
void KshtWaitFinalConversation(void *data);
void KshtWaitReturnCallback(void *data);
void KshtWaitDrawingCallback(void *data);
void DrawingFirstWait(void *data);
void DrawingNewDay(void *data);
void DrawingMorning(void *data);
void DrawingRestore(void *data);
void DrawingExit(void *data);
void KshtWaitAuthorCallback(void *data);
void KshtFreeTalkCallback(void *data);
void KshtSetHighHands(void *data);
void PrepareKshtFreeTalkActors();
void KshtExitCallback(void *data);
void KshtExitWaitCallback(void *data);
void KshtSimpleExitCallback(void *data);
void QueueKshtCloudAuthor(KshtAuthorController *parent);
void SelectKshtCloudPackage(int selection);
void CloudAuthorCallback(void *data);
void CreateKshtLeaves(signed char alternate);
void SetupKshtCloudAuthor();
void CreateKshtBreath(void);
void ExitKshtCloudAuthor(KshtAuthorController *parent);
void FinishKshtCloudAuthor(KshtAuthorController *p);
void PrepareKshtCloudCharacters(int selection);
void RestoreKshtCloudCharacters(int selection);
void QueueKshtDrawingAuthor(KshtAuthorController *parent);
void DrawingFirstCallback(void *data);
void DrawingSecondCallback(void *data);
void SetupKshtDrawingAuthor();
void ExitKshtDrawingAuthor(KshtAuthorController *parent);
void PrepareDrawingCharacters();
void RestoreDrawingCharacters();
void QueueKshtConversationAuthor(KshtAuthorController *parent);
void ConversationCallback(void *data);
void SetupKshtConversationAuthor(void);
void ExitKshtConversationAuthor(KshtAuthorController *parent);
void PrepareKshtConversation(int selection);
void RestoreKshtConversation(int selection);
void QueueKshtRabbitAuthor(KshtAuthorController *parent);
void RabbitCallback(void *data);
void SetupKshtRabbitAuthor(void);
void ExitKshtRabbitAuthor(KshtAuthorController *parent);
void PrepareKshtRabbit(void);
void RestoreKshtRabbit(void);
void QueueKshtDepartureAuthor(KshtAuthorController *parent);
void DepartureCallback(void *data);
void SetupKshtDepartureAuthor();
void ExitKshtDepartureAuthor(KshtAuthorController *parent);
void PrepareDeparture(int selection);
void RestoreDeparture(int selection);
void QueueKshtMorningAuthor(KshtAuthorController *parent);
void MorningCallback(void *data);
void SetupKshtMorningAuthor(void);
void ExitKshtMorningAuthor(KshtAuthorController *parent);
void PrepareKshtMorning(void);
void RestoreKshtMorning(void);
void QueueKshtRabbitDropAuthor(KshtAuthorController *parent);
void RabbitDropCallback(void *data);
void SetupKshtRabbitDropAuthor(void);
void ExitKshtRabbitDropAuthor(KshtAuthorController *parent);
void PrepareKshtRabbitDrop(void);
void RestoreKshtRabbitDrop(void);
void QueueKshtAuthor(int *selection);
void KshtAuthorCallback(void *data);
void PrepareKshtActor(shen_name actor);
void RestoreKshtActor(shen_name actor);
void PrepareKshtProp(shen_name actor);
void RestoreKshtProp(shen_name actor);
void HideKshtActor(shen_name actor);

#include "s2/areas/area_loop_dc.h"
#define kshtDefaultHand ((void *)areaLoopHandPoses[4])
#define kshtHighRightHand ((void *)areaLoopHandPoses[22])
#define kshtHighLeftHand ((void *)areaLoopHandPoses[27])
extern const char kshtTalkBank[];

#endif
