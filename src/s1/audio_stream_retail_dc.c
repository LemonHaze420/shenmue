#include "shenmue_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/adfs_dc.h"
#include "s1/startup_assets_dc.h"
#include "s1/subtitles_dc.h"
#include "platform/dc/aica_dc.h"
#include "platform/dc/audio_dc.h"
#include <cri_adxf.h>
#include <cri_adxt.h>

void InitializeStreamedAudio() {
    SOND_ConfigureStreamSlots(2, 0, 0);
    BindAudioStreams();
    ADXT_Init();
    ADXF_Init();
    ADXT_EntryErrFunc(StreamedAudioErrorCallback, nullptr);
    g_adfsPersistentPartitionCount = 0;
    SOND_ResetPartitions();
    ReloadPreloadedAudioPartitions();
}

void StreamedAudioErrorCallback(void *context, char *message) {
}

void ReleaseStreamedAudio() {
    ADXT_DestroyAll();
    ADXF_CloseAll();
    ADXT_Finish();
}

#endif
