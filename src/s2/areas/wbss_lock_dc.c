#define WBSS_NATIVE_LOCKON 1
#include "wbss_event_dc.h"
void StartWarehouseLockonSequence(void) {

    shen_name target = ((shen_name(*)(unsigned int))FTBL.srchGetTargetName)(0);
    if (target == SHEN_NAME4('M', 'A', '0', '1')) {
        if (FTBL.GetBattleDataConfig(2, SHEN_NAME4('B', 'T', 'E', 'V'))) {
            FTBL.HLib_EnqueueTaskWithoutParameter(WarehouseLockonFirst, 4, 11, SHEN_NAME4('s', 'a', 'p', '_'));
            warehouseLockonTicks = 0;
            FTBL.srchReset();
            FTBL.EV_EnableCharacterDisplay(WBSS_RYO);
            FTBL.SetPlayerControlEnabled(0);
            FTBL.EV_pakUtils(PAK_TASK, PAK_SET_CURRENT_NAMED, "SUS2", 0, 0);
            FTBL.camCtrlSetState(0);
            FTBL.EVS_LoopCamera(1038, 0, 0);
        } else {
            FTBL.GetBattleDataConfig(0, SHEN_NAME4('B', 'T', 'E', 'V'));
        }
    } else if (target == SHEN_NAME4('M', 'A', '0', '2')) {
        if (FTBL.GetBattleDataConfig(2, SHEN_NAME4('B', 'T', 'E', 'V'))) {
            FTBL.HLib_EnqueueTaskWithoutParameter(WarehouseLockonSecond, 4, 11, SHEN_NAME4('s', 'a', 'p', '_'));
            warehouseLockonTicks = 0;
            FTBL.srchReset();
            FTBL.EV_EnableCharacterDisplay(WBSS_RYO);
            FTBL.SetPlayerControlEnabled(0);
            FTBL.EV_pakUtils(PAK_TASK, PAK_SET_CURRENT_NAMED, "SUS2", 0, 0);
            FTBL.camCtrlSetState(0);
            FTBL.EVS_LoopCamera(1039, 0, 0);
        } else {
            FTBL.GetBattleDataConfig(0, SHEN_NAME4('B', 'T', 'E', 'V'));
        }
    } else
        return;
}

void WarehouseLockonFirst(void *data) {
    warehouseLockonTicks = warehouseLockonTicks + 1;
    switch (warehouseLockonTicks) {
    case 1:
        FTBL.EV_PlayDialogue("0031A067");
        {
            Vector3 position = {335.78f, 127.88f, 239.67f};
            Vector3i rotation = {0, 0, 0};
            Vector3 look = {336.276001f, 130.235001f, 237.685898f};
            FTBL.EV_AT_SetPos(WBSS_RYO, 0x38000000, &position);
            FTBL.EV_AT_SetAngY_0(WBSS_RYO, 0x38000000, &rotation, 0);
            FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(WBSS_RYO), &look, 1);
            FTBL.SetHighModelAndFaceFlagsForChara(FTBL.ctrlGetCharaByName(WBSS_RYO), 1, 20, 0.6f);
        }
        break;
    case 120:
        FTBL.EV_pakUtils(PAK_TASK, PAK_SET_CURRENT_NAMED, "SUS2", 0, 0);
        FTBL.EV_EnableCharacterDisplay(WBSS_RYO);
        FTBL.mtwkSetRequestedRootMode(FTBL.scenFindMotionwork(WBSS_RYO), 0);
        FTBL.SetMotionFrameTime(FTBL.scenFindMotionwork(WBSS_RYO), 0, 0);
        FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(WBSS_RYO), 0xf002, 0);
        FTBL.EV_pakUtils(PAK_TASK, PAK_SET_CURRENT_NAMED, "SUS2", 0, 0);
        FTBL.EVS_LoopCamera(1037, 0xffffffff, 0xffffffff);
        FTBL.EV_PlayDialogue("0031A068");
        break;
    case 270:
        FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(WBSS_RYO), 0, 0);
        FTBL.camCtrlSetFovTransitionTo(1);
        FTBL.camCtrlSetState(0);
        FTBL.SetPlayerControlEnabled(1);
        FTBL.HLib_DestroyCurrentTask();
        break;
    }
}

void WarehouseLockonSecond(void *data) {
    warehouseLockonTicks = warehouseLockonTicks + 1;
    switch (warehouseLockonTicks) {
    case 1: {
        FTBL.EV_PlayDialogue("0031A066");
        {
            Vector3 position = {337.16f, 127.88f, 239.66f};
            Vector3i rotation = {0, 0, 0};
            Vector3 look = {337.179993f, 130.309998f, 237.600006f};
            FTBL.EV_AT_SetPos(WBSS_RYO, 0x38000000, &position);
            FTBL.EV_AT_SetAngY_0(WBSS_RYO, 0x38000000, &rotation, 0);
            FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(WBSS_RYO), &look, 1);
            FTBL.SetHighModelAndFaceFlagsForChara(FTBL.ctrlGetCharaByName(WBSS_RYO), 1, 20, 0.6f);
        }
        break;
    }
    case 120: {
        FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(WBSS_RYO), 0, 0);
        FTBL.camCtrlSetFovTransitionTo(1);
        FTBL.camCtrlSetState(0);
        FTBL.SetPlayerControlEnabled(1);
        FTBL.HLib_DestroyCurrentTask();
        break;
    }
    }
}
