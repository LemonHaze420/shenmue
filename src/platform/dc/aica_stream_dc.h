#if !defined(__cplusplus) && !defined(SHENMUE_PLATFORM_DC_AICA_STREAM_HPP)
#define SHENMUE_PLATFORM_DC_AICA_STREAM_HPP
#include "shenmue_dc.h"
#include "platform/dc/aica_dc.h"
#include "common/types_dc.h"
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1 || SHENMUE_IS_S2)

struct AicaStreamChannelConfiguration {
    uint8_t directLevel;
    uint8_t volume;
    uint8_t pan;
    uint8_t effects;
};
struct AicaStreamConfiguration {
    uint32_t signature;
    uint32_t version;
    uint8_t format;
    uint8_t channelCode;
    uint16_t interleave;
    uint32_t dataBytes;
    uint16_t envelope[5];
    uint8_t retained1a[4];
    uint8_t parameter1e;
    uint8_t parameter1f;
    uint16_t retained20;
    uint16_t pitch;
    uint8_t retained24[6];
    uint16_t sampleRate;
    uint8_t retained2c[4];
    AicaStreamChannelConfiguration channels[4];
};
typedef char AicastreamLayoutCheck1[(sizeof(AicaStreamConfiguration) == 0x40) ? 1 : -1];
extern const AicaStreamConfiguration kAicaStreamDefaultConfiguration;
enum AicaStreamConfigurationProperty {
    AicaStreamConfigurationProperty_SampleRate = 0,
    AicaStreamConfigurationProperty_BitsPerSample = 1,
    AicaStreamConfigurationProperty_SampleCount = 2,
    AicaStreamConfigurationProperty_DataBytes = 3,
    AicaStreamConfigurationProperty_Channels = 4,
    AicaStreamConfigurationProperty_Volume = 5,
    AicaStreamConfigurationProperty_Pan = 6,
    AicaStreamConfigurationProperty_EffectSend = 7,
    AicaStreamConfigurationProperty_EffectLevel = 8,
    AicaStreamConfigurationProperty_Unknown9 = 9,
    AicaStreamConfigurationProperty_Unknown10 = 10
};
typedef char AicaStreamPropertySizeCheck[(sizeof(AicaStreamConfigurationProperty) == 4) ? 1 : -1];
struct AicaDmaWork {
    int32_t state;
    uint8_t retained04[12];
};
typedef char AicastreamLayoutCheck6[(sizeof(AicaDmaWork) == 0x10) ? 1 : -1];

extern AicaDmaWork g_aicaDmaWork[16];
extern int32_t g_aicaDmaTransferMode;

void nlsndStreamConfigure(int16_t stream, const AicaStreamConfiguration *configuration);
void *nlsndStreamGetBuffer(int16_t stream, int16_t channel, uint32_t *bytes);
#if SHENMUE_IS_S1 || SHENMUE_IS_DEMO
uint32_t nlsndStreamGetSampleRate(int16_t stream);
int32_t nlsndStreamGetBitsPerSample(int16_t stream);
void nlsndStreamClose(int16_t stream);
#endif
uint32_t nlsndStreamGetPlayPosition(int16_t stream);
int32_t nlsndStreamOpen(int16_t channels);
void nlsndStreamPlay(int16_t stream);
void nlsndStreamStop(int16_t stream);
#if SHENMUE_IS_DEMO || SHENMUE_IS_S1
void nlsndStreamControlNoOpA(int16_t stream);
void nlsndStreamControlNoOpB(int16_t stream);
#endif
void nlsndStreamConfigurationInit(AicaStreamConfiguration *configuration);
void nlsndStreamConfigurationSetPitch(AicaStreamConfiguration *configuration, int16_t octave, uint16_t pitch);
void nlsndStreamConfigurationSetChannels(AicaStreamConfiguration *configuration, int16_t channels);
#if SHENMUE_IS_S1 || SHENMUE_IS_DEMO
void nlsndStreamConfigurationSetVolume(AicaStreamConfiguration *configuration, int16_t channel, int16_t volume);
void nlsndStreamConfigurationSetPan(AicaStreamConfiguration *configuration, int16_t channel, int16_t pan);
void nlsndStreamConfigurationSetBitsPerSample(AicaStreamConfiguration *configuration, int16_t bits);
void nlsndStreamConfigurationSetEffects(AicaStreamConfiguration *configuration, int16_t level, int16_t send);
void nlsndStreamConfigurationSetDirectLevel(AicaStreamConfiguration *configuration, int16_t level);
#endif
int32_t nlsndStreamConfigurationGet(const AicaStreamConfiguration *configuration, AicaStreamConfigurationProperty property, int16_t channel);
void nlsndStreamSetVolume(int16_t stream, int16_t channel, int16_t volume);
void nlsndStreamSetPan(int16_t stream, int16_t channel, int16_t pan);
void nlsndStreamSetParameter0C(int16_t stream, int16_t value);
void nlsndStreamSetParameter08(int16_t stream, int16_t value);
void nlsndStreamSetParameter09(int16_t stream, int16_t value);
void nlsndStreamSetEffectsControl(int16_t stream, int16_t octave, int16_t pitch);
void nlsndStreamSetDirectControl(int16_t stream, int16_t first, int16_t second);
void nlsndDmaInitialize();
void nlsndDmaFinish();
void nlsndDmaSetTransferMode(int32_t mode);
int32_t nlsndDmaGetTransferMode();
AicaDmaWork *nlsndDmaOpen();
int32_t nlsndDmaClose(AicaDmaWork *work);
int32_t nlsndDmaTransfer(AicaDmaWork *work, const void *source, void *destination, uint32_t bytes);
int32_t nlsndDmaGetStatus(const AicaDmaWork *work);

#endif

#endif
