#ifndef SHENMUE_S2_AREAS_VEND_SRC_VEND_H
#define SHENMUE_S2_AREAS_VEND_SRC_VEND_H
#include "s2/events/event_dc.h"
#include "s2/event_queued_dc.h"
#include "s2/event_debug_dc.h"
#include "s2/event_library_tail_dc.h"

#define ID_HAND SHEN_NAME4('c', 'h', 'n', 'd')
#define ID_RYO SHEN_NAME4('R', 'Y', 'O', '_')
#define ID_MACHINE vendMachine
#define ID_BASE SHEN_NAME4('D', 'U', 'M', 'H')
#define ID_CAN SHEN_NAME4('H', 'C', 'A', 'N')

typedef struct VendButtons {
    Vector3 positions[8];
    int count, upper, selected;
} VendButtons;
typedef struct VendWork {
    EventReadCharactersWork *characters;
    Vector3 buttons[8];
    int buttonCount, upperButtons, selected;
    HLibTask *procTask, *task;
    shen_name originalMachine;
    unsigned char retained7c[28];
    unsigned int sound, prizeState, prizeItem, contentState, voiceState;
    unsigned char retainedac[12];
    int colour, previousSelected, archiveRecord, alternateRecord;
    unsigned short canKind, retainedca;
    int wait, firstSelection;
} VendWork;
typedef struct VendLamps {
    int selected, parts[8];
    Vector3 positions[8];
} VendLamps;
typedef struct VendHandWait {
    int reserved;
    HLibTask *task;
    shen_name character;
    int side;
    int commands[171];
    int duration, threshold, timer, state;
} VendHandWait;
typedef struct VendAutoWait {
    HLibTask *task;
    int begin, end, timer, state;
    HLibTaskCallback callback;
    void *argument;
} VendAutoWait;
typedef struct VendColour {
    shen_name map;
    int colour;
} VendColour;
typedef struct VendingCanRecord {
    int record, alternate;
    unsigned short sound, kind;
} VendingCanRecord;
typedef struct VendRetailPart {
    shen_name character;
    int part;
    Vector3 position;
    Vector3i rotation;
    int cleanup;
} VendRetailPart;

extern shen_name vendMachine;
extern const Vector3 vendHandOffset, vendHandRotation;
extern VendColour vendColours[];
extern Vector3 vendCanAttachment, vendWinningAttachment;
extern Vector3i vendCanRotation, vendWinningRotation;
extern int vendWaitHandCommand[57], vendPrizeHandCommand[57];
extern VendLamps vendLamps;
extern VendingCanRecord vendRedCans[], vendOtherCans[];

void RunVendingMachineEvent(void *argument);
void PlayVendingVoice(VendWork *work, int delay);
void SelectVendingCanRecords(VendWork *work);
void eVEND_EVT_InitVend_Enqueue(void *argument);
void eVEND_EVT_InitVend(void *data);
void eVEND_EVT_CheckVend(void *data);
void eVEND_EVT_InitSelect(void *data);
void eVEND_EVT_VoiceInSelect(void *data);
void eVEND_EVT_SelectJuice(void *data);
void DetermineVendingPrize(VendWork *work, float random);
void eVEND_EVT_DrinkJuice(void *data);
void eVEND_EVT_HitCan(void *data);
void eVEND_EVT_VendEnd(void *data);
void eVEND_ET_AbortVend(void *data);
void eVEND_ET_KillVend(void *data);
void VendingProcCallback(void *data);
void InitializeVendingButtons(VendButtons *buttons);
void SelectNextVendingButton(VendButtons *buttons);
void SelectPreviousVendingButton(VendButtons *buttons);
void SelectUpperVendingButton(VendButtons *buttons);
void SelectLowerVendingButton(VendButtons *buttons);
void InitializeVendingResources(VendWork *work);
void ReleaseVendingResources(VendWork *work);
void eVEND_ET_SetHandUpYubiWait(void *data);
int QueueVendingHandWait(shen_name character, int side, const int *commands, int duration, int threshold);

int VendingInsertCoin(int cash);
int VendingLiftCan(int sound);
int VendingLiftWinningCan(void);
int VendingDrink(int delay);
int InterpolateVendingHand(const Vector3 *target, const Vector3 *start, int step, int delay);
int PressVendingButton(const Vector3 *button);
int VendingNoMoney(void);
void VendingItemCallback(void *data);
void QueueVendingItem(int item, int delay);
void eVEND_EVT_CHAR_PARTS_GET(void *data);
void QueueVendingPart(shen_name character, int part, Vector3 *position, Vector3i *rotation, int delay);
int HideVendingLamps(void);
void RestoreVendingLamps(void *data);
int ShowVendingLamps(VendLamps *lamps);
int GetVendingAutoWaitState(void);
int FinishVendingAutoWait(void);
void eVEND_ET_SetVendAutoWait(void *data);
int QueueVendingAutoWait(HLibTaskCallback callback, void *argument, int begin, int end);
int GetVendingMachineColour(const shen_name *scene);
#endif
