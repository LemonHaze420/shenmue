#include "wbss_event_dc.h"
void WbssRandomizeWall(int index) {
    if (wbssWalls[index].column == 1)
        return;
    {
        Vector3 position = {((float)wbssWalls[index].column * 0.9f + 323.0f) + 0.45f,
            (FTBL.GetRandomNumberInRange(0.5f) + (wbssWalls[index].row < 13 ? 129.7f : 128.8f)) - 0.3f, ((float)wbssWalls[index].row * 0.9f + 237.6f) + 0.45f};
        Vector3i rotation = {wbssWalls[index].yaw, 0, 0xc000};
        Vector3 scale = {FTBL.GetRandomNumberInRange(0.5f) + 0.8f, FTBL.GetRandomNumberInRange(0.5f) + 0.8f, FTBL.GetRandomNumberInRange(0.5f) + 0.8f};
        switch (wbssWalls[index].yaw) {
        case 0:
            position.x = 329.53f + FTBL.GetRandomNumberInRange(0.001f);
            rotation.y = FTBL.shenGetRandomInt32(65536);
            break;
        case 0x8000:
            position.x = 343.92f + FTBL.GetRandomNumberInRange(0.001f);
            rotation.y = FTBL.shenGetRandomInt32(65536);
            break;
        case 0xc000:
            position.z = 260.66f + FTBL.GetRandomNumberInRange(0.001f);
            rotation.z = FTBL.shenGetRandomInt32(65536);
            break;
        }
        FTBL.EV_AT_SetPos(wbssWalls[index].character, 0x38000000, &position);
        FTBL.EV_AT_SetAngY_0(wbssWalls[index].character, 0x38000000, &rotation, 0);
        FTBL.mtwkSetMotionworkScale3(wbssWalls[index].character, &scale);
    }
}

#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
void WbssPrepareWalls(void) {
#else
void WbssPrepareWalls(int mode) {
#endif
    int index;
    for (index = 0; wbssWalls[index].column; index++) {
        signed char done = FTBL.EV_GetPlayerFlag(11, wbssWalls[index].flag);
        shen_name name = wbssWalls[index].character;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        {
#else
        if ((wbssWalls[index].column == 1 && mode == 0) || (wbssWalls[index].column != 1 && mode == 1)) {
#endif
            if (done) {
                FTBL.SetScenarioCharacterTransparency(name, 0.5f);
                FTBL.EV_ToggleCharacterFlag(name);
                FTBL.EV_EnableCharacterDisplay(name);
            } else {
                FTBL.EV_ToggleCharacterFlag(name);
                FTBL.EV_DisableCharacterDisplay(name);
            }
            WbssRandomizeWall(index);
        }
    }
}

WbssWallRecord wbssWalls[] = {
    {7, 2, 0, 4, SHEN_NAME4('W', 'L', '0', '0'), 1600},
    {7, 3, 0, 4, SHEN_NAME4('W', 'L', '0', '1'), 1601},
    {7, 9, 0, 4, SHEN_NAME4('W', 'L', '0', '2'), 1602},
    {7, 10, 0, 4, SHEN_NAME4('W', 'L', '0', '3'), 1603},
    {7, 11, 0, 4, SHEN_NAME4('W', 'L', '0', '4'), 1604},
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    {7, 12, 0, 4, SHEN_NAME4('W', 'L', '0', '5'), 1605},
#endif
    {7, 14, 0, 4, SHEN_NAME4('W', 'L', '0', '6'), 1606},
    {7, 15, 0, 4, SHEN_NAME4('W', 'L', '0', '7'), 1607},
    {7, 16, 0, 4, SHEN_NAME4('W', 'L', '0', '8'), 1608},
    {7, 17, 0, 4, SHEN_NAME4('W', 'L', '0', '9'), 1609},
    {7, 19, 0, 4, SHEN_NAME4('W', 'L', '1', '0'), 1610},
    {7, 20, 0, 4, SHEN_NAME4('W', 'L', '1', '1'), 1611},
    {7, 21, 0, 4, SHEN_NAME4('W', 'L', '1', '2'), 1612},
    {7, 22, 0, 4, SHEN_NAME4('W', 'L', '1', '3'), 1613},
    {7, 23, 0, 4, SHEN_NAME4('W', 'L', '1', '4'), 1614},
    {7, 24, 0, 4, SHEN_NAME4('W', 'L', '1', '5'), 1615},
    {22, 1, 32768, 5, SHEN_NAME4('W', 'L', '1', '6'), 1616},
    {22, 9, 32768, 5, SHEN_NAME4('W', 'L', '1', '7'), 1617},
    {22, 10, 32768, 5, SHEN_NAME4('W', 'L', '1', '8'), 1618},
    {22, 11, 32768, 5, SHEN_NAME4('W', 'L', '1', '9'), 1619},
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    {22, 12, 32768, 5, SHEN_NAME4('W', 'L', '2', '0'), 1620},
#endif
    {22, 14, 32768, 5, SHEN_NAME4('W', 'L', '2', '1'), 1621},
    {22, 15, 32768, 5, SHEN_NAME4('W', 'L', '2', '2'), 1622},
    {22, 16, 32768, 5, SHEN_NAME4('W', 'L', '2', '3'), 1623},
    {22, 17, 32768, 5, SHEN_NAME4('W', 'L', '2', '4'), 1624},
    {22, 19, 32768, 5, SHEN_NAME4('W', 'L', '2', '5'), 1625},
    {22, 20, 32768, 5, SHEN_NAME4('W', 'L', '2', '6'), 1626},
    {22, 21, 32768, 5, SHEN_NAME4('W', 'L', '2', '7'), 1627},
    {22, 22, 32768, 5, SHEN_NAME4('W', 'L', '2', '8'), 1628},
    {22, 23, 32768, 5, SHEN_NAME4('W', 'L', '2', '9'), 1629},
    {22, 24, 32768, 5, SHEN_NAME4('W', 'L', '3', '0'), 1630},
    {8, 25, 49152, 6, SHEN_NAME4('W', 'L', '3', '1'), 1631},
    {9, 25, 49152, 6, SHEN_NAME4('W', 'L', '3', '2'), 1632},
    {10, 25, 49152, 6, SHEN_NAME4('W', 'L', '3', '3'), 1633},
    {11, 25, 49152, 6, SHEN_NAME4('W', 'L', '3', '4'), 1634},
    {19, 25, 49152, 6, SHEN_NAME4('W', 'L', '3', '8'), 1635},
    {20, 25, 49152, 6, SHEN_NAME4('W', 'L', '3', '9'), 1636},
    {21, 25, 49152, 6, SHEN_NAME4('W', 'L', '4', '0'), 1637},
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    {1, 1, 49152, 11, SHEN_NAME4('C', 'H', 'R', '1'), 1150},
    {1, 1, 49152, 10, SHEN_NAME4('C', 'H', 'R', '6'), 1149},
#else
    {1, 14, 49152, 11, SHEN_NAME4('C', 'H', 'R', '1'), 1150},
    {1, 14, 49152, 10, SHEN_NAME4('C', 'H', 'R', '6'), 1149},
#endif
    {1, 1, 49152, 8, SHEN_NAME4('C', 'H', 'R', '7'), 1638},
    {1, 1, 49152, 9, SHEN_NAME4('C', 'H', 'R', '8'), 1148},
    {0, 0, 0, 0, 0, 0},
};
