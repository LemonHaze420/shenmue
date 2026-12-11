#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/areas/VEND/src/vend.h"

int VendingInsertCoin(int cash) {
    EVT_AT_SetPosAng(ID_RYO, vendMachine, 0.0f, 1.0f, 0.0f, 0);
    EVT_AT_SetMot(ID_RYO, 5060, 0.0f, 1.0f, 0x40000000, 0);
    EVT_AT_SetCam(1103, vendMachine, vendMachine, 0, 0, 0);
    EVT_AT_SetSound(1481, 30);
    EVT_AT_SetSound(191, 125);
    EVT_AT_StartMoneyCount(cash, 70);
    return 170;
}

int VendingLiftCan(int sound) {
    Vector3 first, second;
    Vector3i rotation;
    int delay = 290;
    Queue_EVT_AT_Cling(ID_CAN, ID_RYO, 14, &vendCanAttachment, &vendCanRotation, 82, 0);
    EVT_AT_CharaDisp(ID_HAND, 0, 1);
    EVT_AT_CharaDisp(ID_RYO, 0, 0);
    EVT_AT_CharaDisp(ID_CAN, 82, 0);
    EVT_AT_SetPosAng(ID_RYO, ID_MACHINE, 0, 1, 0, 0);
    EVT_AT_SetMot(ID_RYO, 5062, 0, 1, 0x40000000, 0);
    EVT_AT_SetCam(1104, ID_MACHINE, ID_MACHINE, 0, 0, 0);
    EVT_AT_SetSound(198, 80);
    if (sound == 0)
        EVT_AT_SetSound(195, delay);
    else
        EVT_AT_SetSound(196, delay);
    FTBL.DebugLogToFileRemoved("ET_VendAuto02 --- START \n");
    FTBL.DebugLogToFileRemoved(" ID = %d\n", ID_CAN);
    FTBL.scenApplyPosOrRotToChildId(ID_CAN, 152, &first, &rotation, 2);
    FTBL.scenApplyPosOrRotToChildId(ID_CAN, 153, &second, &rotation, 2);
    second.y -= 100.f;
    FTBL.DebugLogToFileRemoved(" X, Y, Z = <%f, %f, %f>\n", first.x, first.y, first.z);
    FTBL.DebugLogToFileRemoved(" X, Y, Z = <%f, %f, %f>\n", second.x, second.y, second.z);
    QueueVendingPart(ID_CAN, 153, &first, &rotation, delay);
    QueueVendingPart(ID_CAN, 152, &second, &rotation, delay);
    FTBL.DebugLogToFileRemoved("ET_VendAuto02 --- END \n");
    return 170;
}

int VendingLiftWinningCan(void) {
    FTBL.GetMotionFrameCount(5062);
    FTBL.GetMotionFrameCount(5061);
    Queue_EVT_AT_Cling(ID_CAN, ID_RYO, 14, &vendWinningAttachment, &vendWinningRotation, 82, 0);
    EVT_AT_CharaDisp(ID_HAND, 0, 1);
    EVT_AT_CharaDisp(ID_RYO, 0, 0);
    EVT_AT_CharaDisp(ID_CAN, 82, 0);
    EVT_AT_SetPosAng(ID_RYO, ID_MACHINE, 0, 1, 0, 0);
    EVT_AT_SetMot(ID_RYO, 5062, 0, 1, 0x40000000, 0);
    EVT_AT_SetCam(1104, ID_MACHINE, ID_MACHINE, 0, 0, 0);
    EVT_AT_SetCam(1109, ID_MACHINE, ID_MACHINE, 0, 0, 110);
    EVT_AT_SetSound(198, 80);
    EVT_AT_CharaDisp(ID_MACHINE, 230, 1);
    EVT_AT_CharaDisp(ID_CAN, 230, 1);
    EVT_AT_SetMot(ID_RYO, 5061, 0, 1, 0x40000000, 200);
    EVT_AT_SetCam(1110, ID_MACHINE, ID_MACHINE, 0, 0, 200);
    Queue_EVT_AT_CtrlHandUp_1(ID_RYO, 0, vendPrizeHandCommand, 5, 230);
    EVT_AT_CharaDisp(ID_MACHINE, 390, 0);
    EVT_AT_SetFaceLooks(ID_RYO, 4, 30, .5f, 230);
    EVT_AT_SetFaceLooks(ID_RYO, 3, 30, .3f, 280);
    return 390;
}

