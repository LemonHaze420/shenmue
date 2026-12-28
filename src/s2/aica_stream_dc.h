#ifndef SHENMUE_S2_AICA_STREAM_DC_H
#define SHENMUE_S2_AICA_STREAM_DC_H

typedef struct AicaStreamChannelConfiguration {
    unsigned char directLevel;
    unsigned char volume;
    unsigned char pan;
    unsigned char effects;
} AicaStreamChannelConfiguration;
typedef struct AicaStreamConfiguration {
    unsigned long signature;
    unsigned long version;
    unsigned char format;
    unsigned char channelCode;
    unsigned short interleave;
    unsigned long dataBytes;
    unsigned short envelope[3];
    unsigned short retained16 : 6;
    unsigned short loopCount : 10;
    unsigned short envelope18;
    unsigned char retained1a[4];
    unsigned char parameter1e;
    unsigned char parameter1f;
    unsigned short retained20;
    unsigned short pitch;
    unsigned char retained24[6];
    unsigned short sampleRate;
    unsigned char retained2c[4];
    AicaStreamChannelConfiguration channels[4];
} AicaStreamConfiguration;
typedef struct AicaStream {
    signed char state;
    signed char flags;
    short bitsPerSample;
    unsigned long buffers[2];
    unsigned long sampleRate;
    unsigned long bufferState;
    unsigned long playState;
    unsigned long hardware;
} AicaStream;
typedef struct AicaDmaWork {
    long state;
    const void *source;
    void *destination;
    unsigned long bytes;
} AicaDmaWork;

extern AicaStream g_aicaStreams[8] __asm__("__Q27shenmue2s2.g_aicaStreamSlots");
extern AicaDmaWork g_aicaDmaWork[16] __asm__("__Q27shenmue2s2.g_aicaDmaWork");
extern long g_aicaDmaTransferMode __asm__("__Q27shenmue2s2.g_aicaDmaTransferMode");

long syG2DmaOpen(void **handle, long channel);
long syG2DmaClose(void *handle);
long syG2DmaIsBusy(void *handle, unsigned long *status);
long syG2DmaSetPrm(void *handle, void *destination, const void *source, unsigned long bytes, unsigned long direction, long trigger, long mode,
    void (*callback)(void *), void *user);
long syG2DmaTrigger(void *handle, long mode);
long syG2DmaStop(void *handle);
void syG2DmaEndIntrruptHandler(void *handle);

const unsigned char *nlsndStreamGetHeader(const unsigned char *data, unsigned long *bytes)
    __asm__("_nlsndStreamGetHeader__Q27shenmue2s2PCUcPUl");
void nlsndStreamConfigure(short stream, const unsigned char *configuration)
    __asm__("_nlsndStreamConfigure__Q27shenmue2s2sPCQ37shenmue2s123AicaStreamConfiguration");
unsigned long nlsndStreamGetBuffer(short stream, short channel, unsigned long *bytes) __asm__("_nlsndStreamGetBuffer__Q27shenmue2s2ssPUl");
unsigned long nlsndStreamGetSampleRate(short stream) __asm__("_nlsndStreamGetSampleRate__Q27shenmue2s2s");
long nlsndStreamGetBitsPerSample(short stream) __asm__("_nlsndStreamGetBitsPerSample__Q27shenmue2s2s");
unsigned long nlsndStreamGetPlayPosition(short stream) __asm__("_nlsndStreamGetPlayPosition__Q27shenmue2s2s");
long nlsndStreamOpen(short channels) __asm__("_nlsndStreamOpen__Q27shenmue2s2s");
void nlsndStreamClose(short stream) __asm__("_nlsndStreamClose__Q27shenmue2s2s");
void nlsndStreamPlay(short stream) __asm__("_nlsndStreamPlay__Q27shenmue2s2s");
void nlsndStreamStop(short stream) __asm__("_nlsndStreamStop__Q27shenmue2s2s");
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
long nlsndStreamGetCommandResult(void) __asm__("_nlsndStreamGetCommandResult__Q27shenmue2s2v");
#endif
long nlsndStreamGetStatus(short stream) __asm__("_nlsndStreamGetStatus__Q27shenmue2s2s");
void nlsndStreamNullsub0(short stream) __asm__("_nlsndStreamNullsub0__Q27shenmue2s2s");
void nlsndStreamNullsub1(short stream) __asm__("_nlsndStreamNullsub1__Q27shenmue2s2s");
void nlsndStreamConfigurationInit(AicaStreamConfiguration *configuration)
    __asm__("_nlsndStreamConfigurationInit__Q27shenmue2s2PQ37shenmue2s123AicaStreamConfiguration");
