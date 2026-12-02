#ifndef SHENMUE_S2_AREAS_HASI_DC_H
#define SHENMUE_S2_AREAS_HASI_DC_H
#include <stddef.h>
#include "s2/event_queued_dc.h"
#include "s2/bridge_bending_dc.h"
typedef struct HasiStageDefinition {
    shen_name character;
    int steps[5][2];
    int reversed;
    float scale;
    int qteTime;
    shen_name author;
    int camera;
} HasiStageDefinition;
typedef struct HasiEventWork {
    HLibTask *task;
    int entry, state;
    const HasiStageDefinition *definition;
    int qteTime;
    int sequence, step;
    unsigned int action;
    Vector3 translation;
    Vector3i rotation;
    shen_name author;
    const BridgeQteAction *actions;
    Vector3 previousPosition;
} HasiEventWork;
typedef struct HasiStageRestoreDefinition {
    shen_name stage, first, second;
    float scale;
} HasiStageRestoreDefinition;
#define HASI_RYO SHEN_NAME4('R', 'Y', 'O', '_')
#define HASI_CAMERA SHEN_NAME4('d', 'c', 'a', 'm')
#define HASI_RETURN_AREA SHEN_NAME4('Q', 'D', '0', '1')
#define HASI_STAGE_1 SHEN_NAME4('1', 'B', 'A', 'S')
#define HASI_STAGE_2 SHEN_NAME4('2', 'B', 'A', 'S')
#define HASI_STAGE_3 SHEN_NAME4('3', 'B', 'A', 'S')
#define HASI_STAGE_4 SHEN_NAME4('4', 'B', 'A', 'S')
#define HASI_STAGE_5 SHEN_NAME4('5', 'B', 'A', 'S')
#define HASI_STAGE_6 SHEN_NAME4('6', 'B', 'A', 'S')
#define HASI_STAGE_7 SHEN_NAME4('7', 'B', 'A', 'S')
#define HASI_STAGE_8 SHEN_NAME4('8', 'B', 'A', 'S')
#define HASI_STAGE_9 SHEN_NAME4('9', 'B', 'A', 'S')
#define HASI_AUTHOR_0 SHEN_NAME4('A', 'U', 'H', '0')
#define HASI_AUTHOR_1 SHEN_NAME4('A', 'U', 'H', '1')
#define HASI_AUTHOR_2 SHEN_NAME4('A', 'U', 'H', '2')
#define HASI_AUTHOR_3 SHEN_NAME4('A', 'U', 'H', '3')
#define HASI_AUTHOR_4 SHEN_NAME4('A', 'U', 'H', '4')
#define HASI_AUTHOR_5 SHEN_NAME4('A', 'U', 'H', '5')
#define HASI_AUTHOR_6 SHEN_NAME4('A', 'U', 'H', '6')
#define HASI_AUTHOR_7 SHEN_NAME4('A', 'U', 'H', '7')
#define HASI_AUTHOR_8 SHEN_NAME4('A', 'U', 'H', '8')
#define HASI_AUTHOR_9 SHEN_NAME4('A', 'U', 'H', '9')
#define HASI_AUTHOR_A SHEN_NAME4('A', 'U', 'H', 'a')
#define HASI_AUTHOR_B SHEN_NAME4('A', 'U', 'H', 'b')
#define BRIDGE_DUMMY SHEN_NAME4('d', 'u', 'm', 'm')
#define BRIDGE_MODEL SHEN_NAME4('h', 'a', 's', 'i')
#define EVNT SHEN_NAME4('E', 'V', 'N', 'T')
extern BridgeBendingDefinition hasiBridgeDefinition;
void HasiMain(int entry) __attribute__((section(".text.entry")));
void InitializeHasiEvent(HLibTask *task, int entry);
void InitializeHasiAuth(HLibTask *task, int entry);
void HasiEventCallback(void *data);
void HasiAuthCallback(void *data);
int HasiFailureLevel(void);
void RecordHasiFailure(int level);
int StartHasiAuthor(HasiEventWork *work);
int WaitHasiAuthor(HasiEventWork *work);
void HasiVoiceFadeCallback(void *data);
void QueueHasiVoiceFade(int frames, int delay);
void RestoreHasiStages(void);
typedef char HasiStageSize[(sizeof(HasiStageDefinition) == 64) ? 1 : -1];
typedef char HasiWorkSize[(sizeof(HasiEventWork) == 76) ? 1 : -1];

#endif
