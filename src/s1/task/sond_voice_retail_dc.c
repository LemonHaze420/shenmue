#include "shenmue_dc.h"
#include "s1/subtitles_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/sond_dc.h"
#include <cri_adxf.h>
#include <cri_adxt.h>

void *g_sharedVoiceStreamBuffer = nullptr;

void SOND_AllocateSharedVoiceBuffer() {
    g_sharedVoiceStreamBuffer = HLib_AllocHeapMemBlock(0xd884, SHEN_NAME_VALUE(TASK_VBUF));
}

void SOND_FreeStreamBuffer(CVWKAudioContext *context) {
    ADXT_Destroy(((ADXT)(context->sourceVoice)));
    if (context->streamBuffer != g_sharedVoiceStreamBuffer)
        HLib_FreeTaskDataDefault(((TaskData *)(context->streamBuffer)));
}

void SOND_StopStream(CVWKAudioContext *context) {
    if (context->sourceVoice) {
        if (((ADXT)context->sourceVoice)->stm)
            ADXT_Stop((ADXT)context->sourceVoice);
        SOND_FreeStreamBuffer(context);
        context->sourceVoice = nullptr;
    }
}

void SOND_CloseAuxiliaryFile(void *file) {
    ADXF const handle = ((ADXF)(file));
    if (handle) {
        if (handle->stm)
            ADXF_Stop(handle);
        ADXF_Close(handle);
    }
}

#endif
