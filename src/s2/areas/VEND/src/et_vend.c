#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/areas/VEND/src/vend.h"
#if defined(SHENMUE_EVENT_ENTRY)
void RunVendingMachineEvent(void *argument) {
    QueueClearNpcs(eVEND_EVT_InitVend_Enqueue, argument);
}
#elif defined(SHENMUE_EVENT_CONSTANTS)
const Vector3 vendHandOffset = {-.186f, .01f, .427f};
const Vector3i vendHandRawRotation = {4580, 0, 0};
const Vector3 vendHandRotation = {25.16f, 0, 0};
const float vendPrizeProbability = .5f;
#else
static const shen_name vendCharacters[] = {ID_RYO, 0xffffffffU};
unsigned short vendingPrizeVoice = 1;
VendingCanRecord vendRedCans[9] = {
    {0, 1, 1, 0}, {0, 1, 1, 0}, {0, 1, 1, 0}, {4, 5, 1, 0}, {2, 3, 1, 0}, {8, 9, 1, 0}, {6, 7, 0, 1}, {6, 7, 0, 1}, {10, 11, 0, 0}};
VendingCanRecord vendOtherCans[9] = {
    {2, 3, 0, 2}, {2, 3, 0, 2}, {6, 7, 0, 0}, {6, 7, 0, 0}, {4, 5, 0, 0}, {4, 5, 0, 0}, {2, 3, 0, 2}, {4, 5, 0, 0}, {0, 1, 0, 0}};
int vendArchive = -1;
int vendFade = 0;
Vector3 vendBasePosition = {0, 0, 0};
Vector3i vendBaseRotation = {0, 0, 0}, vendHandAngle = {38229, 32768, 0};
unsigned int vendElapsed = 0;
int vendValidSelection = 0;
int vendCanKind = 1;
Vector3 vendCanAttachment = {0.112f, 0.029f, 0.002f};
Vector3i vendCanRotation = {6917, 11923, 3640};
Vector3 vendWinningAttachment = {0.112f, 0.029f, 0.002f};
Vector3i vendWinningRotation = {6917, 11923, 3640};
VendLamps vendLamps = {0, {172, 173, 174, 175, 176, 177, 178, 179}};
int vendInitialHandCommand[57] = {0, 726, 59712, 0, 0, 65354, 0, 62624, 3822, 0, 2002, 54070, 0, 364, 53160, 0, 0, 62442, 0, 546, 1456, 0, 0, 54798, 0, 0,
    50612, 0, 0, 56436, 0, 546, 1456, 0, 0, 52796, 0, 0, 51340, 0, 0, 56800, 0, 546, 909, 0, 0, 50248, 0, 0, 55708, 0, 0, 57528, 0, 546, 182};
int vendSelectionHandCommand[57] = {0, 726, 63534, 0, 0, 65354, 0, 62624, 3822, 0, 0, 64444, 0, 0, 62806, 0, 0, 65354, 0, 546, 1820, 0, 0, 58802, 0, 0, 54252,
    0, 0, 59894, 0, 546, 1456, 0, 0, 56436, 0, 0, 56072, 0, 0, 59166, 0, 546, 909, 0, 0, 52978, 0, 0, 56800, 0, 0, 59348, 0, 546, 1092};
int vendWaitHandCommand[57] = {0, 726, 63534, 0, 0, 65354, 0, 62624, 3822, 0, 0, 60258, 0, 0, 61168, 0, 0, 64080, 0, 546, 1820, 0, 0, 58802, 0, 0, 54252, 0, 0,
    59894, 0, 546, 1456, 0, 0, 56436, 0, 0, 56072, 0, 0, 59166, 0, 546, 909, 0, 0, 52978, 0, 0, 56800, 0, 0, 59348, 0, 546, 1092};
int vendDrinkHandCommand[57] = {0, 726, 63534, 0, 0, 65354, 0, 62624, 3822, 0, 0, 60258, 0, 0, 61168, 0, 0, 62806, 0, 546, 1820, 0, 0, 58802, 0, 0, 54252, 0, 0,
    59894, 0, 546, 1456, 0, 0, 56436, 0, 0, 56072, 0, 0, 59166, 0, 546, 909, 0, 0, 52978, 0, 0, 56800, 0, 0, 59348, 0, 546, 1092};
int vendCanHandCommand[57] = {0, 63578, 64262, 0, 455, 65354, 0, 63534, 3822, 0, 0, 58223, 0, 0, 54847, 0, 0, 62806, 0, 546, 3822, 0, 0, 60724, 0, 0, 53436, 0,
    0, 61240, 0, 546, 2908, 0, 0, 59041, 0, 0, 56031, 0, 0, 61686, 0, 546, 2539, 0, 0, 58679, 0, 0, 55796, 0, 0, 63690, 0, 546, 1814};
int vendAltHandCommand[57] = {0, 63895, 64262, 0, 63989, 64626, 0, 63534, 3822, 0, 1274, 58413, 0, 1092, 54076, 0, 727, 59166, 0, 546, 3094, 0, 909, 60810, 0,
    1638, 51888, 0, 727, 58874, 0, 546, 2544, 0, 1092, 58487, 0, 546, 52526, 0, 0, 61868, 0, 364, 1993, 0, 0, 58810, 0, 0, 54839, 0, 0, 60778, 0, 546, 1268};
