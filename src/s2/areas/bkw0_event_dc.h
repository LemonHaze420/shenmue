#ifndef SHENMUE_BKW0_EVENT_DC_H
#define SHENMUE_BKW0_EVENT_DC_H
#include "s2/event_queued_dc.h"
#include "s2/areas/area_loop_dc.h"
#include <stddef.h>
#include "s2/event_debug_dc.h"
#include "s2/training_seqp.hpp"

#define BKW0_RYO SHEN_NAME4('R', 'Y', 'O', '_')
#define BKW0_BKN SHEN_NAME4('B', 'K', 'N', '_')
#define BKW0_LKN SHEN_NAME4('L', 'K', 'N', '_')
#define BKW0_BASE SHEN_NAME4('B', 'A', 'S', 'E')
#define BKW0_TASK SHEN_NAME4('E', 'V', 'N', 'T')
#define BKW0_AU0 SHEN_NAME4('A', 'U', '_', '0')
#define BKW0_MYS SHEN_NAME4('M', 'Y', 'S', '_')
#define BKW0_DEKU SHEN_NAME4('D', 'E', 'K', 'U')
#define BKW0_DLCD SHEN_NAME4('D', 'L', 'C', 'D')

typedef struct Bkw0AuthorWork {
    HLibTask *task;
    unsigned int retained04;
    shen_name author;
    short phase;
    unsigned short retained0e;
} Bkw0AuthorWork;
typedef struct Bkw0AuthorLoopWork {
    Bkw0AuthorWork *author;
} Bkw0AuthorLoopWork;
typedef struct Bkw0Work {
    Thr *sequence;
    HLibTask *task;
    int active, state;
    unsigned int frames;
    unsigned short camera, retained16;
    void *motions[16];
    int selector;
    EventReadCharactersWork *characters;
    unsigned int retained60;
    signed char learnedMove;
    unsigned char retained61;
    short resultFrames;
    KnmnMoveResult currentResult, results[100];
    TrainingStats control;
    shen_name opponent;
    int characterIndex, characterLoading;
    unsigned char practiceReady, practiceBlocked;
    unsigned char retained61e[10];
    unsigned char adviceFacingCycle, retained629[3], retained62c[4];
    int differentThrows, repeatedThrows, consecutiveThrows, previousFailure, throwDirection;
    unsigned char throwDirections[4];
    signed char finalPractice;
    unsigned char retained649[3];
} Bkw0Work;
typedef char Bkw0WorkSize[sizeof(Bkw0Work) == 0x64c ? 1 : -1];

extern shen_name bkw0AuthorCharacters[];
extern const shen_name bkw0TrainingCharacters[23], bkw0BowCharacters[21];
extern int bkw0CrowdOffset;
extern unsigned int bkw0Effects[16];
extern Vector3 bkw0CrowdPositions[18];
extern Vector3 bkw0ThrowPlayerPosition, bkw0ThrowOpponentPosition;
extern int bkw0ThrowPlayerYaw, bkw0ThrowOpponentYaw;
extern Vector3 bkw0BasePosition, bkw0InitialPlayerPosition, bkw0InitialOpponentPosition;
extern Vector3i bkw0BaseRotation;
extern int bkw0InitialPlayerYaw, bkw0InitialOpponentYaw;
extern int bkw0AdviceIssued;
extern Vector3 bkw0SmokePositions[2];
extern Vector3 bkw0TrainingTeacherPosition;
extern int bkw0TrainingTeacherYaw;
extern Vector3 bkw0DismissalPlayerPosition, bkw0DismissalTeacherPosition;
extern int bkw0DismissalPlayerYaw, bkw0DismissalTeacherYaw;
extern Vector3 bkw0BowBasePosition, bkw0BowPlayerPosition, bkw0BowWomanPosition;
extern Vector3i bkw0BowBaseRotation, bkw0BowPlayerRotation, bkw0BowWomanRotation;
extern char bkw0FightPackage[];
extern unsigned char bkw0PracticeLcd[];

