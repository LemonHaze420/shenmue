#include "shenmue_dc.h"
#include "s1/task/sond_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)

void SOND_ExecuteSequenceSoundParameter(uint32_t bank, uint32_t channel, uint32_t command, int32_t value) {
    ExecuteAicaCommand2Ch(bank, channel, command, value);
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "platform/dc/sdk_dc.h"
#include "platform/dc/audio_dc.h"
#include "s1/file_loader_dc.h"
#include "s1/hlib_dc.h"
#include "s1/subtitles_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/scen/scen_dc.h"
#include "s1/task/char_dc.h"
#include "s1/player_control_dc.h"

#include <sg_xpt.h>
#include <sg_gd.h>
#include <cri_adxf.h>
#include <cri_adxt.h>

#include <stdio.h>
#include <string.h>

void *g_voiceFile = nullptr;
char g_soundTable[kAicaBankCount][16] = {0};
AudioPartition g_audioPartitions[32] = {0};
uint8_t g_aicaNeedsBankCleanup[16] = {0};
int32_t g_aicaFrameTimer = 0;
int32_t g_soundTaskState = 0;
void *g_pAMB1 = nullptr;

static void *g_sharedVoiceStreamBuffer = nullptr;

void SOND_AllocateSharedVoiceBuffer() {
    g_sharedVoiceStreamBuffer = HLib_AllocHeapMemBlock(0xd884, TASK_VBUF);
}

void SOND_ResetPartitions() {
    int32_t index;
    for (index = 0; index < 32; ++index)
        g_audioPartitions[index].id = -1;
}

AudioPartition *SOND_LoadPartition(const char *directory, const char *filename, int32_t fileCount) {
    int32_t index = 0;
    while (index < 32 && g_audioPartitions[index].id != -1)
        ++index;
    if (index < 32) {
        uint32_t bytes;
        AudioPartition *partition = &(g_audioPartitions[index]);
        partition->id = index;
        bytes = (((uint32_t)(fileCount + 1)) * 2U + 0x16U) & ~3U;
        partition->info = HLib_AllocHeapMemBlock(bytes, TASK_ADFS);
        SelectDiscDirectory(directory, 0);
        if (ADXF_LoadPartition(index, ((char *)(filename)), partition->info, fileCount) == 0)
            return &(*partition);
    }
    return nullptr;
}

void SOND_FreePartition(AudioPartition *partition) {
    HLib_FreeTaskDataDefault(((TaskData *)(partition->info)));
    partition->id = -1;
}

void navGetPlayerPosition(Vector3 *position) {
    const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    CHAR_GetPosition(control->ryo, position);
}

#if !SHENMUE_DC_HOST
int32_t navGetPlayerLocalYaw() {
    return -CHAR_GetLocalYaw(((const MapControlData *)HLib_GetTaskDataForTask(g_mapControlTask))->ryo);
}
#endif

void SOND_ResetVoiceHandle() {
    g_voiceFile = nullptr;
}

void SOND_StopVoice() {
    if (g_voiceFile) {
        ADXF_Stop(((ADXF)(g_voiceFile)));
        ADXF_Close(((ADXF)(g_voiceFile)));
        g_voiceFile = nullptr;
    }
}

void SOND_FreeStreamBuffer(CVWKAudioContext *context) {
    ADXT_Destroy(((ADXT)(context->sourceVoice)));
    if (context->streamBuffer != g_sharedVoiceStreamBuffer)
        HLib_FreeTaskDataDefault(((TaskData *)(context->streamBuffer)));
}

void SOND_StopStream(CVWKAudioContext *context) {
    if (context->sourceVoice) {
        ADXT_Stop(((ADXT)(context->sourceVoice)));
        SOND_FreeStreamBuffer(context);
        context->sourceVoice = nullptr;
    }
}

void SOND_CloseAuxiliaryFile(void *file) {
    if (file) {
        ADXF_Stop(((ADXF)(file)));
        ADXF_Close(((ADXF)(file)));
    }
}

void SOND_InitializeStreaming() {
    SOND_ConfigureStreamSlots(2, 0, 0);
    BindAudioStreams();
    ResetAudioMiddleware();
    ADXF_Init();
    SOND_ResetVoiceHandle();
}

void SOND_FinishStreaming() {
    ADXT_Finish();
}

#endif

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/file_loader_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/scen/scen_dc.h"
#include "s1/task/time_dc.h"
#if SHENMUE_IS_S1
#include "s1/task/scen/flags_retail_dc.h"
#endif
#include <stdio.h>
#include <string.h>
#include "s1/subtitles_dc.h"
#include <cri_adxf.h>
#include <cri_adxt.h>

ADXT g_sharedVoiceStreamHandle = nullptr;

CVWKAudioContext SOND_CreateStreamContext() {
    const int32_t state = g_sharedVoiceStreamHandle ? ADXT_GetStat(g_sharedVoiceStreamHandle) : -1;
    CVWKAudioContext context;
    if (state == 1 || state == 2 || state == 3 || state == 4) {
        if (!(context.streamBuffer = HLib_AllocHeapMemBlock(0xd884, SHEN_NAME_VALUE(TASK_VBUF)))) {
            context.sourceVoice = nullptr;
            return context;
        }
        context.sourceVoice = ADXT_Create(1, context.streamBuffer, 0xd884);
    } else {
        context.streamBuffer = g_sharedVoiceStreamBuffer;
        g_sharedVoiceStreamHandle = ADXT_Create(1, context.streamBuffer, 0xd884);
        context.sourceVoice = g_sharedVoiceStreamHandle;
    }
    ADXT_SetReloadSct(((ADXT)(context.sourceVoice)), 30);
    return context;
}

int32_t SOND_StartStream(CVWKAudioContext *context, int32_t partition, int32_t entry) {
    SOND_StopStream(context);
    *context = SOND_CreateStreamContext();
    if (!context->streamBuffer)
        return 0;
    context->volume = -1;
    context->pan = -1;
    ADXT_StartAfs(((ADXT)(context->sourceVoice)), partition, entry);
    return 1;
}

int32_t SOND_IsStreamActive(CVWKAudioContext *context) {
    int32_t state;
    if (!context->sourceVoice)
        return 0;
    state = ADXT_GetStat(((ADXT)(context->sourceVoice)));
    return state > 0 && state < 5;
}

void SOND_SetStreamVolume(CVWKAudioContext *context, int32_t volume) {
    context->volume = volume;
}

void SOND_SetStreamPan(CVWKAudioContext *context, int32_t pan) {
    context->pan = pan;
}

void SOND_UpdateStream(CVWKAudioContext *context) {
    int32_t state;
    if (!context->sourceVoice)
        return;
    state = ADXT_GetStat(((ADXT)(context->sourceVoice)));
    if ((state == 2 || state == 3 || state == 4) && context->volume != -1) {
        ADXT_SetOutVol(((ADXT)(context->sourceVoice)), context->volume);
        context->volume = -1;

        if (context->volume != -1) {
            ADXT_SetOutPan(((ADXT)(context->sourceVoice)), 0, context->pan);
            context->pan = -1;
        }
    }
}

void *SOND_ReadAuxiliarySector(const uint32_t *partition, int32_t file, int32_t sector, void *destination) {
    ADXF const handle = ADXF_OpenAfs(*partition, file);
    ADXF_Seek(handle, sector, 0);
    ADXF_ReadNw32(handle, 1, destination);
    return handle;
}

int32_t SOND_IsAuxiliaryReadPending(void *file) {
    int32_t state;
    if (!file)
        return 0;
    state = ADXF_GetStat(((ADXF)(file)));
    return state != 3 && state != 0 && state != 4;
}

#endif