int vendReturnRightCommand[57] = {0, 726, 58438, 0, 0, 65354, 0, 62624, 3822, 0, 0, 50794, 0, 0, 53160, 0, 909, 60440, 0, 546, 1820, 0, 0, 54980, 0, 0, 48974,
    0, 1092, 59166, 0, 546, 1456, 0, 0, 54252, 0, 0, 50248, 0, 0, 58438, 0, 546, 909, 0, 0, 52978, 0, 0, 54070, 0, 0, 56072, 0, 546, 1092};
int vendDrinkRightCommand[57] = {0, 726, 63534, 0, 0, 65354, 0, 62624, 3822, 0, 0, 50794, 0, 0, 59530, 0, 0, 64080, 0, 546, 1820, 0, 0, 54980, 0, 0, 48974, 0,
    1092, 59166, 0, 546, 1456, 0, 0, 54252, 0, 0, 50248, 0, 0, 58438, 0, 546, 909, 0, 0, 52978, 0, 0, 54070, 0, 0, 56072, 0, 546, 1092};
int vendPrizeHandCommand[57] = {0, 908, 60440, 0, 1456, 62260, 0, 63534, 4368, 0, 364, 54434, 0, 727, 54890, 0, 364, 58354, 0, 546, 1, 0, 0, 54994, 0, 0, 50035,
    0, 0, 59716, 0, 546, 727, 0, 0, 52978, 0, 0, 52978, 0, 0, 56072, 0, 546, 909, 0, 182, 51158, 0, 182, 53524, 0, 0, 53706, 0, 546, 65354};
Vector3i vendSelectionHandRotation = {55526, 0, 3276}, vendCanHandRotation = {64366, 65219, 450}, vendAltHandRotation = {64366, 65219, 64712};
VendColour vendColours[] = {
    {SHEN_NAME4('A', 'R', '0', '1'), 3},
    {SHEN_NAME4('A', 'R', '0', '2'), 3},
    {SHEN_NAME4('A', 'R', '0', '2'), 3},
    {SHEN_NAME4('A', 'R', '0', '3'), 3},
    {SHEN_NAME4('A', 'K', '0', '0'), 1},
    {SHEN_NAME4('A', 'K', 'S', '0'), 1},
    {SHEN_NAME4('A', 'B', '0', '0'), 2},
    {SHEN_NAME4('W', 'S', '0', '0'), 3},
    {SHEN_NAME4('W', 'K', '0', '0'), 3},
    {SHEN_NAME4('W', 'T', '0', '0'), 2},
    {SHEN_NAME4('W', 'N', '0', '0'), 2},
    {SHEN_NAME4('W', 'R', '0', '0'), 2},
    {SHEN_NAME4('W', 'E', '0', '0'), 3},
    {SHEN_NAME4('W', 'E', 'G', '0'), 3},
    {SHEN_NAME4('W', 'E', 'S', '1'), 3},
    {SHEN_NAME4('Q', '1', '0', '0'), 3},
    {SHEN_NAME4('Q', '2', '0', '0'), 1},
    {SHEN_NAME4('Q', '3', '0', '0'), 2},
    {SHEN_NAME4('Q', 'E', '0', '1'), 2},
    {SHEN_NAME4('Q', 'E', '0', '0'), 2},
};
shen_name vendMachine;

