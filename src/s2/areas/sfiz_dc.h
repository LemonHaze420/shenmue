#ifndef SHENMUE_S2_AREAS_SFIZ_DC_H
#define SHENMUE_S2_AREAS_SFIZ_DC_H
#include "s2/event_queued_dc.h"
#include "s2/sk_event_dc.h"
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
#include "s2/event_voice.hpp"
#endif
#include "s2/areas/common/et_abort.h"
#define SFIZ_RYO SHEN_NAME4('R', 'Y', 'O', '_')
#define SFIZ_IZUMI SHEN_NAME4('X', 'G', 'H', '_')
#define SFIZ_EILEEN SHEN_NAME4('E', 'D', 'L', '_')
#define SFIZ_BASE SHEN_NAME4('B', 'A', 'S', 'E')
#define SFIZ_A015 SHEN_NAME4('a', '0', '1', '5')
#define SFIZ_A016 SHEN_NAME4('a', '0', '1', '6')
#define SFIZ_SF9 SHEN_NAME4('S', 'F', '9', '_')
#define SFIZ_SFA SHEN_NAME4('S', 'F', 'A', '_')
#define SFIZ_SFB SHEN_NAME4('S', 'F', 'B', '_')
#define SFIZ_BOOKIE SHEN_NAME4('C', 'O', 'H', '_')
#define SFIZ_INVALID 0xffffffffU
#define SFIZ_CAMERA_BUTTON SHEN_NAME4('B', 'T', 'C', 'C')
#define SFIZ_IZUMI_START SHEN_NAME4('I', 'Z', 'S', 'T')
#define SFIZ_EILEEN_START SHEN_NAME4('E', 'D', 'S', 'T')
#define SFIZ_IZUMI_WIN SHEN_NAME4('I', 'Z', 'W', 'N')
#define SFIZ_EILEEN_WIN SHEN_NAME4('E', 'D', 'W', 'N')
typedef struct IzumiEventWork {
    HLibTask *task;
    shen_name opponent;
    union {
        int value;
        struct {
            short state, frame;
        } part;
    } phase;
    EventReadCharactersWork *characters;
} IzumiEventWork;
void StartIzumi(void *unused) __attribute__((section(".text.entry")));
void QueueIzumiBattle(void *unused);
int LoadIzumiResources(IzumiEventWork *work);
int FinishIzumiBattle(IzumiEventWork *work);
void EndIzumiBattleCallback(void *data);
void IzumiMainCallback(void *data);
int OfferIzumiBattle(IzumiEventWork *work);
int AcceptIzumiAuthoredFight(IzumiEventWork *work);
int PayIzumiDemonstration(IzumiEventWork *work);
int InsufficientIzumiCash(IzumiEventWork *work);
int StartIzumiAuthor(IzumiEventWork *work);
int IzumiVictoryAuthor(IzumiEventWork *work);
int IzumiDemonstration(IzumiEventWork *work);
void UpdateDemonstrationCamera(void);
int FightIzumi(IzumiEventWork *work);
void EileenAuthorLightCallback(void *unused);
void SetupIzumiMap(void);
void HideIzumiActors(void);

#if defined(SHENMUE_TARGET_S2_DC_EU)
#define SFIZ_CANCEL_CHOICE 34
#else
#define SFIZ_CANCEL_CHOICE 154
#endif
int DeclineIzumiBattle(IzumiEventWork *work);
int IzumiDefeat(IzumiEventWork *work);
void IzumiDefeatDialogue(void);
void EileenDefeatDialogue(void);
int IzumiVictoryReply(IzumiEventWork *work);
int IzumiDefeatReply(IzumiEventWork *work);
void IzumiBattleQte(IzumiEventWork *work);
void IzumiQteAuthorCallback(void *unused);

typedef char IzumiEventWorkSize[(sizeof(IzumiEventWork) == 16) ? 1 : -1];
#endif
