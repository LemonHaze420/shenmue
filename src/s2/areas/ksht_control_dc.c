#include "ksht_event_dc.h"

void QueueKshtAuthor(int *selection) {
    HLibTask *task = FTBL.HLib_EnqueueTaskWithoutParameter(KshtAuthorCallback, 4, 0x0b, (int)(SHEN_NAME4('s', 'h', 'a', 'u')));
    KshtAuthorController *p = &kshtAuthorController;
    p->task = task;
    p->state = 1;
    p->savedFarDistance = FTBL.camCtrlGetFarDistance();
    p->selection = *selection;
    p->result = selection;
    switch (p->selection) {
    case 7:
        FTBL.DebugLogToFileRemoved("0510 NPC Load\n");
        Queue_EVT_UTL_LoadNPCChara_3(kshtGuestList, p->task);
        break;
    default:
        FTBL.DebugLogToFileRemoved("default NPC Load\n");
        Queue_EVT_UTL_LoadNPCChara_3(kshtCompanionList, p->task);
    }
    setup[p->selection]();
}
void KshtAuthorCallback(void *data) {
    KshtAuthorController *p = &kshtAuthorController;
    switch (p->state) {
    case 1:
    case 2:
        producer[p->selection](p);
        break;
    case 4:
        exitAuthor[p->selection](p);
        break;
    case 5:
        FinishKshtCloudAuthor(p);
        break;
    }
}
void PrepareKshtActor(shen_name actor) {
    FTBL.EV_EnableCharacterDisplay(actor);
    FTBL.EV_SetCharaControllerFlags(actor, 1, 0);
    FTBL.EV_SetCharaControllerFlags(actor, 3, 0);
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(actor), 6, 2);
    FTBL.EV_SetCharacterAlphaEnabled(actor, 0);
    FTBL.EV_EnsureCharacterDraw(actor);
}
void RestoreKshtActor(shen_name actor) {
    FTBL.EV_EnableCharacterDisplay(actor);
    FTBL.EV_SetCharaControllerFlags(actor, 1, 1);
    FTBL.EV_SetCharaControllerFlags(actor, 2, 1);
    FTBL.EV_SetCharaControllerFlags(actor, 3, 1);
    SHENMUE_EVENT_BOUNDARY();
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(actor), 6, 0);
    FTBL.EV_SetCharacterAlphaEnabled(actor, 1);
}
void PrepareKshtProp(shen_name actor) {
    FTBL.EV_EnableCharacterDisplay(actor);
    FTBL.EV_SetCharaControllerFlags(actor, 1, 0);
    FTBL.EV_SetCharaControllerFlags(actor, 3, 0);
    FTBL.EV_EnsureCharacterDraw(actor);
}
void RestoreKshtProp(shen_name actor) {
    FTBL.EV_SetCharaControllerFlags(actor, 1, 1);
    FTBL.EV_SetCharaControllerFlags(actor, 2, 1);
    FTBL.EV_SetCharaControllerFlags(actor, 3, 1);
    FTBL.EV_SetCharacterAlphaEnabled(actor, 1);
    FTBL.EV_ToggleCharacterFlag(actor);
    FTBL.EV_DisableCharacterDisplay(actor);
}
void HideKshtActor(shen_name actor) {
    FTBL.EV_ToggleCharacterFlag(actor);
    FTBL.EV_DisableCharacterDisplay(actor);
}
shen_name kshtTalkActors[] = {KSHT_SIN, KSHT_INVALID};
KshtSubtitleRecord subtitles[] = {{45, "●青莎花"}, {60, "もう少し待ってね"}, {60, "あ、涼。おはよう。"}, {45, "●青おはよう"},
    {105, "今、お弁当の準備をしているの。＆もう少し待ってね。"}, {45, "●青そろそろいくか"}, {75, "●青寝室には入らない方がいいな"},
    {150, "夕食に呼ばれるオーサ"}, {150, "食事オーサ"}, {150, "食事後オーサ"}, {150, "裏口ＰＡ"}};
int kshtRabbitDropCount = -1;
HLibTaskCallback talkCallbacks[] = {StartKshtZodiacConversation, WaitKshtZodiac, StartKshtWeatherConversation, WaitKshtWeather, StartKshtNamesConversation,
    WaitKshtNames, StartKshtBadFeelingConversation, WaitKshtBadFeeling, StartKshtDreamConversation, WaitKshtDream, StartKshtDestinyConversation,
    WaitKshtDestiny, KshtPrepareShortConversation, KshtWaitShortConversation, KshtPrepareHelp, KshtWaitHelp, KshtPrepareInstructions, KshtWaitInstructions,
    KshtPrepareFinalConversation, KshtWaitFinalConversation};
