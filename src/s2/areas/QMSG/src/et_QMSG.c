#include "s2/event_library_tail_dc.h"
#include "qmsg_messages.inc"
int selectedQmsgEntry;
void QmsgDispatchCallback(void *data);
void QmsgFadeInCallback(void *data);
void QmsgChaseMessageCallback(void *data);
void QmsgReturnFromChase(void *data);
void QmsgGhostHallMessageCallback(void *data);
void QmsgReturnFromGhostHall(void *data);
void QmsgRenMessageCallback(void *data);
void __attribute__((section(".text.entry"))) QmsgMain(int entry) {
    const char *message;
    HLibTask *task;
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, qmsgPackage, 0, 0);
    FTBL.EV_NPC_NewLoadSw_0(1);
    selectedQmsgEntry = entry;
    switch (entry) {

    case 0x130:
        message = qmsgMessage1;
        break;

    case 0x306:
        message = qmsgMessage2;
        break;

    case 0x136:
        message = qmsgMessage3;
        break;

    case 0x19d:
        message = qmsgMessage4;
        break;

    case 0x19b:
        message = qmsgMessage5;
        break;

    case 0x19c:
        message = qmsgMessage6;
        break;

    case 0x131:
        message = qmsgMessage7;
        break;

    case 0x102:
        message = qmsgMessage8;
        break;

    case 0x103:
        message = qmsgMessage9;
        break;

    case 0x1ff:
        message = qmsgMessage10;
        break;

    case 0x104:
        message = qmsgMessage11;
        break;

    case 0x137:
        message = qmsgMessage12;
        break;

    case 0x138:
        message = qmsgMessage13;
        break;

    case 0x139:
        message = qmsgMessage14;
        break;

    case 0x13a:
        message = qmsgMessage15;
        break;

    case 0x13b:
        message = qmsgMessage16;
        break;

    case 0x13c:
        message = qmsgMessage17;
        break;

    case 0x110:
        message = qmsgMessage18;
        break;

    case 0x13d:
        message = qmsgMessage19;
        break;

    case 0x13e:
        message = qmsgMessage20;
        break;

    case 0x1a6:
        message = qmsgMessage21;
        break;

    case 0x13f:
        message = qmsgMessage22;
        break;

    case 0x1a7:
        message = qmsgMessage23;
        break;

    case 0x109:
        message = qmsgMessage24;
        break;

    case 0x10b:
        message = qmsgMessage25;
        break;

    case 0x18c:
        message = qmsgMessage26;
        break;

    case 0x10d:
        message = qmsgMessage27;
        break;

    case 0x18d:
        message = qmsgMessage28;
        break;

    case 0x107:
        message = qmsgMessage29;
        break;

    case 0x113:
    case 0x124:
        message = qmsgMessage30;
        break;

    case 0x3c2:
        message = qmsgMessage31;
        break;

    case 0x132:
        message = qmsgMessage32;
        break;

    case 0x133:
        message = qmsgMessage33;
        break;

    case 0x114:
        message = qmsgMessage34;
        break;

    case 0x115:
        message = qmsgMessage35;
        break;

    case 0x116:
        message = qmsgMessage36;
        break;

    case 0x117:
        message = qmsgMessage37;
        break;

    case 0x143:
        message = qmsgMessage38;
        break;

    case 0x119:
        message = qmsgMessage39;
        break;

    case 0x11b:
        message = qmsgMessage40;
        break;

    case 0x141:
        message = qmsgMessage41;
        break;

    case 0x1a8:
        message = qmsgMessage42;
        break;

    case 0x11c:
        message = qmsgMessage43;
        break;

    case 0x11e:
        message = qmsgMessage44;
        break;

    case 0x11f:
        message = qmsgMessage45;
        break;

    case 0x142:
        message = qmsgMessage46;
        break;

    case 0x1e3:
        message = qmsgMessage47;
        break;

    case 0x1e4:
        message = qmsgMessage48;
        break;

    case 0x1e5:
        message = qmsgMessage49;
        break;

    case 0x1f2:
        message = qmsgMessage50;
        break;

    case 499:
        message = qmsgMessage51;
        break;

    case 0x120:
        message = qmsgMessage52;
        break;

    case 0x10e:
        message = qmsgMessage53;
        break;

    case 0x148:
        message = qmsgMessage54;
        break;

    case 0x111:
        message = qmsgMessage55;
        break;

    case 0x176:
        message = qmsgMessage56;
        break;

    case 0x127:
        message = qmsgMessage57;
        break;

    case 0x125:
        message = qmsgMessage58;
        break;

    case 0x126:
        message = qmsgMessage59;
        break;

    case 0x128:
        message = qmsgMessage60;
        break;

    case 0x129:
        message = qmsgMessage61;
        break;

    case 0x177:
        message = qmsgMessage62;
        break;

    case 0x178:
        message = qmsgMessage63;
        break;

    case 0x179:
        message = qmsgMessage64;
        break;

    case 0x12e:
        message = qmsgMessage65;
        break;

    case 0x17a:
        message = qmsgMessage66;
        break;

    case 0x17b:
        message = qmsgMessage67;
        break;

    case 0x17c:
        message = qmsgMessage68;
        break;

    case 0x17d:
        message = qmsgMessage69;
        break;

    case 0x187:
        message = qmsgMessage70;
        break;

    case 0x188:
        message = qmsgMessage71;
        break;

    case 0x189:
        message = qmsgMessage72;
        break;

    case 0x18a:
        message = qmsgMessage73;
        break;

    case 0x16f:
        message = qmsgMessage74;
        break;

    case 0x184:
        message = qmsgMessage75;
        break;

    case 0x185:
        message = qmsgMessage76;
        break;

    case 0x186:
        message = qmsgMessage77;
        break;

    case 0x170:
        message = qmsgMessage78;
        break;

    case 0x149:
        message = qmsgMessage79;
        break;

    case 0x14b:
        message = qmsgMessage80;
        break;

    case 0x14c:
        message = qmsgMessage81;
        break;

    case 0x14d:
        message = qmsgMessage82;
        break;

    case 0x14e:
        message = qmsgMessage83;
        break;

    case 0x14a:
        message = qmsgMessage84;
        break;

    case 0x151:
        message = qmsgMessage85;
        break;

    case 0x152:
        message = qmsgMessage86;
        break;

    case 0x153:
        message = qmsgMessage87;
        break;

    case 0x154:
        message = qmsgMessage88;
        break;

    case 0x155:
        message = qmsgMessage89;
        break;

    case 0x156:
        message = qmsgMessage90;
        break;

    case 0x157:
        message = qmsgMessage91;
        break;

    case 0x158:
        message = qmsgMessage92;
        break;

    case 0x159:
        message = qmsgMessage93;
        break;

    case 0x15a:
        message = qmsgMessage94;
        break;

    case 0x15b:
        message = qmsgMessage95;
        break;

    case 0x150:
        message = qmsgMessage96;
        break;

    case 0x15d:
        message = qmsgMessage97;
        break;

    case 0x15c:
        message = qmsgMessage98;
        break;

    case 0x15e:
        message = qmsgMessage99;
        break;

    case 0x15f:
        message = qmsgMessage100;
        break;

    case 0x160:
        message = qmsgMessage101;
        break;

    case 0x161:
        message = qmsgMessage102;
        break;

    case 0x162:
        message = qmsgMessage103;
        break;

    case 0x18b:
        message = qmsgMessage104;
        break;

    case 299:
        message = qmsgMessage105;
        break;

    case 0x12a:
        message = qmsgMessage106;
        break;

    case 0x135:
        message = qmsgMessage107;
        break;

    case 0x1a9:
        message = qmsgMessage108;
        break;

    case 0x1aa:
        message = qmsgMessage109;
        break;

    case 0x1ab:
        message = qmsgMessage110;
        break;

    case 0x163:
        message = qmsgMessage111;
        break;

    case 0x164:
        message = qmsgMessage112;
        break;

    case 0x165:
        message = qmsgMessage113;
        break;

    case 0x171:
        message = qmsgMessage114;
        break;

    case 0x172:
        message = qmsgMessage115;
        break;

    case 0x166:
        message = qmsgMessage116;
        break;

    case 0x167:
        message = qmsgMessage117;
        break;

    case 0x168:
        message = qmsgMessage118;
        break;

    case 0x1ac:
        message = qmsgMessage119;
        break;

    case 0x1ad:
        message = qmsgMessage120;
        break;

    case 0x1ae:
        message = qmsgMessage121;
        break;

    case 0x169:
        message = qmsgMessage122;
        break;

    case 0x16a:
        message = qmsgMessage123;
        break;

    case 0x16c:
        message = qmsgMessage124;
        break;

    case 0x16d:
        message = qmsgMessage125;
        break;

    case 300:
        message = qmsgMessage126;
        break;

    case 0x268:
        message = qmsgMessage127;
        break;
    default:
        message = qmsgMessage128;
        break;
    }

    FTBL.SetPlayerControlEnabled(0);
    FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(SHEN_NAME4('R', 'Y', 'O', '_')), 0xf003, 0);
    FTBL.SetScreenFilmFade(30, 0, 0, 0, 0, 255, 0, 0, 0);
    QueueEventMessage(message, 30, 60);
    task = FTBL.HLib_EnqueueTaskWithoutParameter(QmsgDispatchCallback, 6, 11, SHEN_NAME4('m', 'e', 's', 'g'));
    FTBL.HLib_SetupTimedTask(task, 90);
}
void QmsgDispatchCallback(void *data) {
    Vector3 position;
    switch (selectedQmsgEntry) {
    case 0x130:
        FTBL.scenSetTaskFlags(6);
        FTBL.EV_scenQueueLoad(g_actNumber, SHEN_NAME4('Q', 'R', 'R', '0'), 1);
        return;
    case 0x115:
        FTBL.EV_scenQueueLoad(g_actNumber, SHEN_NAME4('Q', 'E', '0', '0'), 99);
        return;
    case 0x11f:
        FTBL.EV_scenQueueLoad(g_actNumber, SHEN_NAME4('Q', 'R', 'R', '0'), 1);
        return;
    case 0x116:
        FTBL.scenSetTaskFlags(6);
        FTBL.EV_scenQueueLoad(g_actNumber, SHEN_NAME4('Q', 'E', 'D', 'J'), 1);
        return;
    case 0x119:
        return;
    case 0x143:
        FTBL.HLib_SetCurrentTaskTo(QmsgChaseMessageCallback);
        return;
    case 0x11c:
        FTBL.scenSetTaskFlags(6);
        FTBL.EV_scenQueueLoad(g_actNumber, SHEN_NAME4('0', '2', '4', '7'), 0);
        return;
    case 0x111:
        FTBL.scenSetTaskFlags(6);
        FTBL.EV_scenQueueLoad(g_actNumber, SHEN_NAME4('G', 'A', 'B', 'T'), 0);
        return;
    case 0x12b:
        FTBL.scenSetTaskFlags(6);
        FTBL.EV_scenQueueLoad(g_actNumber, SHEN_NAME4('0', '2', '6', '6'), 0);
        return;
    case 0x11e:
        FTBL.scenSetTaskFlags(6);
        FTBL.EV_scenQueueLoad(g_actNumber, SHEN_NAME4('B', 'T', 'T', '1'), 1);
        return;
    case 0x1e3:
        position.x = 191.5f;
        position.y = 100;
        position.z = 166;
        FTBL.EV_AT_SetPos(SHEN_NAME4('R', 'Y', 'O', '_'), 0x38000000, &position);
        FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
        FTBL.HLib_SetCurrentTaskTo(QmsgFadeInCallback);
        break;
    case 0x1e4:
        position.x = 244.4f;
        position.y = 100;
        position.z = 192;
        FTBL.EV_AT_SetPos(SHEN_NAME4('R', 'Y', 'O', '_'), 0x38000000, &position);
        FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
        FTBL.HLib_SetCurrentTaskTo(QmsgFadeInCallback);
        break;
    case 0x1e5:
        position.x = 240.5f;
        position.y = 100;
        position.z = 113.5f;
        FTBL.EV_AT_SetPos(SHEN_NAME4('R', 'Y', 'O', '_'), 0x38000000, &position);
        FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
        FTBL.HLib_SetCurrentTaskTo(QmsgFadeInCallback);
        break;
    case 0x12e:
        FTBL.HLib_SetCurrentTaskTo(QmsgGhostHallMessageCallback);
        return;
    case 0x150:
        FTBL.HLib_SetCurrentTaskTo(QmsgRenMessageCallback);
        return;
    case 0x268:
        FTBL.scenSetTaskFlags(6);
        FTBL.EV_scenQueueLoad(g_actNumber, SHEN_NAME4('0', '3', '0', '8'), 0);
        return;
    default:
        FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
        FTBL.HLib_SetCurrentTaskTo(QmsgFadeInCallback);
        break;
    }
}
void QmsgFadeInCallback(void *data) {
    if (!FTBL.filmCheckFadeTrackColour()) {
        FTBL.SetPlayerControlEnabled(1);
        FTBL.FinishLoading();
        FTBL.HLib_DestroyCurrentTask();
    }
}
void QmsgChaseMessageCallback(void *data) {
    QueueEventMessage(qmsgMessage129, 0, 60);
    QueueEventMessage(qmsgMessage130, 60, 60);
    QueueEventMessage(qmsgMessage131, 120, 60);
    QueueEventMessage(qmsgMessage132, 180, 60);
    FTBL.HLib_SetCurrentTaskTo(QmsgReturnFromChase);
    FTBL.HLib_SetupTaskDelay(240);
}
void QmsgReturnFromChase(void *data) {
    FTBL.HLib_DestroyCurrentTask();
    FTBL.scenSetTaskFlags(6);
    FTBL.EV_scenQueueLoad(g_actNumber, SHEN_NAME4('Q', 'E', '0', '0'), 99);
}
void QmsgGhostHallMessageCallback(void *data) {
    QueueEventMessage(qmsgMessage133, 0, 60);
    FTBL.HLib_SetCurrentTaskTo(QmsgReturnFromGhostHall);
    FTBL.HLib_SetupTaskDelay(60);
}
void QmsgReturnFromGhostHall(void *data) {
    FTBL.HLib_DestroyCurrentTask();
    FTBL.EV_scenQueueLoad(g_actNumber, SHEN_NAME4('Q', 'F', '0', '0'), 1);
}
void QmsgRenMessageCallback(void *data) {
    QueueEventMessage(qmsgMessage134, 0, 60);
    QueueEventMessage(qmsgMessage135, 60, 60);
    FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
    FTBL.HLib_SetCurrentTaskTo(QmsgFadeInCallback);
    FTBL.HLib_SetupTaskDelay(120);
}