void PlayVendingVoice(VendWork *work, int delay) {
    float random = FTBL.GetRandomNumberInRange(1.0f);
    if (work->voiceState == 1) {
        FTBL.DebugLogToFileRemoved(" VOISE_INIT \n");
        if (random < .2f)
            EVT_AT_SetVoice("0109A001", delay);
        else if (random >= .2f && random < .4f)
            EVT_AT_SetVoice("0109A002", delay);
        else if (random >= .4f && random < .6f)
            EVT_AT_SetVoice("0109A003", delay);
        else if (random >= .6f && random < .8f)
            EVT_AT_SetVoice("0109A004", delay);
        else
            EVT_AT_SetVoice("0109A005", delay);
    } else if (work->voiceState == 3) {
        FTBL.DebugLogToFileRemoved(" ********* NOW SELECTING ********** \n");
        if (random < .3f)
            EVT_AT_SetVoice("0109A010", delay);
        else if (random >= .3f && random < .6f)
            EVT_AT_SetVoice("0109A010", delay);
        else
            EVT_AT_SetVoice("0109A010", delay);
    } else if (work->voiceState == 5) {
        if (random < .3f)
            EVT_AT_SetVoice("0109A013", delay);
        else if (random >= .3f && random < .6f)
            EVT_AT_SetVoice("0109A013", delay);
        else
            EVT_AT_SetVoice("0109A013", delay);
    } else if (work->voiceState == 10) {
        if (random < .5f)
            EVT_AT_SetVoice("0109A006", delay);
        else
            EVT_AT_SetVoice("0109A007", delay);
    } else if (work->voiceState == 7) {
        EVT_AT_SetVoice("0109A029", delay);
    } else if (work->voiceState == 2) {
        if (random < .5f)
            EVT_AT_SetVoice("0109A008", delay);
        else
            EVT_AT_SetVoice("0109A009", delay);
    } else if (work->voiceState == 8) {
        switch (vendingPrizeVoice) {
        case 1:
            if (random < .3f)
                EVT_AT_SetVoice("0109A026", delay);
            else if (random >= .3f && random < .6f)
                EVT_AT_SetVoice("0109A027", delay);
            else
                EVT_AT_SetVoice("0109A028", delay);
            break;
        case 2:
            if (random < .3f)
                EVT_AT_SetVoice("0109A030", delay);
            else if (random >= .3f && random < .6f)
                EVT_AT_SetVoice("0109A031", delay);
            else
                EVT_AT_SetVoice("0109A032", delay);
            break;
        case 3:
            if (random < .3f)
                EVT_AT_SetVoice("0109A033", delay);
            else if (random >= .3f && random < .6f)
                EVT_AT_SetVoice("0109A034", delay);
            else
                EVT_AT_SetVoice("0109A035", delay);
            break;
        }
        vendingPrizeVoice++;
    } else if (work->voiceState == 4) {
        if (random < .3f)
            EVT_AT_SetVoice("0109A036", delay);
        else if (random >= .1f && random < .6f)
            EVT_AT_SetVoice("0109A037", delay);
        else
            EVT_AT_SetVoice("0109A038", delay);
    } else if (work->voiceState == 9) {
        if (random < .1f)
            EVT_AT_SetVoice("0109A016", delay);
        else if (random >= .1f && random < .2f)
            EVT_AT_SetVoice("0109A017", delay);
        else if (random >= .2f && random < .3f)
            EVT_AT_SetVoice("0109A018", delay);
        else if (random >= .3f && random < .4f)
            EVT_AT_SetVoice("0109A019", delay);
        else if (random >= .4f && random < .5f)
            EVT_AT_SetVoice("0109A020", delay);
        else if (random >= .5f && random < .6f)
            EVT_AT_SetVoice("0109A021", delay);
        else if (random >= .6f && random < .7f)
            EVT_AT_SetVoice("0109A022", delay);
        else if (random >= .7f && random < .8f)
            EVT_AT_SetVoice("0109A023", delay);
        else if (random >= .8f && random < .9f)
            EVT_AT_SetVoice("0109A024", delay);
        else if (random >= .9f && random < 1.f)
            EVT_AT_SetVoice("0109A017", delay);
    }
}

void SelectVendingCanRecords(VendWork *work) {
    if (work->colour != 1) {
        work->archiveRecord = vendOtherCans[work->previousSelected].record;
        work->alternateRecord = vendOtherCans[work->previousSelected].alternate;
        work->sound = vendOtherCans[work->previousSelected].sound;
        work->canKind = vendOtherCans[work->previousSelected].kind;
    } else {
        work->archiveRecord = vendRedCans[work->previousSelected].record;
        work->alternateRecord = vendRedCans[work->previousSelected].alternate;
        work->sound = vendRedCans[work->previousSelected].sound;
        work->canKind = vendRedCans[work->previousSelected].kind;
    }
    FTBL.DebugLogToFileRemoved("CAN-Num ==> %d\n", work->archiveRecord);
}

void eVEND_EVT_InitVend_Enqueue(void *argument) {
    HLibTask *proc, *task;
    VendWork **procWork, *work;
    proc = FTBL.HLib_EnqueueTaskWithParameter(VendingProcCallback, 5, 11, sizeof(VendWork *), SHEN_NAME4('V', 'N', 'D', '9'));
    task = FTBL.HLib_EnqueueTaskWithParameter(eVEND_EVT_InitVend, 4, 12, sizeof(VendWork), SHEN_NAME4('V', 'N', 'D', '1'));
    procWork = FTBL.HLib_GetTaskParameter(proc);
    work = FTBL.HLib_GetTaskParameter(task);
    *procWork = work;
    work->procTask = proc;
    work->task = task;
    if (argument)
        work->originalMachine = *(shen_name *)argument;
    else
        work->originalMachine = 0xffffffffU;
    InitializeVendingResources(work);
    work->contentState = 0;
    work->voiceState = 1;
    work->firstSelection = 1;
    FTBL.EV_FreeAuthorPak(1, "0109");
    FTBL.EV_EventSetUpHelpIcon_0(25, 0);
    work->colour = GetVendingMachineColour(&g_currentMap);
    if (work->colour == 1) {
        void *archive;
        const char *directory;
        FTBL.DebugLogToFileRemoved(" VM_COLOR ==> RED \n");
        vendMachine = SHEN_NAME4('J', 'H', 'N', 'R');
        directory = FTBL.Filepath_Gen(FILEPATH_PACK_DIRECTORY);
        archive = FTBL.EV_pakUtils(PAK_PARTITION, PAK_MOUNT, (void *)directory, (int)"VEND.afs", 0);
        vendArchive = (int)archive;
    } else if (work->colour == 2) {
        void *archive;
        const char *directory;
        FTBL.DebugLogToFileRemoved(" VM_COLOR ==> WHITE \n");
        vendMachine = SHEN_NAME4('J', 'H', 'N', 'W');
        directory = FTBL.Filepath_Gen(FILEPATH_PACK_DIRECTORY);
        archive = FTBL.EV_pakUtils(PAK_PARTITION, PAK_MOUNT, (void *)directory, (int)"SUNT.afs", 0);
        vendArchive = (int)archive;
    } else if (work->colour == 3) {
        void *archive;
        const char *directory;
        FTBL.DebugLogToFileRemoved(" VM_COLOR ==> GREEN \n");
        vendMachine = SHEN_NAME4('J', 'H', 'N', 'G');
        directory = FTBL.Filepath_Gen(FILEPATH_PACK_DIRECTORY);
        archive = FTBL.EV_pakUtils(PAK_PARTITION, PAK_MOUNT, (void *)directory, (int)"SUNT.afs", 0);
        vendArchive = (int)archive;
    } else {
        FTBL.DebugLogToFileRemoved(" ****** WARNING ********* \n");
        FTBL.DebugLogToFileRemoved(" VEND.EV3 can't get <AREA-ID>\n");
    }
    work->wait = 0;
    EventDebugRegister(3, eVEND_ET_AbortVend, work, 30000);
}

