#include "platform/dc/audio_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1 || SHENMUE_IS_S2)

#include <string.h>

void mwRnaSetupSnd(const AudioLibraryInterface *interface, void *object);
void ADXT_ConfigVsyncSvr(int32_t enabled);

static AudioPort g_audioPorts[kAicaBankCount] = {0};

static void SetVolume(AudioPort *port, int32_t volume);
static void SetPan(AudioPort *port, int32_t channel, int32_t pan);
static void SetExtraParameter(AudioPort *port, int32_t parameter, int32_t first, int32_t second);

static void Initialize(void *object) {
    memset(g_audioPorts, 0, sizeof(g_audioPorts));
}

static void Finish() {
#if SHENMUE_IS_DEMO
    nlsndDmaFinish();
#endif
}

static void Close(AudioPort *port) {
    int32_t channel;
    if (port->playing)
        nlsndStreamStop(port->stream);
    for (channel = 0; channel < port->allocatedChannels; ++channel)
        nlsndDmaClose(port->transfers[channel]);
    for (channel = 0; channel < port->allocatedChannels; ++channel)
        nlsndDmaClose(port->guardTransfers[channel]);
    nlsndStreamClose((int8_t)(port->stream));
    memset(port, 0, sizeof(*port));
}

static void Play(AudioPort *port) {
    int32_t baseRate;
    uint16_t pitch;
    int32_t parameter;
    volatile int32_t delay;
    uint32_t quotient = 44100U / ((uint32_t)(port->sampleRate) + 1U);
    int16_t octave = 0;
    nlsndStreamConfigurationInit(&port->configuration);
    while (quotient) {
        --octave;
        quotient >>= 1;
    }
    baseRate = 44100 >> -octave;
    pitch = (uint16_t)((port->sampleRate - baseRate) * 1024 / baseRate) & 0x3ffU;
    nlsndStreamConfigurationSetPitch(&port->configuration, octave & 15, pitch);
    nlsndStreamConfigurationSetBitsPerSample(&port->configuration, (int16_t)(port->bitsPerSample));
    nlsndStreamConfigurationSetChannels(&port->configuration, (int16_t)(port->channels));
    SetVolume(port, port->volume);
    SetPan(port, 0, port->pan[0]);
    SetPan(port, 1, port->pan[1]);
    for (parameter = 0; parameter < 3; ++parameter)
        SetExtraParameter(port, parameter, port->extraParameters[parameter][0], port->extraParameters[parameter][1]);
    delay = 10000;
    while (delay)
        delay = delay - 1;
    nlsndStreamConfigure(port->stream, &port->configuration);
    nlsndStreamPlay(port->stream);
    port->playing = true;
}

static void Stop(AudioPort *port) {
    nlsndStreamStop(port->stream);
    port->playing = false;
}

static int32_t GetBufferSamples(AudioPort *port) {
    uint32_t bytes;
    nlsndStreamGetBuffer(port->stream, 0, &bytes);
    return (int32_t)(bytes) / port->bitsPerSample * 8;
}

static void SetChannels(AudioPort *port, int32_t channels) {
    port->channels = channels;
    nlsndStreamConfigurationSetChannels(&port->configuration, (int16_t)(channels));
}

static int32_t GetPlayPosition(AudioPort *port, int32_t channel) {
    return (int32_t)(nlsndStreamGetPlayPosition(port->stream));
}

static void SetSampleRate(AudioPort *port, int32_t rate) {
    port->sampleRate = rate;
}

static int32_t GetSampleRate(AudioPort *port) {
    return port->sampleRate;
}

static void SetBitsPerSample(AudioPort *port, int32_t bits) {
    port->bitsPerSample = bits;
}

static int32_t GetBitsPerSample(AudioPort *port) {
    return port->bitsPerSample;
}

static void SetVolume(AudioPort *port, int32_t volume) {
    int32_t level;
    int16_t channel;
    port->volume = volume;
    if (volume <= -959)
        level = 0;
    else if (volume >= 0)
        level = 127;
    else {
        level = 127 - ((volume * 255 - 128) / -959) * 2;
        if (level > 127)
            level = 127;
        else if (level < 0)
            level = 0;
    }
    for (channel = 0; channel < 2; ++channel) {
        if (port->playing)
            nlsndStreamSetVolume(port->stream, channel, (int16_t)(level));
        else
            nlsndStreamConfigurationSetVolume(&port->configuration, channel, (uint8_t)(level));
    }
}

static int32_t GetVolume(AudioPort *port) {
    return port->volume;
}

static void SetPan(AudioPort *port, int32_t channel, int32_t pan) {
    const int32_t encoded = pan < 0 ? -pan | 0x10 : pan;
    port->pan[channel] = pan;
    if (port->playing)
        nlsndStreamSetPan(port->stream, (int16_t)(channel), (int16_t)(encoded));
    else
        nlsndStreamConfigurationSetPan(&port->configuration, (int16_t)(channel), (uint8_t)(encoded));
}

static int32_t GetPan(AudioPort *port, int32_t channel) {
    return port->pan[channel];
}

