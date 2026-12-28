#ifndef SHENMUE_SYW0_EVENT_DC_H
#define SHENMUE_SYW0_EVENT_DC_H

#include "s2/areas/common/et_thr.h"
#include "s2/training_seqp.hpp"
#include "s2/event_queued_dc.h"
#define SYW0_AREA SHEN_NAME4('S', 'Y', 'W', '0')
#define SYW0_TASK SHEN_NAME4('E', 'V', 'N', 'T')
#define SYW0_SEQUENCE SHEN_NAME4('S', 'E', 'Q', 'P')
#define SYW0_RYO SHEN_NAME4('R', 'Y', 'O', '_')
#define SYW0_SYE SHEN_NAME4('S', 'Y', 'E', '_')
#define SYW0_KNK SHEN_NAME4('K', 'N', 'K', '_')
#define SYW0_KSY SHEN_NAME4('K', 'S', 'Y', '_')
#define SYW0_KSM SHEN_NAME4('K', 'S', 'M', '_')
#define SYW0_DEKU SHEN_NAME4('D', 'E', 'K', 'U')
#define SYW0_BASE SHEN_NAME4('B', 'A', 'S', 'E')
#define SYW0_INVALID 0xffffffffU
#define SYW0_GRID SHEN_NAME4('0', '0', '0', '0')
#define SYW0_NIGHT SHEN_NAME4('Y', 'O', 'R', 'U')
#define SYW0_NIGHT_AUTHOR SHEN_NAME4('Y', 'R', '_', '0')
#define SYW0_LIGHT SHEN_NAME4('L', '_', 'Y', 'R')
#define SYW0_RETURN SHEN_NAME4('0', '1', '4', '2')
#define SYW0_NEXT_SCENE SHEN_NAME4('0', '2', '0', '0')

