#ifndef SHENMUE_S2_AREAS_QES2_SRC_QES2_H
#define SHENMUE_S2_AREAS_QES2_SRC_QES2_H

#include "s2/areas/qes_event.hpp"

#define QES2_CHAINSAW SHEN_NAME4('C', 'H', 'S', 'A')
#define QES2_AREA SHEN_NAME4('Q', 'E', 'S', '2')
#define QES2_TIN SHEN_NAME4('I', 'T', 'T', 'O')
#define QES2_SCX SHEN_NAME4('S', 'C', 'X', '_')
#define QES2_SBO SHEN_NAME4('S', 'B', 'O', '_')
#define QES2_KU5 SHEN_NAME4('K', 'U', '5', '_')
#define QES2_RKN SHEN_NAME4('R', 'K', 'N', '_')
#define QES2_MRC SHEN_NAME4('M', 'R', 'C', '_')
#define QES2_KK4 SHEN_NAME4('K', 'K', '4', '_')
#define QES2_SHOH SHEN_NAME4('S', 'H', 'O', 'H')
#define QES2_SHOK SHEN_NAME4('S', 'H', 'O', 'K')
#define QES2_END_AUTHOR SHEN_NAME4('E', 'N', 'D', '_')
#define QES2_TB2 SHEN_NAME4('T', 'B', '2', '_')
#define QES2_SD7 SHEN_NAME4('S', 'D', '7', '_')
#define QES2_WD4 SHEN_NAME4('W', 'D', '4', '_')
#define QES2_AD4 SHEN_NAME4('A', 'D', '4', '_')
#define QES2_KD7 SHEN_NAME4('K', 'D', '7', '_')
#define QES2_DRA0 SHEN_NAME4('D', 'R', 'A', '0')
#define QES2_DRA1 SHEN_NAME4('D', 'R', 'A', '1')
#define QES2_DRA2 SHEN_NAME4('D', 'R', 'A', '2')
#define QES2_DRA3 SHEN_NAME4('D', 'R', 'A', '3')
#define QES2_DRA4 SHEN_NAME4('D', 'R', 'A', '4')

typedef struct Qes2EventWork {
    HLibTask *task;
    short phase, subphase;
    EventReadCharactersWork *characters;
    int qteResult[4];
} Qes2EventWork;

typedef struct Qes2SmokeWork {
    int frames, phase;
    unsigned int effect;
} Qes2SmokeWork;

void Qes2Enqueue(void *data);
void Qes2Callback(void *data);
void Qes2PrepareCleanup(void *data);
void Qes2Cleanup(void *data);
void Qes2Main(short entry) __attribute__((section(".text.entry")));
int Qes2Initialize(Qes2EventWork *work);
int Qes2FirstChase(Qes2EventWork *work);
int Qes2FirstPairedFight(Qes2EventWork *work);
int Qes2FirstFloorboard(Qes2EventWork *work);
int Qes2SecondFloorboard(Qes2EventWork *work);
int Qes2Drawers(Qes2EventWork *work);
int Qes2SecondPairedFight(Qes2EventWork *work);
int Qes2TinEncounter(Qes2EventWork *work);
int Qes2TinClear(Qes2EventWork *work);
int Qes2ShopEscape(Qes2EventWork *work);
int Qes2Surrounded(Qes2EventWork *work);
int Qes2DefeatAudio(Qes2EventWork *work);
int Qes2Finish(Qes2EventWork *work);
void Qes2HideCharacters(void);
void Qes2ShowCharacter(shen_name character, int show);
void Qes2QueueFloorboardQte(Qes2EventWork *work);
int Qes2FloorboardFailure(void);
int Qes2TinSuccess(void);
int Qes2TinFailure(void);
int Qes2ShopSuccess(void);
int Qes2ShopFailure(void);
int Qes2ShopMiss(void);
void QueueQes2ExtinguisherSmoke(int frames, int delay);
void Qes2ExtinguisherSmokeCallback(void *data);

int Qes2FloorboardSuccess(void);
int Qes2FirstDrawerSuccess(void);
int Qes2FirstDrawerFailure(void);
int Qes2SecondDrawerSuccess(void);
int Qes2SecondDrawerFailure(void);
void InitializeQes2FirstPairedSequence(float x, float y, float z, float degrees);
void SetQes2FirstPairedCharacters(shen_name first, shen_name second, shen_name third);
int UpdateQes2FirstPairedSequence(int *result);
int Qes2PairFirstSuccess(void);
int Qes2PairFirstFailure(void);
int Qes2PairSplitSuccess(void);
int Qes2PairDoubleFailure(void);
int Qes2PairSecondRecovery(void);
int Qes2PairSecondFailure(void);
int Qes2PairCounterSuccess(void);
int Qes2PairCounterFailure(void);
void InitializeQes2SecondPairedSequence(float x, float y, float z, float degrees);
void SetQes2SecondPairedCharacters(shen_name first, shen_name second, shen_name third);
int UpdateQes2SecondPairedSequence(int *result);
int Qes2SecondPairFirstSuccess(void);
int Qes2SecondPairFirstFailure(void);
int Qes2SecondPairSplitSuccess(void);
int Qes2SecondPairDoubleFailure(void);
int Qes2SecondPairRecovery(void);
int Qes2SecondPairFailure(void);
int Qes2SecondPairCounterSuccess(void);
int Qes2SecondPairCounterFailure(void);

#endif
