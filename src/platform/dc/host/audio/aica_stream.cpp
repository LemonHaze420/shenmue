#include "platform/dc/aica_stream.hpp"
#include "platform/dc/host/audio/backend.hpp"
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1 || SHENMUE_IS_S2)
#include "platform/dc/runtime_arithmetic.hpp"
#include <cstring>

#if SHENMUE_IS_S2
namespace shenmue {
namespace s2 {
#else
namespace shenmue {
namespace s1 {
#endif
namespace {
AicaStreamSlot &StreamSlot(std::int32_t stream) {
#if SHENMUE_IS_S2
    return g_aicaStreamSlots[stream];
#else
    const std::uint8_t offset = static_cast<std::uint8_t>(stream * sizeof(AicaStreamSlot));
    return *reinterpret_cast<AicaStreamSlot *>(reinterpret_cast<std::uint8_t *>(g_aicaStreamSlots) + offset);
#endif
}
} // namespace

void nlsndStreamConfigure(std::int16_t stream, const AicaStreamConfiguration *configuration) {
    AicaStreamSlot &slot = StreamSlot(stream);
    if (slot.state != 1 || slot.flags)
        return;
    if (dc_host_aica_stream_configure(stream, configuration))
        return;
    slot.sampleRate = configuration->sampleRate;
    slot.bitsPerSample = configuration->format == 0 ? 16 : configuration->format == 1 ? 8 : 4;
}

void *nlsndStreamGetBuffer(std::int16_t stream, std::int16_t channel, std::uint32_t *bytes) {
    const AicaStreamSlot &slot = StreamSlot(stream);
    if (slot.state != 1 || channel < 0 || channel > 1)
        return 0;
    *bytes = g_aicaStreamBufferBytes;
    return reinterpret_cast<void *>(static_cast<std::uintptr_t>(channel ? slot.rightBuffer : slot.leftBuffer));
}

#if SHENMUE_IS_S2
std::uint32_t nlsndStreamGetSampleRate(std::int16_t stream) {
#else
std::uint32_t nlsndStreamGetSampleRate(std::int8_t stream) {
#endif
    const AicaStreamSlot &slot = StreamSlot(stream);
    return slot.state == 1 ? slot.sampleRate : 0;
}

#if SHENMUE_IS_S2
std::int32_t nlsndStreamGetBitsPerSample(std::int16_t stream) {
#else
std::int32_t nlsndStreamGetBitsPerSample(std::int8_t stream) {
#endif
    const AicaStreamSlot &slot = StreamSlot(stream);
    return slot.state == 1 ? slot.bitsPerSample : 0;
}

std::uint32_t nlsndStreamGetPlayPosition(std::int16_t stream) {
    const AicaStreamSlot &slot = StreamSlot(stream);
    return slot.state == 1 && slot.flags ? dc_host_aica_stream_position(stream) : 0;
}

std::int32_t nlsndStreamOpen(std::int16_t channels) {
    std::int16_t index;
    if (channels == 1) {
        for (index = 0; index < 8; ++index) {
            if (g_aicaStreamSlots[index].state == 0 && g_aicaStreamSlots[index].rightBuffer == 0)
                break;
        }
    } else if (channels == 2) {
        for (index = 0; index < 8; ++index) {
            if (g_aicaStreamSlots[index].state == 0 && g_aicaStreamSlots[index].rightBuffer != 0)
                break;
        }
    } else {
        return -1;
    }
    if (index >= 8)
        return -1;
    g_aicaStreamSlots[index].state = 1;
    return index;
}

#if SHENMUE_IS_S2
void nlsndStreamClose(std::int16_t stream) {
#else
void nlsndStreamClose(std::int8_t stream) {
#endif
    AicaStreamSlot &slot = StreamSlot(stream);
    if (slot.state == 1 && !slot.flags)
        slot.state = 0;
}

void nlsndStreamPlay(std::int16_t stream) {
    AicaStreamSlot &slot = StreamSlot(stream);
    if (slot.state != 1 || slot.flags)
        return;
    SOND_ExecuteRawAicaCommand((static_cast<std::uint32_t>(stream) << 12U) + 0x1a1U);
    slot.flags = 1;
}

void nlsndStreamStop(std::int16_t stream) {
    AicaStreamSlot &slot = StreamSlot(stream);
    if (slot.state != 1 || !slot.flags)
        return;
    if (dc_host_aica_stream_stop(stream) == 0)
        slot.flags = 0;
}

void nlsndStreamConfigurationInit(AicaStreamConfiguration *configuration) {
    const std::uint8_t *const source = reinterpret_cast<const std::uint8_t *>(&kAicaStreamDefaultConfiguration);
    std::uint8_t *const destination = reinterpret_cast<std::uint8_t *>(configuration);
    for (std::uint32_t byte = 0; byte < sizeof(AicaStreamConfiguration); ++byte)
        destination[byte] = source[byte];
}

void nlsndStreamConfigurationSetPitch(AicaStreamConfiguration *configuration, std::int16_t octave, std::uint16_t pitch) {
    configuration->pitch = static_cast<std::uint16_t>(pitch | (static_cast<std::uint32_t>(octave) << 11U));
}

void nlsndStreamConfigurationSetChannels(AicaStreamConfiguration *configuration, std::int16_t channels) {
    if (channels == 1)
        configuration->channelCode &= 0x80U;
    else if (channels == 2)
        configuration->channelCode = (configuration->channelCode & 0x80U) | 1U;
    else if (channels == 4)
        configuration->channelCode = (configuration->channelCode & 0x80U) | 2U;
}

void nlsndStreamConfigurationSetVolume(AicaStreamConfiguration *configuration, std::int16_t channel, std::uint8_t volume) {
    configuration->channels[channel].volume = volume;
}

void nlsndStreamConfigurationSetPan(AicaStreamConfiguration *configuration, std::int16_t channel, std::uint8_t pan) {
    configuration->channels[channel].pan = pan;
}

void nlsndStreamConfigurationSetBitsPerSample(AicaStreamConfiguration *configuration, std::int16_t bits) {
    if (bits == 4)
        configuration->format = 3;
    else if (bits == 8)
        configuration->format = 1;
    else if (bits == 16)
        configuration->format = 0;
}

#if SHENMUE_IS_S2
void nlsndStreamConfigurationSetEffects(AicaStreamConfiguration *configuration, std::uint8_t send, std::int16_t level) {
#else
void nlsndStreamConfigurationSetEffects(AicaStreamConfiguration *configuration, std::int8_t level, std::uint8_t send) {
#endif
    for (std::uint32_t index = 0; index < 4; ++index)
        configuration->channels[index].effects = static_cast<std::uint8_t>((static_cast<std::uint32_t>(level) << 4U) | send);
}

void nlsndStreamConfigurationSetDirectLevel(AicaStreamConfiguration *configuration, std::uint8_t level) {
    for (std::uint32_t index = 0; index < 4; ++index)
        configuration->channels[index].directLevel = level;
}

std::int32_t nlsndStreamConfigurationGet(const AicaStreamConfiguration *configuration, AicaStreamConfigurationProperty property, std::int16_t channel) {
    std::int32_t channels;
    switch (configuration->channelCode & 3U) {
    case 0:
        channels = 1;
        break;
    case 1:
        channels = 2;
        break;
    case 2:
        channels = 4;
        break;
    }
    std::int32_t bits;
    switch (configuration->format) {
    case 0:
        bits = 16;
        break;
    case 1:
        bits = 8;
        break;
    case 2:
    case 3:
        bits = 4;
        break;
    }
    switch (property) {
    case AicaStreamConfigurationProperty_SampleRate:
        return configuration->sampleRate;
    case AicaStreamConfigurationProperty_BitsPerSample:
        return bits;
    case AicaStreamConfigurationProperty_SampleCount:
        return dc::SignedDivide(dc::SignedDivide(static_cast<std::int32_t>(configuration->dataBytes << 3U), bits), channels);
    case AicaStreamConfigurationProperty_DataBytes:
        return static_cast<std::int32_t>(configuration->dataBytes);
    case AicaStreamConfigurationProperty_Channels:
        return channels;
    case AicaStreamConfigurationProperty_Volume:
        return configuration->channels[channel].volume;
    case AicaStreamConfigurationProperty_Pan:
        return configuration->channels[channel].pan;
    case AicaStreamConfigurationProperty_EffectSend:
        return configuration->channels[0].effects & 15U;
    case AicaStreamConfigurationProperty_EffectLevel:
        return configuration->channels[0].effects >> 4U;
    case AicaStreamConfigurationProperty_Unknown9:
        if (configuration->parameter1f)
            return 0;
        return (configuration->envelope[3] >> 6U) ? configuration->envelope[3] >> 6U : 1;
    case AicaStreamConfigurationProperty_Unknown10:
        return configuration->parameter1e;
    default:
        return -1;
    }
}

void nlsndStreamSetVolume(std::int16_t stream, std::int16_t channel, std::int16_t volume) {
    if (StreamSlot(stream).state == 1)
        SOND_ExecuteRawAicaCommand(((static_cast<std::uint32_t>(stream) << 12U) | (static_cast<std::uint32_t>(volume) << 16U) | 0xa2U) + channel * 0x800U);
}

void nlsndStreamSetPan(std::int16_t stream, std::int16_t channel, std::int16_t pan) {
    if (StreamSlot(stream).state == 1)
        SOND_ExecuteRawAicaCommand(((static_cast<std::uint32_t>(stream) << 12U) | (static_cast<std::uint32_t>(pan) << 16U) | 0x1a2U) + channel * 0x800U);
}

void nlsndStreamSetParameter0C(std::int16_t stream, std::int16_t value) {
    if (StreamSlot(stream).state == 1)
        SOND_ExecuteRawAicaCommand((static_cast<std::uint32_t>(value + 64) << 16U) | (static_cast<std::uint32_t>(stream) << 12U) | 0xca1U);
}

void nlsndStreamSetParameter08(std::int16_t stream, std::int16_t value) {
    if (StreamSlot(stream).state == 1)
        SOND_ExecuteRawAicaCommand((static_cast<std::uint32_t>(value + 64) << 16U) | (static_cast<std::uint32_t>(stream) << 12U) | 0x8a1U);
}

void nlsndStreamSetParameter09(std::int16_t stream, std::int16_t value) {
    if (StreamSlot(stream).state == 1)
        SOND_ExecuteRawAicaCommand((static_cast<std::uint32_t>(value + 64) << 16U) | (static_cast<std::uint32_t>(stream) << 12U) | 0x9a1U);
}

void nlsndStreamSetEffectsControl(std::int16_t stream, std::int16_t octave, std::int16_t pitch) {
    const AicaStreamSlot &slot = StreamSlot(stream);
    if (slot.state != 1)
        return;
    const std::uint32_t pitchCommand = (static_cast<std::uint32_t>(stream) << 12U) | (static_cast<std::uint32_t>(pitch) << 16U) | 0x2a2U;
    const std::uint32_t octaveCommand = (static_cast<std::uint32_t>(stream) << 12U) | (static_cast<std::uint32_t>(octave) << 16U) | 0x3a2U;
    SOND_ExecuteRawAicaCommand(pitchCommand);
    SOND_ExecuteRawAicaCommand(octaveCommand);
    if (slot.rightBuffer) {
        SOND_ExecuteRawAicaCommand(pitchCommand + 0x800U);
        SOND_ExecuteRawAicaCommand(octaveCommand + 0x800U);
    }
}

void nlsndStreamSetDirectControl(std::int16_t stream, std::int16_t first, std::int16_t second) {
    if (StreamSlot(stream).state != 1)
        return;
    SOND_ExecuteRawAicaCommand((static_cast<std::uint32_t>(stream) << 12U) | (static_cast<std::uint32_t>(first) << 16U) | 0xaa1U);
    SOND_ExecuteRawAicaCommand((static_cast<std::uint32_t>(stream) << 12U) | (static_cast<std::uint32_t>(second) << 16U) | 0xba1U);
}
}
} // namespace shenmue
#endif