int VendingDrink(int delay) {
    int detach;
    Queue_EVT_AT_Cling(ID_CAN, ID_RYO, 14, 0, 0, (detach = delay + 690), 1);
    EVT_AT_CharaDisp(ID_CAN, detach, 1);
    EVT_AT_SetMot(ID_RYO, 5059, 0, 1, 0, delay);
    EVT_AT_SetCam(1105, ID_MACHINE, ID_MACHINE, 0, 0, delay);
    EVT_AT_SetCam(1106, ID_MACHINE, ID_MACHINE, 0, 0, delay + 575);
    EVT_AT_SetSound(192, delay + 210);
    EVT_AT_SetSound(192, delay + 285);
    EVT_AT_SetSound(192, delay + 470);
    EVT_AT_SetSound(197, detach);
    EVT_AT_SetFaceLooks(ID_RYO, 3, 30, .5f, delay + 200);
    EVT_AT_SetFaceLooks(ID_RYO, 0, 30, 1.f, delay + 300);
    return delay + 765;
}

static const float vendInterpolation[8] = {0, .022727f, .113636f, .318182f, .681818f, .886364f, .977273f, 1};
int InterpolateVendingHand(const Vector3 *target, const Vector3 *start, int step, int delay) {
    int i;
    for (i = 0; i < 8; i += step) {
        shen_name machine = vendMachine;
        const float *p = (const float *)target;
        float x, y, z;
        x = (*p++ - start->x) * vendInterpolation[i] + start->x;
        y = (*p - start->y) * vendInterpolation[i] + start->y;
        p = (const float *)target + 2;
        z = (*p - start->z) * vendInterpolation[i] + start->z;
        EVT_AT_SetPos(ID_BASE, machine, x, y, z, i + delay);
    }
    return 8 / step + delay;
}

int PressVendingButton(const Vector3 *button) {
    Vector3 pressed, target;
    int begin, end;
    target.x = button->x;
    target.y = button->y - 0.01f;
    target.z = button->z;
    *(int *)&pressed.x = *(int *)&target.x;
    *(int *)&pressed.y = *(int *)&target.y;
    *(int *)&pressed.z = *(int *)&target.z;
    target.x = pressed.x;
    target.y = pressed.y;
    target.z = pressed.z - 0.008f;
    begin = InterpolateVendingHand(&pressed, button, 1, 7);
    QueueVendingHandWait(ID_HAND, 0, vendWaitHandCommand, 5, 5);
    end = InterpolateVendingHand(&target, &pressed, 4, begin);
    end = InterpolateVendingHand(&pressed, &target, 4, end);
    EVT_AT_CharaDisp(ID_RYO, 0, 1);
    EVT_AT_SetCam(1102, vendMachine, vendMachine, 0, 0, 0);
    EVT_AT_SetSound(190, end - 2);
    EVT_AT_SetSound(193, end);
    return end;
}

int VendingNoMoney(void) {
    EVT_AT_StartMoneyCount(0, 10);
    EVT_AT_SetPosAng(ID_RYO, ID_MACHINE, 0, 1, 0, 0);
    EVT_AT_SetCam(1111, ID_MACHINE, ID_MACHINE, 0, 0, 0);
    return 70;
}

void VendingItemCallback(void *data) {
    int *work = (int *)data;
    FTBL.AddInventoryItem(work[1], 1, 1);
    if (work[0])
        FTBL.HLib_DestroyCurrentTask();
}

void QueueVendingItem(int item, int delay) {
    if (delay != 0) {
        HLibTask *task = FTBL.HLib_EnqueueTaskWithParameter(VendingItemCallback, 6, 11, 8, TASK_EVNT);
        int *work;
        if (delay > 0)
            FTBL.HLib_SetupTimedTask(task, delay);
        work = FTBL.HLib_GetTaskParameter(task);
        work[0] = 1;
        work[1] = item;
    } else
        FTBL.AddInventoryItem(item, 1, 1);
}

void eVEND_EVT_CHAR_PARTS_GET(void *data) {
    VendRetailPart *work = data;
    FTBL.scenApplyPosOrRotToChildId(work->character, work->part, &work->position, &work->rotation, 0);
    if (work->cleanup)
        FTBL.HLib_DestroyCurrentTask();
}

