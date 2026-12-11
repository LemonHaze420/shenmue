#ifndef SHENMUE_S2_AREAS_WSSF_SRC_WSSF_H
#define SHENMUE_S2_AREAS_WSSF_SRC_WSSF_H
#include "s2/events/event_dc.h"
#include "s2/event_debug_dc.h"
#include "s2/event_queued_dc.h"
#include "s2/event_utility_dc.h"
#define WSSF_RYO SHEN_NAME4('R', 'Y', 'O', '_')
#define WSSF_WESM SHEN_NAME4('W', 'E', 'S', 'M')
#define WSSF_TASK SHEN_NAME4('E', 'V', 'N', 'T')
typedef struct WssfMainWork {
    signed char phase, step, result, reserved03, tier, attempts;
    short timer, difficulty, latchedPower, power, reserved0e;
    float scale, endFrame;
    HLibTask *task, *player, *partner, *stone, *spectators;
    unsigned int reserved2c, reserved30, reserved34;
    struct WssfMainWork *self;
} WssfMainWork;
typedef struct WssfChildWork {
    signed char phase, step;
    short timer;
    short counter;
    unsigned char reserved06[2];
    HLibTask *task, *parent;
    float frame;
    int variant;
    unsigned int reserved18;
    struct WssfChildWork *self;
} WssfChildWork;
void InitializeWssfScene(unsigned int argument);
void SetupGrip(void);
HLibTask *CreateWssfMainTask(void);
void WssfMain(unsigned int argument);
void WssfMainCallback(void *data);
void WssfRetireCallback(void *data);
void InitializeChildren(WssfMainWork *work);
void ShowWssfPrompt(WssfMainWork *work);
void Opening(WssfMainWork *work);
void Challenge(WssfMainWork *work);
void ResetChildren(WssfMainWork *work);
void ResetChallenge(WssfMainWork *work);
void FinishChallenge(WssfMainWork *work);
void Finish(WssfMainWork *work);
void InitializeWssfChild(HLibTask *parent, HLibTask *child, int phase);
void SetupOrigins(void);
void PrepareCharacters(void);
void RestoreWssfScene(WssfMainWork *work);
void WssfPlayerCallback(void *data);
void WssfPartnerCallback(void *data);
void WssfStoneCallback(void *data);
void WssfSpectatorCallback(void *data);

void PreparePerson(shen_name name);
void RestorePerson(shen_name name);
void PrepareProp(shen_name name);
void RestoreProp(shen_name name);
void RestoreCharacters(void);
void HideSpectators(void);

void PlayerInit(WssfChildWork *work);
void PlayerIdle(WssfChildWork *work);
void Power(WssfChildWork *work);
void CheckHit(WssfChildWork *work);
void FailedAgain(WssfChildWork *work);
void Complete(WssfChildWork *work);
void PlayerFinished(WssfChildWork *work);
void PartnerInit(WssfChildWork *work);
void PartnerWait(WssfChildWork *work);
void PartnerTalk(WssfChildWork *work);
void SpectatorInit(WssfChildWork *work);
void SpectatorIdle(WssfChildWork *work);
void StoneInit(WssfChildWork *work);
void StoneIdle(WssfChildWork *work);
void StoneAttach(WssfChildWork *work);
void StoneBreak(WssfChildWork *work);

void PartnerWarning(WssfMainWork *work);
void PartnerDialogue(WssfMainWork *work);
void FailureSounds(WssfMainWork *work);

int ComputePower(float frame, float end);
int ComputeStrikePower(float frame, int difficulty);
void AttachStone(void);

void StoneFailure(int attempts);
unsigned int CreateStoneDust(void);
#endif