extern shen_name syw0AuthorCharacters[];
typedef struct Syw0AuthorWork {
    HLibTask *task;
    unsigned reserved;
    shen_name author;
    short phase, unused;
} Syw0AuthorWork;
typedef struct Syw0AuthorLoopWork {
    Syw0AuthorWork *parent;
    short frame;
} Syw0AuthorLoopWork;
#include "s2/areas/common/et_abort.h"
extern Vector3 syw0FirePositions[10];
extern unsigned syw0FireEffect;
extern EventDateTime syw0SavedDateTime;
extern const shen_name syw0Characters[];
float TrainingRandom(float);
extern unsigned syw0SmokeEffects[2];
typedef struct Syw0ClipPoint {
    float x, y;
} Syw0ClipPoint;
extern Syw0ClipPoint syw0RainClip[], syw0ParticleClip[];
void ResetTrainingAuthorCharacter(shen_name);
void RestoreTrainingCharacter(shen_name);
typedef struct Syw0Response {
    HLibTaskCallback callback;
    int argument;
} Syw0Response;
typedef struct Syw0Work {
    Thr *sequence;
    HLibTask *task;
    int active, state;
    unsigned int frames;
    unsigned short camera, retained16;
    void *motions[16];
    int selector;
    EventReadCharactersWork *characters;
    unsigned char retained60[4];
    signed char learnedMove;
    unsigned char retained65;
    short resultFrames;
    KnmnMoveResult currentResult;
    KnmnMoveResult results[100];
    KnmnPracticeControl control;

    shen_name opponent;
    unsigned char retained614[8], following, turning, retained61e[10], greeting, retained629[3], retained62c[8];
    int adviceCount;
    unsigned char retained638[16], finished, retained649[3];
} Syw0Work;
typedef struct Syw0Fight {
    TrainingFightState state;
    shen_name opponent;
} Syw0Fight;
extern Vector3 syw0WeightPos, syw0ForcePos, syw0WeightStudent, syw0ForceStudent, syw0WeightDummy, syw0ForceDummy;
extern int syw0WeightPlayerYaw, syw0ForcePlayerYaw, syw0WeightStudentYaw, syw0ForceStudentYaw, syw0WeightDummyYaw, syw0ForceDummyYaw;
extern char syw0Package[];
extern const int syw0Open[], syw0Closed[], syw0Strike[];
extern unsigned char syw0WeightLcd[], syw0ForceLcd[];
extern Vector3 syw0DemoWeight, syw0DemoForce;
extern Vector3i syw0DemoWeightRotation, syw0DemoForceRotation;
extern Vector3 syw0WeightTeacher, syw0ForceTeacher;
extern int syw0WeightTeacherYaw, syw0ForceTeacherYaw;
extern Vector3 syw0SmokePositions[2];
extern Vector3 syw0PlayerPracticePosition, syw0DummyPracticePosition;
extern int syw0PlayerPracticeYaw, syw0DummyPracticeYaw;
extern Vector3i syw0SparRotation, syw0TeacherRotation;
void Syw0Entry(void);
void Syw0QueueAuthor(shen_name author);
void Syw0AuthorCallback(void *data);
void Syw0StartAuthor(Syw0AuthorWork *work);
void Syw0AuthorLoop(void *data);
void Syw0DisablePlayer(void);
void Syw0ExitAuthor(Syw0AuthorWork *work);
void Syw0SetupAuthorCharacters(void);
void Syw0FinishAuthorCharacters(void);
void Syw0AuthorCharacter(shen_name character);
void Syw0FinishAuthorCharacter(shen_name character);
void Syw0Start(int entry);
void Syw0LoadResources(Syw0Work *work);
void Syw0SetupCharacters(Syw0Work *work);
void Syw0Abort(void *data);
void Syw0Cleanup(Syw0Work *work);
void Syw0RootCallback(void *data);
void Syw0TrainingSequence(void *data);
void Syw0LookAt(shen_name actor, shen_name target, int frames);
void Syw0RestoreAlpha(void *data);
void Syw0FirstDemonstrationSequence(void *data);
void Syw0SecondDemonstrationSequence(void *data);
void Syw0SparringSequence(void *data);
int Syw0Cycle(const unsigned short *choices, unsigned short *index, int count);
int Syw0CycleCamera(void *index);
void Syw0PracticeSequence(void *data);
void Syw0AwardSequence(void *data);
void Syw0NightSequence(void *data);
void Syw0Lighting(int night);
void Syw0CreateFire(void);
void Syw0PrepareAuthorCharacters(void *work);
void Syw0RestoreTrainingCharacters(void);
void Syw0CreateSmoke(void);
void Syw0FreeSmoke(void);
void Syw0CheckPlayerPosition(int line);
void Syw0Advice(int mode);
void Syw0ExitPracticeSequence(void *data);
Syw0Response *Syw0SelectWeightFeedback(Thr *thr, Syw0Response *out);
Syw0Response *Syw0SelectForceFeedback(Thr *thr, Syw0Response *out);
Syw0Response *Syw0SelectGateFeedback(Thr *thr, Syw0Response *result);
void Syw0WeightFeedbackSequence(void *data);
void Syw0ForceFeedbackSequence(void *data);
void Syw0GateFeedbackSequence(void *data);
int Syw0PracticeExitNullsub(Thr *thr, int practice);
void Syw0WeightSuccessSequence(void *data);
void Syw0ForceSuccessSequence(void *data);
void Syw0GateSuccessSequence(void *data);
int Syw0NeedsFacingReset(int practice);
void Syw0PracticeCameraSequence(void *data);
int Syw0SelectPracticeCamera(TrainingWork *work, int practice);
void Syw0ClearPracticeCamera(TrainingStats *control);
void Syw0SetTrainingCameraSequence(Thr *thr, unsigned int camera);
void Syw0ResetActors(int practice);
void Syw0RestartMotion(Thr *thr, int practice);
void Syw0PracticeDecisionSequence(void *data);
void Syw0GateSequence(void *data);
void Syw0FacePlayer(void);
void Syw0PlaceTeacher(int practice);
void Syw0BeginTeacherGesture(Thr *thr);
void Syw0EndTeacherGesture(Thr *thr);
void Syw0NoAttemptFeedback(void *data);
void Syw0SimultaneousForceFeedback(void *data);
void Syw0SlowFeedback(void *data);
void Syw0StepBackFeedback(void *data);
void Syw0ForgotStepFeedback(void *data);
void Syw0WeightOnlyFeedback(void *data);
void Syw0FirstStepFeedback(void *data);
void Syw0UnneededArmFeedback(void *data);
void Syw0UnneededLegFeedback(void *data);
void Syw0UnneededForceFeedback(void *data);
void Syw0UnneededMoveFeedback(void *data);
void Syw0DefaultFeedback(void *data);
void Syw0WeightFallback(void *data);
void Syw0ExtraMotionFeedback(void *data);
void Syw0ExcessFeedback(void *data);
void Syw0ExtraStepFeedback(void *data);
void Syw0ArmConcentrationFeedback(void *data);
void Syw0LegConcentrationFeedback(void *data);
void Syw0ArmFeedback(void *data);
void Syw0ArmForceFeedback(void *data);
void Syw0ArmForceLateFeedback(void *data);
void Syw0EarlyArmForceFeedback(void *data);
void Syw0EarlyArmForceLateFeedback(void *data);
void Syw0LegForceFeedback(void *data);
void Syw0LegForceLateFeedback(void *data);
void Syw0EarlyLegForceFeedback(void *data);
void Syw0EarlyLegForceLateFeedback(void *data);
void Syw0BothForceFeedback(void *data);
void Syw0BothForceLateFeedback(void *data);
void Syw0NoArmForceFeedback(void *data);
void Syw0NoLegForceFeedback(void *data);
void Syw0ForceWasteFeedback(void *data);
void Syw0MotionWasteFeedback(void *data);
void Syw0ForceFallback(void *data);
void Syw0AdviceFeedback(void *data);

#endif
