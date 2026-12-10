#pragma once
#include "s2/areas/area_kach.hpp"
#include "s2/event_queued_dc.h"
#include "s2/areas/common/et_abort.h"
#include "s2/event_library_tail_dc.h"
#define KACH_RYO SHEN_NAME4('R', 'Y', 'O', '_')
#define KACH_BASE SHEN_NAME4('b', 'a', 's', 'e')
#define KACH_BALL SHEN_NAME4('B', 'A', 'L', 'L')
#define KACH_BOWL SHEN_NAME4('D', 'O', 'N', 'B')
#define KACH_HAND SHEN_NAME4('r', 'h', 'n', 'd')
#define KACH_TASK SHEN_NAME4('k', 'a', 'c', 'h')
extern HLibTask *kachMainTask;
extern shen_name kachDealer;
extern int kachSavedFloor;
typedef struct KachSmallWork {
    int timer, reserved04, phase, reserved0c, boardIndex, bet;
    unsigned int result;
    int selection;
    unsigned int soundFlags;
    Vector3 ballPosition, ballVelocity, bowlOrigin, handPosition, handTarget;
} KachSmallWork;
extern KachSmallWork kachSmallWork;
void KachSmallNextAfter(HLibTaskCallback callback, int frames);
void KachSmallNext(HLibTaskCallback callback);
void KachSmallInitialize(void *data);
void KachSmallGreeting(void *data);
void KachSmallRules(void *data);
void KachSmallJoin(void *data);
void KachSmallBet(void *data);
void KachSmallSelect(void *data);
void KachSmallThrow(void *data);
void KachSmallWin(void *data);
void KachSmallLose(void *data);
void KachSmallAgain(void *data);
void KachSmallCancel(void *data);
void KachSmallExit(void *data);
void KachSmallResetBall(void);
void KachSmallRoll(void *data);

extern Vector3 kachSmallChoices[4];
extern Vector3 kachSmallExitPositions[7];
extern int kachSmallExitAngles[7];
extern Vector3 kachSmallBoardOrigins[7];
extern int kachSmallBoardAngles[7];
extern const char *kachSmallResultNames[4];