void eVEND_EVT_InitVend(void *data) {
    VendWork *work = data;
    Vector3 position;
    Vector3i rotation;
    switch (vendFade) {
    case 0:
        vendFade = 1;
        if (FTBL.GetPlayerStat(2) > 5)
            PlayVendingVoice(work, 25);
    case 1:
        vendFade = 2;
        FTBL.DebugLogToFileRemoved(" Now state -->VEND_FADE \n");
        EVT_AT_MenCtrl(40, 255, 0, 0, 0, 0, 0, 0, 0, 15);
        FTBL.HLib_SetupTaskDelay(6);
        break;
    case 2:
        vendFade = 1;
        FTBL.DebugLogToFileRemoved(" Now state -->VM_VEND_TRANS_CHARA \n");
        EventDebugCheck(3, 4);
        if (FTBL.DoesScenarioCharacterExist(work->originalMachine)) {
            FTBL.EV_EnableCharacterDisplay(ID_MACHINE);
            FTBL.EV_DisableCharacterDisplay(work->originalMachine);
            FTBL.GetCharaPosition(work->originalMachine, 0xffffffffU, &position, 0x40000000);
            FTBL.GetScenarioCharacterEulerAngles(work->originalMachine, &rotation, 0x40000000);
            FTBL.EV_AT_SetPos(ID_MACHINE, 0x78000000, &position);
            FTBL.EV_AT_SetAngY_0(ID_MACHINE, 0x78000000, &rotation, 0);
        }
        FTBL.SetLowQualityHands(FTBL.ctrlGetCharaByName(ID_HAND));
        FTBL.SetLowQualityHands(FTBL.ctrlGetCharaByName(ID_RYO));
        FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(ID_RYO), 1, 0, 0);
        FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(ID_RYO), 1, 1, 0);
        FTBL.AT_SetLocalBaseChara(ID_RYO, ID_MACHINE);
        FTBL.AT_SetLocalBaseChara(ID_BASE, ID_MACHINE);
        FTBL.AT_SetLocalBaseChara(ID_HAND, ID_BASE);
        FTBL.EV_AT_SetAngY_0(ID_HAND, 0x38000000, &vendHandAngle, 0);
        FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(ID_RYO), 0, vendInitialHandCommand, 0);
        FTBL.EV_SetPlayerFlag(12, 551, 1);
        FTBL.SetPlayerControlEnabled(0);
        FTBL.EV_AT_SetPos(ID_BASE, 0x38000000, &vendBasePosition);
        FTBL.EV_AT_SetAngY_0(ID_BASE, 0x38000000, &vendBaseRotation, 0);
        EVT_AT_SetMot(ID_RYO, 0xf003, 0, 1, 0x40000000, 0);
        FTBL.HLib_SetCurrentTaskTo(eVEND_EVT_CheckVend);
        break;
    }
}

void eVEND_EVT_CheckVend(void *data) {
    int frames;
    VendWork *work = data;
    FTBL.DebugLogToFileRemoved("@@@    EVT_CheckVend ( ) \n");
    if (FTBL.GetCurrentControlInput(1) == 0x400 || work->originalMachine != 0xffffffffU) {
        if (FTBL.GetPlayerStat(2) >= 5) {
            frames = VendingInsertCoin(-5);
            FTBL.HLib_SetCurrentTaskTo(eVEND_EVT_InitSelect);
            FTBL.HLib_SetupTaskDelay(frames);
        } else {
            work->voiceState = 2;
            frames = VendingNoMoney();
            PlayVendingVoice(work, 45);
            FTBL.HLib_SetCurrentTaskTo(eVEND_EVT_VendEnd);
            FTBL.HLib_SetupTaskDelay(frames + 50);
        }
    }
}

