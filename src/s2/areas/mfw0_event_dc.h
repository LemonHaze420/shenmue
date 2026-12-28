#ifndef SHENMUE_MFW0_EVENT_DC_H
#define SHENMUE_MFW0_EVENT_DC_H
#include "s2/event_queued_dc.h"
#include "s2/event_debug_dc.h"
#include "s2/training_seqp.hpp"

#define MFW0_RYO SHEN_NAME4('R', 'Y', 'O', '_')
#define MFW0_TKR SHEN_NAME4('T', 'K', 'R', '_')
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
#define MFW0_AB10 SHEN_NAME4('a', '1', '9', '9')
#define MFW0_AB11 SHEN_NAME4('a', '1', '9', '7')
#else
#define MFW0_AB10 SHEN_NAME4('a', 'b', '1', '0')
#define MFW0_AB11 SHEN_NAME4('a', 'b', '1', '1')
#endif
#define MFW0_BASE SHEN_NAME4('B', 'A', 'S', 'E')
#define MFW0_TASK SHEN_NAME4('E', 'V', 'N', 'T')
#define MFW0_INVALID 0xffffffffU

typedef struct Mfw0AuthorWork {
    HLibTask *task;
    unsigned int retained04;
    shen_name author;
    short phase;
    unsigned short retained0e;
} Mfw0AuthorWork;

typedef struct Mfw0AuthorLoopWork {
    Mfw0AuthorWork *parent;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    short frame;
#endif
} Mfw0AuthorLoopWork;

typedef char Mfw0AuthorSizeCheck[sizeof(Mfw0AuthorWork) == 16 ? 1 : -1];

typedef struct Mfw0WorkPrefix {
    Thr *sequence;
    HLibTask *task;
    int active, state;
    unsigned int frames;
    unsigned short camera;
    void *motions[16];
    int selector;
    EventReadCharactersWork *characters;
} Mfw0WorkPrefix;

typedef struct Mfw0Calendar {
    signed char year, month, day;
    unsigned char week;
    signed char hour, minute, second;
    unsigned char retained07;
    unsigned short flags;
} Mfw0Calendar;

typedef char Mfw0WorkPrefixSizeCheck[sizeof(Mfw0WorkPrefix) == 0x60 ? 1 : -1];
typedef char Mfw0CalendarSizeCheck[sizeof(Mfw0Calendar) == 10 ? 1 : -1];
enum { MFW0_WORK_BYTES = 0x64c };

extern const int mfw0HandPose[19][3];
extern const int mfw0TeacherHandPose[19][3];
extern Vector3 mfw0InitialRyoPosition, mfw0InitialTeacherPosition;
extern int mfw0InitialRyoYaw, mfw0InitialTeacherYaw;
extern shen_name mfw0AuthorCharacters[];
extern unsigned short mfw0SplashFrames;
extern const shen_name mfw0TrainingCharacters[];

void RunMfw0Event(int entry) __attribute__((section(".text.entry")));
void QueueMfw0Event(int entry);
void Mfw0QueueAuthor(shen_name author);
void Mfw0AuthorCallback(void *data);
void Mfw0QueueAuthorLoop(Mfw0AuthorWork *work);
void Mfw0AuthorLoop(void *data);
void Mfw0CreateSplash(void);
void Mfw0SplashCallback(void *data);
void Mfw0BeginAuthor(void);
void Mfw0EndAuthor(Mfw0AuthorWork *work);
void Mfw0PrepareAuthorCharacters(void);
void Mfw0RestoreAuthorCharacters(void);
void Mfw0AuthorCharacter(shen_name character);
void Mfw0RestoreAuthorCharacter(shen_name character);
void Mfw0RestoreAuthorProp(shen_name character);
void Mfw0HideAuthorProp(shen_name character);
void Mfw0LoadResources(Mfw0WorkPrefix *work);
void Mfw0CleanupCallback(void *data);
void Mfw0Cleanup(Mfw0WorkPrefix *work);
void Mfw0RootCallback(void *data);
void Mfw0TrainingSequence(void *data);
void Mfw0InitializeActorsSequence(void *data);
void Mfw0RestorePlayerSequence(void *data);
void Mfw0FaceTeacherSequence(void *data);

void Mfw0NoAttemptFeedback(void *data);
void Mfw0SimultaneousFeedback(void *data);
void Mfw0SlowFeedback(void *data);
void Mfw0VerySlowFeedback(void *data);
void Mfw0BodyFeedback(void *data);
void Mfw0UnnecessaryMovementFeedback(void *data);
void Mfw0HandForceFeedback(void *data);
void Mfw0LegForceFeedback(void *data);
void Mfw0MovesFeedback(void *data);
void Mfw0ForceFeedback(void *data);

extern Vector3 mfw0SavedRyoPosition;
extern int mfw0SavedRyoYaw;
void Mfw0RestorePlayerPose(int resetPosition);

extern Vector3 mfw0SavedTeacherPosition;
extern int mfw0SavedTeacherYaw;

extern float mfw0TrainingReflector[4];
void Mfw0StartTrainingSequence(void *data);
void Mfw0IntroductionSequence(void *data);
void Mfw0FirstLessonSequence(void *data);
void Mfw0SecondLessonSequence(void *data);
void Mfw0FinalLessonSequence(void *data);
void Mfw0FinishTrainingSequence(void *data);
void Mfw0AwardMoveSequence(void *data);
void Mfw0PracticeDecisionSequence(void *data);

