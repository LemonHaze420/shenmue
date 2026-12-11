#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_KUTI_HPP)
#define SHENMUE_S1_TASK_KUTI_HPP
#include "shenmue_dc.h"
#include "s1/hlib_dc.h"
#include "common/math_dc.h"

#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

#define TASK_KUTI ((shen_name)(SHEN_NAME4('K', 'U', 'T', 'I')))
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#if SHENMUE_IS_DEMO
enum { kKutiCharacterSlots = 256 };
#else
enum { kKutiCharacterSlots = 128 };
#endif
enum { kKutiLargeScratchBytes = 0x960 };
enum { kKutiSmallScratchBytes = 0x4b0 };
#endif

struct KutiScratchBank {
    SHEN_ARRAY(void *, 3, pools) SHEN_DEFAULT(SHEN_ZERO);
    int16_t vertexCount SHEN_DEFAULT({});
    int16_t frame SHEN_DEFAULT({});
    int16_t frameCount SHEN_DEFAULT({});
    uint16_t allocated SHEN_DEFAULT({});
};




extern SHEN_ARRAY(KutiScratchBank, 3, g_kutiScratchBanks);
extern SHEN_ARRAY(Character *, kKutiCharacterSlots, g_clipMemory);
extern void *g_pCurrentFaceActor;
extern void *g_pFACE;
extern Vector3 g_activeDialoguePosition;
extern uint16_t g_activeDialogueSlot;
extern int16_t g_clipSlotHighWaterIndex;
extern int16_t g_clipScanIndex;

extern Task *g_kutiTask;

void KUTI_Callback(TaskData *taskData);
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
void KUTI_Init();
#endif
void KUTI_Cleanup();
void KUTI_BeginFaceHandoff(void *faceActor, void *faceWork);
void KUTI_EndFaceHandoff();

int16_t KUTI_RegisterClipCharacter(Character *character);
bool KUTI_GetActiveDialogueAnchor(Character **character, Vector3 *position);

#endif
