#if defined(SHENMUE_EVENT_OVERLAY)

#include "s2/areas/common/et_street_watch.h"

static const shen_name lostActors[] = {SHEN_NAME4('S', 'F', '3', '_'), SHEN_NAME4('A', 'W', '5', '_'), STREET_FIGHT_INVALID};
void LoadLostActors(StreetWatchWork *work) {
    FTBL.EV_NPC_NewLoadSw_0(0);
    FTBL.EV_ResetFreeTalkFlags();
    work->audience = QueueStreetFightAudience(30, 0);
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_LOAD, FTBL.Filepath_Gen(FILEPATH_SCENE_DIRECTORY), (int)"QLBT", 0);
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FINISH_LOADING, 0, 0, 0);
    FTBL.EV_pakUtils(PAK_TASK, PAK_LOAD_NAMED, "QLBT", 0, 0);
    FTBL.EV_pakUtils(PAK_TASK, PAK_SET_CURRENT_NAMED, "QLBT", 0, 0);
    work->characters = Queue_EVT_AT_ReadChr(work->task, lostActors);
}
void UnloadLostActors(StreetWatchWork *work) {
    FTBL.SetPlayerControlEnabled(0);
    ET_AT_KillWork(work->characters);
    FTBL.SetPlayerControlEnabled(0);
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, "QLBT", 0, 0);
    ReleaseStreetFightAudience(work->audience);
    FTBL.HLib_DestroyTaskInternal(work->task);
}
void LostSyunenCallback(void *data) {
    static Vector3 firstLostPosition = {232.0f, 128.8000030517578f, 94.5999984741211f};
    static Vector3 secondLostPosition = {233.10000610351562f, 128.6999969482422f, 95.19999694824219f};
    StreetWatchWork *work = (StreetWatchWork *)data;
    switch (work->state) {
    case 0:
        FTBL.EV_SetPlayerFlag(12, 1233, 1);
        LoadLostActors(work);
        work->state = 1;
        break;
    case 1:
        SetStreetFightCharacterVisible(WATCH_FIGHTER, 1);
        SetStreetFightCharacterVisible(SHEN_NAME4('A', 'W', '5', '_'), 1);
        EVT_AT_SetPos(WATCH_FIGHTER, STREET_FIGHT_INVALID, firstLostPosition.x, firstLostPosition.y, firstLostPosition.z, 0);
        EVT_AT_SetPos(SHEN_NAME4('A', 'W', '5', '_'), STREET_FIGHT_INVALID, secondLostPosition.x, secondLostPosition.y, secondLostPosition.z, 0);
        EVT_AT_SetAngY(WATCH_FIGHTER, STREET_FIGHT_INVALID, 0, 0);
        EVT_AT_SetAngY(SHEN_NAME4('A', 'W', '5', '_'), STREET_FIGHT_INVALID, 0, 0);
        EVT_AT_SetMot(WATCH_FIGHTER, 10052, 0, 1.0f, 0, 0);
        EVT_AT_SetMot(SHEN_NAME4('A', 'W', '5', '_'), 10049, 0, 1.0f, 0, 0);
        FTBL.SetScenarioCharacterType(STREET_FIGHT_RYO, 0);
        FTBL.SetScenarioCharacterType(WATCH_FIGHTER, 0);
        FTBL.SetScenarioCharacterType(SHEN_NAME4('A', 'W', '5', '_'), 0);
        FTBL.SetScenarioCharacterDrawControl(STREET_FIGHT_RYO, 2, 1, 0.0f);
        FTBL.SetScenarioCharacterDrawControl(WATCH_FIGHTER, 2, 1, 0.0f);
        FTBL.SetScenarioCharacterDrawControl(SHEN_NAME4('A', 'W', '5', '_'), 2, 1, 0.0f);
        FTBL.EV_SetCharacterAlphaEnabled(STREET_FIGHT_RYO, 1);
        FTBL.EV_SetCharacterAlphaEnabled(WATCH_FIGHTER, 0);
        FTBL.EV_SetCharacterAlphaEnabled(SHEN_NAME4('A', 'W', '5', '_'), 0);
        FTBL.EV_SetPlayerFlag(12, 1233, 0);
        FTBL.SetClothFlag(FTBL.ctrlGetCharaByName(WATCH_FIGHTER), 4, 1);
        FTBL.SetClothFlag(FTBL.ctrlGetCharaByName(SHEN_NAME4('A', 'W', '5', '_')), 4, 1);
        work->state = 2;
        break;
    case 2:
        if (FTBL.EV_GetPlayerFlag(11, 1234)) {
            UnloadLostActors(work);
            FTBL.EV_SetPlayerFlag(12, 1234, 0);
        }
        break;
    }
}

#endif