void QueueVendingPart(shen_name character, int part, Vector3 *position, Vector3i *rotation, int delay) {
    if (delay) {
        HLibTask *task = FTBL.HLib_EnqueueTaskWithParameter(eVEND_EVT_CHAR_PARTS_GET, 6, 11, sizeof(VendRetailPart), TASK_EVNT);
        VendRetailPart *work;
        if (delay > 0)
            FTBL.HLib_SetupTimedTask(task, delay);
        work = FTBL.HLib_GetTaskParameter(task);
        work->cleanup = 1;
        work->character = character;
        work->part = part;
        work->position.x = position->x;
        work->position.y = position->y;
        work->position.z = position->z;
        work->rotation.x = rotation->x;
        work->rotation.y = rotation->y;
        work->rotation.z = rotation->z;
    } else {
        VendRetailPart work;
        work.cleanup = 0;
        work.character = character;
        work.part = part;
        work.position.x = position->x;
        work.position.y = position->y;
        work.position.z = position->z;
        work.rotation.x = rotation->x;
        work.rotation.y = rotation->y;
        work.rotation.z = rotation->z;
        FTBL.scenApplyPosOrRotToChildId(character, part, position, rotation, 0);
    }
}

int HideVendingLamps(void) {
    Vector3 position;
    Vector3i rotation;
    int i;
    FTBL.DebugLogToFileRemoved("**** END_VendAuto10  ***\n");
    for (i = 0; i < 8; i++) {
        FTBL.scenApplyPosOrRotToChildId(ID_MACHINE, vendLamps.parts[i], &position, &rotation, 2);
        vendLamps.positions[i].x = position.x;
        vendLamps.positions[i].y = position.y;
        vendLamps.positions[i].z = position.z;
        position.z += .1f;
        FTBL.scenApplyPosOrRotToChildId(ID_MACHINE, vendLamps.parts[i], &position, 0, 0);
    }
    return 0;
}

void RestoreVendingLamps(void *data) {
    VendLamps *lamps = (VendLamps *)data;
    int i;
    for (i = 0; i < 8; i++) {
        if (lamps->selected != lamps->parts[i])
            FTBL.scenApplyPosOrRotToChildId(vendMachine, lamps->parts[i], &lamps->positions[i], 0, 0);
        else if (lamps->selected == lamps->parts[i])
            FTBL.DebugLogToFileRemoved("@@@   part == lamp[%d]\n", i);
    }
}

int ShowVendingLamps(VendLamps *lamps) {
    int i;
    for (i = 0; i < 8; i++)
        FTBL.scenApplyPosOrRotToChildId(vendMachine, lamps->parts[i], &lamps->positions[i], 0, 0);
    return 0;
}

int GetVendingAutoWaitState(void) {
    HLibTask *task = FTBL.HLib_GetCurrentTask();
    return ((VendAutoWait *)FTBL.HLib_GetTaskParameter(task))->state;
}

int FinishVendingAutoWait(void) {
    HLibTask *task = FTBL.HLib_GetCurrentTask();
    return ((VendAutoWait *)FTBL.HLib_GetTaskParameter(task))->state = 5;
}

void eVEND_ET_SetVendAutoWait(void *data) {
    VendAutoWait *work = (VendAutoWait *)data;
    switch (work->state) {
    case 0:
    case 1:
        if (work->timer >= work->begin) {
            work->callback(work->argument);
            work->state = 2;
        } else
            work->state = 1;
        break;
    case 2:
        if (work->timer < work->end)
            work->callback(work->argument);
        else
            work->state = 3;
        break;
    case 3:
    case 4:
    case 5:
        FTBL.EV_HLKillOtherHierarchyTask(work->task);
        break;
    }
    work->timer++;
}

int QueueVendingAutoWait(HLibTaskCallback callback, void *argument, int begin, int end) {
    if (begin >= end)
        end = begin + 1;
    if (!callback || ((unsigned int)callback & 1))
        return 0;
    {
        HLibTask *task = FTBL.HLib_EnqueueTaskWithParameter(eVEND_ET_SetVendAutoWait, 3, 11, sizeof(VendAutoWait), TASK_EVNT);
        VendAutoWait *work = (VendAutoWait *)FTBL.HLib_GetTaskParameter(task);
        work->task = task;
        work->begin = begin;
        work->end = end;
        work->timer = work->state = 0;
        work->callback = callback;
        work->argument = argument;
    }
    return end;
}

int GetVendingMachineColour(const shen_name *scene) {
    int i;
    for (i = 0; vendColours; i++) {
        if (vendColours[i].map == *scene)
            return vendColours[i].colour;
    }
    return 0;
}
#endif
