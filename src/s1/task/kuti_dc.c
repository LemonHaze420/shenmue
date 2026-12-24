#include "shenmue_dc.h"

#include "s1/task/kuti_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/face_dc.h"
#include "s1/matrix_stack_dc.h"
#include "s1/task/char_dc.h"
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"

SHEN_ARRAY(KutiScratchBank, 3, g_kutiScratchBanks) = SHEN_ZERO;
SHEN_ARRAY(Character *, kKutiCharacterSlots, g_clipMemory) = SHEN_ZERO;
void *g_pCurrentFaceActor = nullptr;
void *g_pFACE = nullptr;
Vector3 g_activeDialoguePosition = SHEN_ZERO;
uint16_t g_activeDialogueSlot = 0;
int16_t g_clipSlotHighWaterIndex = 0;
int16_t g_clipScanIndex = 0;

void KUTI_Callback(TaskData *unused) {
    g_activeDialogueSlot = kKutiCharacterSlots + 1;
    g_clipScanIndex = 0;
    while (g_clipScanIndex < g_clipSlotHighWaterIndex) {
        Character *const character = g_clipMemory[g_clipScanIndex];
        if (character) {
            if (CHAR_IsActive(character)) {
                const FaceClipControllerState *const clip = ((FaceClipControllerState *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_CLIP))));
                if (clip && clip->activeLipCues) {
                    g_activeDialogueSlot = g_clipScanIndex;
                    Matrix4x4_Push(nullptr);
                    LoadMatrix(GetTransformForFACE_ForSpecificChara(character, 5));
                    GetTranslation(&g_activeDialoguePosition);
                    MATRIX_CALL(Pop)(1);
                    break;
                }
            } else {
                g_clipMemory[g_clipScanIndex] = nullptr;
            }
        }
        ++g_clipScanIndex;
    }
}

void KUTI_Init() {
    HLib_EnqueueTaskWithoutParameter(KUTI_Callback, 8, 0);
    g_activeDialogueSlot = kKutiCharacterSlots + 1;
    g_activeDialoguePosition.x = 0.0f;
    g_activeDialoguePosition.y = 0.0f;
    g_activeDialoguePosition.z = 0.0f;
    g_pCurrentFaceActor = nullptr;
    g_pFACE = nullptr;
    g_kutiScratchBanks[0].pools[0] = HLib_AllocHeapMemBlock(kKutiLargeScratchBytes, SHEN_NAME4('P', 'A', '0', '0'));
    g_kutiScratchBanks[0].pools[1] = HLib_AllocHeapMemBlock(kKutiSmallScratchBytes, SHEN_NAME4('P', 'A', '0', '1'));
    g_kutiScratchBanks[0].pools[2] = HLib_AllocHeapMemBlock(kKutiSmallScratchBytes, SHEN_NAME4('P', 'A', '0', '2'));
    g_kutiScratchBanks[0].allocated = 0;
    g_kutiScratchBanks[1].pools[0] = HLib_AllocHeapMemBlock(kKutiLargeScratchBytes, SHEN_NAME4('P', 'A', '1', '0'));
    g_kutiScratchBanks[1].pools[1] = HLib_AllocHeapMemBlock(kKutiSmallScratchBytes, SHEN_NAME4('P', 'A', '1', '1'));
    g_kutiScratchBanks[1].pools[2] = HLib_AllocHeapMemBlock(kKutiSmallScratchBytes, SHEN_NAME4('P', 'A', '1', '2'));
    g_kutiScratchBanks[1].allocated = 0;
    g_kutiScratchBanks[2].pools[0] = HLib_AllocHeapMemBlock(kKutiLargeScratchBytes, SHEN_NAME4('P', 'A', '2', '0'));
    g_kutiScratchBanks[2].pools[1] = HLib_AllocHeapMemBlock(kKutiSmallScratchBytes, SHEN_NAME4('P', 'A', '2', '1'));
    g_kutiScratchBanks[2].pools[2] = HLib_AllocHeapMemBlock(kKutiSmallScratchBytes, SHEN_NAME4('P', 'A', '2', '2'));
    g_kutiScratchBanks[2].allocated = 0;
#if SHENMUE_IS_S1
    HLib_EnableTokenCheck(g_kutiScratchBanks[0].pools[0]);
    HLib_EnableTokenCheck(g_kutiScratchBanks[0].pools[1]);
    HLib_EnableTokenCheck(g_kutiScratchBanks[0].pools[2]);
    HLib_EnableTokenCheck(g_kutiScratchBanks[1].pools[0]);
    HLib_EnableTokenCheck(g_kutiScratchBanks[1].pools[1]);
    HLib_EnableTokenCheck(g_kutiScratchBanks[1].pools[2]);
    HLib_EnableTokenCheck(g_kutiScratchBanks[2].pools[0]);
    HLib_EnableTokenCheck(g_kutiScratchBanks[2].pools[1]);
    HLib_EnableTokenCheck(g_kutiScratchBanks[2].pools[2]);
#endif
    g_clipScanIndex = 0;
    while (g_clipScanIndex < ((int16_t)((sizeof(g_clipMemory) / sizeof((g_clipMemory)[0]))))) {
        g_clipMemory[g_clipScanIndex] = nullptr;
        ++g_clipScanIndex;
    }
    g_clipSlotHighWaterIndex = 0;
    g_clipScanIndex = 0;
}

#endif
