#if !defined(__cplusplus) && !defined(SHENMUE_PLATFORM_DC_AUDIO_HPP)
#define SHENMUE_PLATFORM_DC_AUDIO_HPP

#include "shenmue_dc.h"
#include <stdbool.h>

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1 || SHENMUE_IS_S2)
#include "platform/dc/aica_stream_dc.h"

struct AudioPortInterface {
    void *reserved[3];
    void (*close)(AudioPort *port);
    void (*play)(AudioPort *port);
    void (*stop)(AudioPort *port);
    int32_t (*getBufferSamples)(AudioPort *port);
    void (*setChannels)(AudioPort *port, int32_t channels);
    int32_t (*getPlayPosition)(AudioPort *port, int32_t channel);
    void (*setSampleRate)(AudioPort *port, int32_t rate);
    int32_t (*getSampleRate)(AudioPort *port);
    void (*setBitsPerSample)(AudioPort *port, int32_t bits);
    int32_t (*getBitsPerSample)(AudioPort *port);
    void (*setVolume)(AudioPort *port, int32_t volume);
    int32_t (*getVolume)(AudioPort *port);
    void (*setPan)(AudioPort *port, int32_t channel, int32_t pan);
    int32_t (*getPan)(AudioPort *port, int32_t channel);
    void (*setExtraParameter)(AudioPort *port, int32_t parameter, int32_t first, int32_t second);
    void (*getExtraParameter)(AudioPort *port, int32_t parameter, int32_t *first, int32_t *second);
    void (*transfer)(AudioPort *port, int32_t channel, int32_t position, const void *source, int32_t samples);
    int32_t (*getTransferStatus)(AudioPort *port, int32_t channel);
    int32_t (*adjustBufferOnPause)(AudioPort *port, int32_t position, int32_t *shift);
    int32_t (*adjustBufferOnDiscard)(AudioPort *port, int32_t samples);
};

struct AudioLibraryInterface {
    void *reserved[3];
    void (*initialize)(void *object);
    void (*finish)();
    AudioPort *(*open)(int32_t channels);
};

struct AudioPort {
    const AudioPortInterface *interface;
    bool allocated;
    bool playing;
    int16_t stream;
    int32_t allocatedChannels;
    int32_t channels;
    int32_t bitsPerSample;
    int32_t sampleRate;
    int32_t volume;
    int32_t pan[2];
    int32_t extraParameters[3][2];
    AicaStreamConfiguration configuration;
    AicaDmaWork *transfers[2];
    AicaDmaWork *guardTransfers[2];
};


void BindAudioStreams();

#endif

#endif
