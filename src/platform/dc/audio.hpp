#pragma once

#include "shenmue.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1 || SHENMUE_IS_S2)

#include "platform/dc/aica_stream.hpp"

namespace shenmue { namespace dc { namespace sdk {

struct AudioPort;

struct AudioPortInterface {
    void * SHENMUE_DC_PTR32 reserved[3];
    void (* SHENMUE_DC_PTR32 close)(AudioPort *port);
    void (* SHENMUE_DC_PTR32 play)(AudioPort *port);
    void (* SHENMUE_DC_PTR32 stop)(AudioPort *port);
    std::int32_t (* SHENMUE_DC_PTR32 getBufferSamples)(AudioPort *port);
    void (* SHENMUE_DC_PTR32 setChannels)(AudioPort *port, std::int32_t channels);
    std::int32_t (* SHENMUE_DC_PTR32 getPlayPosition)(AudioPort *port, std::int32_t channel);
    void (* SHENMUE_DC_PTR32 setSampleRate)(AudioPort *port, std::int32_t rate);
    std::int32_t (* SHENMUE_DC_PTR32 getSampleRate)(AudioPort *port);
    void (* SHENMUE_DC_PTR32 setBitsPerSample)(AudioPort *port, std::int32_t bits);
    std::int32_t (* SHENMUE_DC_PTR32 getBitsPerSample)(AudioPort *port);
    void (* SHENMUE_DC_PTR32 setVolume)(AudioPort *port, std::int32_t volume);
    std::int32_t (* SHENMUE_DC_PTR32 getVolume)(AudioPort *port);
    void (* SHENMUE_DC_PTR32 setPan)(AudioPort *port, std::int32_t channel, std::int32_t pan);
    std::int32_t (* SHENMUE_DC_PTR32 getPan)(AudioPort *port, std::int32_t channel);
    void (* SHENMUE_DC_PTR32 setExtraParameter)(AudioPort *port, std::int32_t parameter, std::int32_t first, std::int32_t second);
    void (* SHENMUE_DC_PTR32 getExtraParameter)(AudioPort *port, std::int32_t parameter, std::int32_t *first, std::int32_t *second);
    void (* SHENMUE_DC_PTR32 transfer)(AudioPort *port, std::int32_t channel, std::int32_t position, const void *source, std::int32_t samples);
    std::int32_t (* SHENMUE_DC_PTR32 getTransferStatus)(AudioPort *port, std::int32_t channel);
    std::int32_t (* SHENMUE_DC_PTR32 adjustBufferOnPause)(AudioPort *port, std::int32_t position, std::int32_t *shift);
    std::int32_t (* SHENMUE_DC_PTR32 adjustBufferOnDiscard)(AudioPort *port, std::int32_t samples);
};

struct AudioLibraryInterface {
    void * SHENMUE_DC_PTR32 reserved[3];
    void (* SHENMUE_DC_PTR32 initialize)(void *object);
    void (* SHENMUE_DC_PTR32 finish)();
    AudioPort *(* SHENMUE_DC_PTR32 open)(std::int32_t channels);
};

struct AudioPort {
    const AudioPortInterface * SHENMUE_DC_PTR32 interface;
    bool allocated;
    bool playing;
    std::int16_t stream;
    std::int32_t allocatedChannels;
    std::int32_t channels;
    std::int32_t bitsPerSample;
    std::int32_t sampleRate;
    std::int32_t volume;
    std::int32_t pan[2];
    std::int32_t extraParameters[3][2];
    s1::AicaStreamConfiguration configuration;
    s1::AicaDmaWork * SHENMUE_DC_PTR32 transfers[2];
    s1::AicaDmaWork * SHENMUE_DC_PTR32 guardTransfers[2];
};

typedef char AudioLayoutCheck1[(offsetof(AudioLibraryInterface, initialize) == 0xc) ? 1 : -1];
typedef char AudioLayoutCheck2[(offsetof(AudioLibraryInterface, open) == 0x14) ? 1 : -1];
typedef char AudioLayoutCheck3[(offsetof(AudioPortInterface, transfer) == 0x4c) ? 1 : -1];
typedef char AudioLayoutCheck4[(offsetof(AudioPortInterface, adjustBufferOnDiscard) == 0x58) ? 1 : -1];

void BindAudioStreams();

} } } // namespace shenmue::dc::sdk

#endif