KshtPose poses[] = {
    {{142.0f, 100.449997f, 202.899994f}, {0, 16384, 0}, 0},
    {{0.0f, 0.0f, 0.0f}, {0, 0, 0}, 57.0f, 4097},
    {{-1.53849995f, 0.0f, 1.07745004f}, {0, 0, 0}, 57.0f, 4101},
    {{142.0f, 100.449997f, 204.399994f}, {0, 16384, 0}, 0},
    {{0.0f, 0.0f, 0.0f}, {0, 0, 0}, 0.0f, 4108},
    {{0.365229994f, 0.0f, 2.80767012f}, {0, 0, 0}, 0.0f, 4107},
    {{141.699997f, 100.0f, 208.5f}, {0, 32768, 0}, 0},
    {{0.0f, 0.0f, 0.0f}, {0, 0, 0}, 172.0f, 4099},
    {{-0.806400001f, 0.0f, 2.43062997f}, {0, 0, 0}, 172.0f, 4103},
    {{145.600006f, 100.0f, 208.300003f}, {0, 32768, 0}, 0},
    {{0.0f, 0.0f, 0.0f}, {0, 0, 0}, 122.0f, 4100},
    {{-1.47275996f, 0.0f, 1.33340001f}, {0, 0, 0}, 122.0f, 4104},
    {{144.5f, 100.449997f, 206.100006f}, {0, 0, 0}, 0},
    {{0.0f, 0.0f, 0.0f}, {0, 0, 0}, 42.0f, 4098},
    {{-2.17475009f, 0.0f, 0.198200002f}, {0, 0, 0}, 42.0f, 4102},
    {{141.800003f, 100.0f, 208.600006f}, {0, 32768, 0}, 0},
    {{0.0f, 0.0f, 0.0f}, {0, 0, 0}, 0.0f, 4105},
    {{-2.70000005f, 0.0f, 0.776600003f}, {0, 0, 0}, 0.0f, 4106},
    {{0.0f, 0.0f, 0.0f}, {0, 0, 0}, 0},
    {{142.899994f, 99.9800034f, 209.300003f}, {0, 32768, 0}, 0.0f, 61573},
    {{0.0f, 0.0f, 0.0f}, {0, 0, 0}, 0.0f, 0},
    {{0.0f, 0.0f, 0.0f}, {0, 0, 0}, 0},
    {{142.899994f, 99.9800034f, 209.300003f}, {0, 32768, 0}, 0.0f, 61573},
    {{0.0f, 0.0f, 0.0f}, {0, 0, 0}, 0.0f, 0},
    {{0.0f, 0.0f, 0.0f}, {0, 0, 0}, 0},
    {{142.899994f, 99.9800034f, 209.300003f}, {0, 32768, 0}, 0.0f, 61573},
    {{0.0f, 0.0f, 0.0f}, {0, 0, 0}, 0.0f, 0},
    {{0.0f, 0.0f, 0.0f}, {0, 0, 0}, 0},
    {{147.149994f, 100.0f, 209.399994f}, {0, 32768, 0}, 0.0f, 61573},
    {{0.0f, 0.0f, 0.0f}, {0, 0, 0}, 0.0f, 0},
};
int kshtCameraIds[] = {200, 700, 300, 400, 500, 800, 610, 610, 610, 900};
shen_name freeTalkList[] = {KSHT_SIN, KSHT_INVALID};
Vector3 playerPos = {145.6905059814453f, 100.4520034790039f, 205.2657012939453f};
Vector3i playerAng = {0, 2251, 0};
Vector3 companionPos = {145.61920166015625f, 100.4302978515625f, 203.05679321289062f};
Vector3i companionAng = {0, 63442, 0};
Vector3 playerAttachPos = {.114f, -.012f, -.004f};
Vector3i playerAttachAng = {1547, 0, 0};
Vector3 companionAttachPos = {.068f, -.015f, -.021f};
Vector3i companionAttachAng = {1091, 0, 62442};
unsigned kshtLeafEffect = -1;
void (*setup[])(void) = {SetupKshtCloudAuthor, SetupKshtCloudAuthor, SetupKshtCloudAuthor, SetupKshtCloudAuthor, SetupKshtCloudAuthor, SetupKshtCloudAuthor,
    SetupKshtCloudAuthor, SetupKshtCloudAuthor, SetupKshtDrawingAuthor, SetupKshtDrawingAuthor, SetupKshtConversationAuthor, SetupKshtConversationAuthor,
    SetupKshtConversationAuthor, SetupKshtConversationAuthor, SetupKshtConversationAuthor, SetupKshtConversationAuthor, SetupKshtRabbitAuthor,
    SetupKshtRabbitAuthor, SetupKshtRabbitAuthor, SetupKshtDepartureAuthor, SetupKshtDepartureAuthor, SetupKshtMorningAuthor, SetupKshtMorningAuthor,
    SetupKshtRabbitDropAuthor, SetupKshtRabbitDropAuthor};
