#ifndef SHENMUE_S2_AREAS_QDH_DC_H
#define SHENMUE_S2_AREAS_QDH_DC_H
#include "s2/event_utility_dc.h"
#include <stddef.h>
#include "s2/event_queued_dc.h"
#include "s2/bridge_bending_dc.h"
typedef struct QdhStageDefinition {
    shen_name character;
    int steps[6][2];
    int reversed;
    float scale;
    int qteTime, reserved40, camera;
} QdhStageDefinition;
typedef struct QdhEventWork {
    HLibTask *task;
    int entry, state;
    QdhStageDefinition *definition;
    int qteTime, sequence, step;
    unsigned int action;
    int authorMode;
    const BridgeQteAction *actions;
    int failureLevel;
    float speed;
    Vector3 previousPosition;
} QdhEventWork;
#define QDH_RYO SHEN_NAME4('R', 'Y', 'O', '_')
#define QDH_REN SHEN_NAME4('R', 'E', 'N', '_')
#define QDH_TGY SHEN_NAME4('T', 'G', 'Y', '_')
#define QDH_CAMERA SHEN_NAME4('d', 'c', 'a', 'm')
#define QDH_BACKGROUND SHEN_NAME4('a', '9', '4', '2')
#define QDH_STAGE_1 SHEN_NAME4('1', 'B', 'A', 'S')
#define QDH_STAGE_2 SHEN_NAME4('2', 'B', 'A', 'S')
#define QDH_BRIDGE_1 SHEN_NAME4('B', 'R', 'G', '1')
#define QDH_BRIDGE_2 SHEN_NAME4('B', 'R', 'G', '2')
#define QDH_AUTHOR_KYA0 SHEN_NAME4('K', 'Y', 'A', '0')
#define QDH_AUTHOR_KYA1 SHEN_NAME4('K', 'Y', 'A', '1')
#define QDH_AUTHOR_KYA2 SHEN_NAME4('K', 'Y', 'A', '2')
#define QDH_AUTHOR_NOA0 SHEN_NAME4('N', 'O', 'A', '0')
#define QDH_AUTHOR_NOA1 SHEN_NAME4('N', 'O', 'A', '1')
#define QDH_MOTION_IDLE 0xf003
#define QDH_MOTION_START 0x1cd8
#define QDH_MOTION_WALK 0x1cdb
#define QDH_MOTION_LEAN_RIGHT 0x1ccc
#define QDH_MOTION_RECOVER_RIGHT 0x1cd0
#define QDH_MOTION_EXIT 0x1cdf
#define QDH_MOTION_CALL 0x1ce5
#define BRIDGE_DUMMY SHEN_NAME4('d', 'u', 'm', 'm')
#define BRIDGE_MODEL SHEN_NAME4('h', 'a', 's', 'i')
extern BridgeBendingDefinition qdhBridgeDefinition;
extern QdhStageDefinition *QDH_STAGES[4];
extern BridgeQteAction QDH_ACTIONS[4];
extern shen_name QDH_CHARACTERS[3];
extern int qdhVoiceFade;
void QdhMain(int entry) __attribute__((section(".text.entry")));
void InitializeQdhEvent(HLibTask *task, int entry);
void QdhEventCallback(void *data);
int QdhFailureLevel(QdhEventWork *work);
void RecordQdhFailure(QdhEventWork *work, int level);
int StartQdhRenCrossing(QdhEventWork *work);
int StartQdhAuthor(QdhEventWork *work);
int WaitQdhAuthor(QdhEventWork *work);
void QdhVoiceFadeCallback(void *data);
void QueueQdhVoiceFade(int frames, int delay);
void HideQdhCharacter(shen_name character);
void ShowQdhCharacter(shen_name character);
void HideQdhProp(shen_name character);
void ShowQdhProp(shen_name character);

#if defined(SHENMUE_AREA_QDH_SECOND)
#define QDH_PACKAGE_NAME "QDH2"
#define QDH_SCRIPT_NAME "QDH2.EV3"
#define QDH_CUTSCENE_NAME "0303E000.smp"
#define QDH_AUDIO_NAME "0303E000"
#else
#define QDH_PACKAGE_NAME "QDH1"
#define QDH_SCRIPT_NAME "QDH1.EV3"
#define QDH_CUTSCENE_NAME "0289A000.smp"
#define QDH_AUDIO_NAME "0289A000"
#endif

typedef char QdhStageSize[(sizeof(QdhStageDefinition) == 72) ? 1 : -1];
typedef char QdhWorkSize[(sizeof(QdhEventWork) == 60) ? 1 : -1];
#endif
