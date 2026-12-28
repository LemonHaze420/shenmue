#ifndef SHENMUE_S2_AREAS_QES3_SRC_QES3_H
#define SHENMUE_S2_AREAS_QES3_SRC_QES3_H
#include "s2/event_queued_dc.h"
#include "s2/event_utility_dc.h"
#include "s2/sk_event_dc.h"

#define QES_RYO SHEN_NAME4('R', 'Y', 'O', '_')
#define QES_REN SHEN_NAME4('R', 'E', 'N', '_')
#define QES_YUA SHEN_NAME4('Y', 'U', 'A', '_')
#define QES3_AREA SHEN_NAME4('Q', 'E', 'S', '3')
#define QES3_POLE SHEN_NAME4('a', '0', '7', '3')
#define QES3_KT8 SHEN_NAME4('K', 'T', '8', '_')
#define QES_BASE SHEN_NAME4('B', 'A', 'S', 'E')
#define QES3_DUMMY SHEN_NAME4('D', 'D', 'U', 'M')
#define QES_CHAINSAW SHEN_NAME4('a', '3', '9', '2')
typedef struct QesSoundIntensityWork {
    int initial, target, frames, phase;
    float step;
} QesSoundIntensityWork;
void Qes3Enqueue(void *data);
void Qes3Main(void *data);
void InitializeQes3Sparks(void);
void StopQes3Sparks(short index);
void FreeQes3Sparks(short index);
void FreeAllQes3Sparks(void);
void InitializeQes3Sound(int key);
void StopQes3Sound(void);
void Qes3SoundIntensityCallback(void *data);
void QueueQes3SoundIntensity(int initial, int target, int frames, int delay);
void RestoreQes3FightCharacter(shen_name character);
void Qes3AuthorAudioCallback(void *data);
typedef struct Qes3EventWork {
    HLibTask *task;
    short phase, subphase;
    EventReadCharactersWork *characters;
    int elapsed;
    unsigned short status, field12;
    int succeeded, timer;
} Qes3EventWork;
typedef Qes3EventWork Qes3PhaseWork;
int Qes3Finish(Qes3PhaseWork *work);
void CreateQes3Sparks(short index, const Vector3 *position, float floorHeight, float rate);
void UpdateQes3Sparks(short index, const Vector3 *position);
typedef struct Qes3SparkWork {
    short index, reserved02;
    Vector3 offset;
    int frames, retireFrames;
} Qes3SparkWork;
typedef struct QesAngleWork {
    shen_name character;
    float degrees;
    int frames;
} QesAngleWork;
void Qes3SparkCallback(void *data);
void QueueQes3Spark(short index, const Vector3 *offset, float floorHeight, int frames, int totalFrames, int delay);
void QesAngleCallback(void *data);
void QueueQesAngle(shen_name character, float degrees, int frames, int delay);
void QueueQesRetryFade(int delay);
void Qes3AfterFightAuthorCallback(void *data);
int Qes3Initialize(Qes3EventWork *work);
void Qes3Cleanup(void *data);
void Qes3PrepareCleanup(void *data);
int Qes3Exit(Qes3EventWork *work);
int Qes3Chase(Qes3EventWork *work);
int Qes3PoleQte(Qes3EventWork *work);
int Qes3ChainsawQtes(Qes3EventWork *work);
int Qes3Fight(Qes3EventWork *work);
int Qes3CommandOutcome(Qes3EventWork *work);
void Qes3Callback(void *data);
void Qes3AdmissionNoop(int code, HLibTaskCallback function, void *data, int budget);
int Qes3ReturnZero0(int first, int second);
int Qes3ReturnZero1(void);
int Qes3ReturnZero2(void);
int Qes3ReturnZero3(void);
int Qes3ReturnZero4(void);
void Qes3UnregisterCallback(int code);
void Qes3OtherNoop(void);
int Qes3PoleFailure(void);
int Qes3PoleSuccess(void);
int Qes3FirstChainsawFailure(void);
int Qes3FirstChainsawSuccess(void);
int Qes3SecondChainsawFailure(void);
int Qes3SecondChainsawSuccess(void);
int Qes3ThirdChainsawSuccess(void);
int Qes3ThirdChainsawFailure(void);
#endif
