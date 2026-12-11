#include "s1/task/sond_stream_dc.h"
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "platform/dc/runtime_arithmetic_dc.h"
#include <string.h>

AicaDmaWork g_aicaDmaWork[16] = SHEN_ZERO;
int32_t g_aicaDmaTransferMode = 0;

void nlsndDmaInitialize() {
    int32_t index;
    for (index = 0; index < 16; ++index)
        g_aicaDmaWork[index].state = 0;
    g_aicaDmaTransferMode = 0;
}

void nlsndDmaFinish() {
}

void nlsndDmaSetTransferMode(int32_t mode) {
    if (!mode)
        g_aicaDmaTransferMode = mode;
}

int32_t nlsndDmaGetTransferMode() {
    return g_aicaDmaTransferMode;
}

AicaDmaWork *nlsndDmaOpen() {
    uint32_t index;
    for (index = 0; index < 16; ++index) {
        AicaDmaWork *work = &g_aicaDmaWork[index];
        if (!work->state) {
            work->state = 1;
            return work;
        }
    }
    return nullptr;
}

int32_t nlsndDmaClose(AicaDmaWork *work) {
    if (work->state != 1)
        return -1;
    work->state = 0;
    return 0;
}

int32_t nlsndDmaTransfer(AicaDmaWork *work, const void *source, void *destination, uint32_t bytes) {
    if (work->state != 1)
        return -1;
    if (((uintptr_t)(source)) & 31U)
        return -2;
    if (((uintptr_t)(destination)) & 31U)
        return -3;
    if (bytes & 31U)
        return -4;
    if (!g_aicaDmaTransferMode) {
        uint32_t word;
        const volatile uint32_t *const from = ((const volatile uint32_t *)(source));
        volatile uint32_t *const to = ((volatile uint32_t *)(destination));
        for (word = 0; word < bytes >> 2U; ++word)
            to[word] = from[word];
    } else if (g_aicaDmaTransferMode != 1) {
        return -5;
    }
    return 0;
}

int32_t nlsndDmaGetStatus(const AicaDmaWork *work) {
    if (work->state != 1)
        return -1;
    if (!g_aicaDmaTransferMode)
        return 0x100;
    return g_aicaDmaTransferMode == 1 ? 0 : -5;
}

#endif