void eVEND_EVT_InitSelect(void *data) {
    VendWork *work = (VendWork *)data;
    VendButtons *buttons = (VendButtons *)&work->buttons;
    const Vector3 *button;
    FTBL.DebugLogToFileRemoved("@@@  EVT_InitSelect( ) \n");
    button = &buttons->positions[buttons->selected];
    FTBL.EV_DisableCharacterDisplay(ID_RYO);
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(ID_HAND), 1, 0, 0);
    FTBL.imgmSetHandPos(FTBL.ctrlGetCharaByName(ID_HAND), 0, 21, &vendSelectionHandRotation);
    FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(ID_HAND), 0, vendSelectionHandCommand, 0);
    FTBL.EV_EnableCharacterDisplay(ID_HAND);
    FTBL.EV_EnsureCharacterDraw(ID_HAND);
    EVT_AT_SetPos(ID_HAND, ID_BASE, vendHandOffset.x, vendHandOffset.y, vendHandOffset.z, 0);
    EVT_AT_SetAng(ID_HAND, ID_BASE, vendHandRotation.x, vendHandRotation.y, vendHandRotation.z, 0);
    EVT_AT_SetPos(ID_BASE, ID_MACHINE, button->x, button->y, button->z, 0);
    EVT_AT_SetAng(ID_BASE, ID_MACHINE, 0.0f, 0.0f, 0.0f, 0);
    work->contentState = 1;
    EVT_AT_SetCam(1101, ID_BASE, ID_BASE, 0, 0, 0);
    HideVendingLamps();
    FTBL.HLib_SetCurrentTaskTo(eVEND_EVT_VoiceInSelect);
    FTBL.HLib_SetupTaskDelay(5);
}

void eVEND_EVT_VoiceInSelect(void *data) {
    VendWork *work = data;
    if (work->firstSelection) {
        work->voiceState = 3;
        work->firstSelection = 0;
    } else
        work->voiceState = 4;
    PlayVendingVoice(work, 0);
    FTBL.HLib_SetCurrentTaskTo(eVEND_EVT_SelectJuice);
    FTBL.HLib_SetupTaskDelay(50);
}

void eVEND_EVT_SelectJuice(void *data) {
    VendWork *work = data;
    VendButtons *buttons = (VendButtons *)&work->buttons;
    int minutes = FTBL.shenGetMinutesUntilNextFrameMinute();
    unsigned int input;
    vendElapsed++;
    if (vendElapsed > 3000 || minutes < 1) {
        work->voiceState = 10;
        PlayVendingVoice(work, 0);
        EVT_AT_StartMoneyCount(5, 50);
        FTBL.HLib_SetCurrentTaskTo(eVEND_EVT_VendEnd);
        FTBL.HLib_SetupTaskDelay(70);
    }
    FTBL.GetBattleDataConfig(0, SHEN_NAME4('B', 'T', 'C', 'C'));
    FTBL.GetBattleDataConfig(0, SHEN_NAME4('B', 'T', 'E', 'V'));
    input = FTBL.GetCurrentControlInput(1);
    if (work->wait > 0) {
        work->wait--;
        return;
    }
    if (FTBL.GetBattleDataConfig(1, SHEN_NAME4('B', 'T', 'E', 'V')) && FTBL.GetBattleDataConfig(2, SHEN_NAME4('B', 'T', 'E', 'V')) && vendValidSelection == 0) {
        int frames;
        work->voiceState = 5;
        work->contentState = 2;
        work->previousSelected = buttons->selected;
        PlayVendingVoice(work, 0);
        frames = PressVendingButton(&buttons->positions[buttons->selected]);
        vendLamps.selected = buttons->selected;
        QueueVendingAutoWait(RestoreVendingLamps, &vendLamps, frames - 5, frames - 7);
        if (work->prizeState == 0) {
            float random;
            work->prizeState = 1;
            random = FTBL.GetRandomNumberInRange(1);
            FTBL.DebugLogToFileRemoved(" prob = %f \n", random);
            DetermineVendingPrize(work, random);
        }
        if (work->prizeState == 1) {
            work->prizeState = 2;
            vendElapsed = 0;
            SelectVendingCanRecords(work);
            FTBL.EV_pakUtils(PAK_PACKAGE, PAK_LOAD_AFS, (void *)vendArchive, work->archiveRecord, work->alternateRecord);
            FTBL.HLib_SetCurrentTaskTo(eVEND_EVT_HitCan);
            FTBL.HLib_SetupTaskDelay(30);
        } else {
            SelectVendingCanRecords(work);
            FTBL.EV_pakUtils(PAK_PACKAGE, PAK_LOAD_AFS, (void *)vendArchive, work->archiveRecord, work->alternateRecord);
            FTBL.HLib_SetCurrentTaskTo(eVEND_EVT_DrinkJuice);
        }
        FTBL.HLib_SetupTaskDelay(frames);
    } else if (FTBL.GetBattleDataConfig(1, SHEN_NAME4('B', 'T', 'C', 'C')) && FTBL.GetBattleDataConfig(2, SHEN_NAME4('B', 'T', 'C', 'C'))) {
        work->voiceState = 7;
        PlayVendingVoice(work, 0);
        EVT_AT_StartMoneyCount(5, 0);
        FTBL.DebugLogToFileRemoved("Put B button at selecting Can\n");
        FTBL.HLib_SetCurrentTaskTo(eVEND_EVT_VendEnd);
    } else {
        int previous;
        vendValidSelection = 0;
        previous = buttons->selected;
        if (input == 0x8000)
            SelectNextVendingButton(buttons);
        else if (input == 0x4000)
            SelectPreviousVendingButton(buttons);
        else if (input == 0x1000)
            SelectUpperVendingButton(buttons);
        else if (input == 0x2000)
            SelectLowerVendingButton(buttons);
        if (input == 0x8000 || input == 0x4000 || input == 0x1000 || input == 0x2000)
            FTBL.DebugLogToFileRemoved("Can No:mw->cbtn=%d\n", buttons->selected);
        if (previous != buttons->selected) {
            vendValidSelection = 1;
            work->wait = InterpolateVendingHand(&buttons->positions[buttons->selected], &buttons->positions[previous], 1, 0);
        }
    }
}