void nlsndStreamConfigurationSetPitch(unsigned char *configuration, short octave, unsigned short pitch)
    __asm__("_nlsndStreamConfigurationSetPitch__Q27shenmue2s2PQ37shenmue2s123AicaStreamConfigurationsUs");
void nlsndStreamConfigurationSetChannels(AicaStreamConfiguration *configuration, short channels)
    __asm__("_nlsndStreamConfigurationSetChannels__Q27shenmue2s2PQ37shenmue2s123AicaStreamConfigurations");
void nlsndStreamConfigurationSetVolume(unsigned char *configuration, short channel, short volume)
    __asm__("_nlsndStreamConfigurationSetVolume__Q27shenmue2s2PQ37shenmue2s123AicaStreamConfigurationsUc");
void nlsndStreamConfigurationSetPan(unsigned char *configuration, short channel, short pan)
    __asm__("_nlsndStreamConfigurationSetPan__Q27shenmue2s2PQ37shenmue2s123AicaStreamConfigurationsUc");
void nlsndStreamConfigurationSetBitsPerSample(unsigned char *configuration, short bits)
    __asm__("_nlsndStreamConfigurationSetBitsPerSample__Q27shenmue2s2PQ37shenmue2s123AicaStreamConfigurations");
void nlsndStreamConfigurationSetEffects(unsigned char *configuration, short send, short level)
    __asm__("_nlsndStreamConfigurationSetEffects__Q27shenmue2s2PQ37shenmue2s123AicaStreamConfigurationUcs");
void nlsndStreamConfigurationSetDirectLevel(unsigned char *configuration, short level)
    __asm__("_nlsndStreamConfigurationSetDirectLevel__Q27shenmue2s2PQ37shenmue2s123AicaStreamConfigurationUc");
long nlsndStreamConfigurationGet(const char *configuration, long property, short channel)
    __asm__("_nlsndStreamConfigurationGet__Q27shenmue2s2PCQ37shenmue2s123AicaStreamConfigurationQ37shenmue2s131AicaStreamConfigurationPropertys");
void nlsndStreamSetVolume(short stream, short channel, short volume) __asm__("_nlsndStreamSetVolume__Q27shenmue2s2sss");
void nlsndStreamSetParameter0C(short stream, short value) __asm__("_nlsndStreamSetParameter0C__Q27shenmue2s2ss");
void nlsndStreamSetPan(short stream, short channel, short pan) __asm__("_nlsndStreamSetPan__Q27shenmue2s2sss");
void nlsndStreamSetParameter08(short stream, short value) __asm__("_nlsndStreamSetParameter08__Q27shenmue2s2ss");
void nlsndStreamSetParameter09(short stream, short value) __asm__("_nlsndStreamSetParameter09__Q27shenmue2s2ss");
void nlsndStreamSetEffectsControl(short stream, short octave, short pitch) __asm__("_nlsndStreamSetEffectsControl__Q27shenmue2s2sss");
void nlsndStreamSetDirectControl(short stream, short first, short second) __asm__("_nlsndStreamSetDirectControl__Q27shenmue2s2sss");
long nlsndDmaSetTransferMode(long mode) __asm__("_nlsndDmaSetTransferMode__Q27shenmue2s2l");
long nlsndDmaGetTransferMode(void) __asm__("_nlsndDmaGetTransferMode__Q27shenmue2s2v");
AicaDmaWork *nlsndDmaOpen(void) __asm__("_nlsndDmaOpen__Q27shenmue2s2v");
long nlsndDmaClose(AicaDmaWork *work) __asm__("_nlsndDmaClose__Q27shenmue2s2PQ37shenmue2s111AicaDmaWork");
long nlsndDmaTransfer(AicaDmaWork *work, const void *source, void *destination, unsigned long bytes)
    __asm__("_nlsndDmaTransfer__Q27shenmue2s2PQ37shenmue2s111AicaDmaWorkPCvPvUl");
long nlsndDmaCancel(AicaDmaWork *work) __asm__("_nlsndDmaCancel__Q27shenmue2s2PQ37shenmue2s111AicaDmaWork");
long nlsndDmaGetStatus(const AicaDmaWork *work) __asm__("_nlsndDmaGetStatus__Q27shenmue2s2PCQ37shenmue2s111AicaDmaWork");
long nlsndDmaBegin(AicaDmaWork *work) __asm__("_nlsndDmaBegin__Q27shenmue2s2PQ37shenmue2s111AicaDmaWork");
void nlsndDmaAdvance(void) __asm__("_nlsndDmaAdvance__Q27shenmue2s2v");

#endif