extern Vector3 mfw0DemoRyoPosition, mfw0DemoTeacherPosition;
extern int mfw0DemoRyoYaw, mfw0DemoTeacherYaw;
extern char mfw0DemonstrationTelop[];

extern const char mfw0PunchCauseError[];
void Mfw0DoubleStepDemonstrationFeedback(void *data);
void Mfw0DoubleStepReminderFeedback(void *data);
void Mfw0EarlyDemonstrationFeedback(void *data);
void Mfw0EarlyRepeatFeedback(void *data);
void Mfw0FailureFeedback(void *data);
void Mfw0ForgotDoubleFeedback(void *data);
void Mfw0ForgotRepeatFeedback(void *data);
void Mfw0LateDemonstrationFeedback(void *data);
void Mfw0LateRepeatFeedback(void *data);
void Mfw0PunchDemonstrationFeedback(void *data);
void Mfw0PunchFailureFeedback(void *data);
void Mfw0PunchForceFeedback(void *data);
void Mfw0PunchLegForceFeedback(void *data);
void Mfw0PunchMovesFeedback(void *data);
void Mfw0PunchReminderFeedback(void *data);
void Mfw0RepeatFailureFeedback(void *data);
KnmnFeedbackSelection *Mfw0SelectPunchFeedback(Thr *thr, KnmnFeedbackSelection *selection);
KnmnFeedbackSelection *Mfw0SelectStepFeedback(Thr *thr, KnmnFeedbackSelection *selection);
void Mfw0StepDemonstrationFeedback(void *data);
void Mfw0StepNoAttemptFeedback(void *data);
void Mfw0StepReminderFeedback(void *data);
void Mfw0StepSimultaneousFeedback(void *data);
void Mfw0StepSlowFeedback(void *data);
void Mfw0StepTwiceFeedback(void *data);
void Mfw0UnnecessaryFeedback(void *data);
void Mfw0VeryEarlyDemonstrationFeedback(void *data);
void Mfw0VeryEarlyRepeatFeedback(void *data);
void Mfw0VeryLateDemonstrationFeedback(void *data);
void Mfw0VeryLateRepeatFeedback(void *data);

void Mfw0LastDemonstrationSequence(void *data);
int Mfw0FeedbackHasDemonstration(Thr *thr, int practice);

extern Vector3 mfw0DekuPosition;

void Mfw0PrepareTrainingCharacters(Mfw0WorkPrefix *unused);
void Mfw0RestoreTrainingCharacters(void);
void Mfw0ResetTeacher(int unused);

void Mfw0DemonstrationSequence(void *data);
void Mfw0SlowDemonstrationSequence(void *data);

void Mfw0RestSequence(void *data);

extern unsigned char mfw0StepLcd[], mfw0PunchLcd[];
int Mfw0SelectPracticeCamera(TrainingWork *work, int practice);
void Mfw0QueuePracticeCamera(void *data, int camera);
void Mfw0ResetActors(int practice);
int Mfw0NeedsFacingReset(int practice);
void Mfw0ClassifyRestart(Thr *thr, int practice);
void Mfw0StopCameraSequence(KnmnPracticeControl *control);
void Mfw0AssertPosition(int line);
void Mfw0PracticeSequence(void *data);
void Mfw0StepFeedbackSequence(void *data);
void Mfw0PunchFeedbackSequence(void *data);
void Mfw0FinalFeedbackSequence(void *data);
void Mfw0ExitPracticeSequence(void *data);
void Mfw0PracticeSuccessSequence(void *data);
void Mfw0StepSuccessSequence(void *data);
void Mfw0PunchSuccessSequence(void *data);
void Mfw0RepeatedDemonstrationSequence(void *data);
void Mfw0RepeatSuccessSequence(void *data);

#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
enum { MFW0_POSITION_ASSERT_LINE = 162, MFW0_CAMERA_ASSERT_LINE = 2244, MFW0_STEP_SUCCESS_CAMERA = 9051, MFW0_AUTHOR_RESTORE_ALPHA = 1 };
#else
enum { MFW0_POSITION_ASSERT_LINE = 165, MFW0_CAMERA_ASSERT_LINE = 2263, MFW0_STEP_SUCCESS_CAMERA = 9072, MFW0_AUTHOR_RESTORE_ALPHA = 0 };
#endif

extern char mfw0TrainingPackage[];

void Mfw0SignalBeginMotion(void *data);
void Mfw0SignalRepeatMotion(void *data);
void Mfw0PlaceTeacherAtPlayer(void *data);
void Mfw0RestoreActorPositions(void *data);
void Mfw0TurnActorPair(void *data);
void Mfw0PlayRyoMotionPair(void *data);
void Mfw0RestorePlayerMotionRate(void *data);
void Mfw0FollowTeacherSequence(void *data);
void Mfw0TeacherDemonstrationSequence(void *data);
void Mfw0RestorePracticeActors(void *data);
void Mfw0CyclePracticeCamera(void *data);
void Mfw0ThirdLessonSequence(void *data);
void Mfw0FourthLessonSequence(void *data);
void Mfw0FifthLessonSequence(void *data);
#endif