void DetermineVendingPrize(VendWork *work, float random) {
    int previous = work->previousSelected;
    work->previousSelected = 8;
    if (random < 0.01f) {
        FTBL.DebugLogToFileRemoved("Dual-S val=%f\n", random);
        work->prizeItem = 4016;
    } else if (random >= 0.01f && random < 0.02f) {
        FTBL.DebugLogToFileRemoved("Dual-G val=%f\n", random);
        work->prizeItem = 4017;
    } else if (random >= 0.02f && random < 0.0425f) {
        FTBL.DebugLogToFileRemoved("PROB_AKIRA val=%f\n", random);
        work->prizeItem = 4000;
    } else if (random >= 0.0425f && random < 0.065f) {
        FTBL.DebugLogToFileRemoved("JUKY  val=%f\n", random);
        work->prizeItem = 4002;
    } else if (random >= 0.065f && random < 0.0875f) {
        FTBL.DebugLogToFileRemoved("SARA  val=%f\n", random);
        work->prizeItem = 4004;
    } else if (random >= 0.0875f && random < 0.11f) {
        FTBL.DebugLogToFileRemoved("RAU  val=%f\n", random);
        work->prizeItem = 4006;
    } else if (random >= 0.11f && random < 0.1325f) {
        FTBL.DebugLogToFileRemoved("PAI  val=%f\n", random);
        work->prizeItem = 4008;
    } else if (random >= 0.1325f && random < 0.155f) {
        FTBL.DebugLogToFileRemoved("URFU  val=%f\n", random);
        work->prizeItem = 4010;
    } else if (random >= 0.155f && random < 0.1775f) {
        FTBL.DebugLogToFileRemoved("JEFLY  val=%f\n", random);
        work->prizeItem = 4012;
    } else if (random >= 0.1775f && random < 0.2f) {
        FTBL.DebugLogToFileRemoved("KAGE  val=%f\n", random);
        work->prizeItem = 4014;
    } else {
        work->prizeState = 3;
        work->previousSelected = previous;
    }
}

void eVEND_EVT_DrinkJuice(void *data) {
    VendWork *work = data;
    int frames;
    FTBL.DebugLogToFileRemoved("@@@     EVT_DrinkJuice( ) \n");
    work->voiceState = 9;
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FINISH_LOADING, 0, 0, 0);
    work->contentState = 4;
    if (work->canKind == 0) {
        FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(ID_RYO), 0, vendCanHandCommand, 0);
        FTBL.imgmSetHandPos(FTBL.ctrlGetCharaByName(ID_RYO), 0, 21, &vendCanHandRotation);
    } else {
        FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(ID_RYO), 0, vendAltHandCommand, 0);
        FTBL.imgmSetHandPos(FTBL.ctrlGetCharaByName(ID_RYO), 0, 21, &vendAltHandRotation);
    }
    FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(ID_RYO), 1, vendDrinkRightCommand, 190);
    FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(ID_RYO), 1, vendReturnRightCommand, 410);
    frames = VendingLiftCan(work->sound);
    frames = VendingDrink(frames);
    PlayVendingVoice(work, frames - 240);
    FTBL.HLib_SetCurrentTaskTo(eVEND_EVT_VendEnd);
    FTBL.HLib_SetupTaskDelay(frames);
}

void eVEND_EVT_HitCan(void *data) {
    VendWork *work = data;
    int frames;
    work->voiceState = 8;
    switch (vendFade) {
    case 1:
        vendFade = 2;
        FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FINISH_LOADING, 0, 0, 0);
        work->contentState = 4;
        FTBL.DebugLogToFileRemoved("HIT_prosesing_01\n");
        FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(ID_RYO), 0, vendCanHandCommand, 0);
        FTBL.imgmSetHandPos(FTBL.ctrlGetCharaByName(ID_RYO), 0, 21, &vendCanHandRotation);
        frames = VendingLiftWinningCan();
        PlayVendingVoice(work, frames - 270);
        PlayVendingVoice(work, frames - 190);
        PlayVendingVoice(work, frames - 130);
        EVT_AT_SetPoint(ID_RYO, ID_CAN, 0, 1, 0, frames - 190, 190, 0);
        QueueVendingItem(work->prizeItem, frames - 120);
        EVT_AT_MenCtrl(6, 0, 0, 0, 0, 255, 0, 0, 0, frames - 10);
        EVT_AT_MenCtrl(40, 255, 0, 0, 0, 0, 0, 0, 0, frames);
        FTBL.HLib_SetupTaskDelay(frames);
        break;
    case 2:
        vendFade = 1;
        if (vendArchive != -1) {
            if (FTBL.EV_pakUtils(PAK_PACKAGE, PAK_IS_LOAD_PENDING, 0, 0, 0)) {
                FTBL.EV_pakUtils(PAK_PACKAGE, PAK_DESTROY_AFS, (void *)vendArchive, work->archiveRecord, work->alternateRecord);
            } else if (work->contentState == 4) {
                FTBL.DebugLogToFileRemoved("Hit Hit 2 Do EV_FREE_PAKFILE_AFS\n");
                FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE_AFS, (void *)vendArchive, work->archiveRecord, work->alternateRecord);
            }
        }
        work->contentState = 1;
        FTBL.DebugLogToFileRemoved("HIT_prosesing_02\n");
        FTBL.HLib_SetCurrentTaskTo(eVEND_EVT_InitSelect);
        break;
    }
}