void (*producer[])(KshtAuthorController *) = {QueueKshtCloudAuthor, QueueKshtCloudAuthor, QueueKshtCloudAuthor, QueueKshtCloudAuthor, QueueKshtCloudAuthor,
    QueueKshtCloudAuthor, QueueKshtCloudAuthor, QueueKshtCloudAuthor, QueueKshtDrawingAuthor, QueueKshtDrawingAuthor, QueueKshtConversationAuthor,
    QueueKshtConversationAuthor, QueueKshtConversationAuthor, QueueKshtConversationAuthor, QueueKshtConversationAuthor, QueueKshtConversationAuthor,
    QueueKshtRabbitAuthor, QueueKshtRabbitAuthor, QueueKshtRabbitAuthor, QueueKshtDepartureAuthor, QueueKshtDepartureAuthor, QueueKshtMorningAuthor,
    QueueKshtMorningAuthor, QueueKshtRabbitDropAuthor, QueueKshtRabbitDropAuthor};
void (*exitAuthor[])(KshtAuthorController *) = {ExitKshtCloudAuthor, ExitKshtCloudAuthor, ExitKshtCloudAuthor, ExitKshtCloudAuthor, ExitKshtCloudAuthor,
    ExitKshtCloudAuthor, ExitKshtCloudAuthor, ExitKshtCloudAuthor, ExitKshtDrawingAuthor, ExitKshtDrawingAuthor, ExitKshtConversationAuthor,
    ExitKshtConversationAuthor, ExitKshtConversationAuthor, ExitKshtConversationAuthor, ExitKshtConversationAuthor, ExitKshtConversationAuthor,
    ExitKshtRabbitAuthor, ExitKshtRabbitAuthor, ExitKshtRabbitAuthor, ExitKshtDepartureAuthor, ExitKshtDepartureAuthor, ExitKshtMorningAuthor,
    ExitKshtMorningAuthor, ExitKshtRabbitDropAuthor, ExitKshtRabbitDropAuthor};
shen_name kshtAuthorIds[] = {SHEN_NAME4('A', '1', '0', '0'), SHEN_NAME4('A', '1', '0', '1'), SHEN_NAME4('A', '1', '0', '2'), SHEN_NAME4('A', '1', '0', '3'),
    SHEN_NAME4('A', '1', '0', '4'), SHEN_NAME4('A', '1', '0', '5'), SHEN_NAME4('A', '1', '0', '6'), SHEN_NAME4('A', '1', '0', '7'),
    SHEN_NAME4('A', '1', '2', '0'), SHEN_NAME4('A', '1', '2', '1'), SHEN_NAME4('A', '2', '1', '0'), SHEN_NAME4('A', '2', '1', '1'),
    SHEN_NAME4('A', '2', '1', '2'), SHEN_NAME4('A', '2', '1', '3'), SHEN_NAME4('A', '2', '1', '4'), SHEN_NAME4('A', '2', '1', '5'),
    SHEN_NAME4('A', '2', '8', '0'), SHEN_NAME4('A', '2', '8', '1'), SHEN_NAME4('A', '2', '8', '2'), SHEN_NAME4('A', '3', '7', '0'),
    SHEN_NAME4('A', '3', '7', '1'), SHEN_NAME4('A', '4', '3', '0'), SHEN_NAME4('A', '4', '3', '1'), SHEN_NAME4('A', '4', '5', '0'),
    SHEN_NAME4('A', '4', '5', '1')};
shen_name allActors[] = {SHEN_NAME4('I', 'W', 'A', '_'), SHEN_NAME4('L', 'R', 'Y', '_'), KSHT_SIN, SHEN_NAME4('S', 'N', '5', '_'),
    SHEN_NAME4('S', 'N', 'P', '_'), SHEN_NAME4('S', 'N', 'M', '_'), KSHT_INVALID};
shen_name kshtParentList[] = {SHEN_NAME4('S', 'N', 'P', '_'), SHEN_NAME4('S', 'N', 'M', '_'), KSHT_INVALID};
shen_name kshtCompanionAndChildList[] = {KSHT_SIN, SHEN_NAME4('S', 'N', '5', '_'), KSHT_INVALID};
shen_name kshtGuestList[] = {SHEN_NAME4('I', 'W', 'A', '_'), SHEN_NAME4('L', 'R', 'Y', '_'), KSHT_INVALID};
shen_name kshtCompanionList[] = {KSHT_SIN, KSHT_INVALID};
KshtAuthorController kshtAuthorController;
