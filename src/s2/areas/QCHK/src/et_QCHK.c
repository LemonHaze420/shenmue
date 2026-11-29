#include "s2/event_queued_dc.h"
#define RYO SHEN_NAME4('R', 'Y', 'O', '_')
typedef struct QchkWork {
    int reserved00;
    HLibTask *self;
    unsigned int state;
} QchkWork;
void QchkCallback(void *data);
void FinishQchk(QchkWork *work);
void QueueQchkMessage(void *text);
void QchkMessageCallback(void *data);
void __attribute__((section(".text.entry"))) QchkMain(unsigned char *argument) {
    HLibTask *task = FTBL.HLib_EnqueueTaskWithParameter(QchkCallback, 5, 11, sizeof(QchkWork), TASK_EVNT);
    QchkWork *work = (QchkWork *)FTBL.HLib_GetTaskParameter(task);
    work->self = task;
    work->state = *argument;
    FTBL.SetPlayerControlEnabled(0);
    switch (work->state) {
    case 1:
        FTBL.EV_FreeAuthorPak(1, "0206");
        break;
    case 2:
        FTBL.EV_FreeAuthorPak(1, "0223");
        break;
    case 3:
        FTBL.EV_FreeAuthorPak(1, "0230");
        break;
    case 4:
    case 5:
        FTBL.EV_FreeAuthorPak(1, "0231");
        FTBL.EV_FreeAuthorPak(1, "0232");
        break;
    case 6:
        FTBL.EV_FreeAuthorPak(1, "0294");
        break;
    case 7:
        FTBL.EV_FreeAuthorPak(1, "0244");
        break;
    case 8:
        FTBL.EV_FreeAuthorPak(1, "0246");
        break;
    default:
        FTBL.EventAssertNullsub(__FILE__, 75);
        break;
    }
}
void QchkCallback(void *data) {
    QchkWork *work = (QchkWork *)data;
    int frames = 0;
    switch (work->state) {
    case 1:
        EVT_AT_SetMot(RYO, 0xf003, 0, 1, 0x80000000, 0);
        EVT_AT_SetVoice("0206A001", 0);
        work->state = 99;
        frames = 45;
        break;
    case 2:
        EVT_AT_SetMot(RYO, 0xf003, 0, 1, 0x80000000, 0);
        EVT_AT_SetVoice("0223A001", 0);
        work->state = 99;
        frames = 40;
        break;
    case 3:
        EVT_AT_SetMot(RYO, 0xf003, 0, 1, 0x80000000, 0);
        EVT_AT_SetVoice("0230B001", 0);
        EVT_AT_SetVoice("0230A001", 70);
        EVT_AT_SetVoice("0230B002", 132);
        EVT_AT_SetVoice("0230B003", 211);
        work->state = 99;
        frames = 180;
        break;
    case 4:
    case 5:
        EVT_AT_SetMot(RYO, 0xf003, 0, 1, 0x80000000, 0);
        EVT_AT_SetVoice("0231B001", 0);
        EVT_AT_SetVoice("0231A001", 88);
        EVT_RepeatCall(QueueQchkMessage, "オーサ", 90, 1);
        EVT_AT_SetVoice("0232C001", 141);
        EVT_AT_SetVoice("0232A005", 194);
        EVT_AT_SetVoice("0232A006", 256);
        EVT_AT_SetVoice("0232C002", 335);
        work->state = 99;
        frames = 320;
        break;
    case 6:
        EVT_AT_SetMot(RYO, 0xf003, 0, 1, 0x80000000, 0);
        EVT_AT_SetVoice("0294A001", 0);
        EVT_AT_SetVoice("0294B001", 79);
        work->state = 99;
        frames = 90;
        break;
    case 7:
        EVT_AT_SetMot(RYO, 0xf003, 0, 1, 0x80000000, 0);
        EVT_AT_SetVoice("0244A001", 0);
        EVT_AT_SetVoice("0244B001", 120);
        work->state = 99;
        frames = 95;
        break;
    case 8:
        EVT_AT_SetMot(RYO, 0xf003, 0, 1, 0x80000000, 0);
        EVT_AT_SetVoice("0246A001", 0);
        EVT_AT_SetVoice("0246A002", 35);
        EVT_AT_SetVoice("0246B001", 97);
        EVT_AT_SetVoice("0246B002", 203);
        EVT_AT_MenCtrl(20, 0, 0, 0, 0, 255, 0, 0, 0, 300);
        work->state = 98;
        frames = 320;
        break;
    case 98:
    case 99:
        FinishQchk(work);
        break;
    default:
        FTBL.EventAssertNullsub(__FILE__, 150);
        break;
    }
    if (frames)
        FTBL.HLib_SetupTaskDelay(frames);
}
void FinishQchk(QchkWork *work) {
    FTBL.EV_NPC_NewLoadSw_0(1);
    FTBL.HLib_ResolveDeferredCallback(FTBL.HLib_GetCurrentParentTask());
    FTBL.SetPlayerControlEnabled(1);
    if (work->state == 98)
        FTBL.EV_scenQueueLoad(g_actNumber, SHEN_NAME4('Q', 'D', 'K', 'J'), 1);
    FTBL.EV_HLKillOtherHierarchyTask(work->self);
}
void QueueQchkMessage(void *text) {
    HLibTask *task = FTBL.HLib_EnqueueTaskWithoutParameter(QchkMessageCallback, 4, 11, TASK_EVNT);
    FTBL.dbgPrintEventMessage((char *)text);
    FTBL.HLib_SetupTimedTask(task, 40);
}
void QchkMessageCallback(void *data) {
    FTBL.ctrlStopSubtitles();
    FTBL.HLib_DestroyCurrentTask();
}