static void SetExtraParameter(AudioPort *port, int32_t parameter, int32_t first, int32_t second) {
    port->extraParameters[parameter][0] = first;
    port->extraParameters[parameter][1] = second;
    if (parameter == 0) {
        const int16_t level = second < -42 ? 0 : second < 0 ? (int16_t)(second / 3 + 15) : 15;
        if (port->playing)
            nlsndStreamSetEffectsControl(port->stream, (int16_t)(first), level);
        else {
#if   SHENMUE_IS_S1
            nlsndStreamConfigurationSetEffects(&port->configuration, (int8_t)(level), (uint8_t)(first));
#else
            nlsndStreamConfigurationSetEffects(&port->configuration, (int8_t)(first), (uint8_t)(level));
#endif
        }
    } else if (parameter == 1) {
        const int16_t coarse = first <= -100 ? -64 : first >= 100 ? 63 : (int16_t)(first * 64 / 100);
        const int16_t fine = second <= -100 ? -64 : second >= 100 ? 63 : (int16_t)(second * 64 / 100);
        nlsndStreamSetParameter08(port->stream, coarse);
        nlsndStreamSetParameter09(port->stream, fine);
    } else if (parameter == 2) {
        const int16_t direct = first < 1 ? 0 : first > 126 ? 127 : (int16_t)(first);
        const int16_t pan = second < 1 ? 0 : second > 30 ? 31 : (int16_t)(second);
        nlsndStreamSetDirectControl(port->stream, direct, pan);
    }
}

static void GetExtraParameter(AudioPort *port, int32_t parameter, int32_t *first, int32_t *second) {
    if (parameter >= 0 && parameter < 3) {
        *first = port->extraParameters[parameter][0];
        *second = port->extraParameters[parameter][1];
    } else {
        *first = 0;
        *second = 0;
    }
}

static void Transfer(AudioPort *port, int32_t channel, int32_t position, const void *source, int32_t samples) {
    uint32_t bufferBytes;
    uint8_t *const buffer = (uint8_t *)(nlsndStreamGetBuffer(port->stream, (int16_t)(channel), &bufferBytes));
    const int32_t offset = position * port->bitsPerSample / 8;
    int32_t bytes = samples * port->bitsPerSample / 8;
    if (bytes == 4)
        bytes = 32;
    nlsndDmaTransfer(port->transfers[channel], source, buffer + offset, (uint32_t)(bytes));
    if (position == 0)
        nlsndDmaTransfer(port->guardTransfers[channel], source, buffer + bufferBytes, 32);
}

static int32_t GetTransferStatus(AudioPort *port, int32_t channel) {
    const int32_t status = nlsndDmaGetStatus(port->transfers[channel]);
    return status == 0x100 ? 1 : status == 0x101 ? 2 : 0;
}

static int32_t AdjustBufferOnPause(AudioPort *port, int32_t channel, int32_t *shift) {
    *shift = 0;
    return 0;
}

static int32_t AdjustBufferOnDiscard(AudioPort *port, int32_t channel) {
    return 0;
}

static const AudioPortInterface kAudioPortInterface = {{0},
    Close,
    Play,
    Stop,
    GetBufferSamples,
    SetChannels,
    GetPlayPosition,
    SetSampleRate,
    GetSampleRate,
    SetBitsPerSample,
    GetBitsPerSample,
    SetVolume,
    GetVolume,
    SetPan,
    GetPan,
    SetExtraParameter,
    GetExtraParameter,
    Transfer,
    GetTransferStatus,
    AdjustBufferOnPause,
    AdjustBufferOnDiscard};

static AudioPort *Open(int32_t channels) {
    AudioPort *port = 0;
    size_t index;
    int32_t channel;
    if (channels < 1 || channels > 2)
        return 0;
    for (index = 0; index < kAicaBankCount; ++index) {
        AudioPort *candidate = &g_audioPorts[index];
        if (!candidate->allocated) {
            port = candidate;
            break;
        }
    }
    if (!port)
        return 0;
    for (channel = 0; channel < channels; ++channel) {
        port->transfers[channel] = nlsndDmaOpen();
        if (!port->transfers[channel]) {
            int32_t opened;
            for (opened = 0; opened < channel; ++opened)
                nlsndDmaClose(port->transfers[opened]);
            return 0;
        }
    }
    for (channel = 0; channel < channels; ++channel) {
        port->guardTransfers[channel] = nlsndDmaOpen();
        if (!port->guardTransfers[channel]) {
            int32_t opened;
            for (opened = 0; opened < channel; ++opened) {
                nlsndDmaClose(port->guardTransfers[opened]);
                port->transfers[opened] = 0;
            }
            return 0;
        }
    }
    port->stream = (int16_t)(nlsndStreamOpen((int16_t)(channels)));
    if (port->stream < 0 || port->stream >= (int16_t)(kAicaBankCount))
        return 0;
    port->interface = &kAudioPortInterface;
    nlsndStreamConfigurationInit(&port->configuration);
    port->allocatedChannels = channels;
    port->channels = channels;
    port->bitsPerSample = 16;
    port->sampleRate = 44100;
    port->volume = 0;
    port->playing = false;
    nlsndStreamConfigurationSetChannels(&port->configuration, (int16_t)(channels));
    SetPan(port, 0, channels == 2 ? -15 : 0);
    SetPan(port, 1, channels == 2 ? 15 : 0);
    port->extraParameters[0][0] = -1;
    port->allocated = true;
    return port;
}

static const AudioLibraryInterface kAudioLibraryInterface = {{0}, Initialize, Finish, Open};

void BindAudioStreams() {
#if SHENMUE_IS_DEMO
    ADXT_ConfigVsyncSvr(0);
#endif
    mwRnaSetupSnd(&kAudioLibraryInterface, 0);
}

#endif
