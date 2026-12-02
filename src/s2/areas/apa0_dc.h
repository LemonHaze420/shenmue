#ifndef SHENMUE_S2_AREAS_APA0_DC_H
#define SHENMUE_S2_AREAS_APA0_DC_H
#include <stddef.h>
#include "s2/event_queued_dc.h"
#include "s2/event_library_tail_dc.h"
typedef struct ApartmentDateTime {
    signed char year, month, day;
    unsigned char week;
    signed char hour, minute, second;
    unsigned char reserved07[5];
} ApartmentDateTime;
typedef struct ApartmentWork {
    HLibTask *self;
    int mode, phase;
    int *source;
    HLibTask *flight;
    union {
        int bits;
        float value;
    } farDistance;
} ApartmentWork;
#define APA0_RYO SHEN_NAME4('R', 'Y', 'O', '_')
#define APA0_TARGET SHEN_NAME4('C', 'G', 'T', '1')
#define APA0_PLANE SHEN_NAME4('A', 'I', 'R', 'P')
#define APA0_DUMMY SHEN_NAME4('D', 'U', 'M', 'Y')
#define APA0_FIGHTER(n) SHEN_NAME4('S', 'P', 'H', n)
#define APA0_OBJECT SHEN_NAME4('T', 'E', 'G', 'M')
void AreaAPA0Main(int *source) __attribute__((section(".text.entry")));
void Reload(ApartmentWork *work);
void Loop_Callback(void *data);
void Shutter_Callback(void *data);
int BeginPlane_Callback(ApartmentWork *work);
void Plane_Callback(void *data);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
int BeginFighters_Callback(ApartmentWork *work);
void Fighters_Callback(void *data);
#endif
int ConstructionDialogue(void);
void SayNext_Callback(void *data);
void FinishSay_Callback(void *data);
typedef char ApartmentWorkSize[(sizeof(ApartmentWork) == 24) ? 1 : -1];
typedef char ApartmentWorkDistanceOffset[(offsetof(ApartmentWork, farDistance) == 20) ? 1 : -1];
#endif