void RunBkw0Event(void);
void Bkw0QueueAuthor(shen_name command);
void Bkw0AuthorCallback(void *data);
void Bkw0StartAuthorLoop(Bkw0AuthorWork *work);
void Bkw0AuthorLoop(void *data);
void Bkw0BeginAuthor(void);
void Bkw0EndAuthor(Bkw0AuthorWork *work);
void Bkw0PrepareAuthorCharacters(void);
void Bkw0RestoreAuthorCharacters(void);
void Bkw0PrepareAuthorCharacter(shen_name character);
void Bkw0RestoreAuthorCharacter(shen_name character);
void Bkw0HideAuthorProp(shen_name character);
void Bkw0RestoreAuthorProp(shen_name character);
void Bkw0CleanupCallback(void *data);
void Bkw0Retire(Bkw0Work *work);
void QueueBkw0Event(int selector);
void Bkw0RootCallback(void *data);
void Bkw0TrainCrowd(int includeSisters, int fixed);
void Bkw0RandomizeCrowdPractice(void);
void Bkw0ClearCrowdLooks(void);
void Bkw0IdleCrowd(void);

void Bkw0LoadResources(Bkw0Work *work);
void Bkw0RaiseHands(shen_name character);
void Bkw0FreeSmoke(void);
void Bkw0CreateSmoke(void);
void Bkw0TrainingSequence(void *data);
void Bkw0BowSequence(void *data);
void Bkw0PlaceCrowd(void);
void Bkw0PrepareThrowSequence(void *data);
void Bkw0InitializeTrainingSequence(void *data);
int Bkw0PracticeNullsub(Thr *thr, int practice);
int Bkw0QueueFightAdvice(void);
int Bkw0NeedsFacingReset(int practice);
void Bkw0ClearThrowTracking(Bkw0Work *work);
int Bkw0SelectPracticeCamera(Bkw0Work *work, int practice);
void Bkw0KillPracticeCamera(TrainingStats *control);
void Bkw0SetPracticeCamera(Thr *thr, shen_name camera);
void Bkw0PracticeCameraSequence(void *data);
void Bkw0LookAtPlayer(void);
void Bkw0PrepareAdviceFacing(void *data);
void Bkw0CompleteAdviceFacing(void *data);
void Bkw0HesitationAdviceSequence(void *data);
void Bkw0GripAdviceSequence(void *data);
void Bkw0DefaultThrowAdviceSequence(void *data);
void Bkw0LookSequence(void *data);
void Bkw0ResetFinalThrowActors(Bkw0Work *work);
void Bkw0ResetReflectors(void);
void Bkw0FinishTrainingSequence(void *data);
void Bkw0ResetActors(int practice);
typedef struct Bkw0AdviceSelection {
    HLibTaskCallback callback;
    int argument;
} Bkw0AdviceSelection;
Bkw0AdviceSelection *Bkw0SelectAdvice(Thr *thr, Bkw0AdviceSelection *selection);
void Bkw0IdleAdviceSequence(void *data);
void Bkw0DefaultAdviceSequence(void *data);
void Bkw0GripRetryAdviceSequence(void *data);
void Bkw0UnnecessaryThrowAdviceSequence(void *data);
void Bkw0ThrowAdviceSequence(void *data);
void Bkw0UnnecessaryMoveAdviceSequence(void *data);
void Bkw0ArmForceAdviceSequence(void *data);
void Bkw0LegForceAdviceSequence(void *data);
void Bkw0ExcessiveForceAdviceSequence(void *data);
void Bkw0DefaultAdviceAlias(void *data);

void Bkw0StartTrainingSequence(void *data);
void Bkw0IntroductionSequence(void *data);
void Bkw0AwardMoveSequence(void *data);
void Bkw0PracticeDecisionSequence(void *data);

void Bkw0AssertPosition(int line);
void Bkw0PracticeFeedbackSequence(void *data);
void Bkw0PracticeDismissalSequence(void *data);
void Bkw0PracticeExitSequence(void *data);
void Bkw0FinalThrowSequence(void *data);
void Bkw0PracticeSequence(void *data);
void Bkw0ThrowOutcomeSequence(void *data);

typedef struct Bkw0TrainingState {
    TrainingFightState fight;
    shen_name opponent;
    int characterIndex, characterLoading;
} Bkw0TrainingState;
#endif