void eVEND_EVT_VendEnd(void *data) {
    FTBL.DebugLogToFileRemoved("@@@             EVT_VendEnd( ) \n");
    FTBL.DebugLogToFileRemoved("Do EV_EventSetUpHelpIcon\n");
    FTBL.EV_EventSetUpHelpIcon_0(0, 0);
    FTBL.CheckHelpIcon(0, 0, 0);
    FTBL.DebugLogToFileRemoved("EntryNumber is %d\n", g_entryPoint);
    FTBL.HLib_SetCurrentTaskTo(eVEND_ET_KillVend);
    EVT_AT_MenCtrl(10, 0, 0, 0, 0, 255, 0, 0, 0, 0);
    FTBL.HLib_SetupTaskDelay(10);
}

void eVEND_ET_AbortVend(void *data) {
    FTBL.DebugLogToFileRemoved("@@@    EV_AbortVend( ) @\n");
    eVEND_ET_KillVend(data);
}

void eVEND_ET_KillVend(void *data) {
    VendWork *work = data;
    FTBL.DebugLogToFileRemoved("@@@     EV_KillVend( ) \n");
    switch (vendFade) {
    case 1:
        vendFade = 2;
        if (work->voiceState == 7 || work->voiceState == 10) {
            EVT_AT_MenCtrl(10, 255, 0, 0, 0, 0, 0, 0, 0, 100);
            FTBL.HLib_SetupTaskDelay(100);
        } else
            EVT_AT_MenCtrl(10, 255, 0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 2:
        work->voiceState = 11;
        if (vendArchive != -1) {
            if (FTBL.EV_pakUtils(PAK_PACKAGE, PAK_IS_LOAD_PENDING, 0, 0, 0)) {
                FTBL.EV_pakUtils(PAK_PACKAGE, PAK_DESTROY_AFS, (void *)vendArchive, work->archiveRecord, work->alternateRecord);
            } else if (work->contentState == 4) {
                FTBL.DebugLogToFileRemoved("Do EV_FREE_PAKFILE_AFS\n");
                FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE_AFS, (void *)vendArchive, work->archiveRecord, work->alternateRecord);
            }
            work->contentState = 5;
            FTBL.DebugLogToFileRemoved("EV_UNMOUNT_AFS_PARTITION in ET_KillVend\n");
            FTBL.EV_pakUtils(PAK_PARTITION, PAK_UNMOUNT, (void *)vendArchive, 0, 0);
            vendArchive = -1;
        }
        FTBL.camCtrlSetFovTransitionTo(1);
        FTBL.camCtrlSetState(0);
        FTBL.DebugLogToFileRemoved("EV_DispUpHandModel False in ET_KillVend\n");
        FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(ID_HAND), 0, 0, 0);
        FTBL.DebugLogToFileRemoved("EV_DisableCharDisplay ID_HAND in ET_KillVend\n");
        FTBL.EV_DisableCharacterDisplay(ID_HAND);
        FTBL.DebugLogToFileRemoved("EV_FreeData Real Hand in ET_KillVend\n");
        FTBL.hndlSetFlags(FTBL.ctrlGetCharaByName(ID_HAND));
        FTBL.hndlSetFlags(FTBL.ctrlGetCharaByName(ID_RYO));
        EVT_AT_SetFaceLooks(ID_RYO, 0, 0, 1.0f, 0);
        FTBL.DebugLogToFileRemoved("Do EV_HLKillOtherHierarchyTask\n");
        FTBL.EV_HLKillOtherHierarchyTask(work->task);
        FTBL.DebugLogToFileRemoved("Do EV_HLKillOtherHierarchyTask\n");
        FTBL.EV_HLKillOtherHierarchyTask(work->procTask);
        FTBL.EV_SetPlayerFlag(12, 551, 0);
        FTBL.SetPlayerControlEnabled(1);
        FTBL.DebugLogToFileRemoved("Do ET_KillVend\n");
        ReleaseVendingResources((VendWork *)work);
        FTBL.LoadCutsceneAndSoundProgramForArea();
        FTBL.DebugLogToFileRemoved("Do EV_NPC_NewLoadSw\n");
        FTBL.EV_NPC_NewLoadSw_0(1);
        FTBL.DebugLogToFileRemoved("Do ET_AB_EndEvent\n");
        EventDebugUnregister(3);
        break;
    }
}

void VendingProcCallback(void *data) {
}

void InitializeVendingButtons(VendButtons *buttons) {
    int i;
    buttons->count = 8;
    buttons->upper = 6;
    buttons->selected = 3;
    {
        Vector3 origin;
        origin.x = 0.0 - (buttons->upper / 2 - 1) * 0.086 - 0.015;
        origin.y = 1.25;
        origin.z = 0.42;
        for (i = 0; i < buttons->count; i++) {
            if (i < buttons->upper) {
                buttons->positions[i].x = origin.x + i * 0.086;
                buttons->positions[i].y = origin.y + 0.0;
                buttons->positions[i].z = origin.z + 0.0;
            } else {
                buttons->positions[i].x = origin.x + (i - buttons->count + buttons->upper) * 0.086;
                buttons->positions[i].y = origin.y - 0.3;
                buttons->positions[i].z = origin.z + 0.0;
            }
        }
    }
}

void SelectNextVendingButton(VendButtons *buttons) {
    if (buttons->selected != buttons->upper - 1 && buttons->selected < buttons->count - 1)
        buttons->selected++;
}

void SelectPreviousVendingButton(VendButtons *buttons) {
    if (buttons->selected > 0 && buttons->selected != buttons->upper)
        buttons->selected--;
}

void SelectUpperVendingButton(VendButtons *buttons) {
    if (buttons->selected >= buttons->upper)
        buttons->selected = buttons->selected - buttons->count + buttons->upper;
}

void SelectLowerVendingButton(VendButtons *buttons) {
    if (buttons->selected < buttons->upper) {
        buttons->selected = buttons->selected - buttons->upper + buttons->count;
        if (buttons->selected < buttons->upper)
            buttons->selected = buttons->upper;
    }
}

void InitializeVendingResources(VendWork *work) {
    const char *directory;
    work->characters = Queue_EVT_AT_ReadChr(work->task, vendCharacters);
    InitializeVendingButtons((VendButtons *)&work->buttons);
    directory = FTBL.Filepath_Gen(FILEPATH_PACK_DIRECTORY);
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_LOAD, (void *)directory, (int)"VEND", 0);
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FINISH_LOADING, 0, 0, 0);
    FTBL.EV_pakUtils(PAK_TASK, PAK_SET_CURRENT_NAMED, "VEND", 0, 0);
    FTBL.EV_pakUtils(PAK_TASK, PAK_LOAD_NAMED, "VEND", 0, 0);
    FTBL.EV_SetNewSceneIndex();
    FTBL.EV_LoadCutsceneFromCurrentScene("0109E000");
    work->prizeState = 0;
}

void ReleaseVendingResources(VendWork *work) {
    FTBL.DebugLogToFileRemoved("Do EV_EnableCharDisplay\n");
    FTBL.EV_EnableCharacterDisplay(ID_RYO);
    FTBL.DebugLogToFileRemoved("Do EV_DisableCharDisplay\n");
    FTBL.EV_DisableCharacterDisplay(vendMachine);
    FTBL.DebugLogToFileRemoved("Do EV_IsCharacterExist\n");
    if (FTBL.DoesScenarioCharacterExist(work->originalMachine)) {
        FTBL.DebugLogToFileRemoved("Do EV_EnableCharDisplay\n");
        FTBL.EV_EnableCharacterDisplay(work->originalMachine);
    }
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, "VEND", 0, 0);
    FTBL.DebugLogToFileRemoved("Do ET_AT_KillWork\n");
    ET_AT_KillWork(work->characters);
}

void eVEND_ET_SetHandUpYubiWait(void *data) {
    VendHandWait *work = (VendHandWait *)data;
    if (work->state == 2) {
        work->state = 3;
        FTBL.DebugLogToFileRemoved("EVVendHand_END in ET_SetHandUpYubiWait\n");
        FTBL.EV_HLKillOtherHierarchyTask(work->task);
    }
    if (work->state == 4) {
        FTBL.DebugLogToFileRemoved("EVVendHand_ERROR in ET_SetHandUpYubiWait\n");
        FTBL.EV_HLKillOtherHierarchyTask(work->task);
    }
    if (work->timer > work->threshold) {
        FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(work->character), work->side, work->commands, work->duration);
        work->state = 2;
        FTBL.HLib_SetupTaskDelay(work->duration);
    }
    work->timer++;
}

int QueueVendingHandWait(shen_name character, int side, const int *commands, int duration, int threshold) {
    HLibTask *task = FTBL.HLib_EnqueueTaskWithParameter(eVEND_ET_SetHandUpYubiWait, 3, 11, sizeof(VendHandWait), TASK_EVNT);
    VendHandWait *work = (VendHandWait *)FTBL.HLib_GetTaskParameter(task);
    work->task = task;
    memcpy(work->commands, commands, sizeof(work->commands));
    work->character = character;
    work->side = side;
    work->duration = duration;
    work->threshold = threshold;
    work->state = 0;
    work->timer = 0;
    return threshold + duration;
}
#endif
#endif
