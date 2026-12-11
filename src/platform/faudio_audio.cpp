#include "platform/audio.hpp"
#include "api/audio.h"

#include <FAudio.h>

extern "C" {
#include <libavcodec/avcodec.h>
#include <libavutil/log.h>
}

#include <array>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <memory>
#include <mutex>
#include <vector>

namespace shenmue::platform::audio {
namespace {
constexpr float kMaxFrequencyRatio = 8.0f;
constexpr std::uint32_t kOutputRate = 48000;

struct VoiceState {
    Voice voice;
    FAudioSourceVoice *source{};
    std::deque<std::vector<std::byte>> buffers;
    std::array<float, 12> matrix{};
    FAudioFilterParameters filter{.Type = FAudioLowPassFilter, .Frequency = 1.0f, .OneOverQ = 1.0f};
    std::uint64_t playedBase{};
    float volume{1}, ratio{1};
    std::uint16_t formatTag{};
    bool playing{}, paused{};
};
std::vector<std::unique_ptr<VoiceState>> voices;
std::recursive_mutex mutex;
FAudio *engine;
FAudioMasteringVoice *master;

VoiceState *Find(const Voice *voice) {
    return voice && voice->id && voice->id <= voices.size() ? voices[voice->id - 1].get() : nullptr;
}

std::uint32_t QueuedBuffers(VoiceState &state) {
    if (!state.source)
        return 0;
    FAudioVoiceState native{};
    FAudioSourceVoice_GetState(state.source, &native, FAUDIO_VOICE_NOSAMPLESPLAYED);
    while (state.buffers.size() > native.BuffersQueued)
        state.buffers.pop_front();
    return native.BuffersQueued;
}

std::uint64_t SamplesPlayed(const VoiceState &state) {
    if (!state.source)
        return 0;
    FAudioVoiceState native{};
    FAudioSourceVoice_GetState(state.source, &native, 0);
    return native.SamplesPlayed;
}

void ApplyMatrix(VoiceState &state) {
    if (!state.source)
        return;
    const std::uint32_t channels = state.voice.channels;
    std::array<float, 4> stereo{};
    for (std::uint32_t source = 0; source < channels; ++source) {
        const float *const m = state.matrix.data();
        stereo[source] = m[source] + 0.70710678f * (m[2 * channels + source] + m[3 * channels + source] + m[4 * channels + source]);
        stereo[channels + source] = m[channels + source] + 0.70710678f * (m[2 * channels + source] + m[3 * channels + source] + m[5 * channels + source]);
    }
    FAudioVoice_SetOutputMatrix(state.source, master, channels, 2, stereo.data(), 0);
}

void DestroySource(VoiceState &state) {
    if (state.source) {
        FAudioSourceVoice_Stop(state.source, 0, 0);
        FAudioVoice_DestroyVoice(state.source);
    }
    state.source = nullptr;
    state.buffers.clear();
    state.playing = false;
    state.paused = false;
    state.playedBase = 0;
}

bool CreateSource(VoiceState &state, std::uint16_t tag, std::uint16_t bits, std::uint32_t rate) {
    const std::uint16_t channels = state.voice.channels;
    const std::uint16_t blockAlign = static_cast<std::uint16_t>(channels * bits / 8);
    const FAudioWaveFormatEx format{.wFormatTag = tag, .nChannels = channels, .nSamplesPerSec = rate, .nAvgBytesPerSec = rate * blockAlign,
        .nBlockAlign = blockAlign, .wBitsPerSample = bits, .cbSize = 0};
    if (FAudio_CreateSourceVoice(engine, &state.source, &format, FAUDIO_VOICE_USEFILTER, kMaxFrequencyRatio, nullptr, nullptr, nullptr) != 0) {
        state.source = nullptr;
        return false;
    }
    state.formatTag = tag;
    state.voice.bitsPerSample = bits;
    state.voice.sampleRate = rate;
    state.playedBase = 0;
    FAudioVoice_SetVolume(state.source, state.volume, 0);
    FAudioSourceVoice_SetFrequencyRatio(state.source, state.ratio, 0);
    FAudioVoice_SetFilterParameters(state.source, &state.filter, 0);
    ApplyMatrix(state);
    return true;
}

bool DecodeWma(const std::byte *format, const std::byte *data, std::uint32_t bytes, std::vector<float> &samples) {
    shen_audio_wave_format wave{};
    std::memcpy(&wave, format, sizeof(wave));
    const AVCodec *const codec = avcodec_find_decoder(wave.format_tag == 0x162 ? AV_CODEC_ID_WMAPRO : AV_CODEC_ID_WMAV2);
    if (!codec || !wave.channels || !wave.block_align)
        return false;
    AVCodecContext *context = avcodec_alloc_context3(codec);
    AVPacket *packet = av_packet_alloc();
    AVFrame *frame = av_frame_alloc();
    bool decoded = false;
    if (context && packet && frame) {
        context->sample_rate = static_cast<int>(wave.sample_rate);
        context->bit_rate = static_cast<std::int64_t>(wave.average_bytes_per_second) * 8;
        context->block_align = wave.block_align;
        context->bits_per_coded_sample = wave.bits_per_sample;
        av_channel_layout_default(&context->ch_layout, wave.channels);
        const int extraSize = wave.extra_size ? wave.extra_size : wave.format_tag == 0x162 ? 18 : 6;
        context->extradata = static_cast<std::uint8_t *>(av_mallocz(static_cast<std::size_t>(extraSize) + AV_INPUT_BUFFER_PADDING_SIZE));
        if (context->extradata) {
            context->extradata_size = extraSize;
            if (wave.extra_size) {
                std::memcpy(context->extradata, format + sizeof(wave), wave.extra_size);
            } else if (wave.format_tag == 0x162) {
                context->extradata[0] = static_cast<std::uint8_t>(wave.bits_per_sample);
                context->extradata[14] = 224;
            } else {
                context->extradata[4] = 31;
            }
        }
        if (context->extradata && avcodec_open2(context, codec, nullptr) == 0) {
            decoded = true;
            for (std::uint32_t offset = 0; offset <= bytes; offset += wave.block_align) {
                const bool flush = offset == bytes || bytes - offset < wave.block_align;
                if (flush) {
                    avcodec_send_packet(context, nullptr);
                } else {
                    if (av_new_packet(packet, wave.block_align) < 0)
                        break;
                    std::memcpy(packet->data, data + offset, wave.block_align);
                    const int sent = avcodec_send_packet(context, packet);
                    av_packet_unref(packet);
                    if (sent < 0)
                        continue;
                }
                while (avcodec_receive_frame(context, frame) == 0) {
                    const std::size_t channels = static_cast<std::size_t>(frame->ch_layout.nb_channels);
                    const std::size_t count = static_cast<std::size_t>(frame->nb_samples);
                    const std::size_t base = samples.size();
                    samples.resize(base + count * channels);
                    const bool planar = frame->format == AV_SAMPLE_FMT_FLTP;
                    if (frame->format != AV_SAMPLE_FMT_FLTP && frame->format != AV_SAMPLE_FMT_FLT) {
                        samples.resize(base);
                        decoded = false;
                        continue;
                    }
                    for (std::size_t sample = 0; sample < count; ++sample)
                        for (std::size_t channel = 0; channel < channels; ++channel)
                            samples[base + sample * channels + channel] = planar ? reinterpret_cast<const float *>(frame->extended_data[channel])[sample] :
                                                                                   reinterpret_cast<const float *>(frame->extended_data[0])[sample * channels + channel];
                }
                if (flush)
                    break;
            }
        }
    }
    av_frame_free(&frame);
    av_packet_free(&packet);
    avcodec_free_context(&context);
    return decoded && !samples.empty();
}
} // namespace

bool Initialize() {
    const std::lock_guard<std::recursive_mutex> lock(mutex);
    if (master)
        return true;
    av_log_set_level(AV_LOG_ERROR);
    if (!engine && FAudioCreate(&engine, 0, FAUDIO_DEFAULT_PROCESSOR) != 0) {
        engine = nullptr;
        return false;
    }
    if (FAudio_CreateMasteringVoice(engine, &master, 2, kOutputRate, 0, 0, nullptr) != 0) {
        master = nullptr;
        return false;
    }
    std::atexit([] {
        const std::lock_guard<std::recursive_mutex> exitLock(mutex);
        for (const std::unique_ptr<VoiceState> &state : voices)
            if (state)
                DestroySource(*state);
        voices.clear();
        if (master)
            FAudioVoice_DestroyVoice(master);
        master = nullptr;
        if (engine)
            FAudio_Release(engine);
        engine = nullptr;
    });
    return true;
}

bool IsInitialized() { return master != nullptr; }

void SetEnabled(bool value) {
    const std::lock_guard<std::recursive_mutex> lock(mutex);
    if (master)
        FAudioVoice_SetVolume(master, value ? 1.0f : 0.0f, 0);
}

Voice *CreateVoice(std::uint16_t channels, std::uint16_t bitsPerSample) {
    if (!channels || channels > 2 || !Initialize())
        return nullptr;
    const std::lock_guard<std::recursive_mutex> lock(mutex);
    std::size_t index = 0;
    while (index < voices.size() && voices[index])
        ++index;
    std::unique_ptr<VoiceState> state = std::make_unique<VoiceState>();
    state->voice = {.id = static_cast<std::uint32_t>(index + 1), .sampleRate = 44100, .channels = channels, .bitsPerSample = bitsPerSample};
    for (std::size_t target = 0; target < 6; ++target)
        for (std::size_t source = 0; source < channels; ++source)
            state->matrix[target * channels + source] = channels == 1 ? static_cast<float>(target == 2) : static_cast<float>(target == source);
    Voice *const result = &state->voice;
    if (index == voices.size())
        voices.push_back(std::move(state));
    else
        voices[index] = std::move(state);
    return result;
}

void DestroyVoice(Voice *voice) {
    const std::lock_guard<std::recursive_mutex> lock(mutex);
    if (VoiceState *const state = Find(voice)) {
        DestroySource(*state);
        voices[voice->id - 1].reset();
    }
}

bool Submit(Voice *voice, const PcmBuffer &buffer) {
    if (!voice || !buffer.data || !buffer.bytes || !buffer.sampleRate || buffer.channels != voice->channels ||
        (buffer.floatingPoint ? buffer.bitsPerSample != 32 :
            buffer.bitsPerSample != 8 && buffer.bitsPerSample != 16 && buffer.bitsPerSample != 24 && buffer.bitsPerSample != 32))
        return false;
    const std::uint32_t frameBytes = buffer.channels * (buffer.bitsPerSample / 8U);
    const std::uint32_t frames = buffer.bytes / frameBytes;
    const std::uint32_t length = buffer.playLength ? buffer.playLength : frames - (frames < buffer.playBegin ? frames : buffer.playBegin);
    if (buffer.bytes % frameBytes || buffer.playBegin >= frames || length > frames - buffer.playBegin)
        return false;
    const std::uint32_t loopEnd = buffer.loopLength ? buffer.loopBegin + buffer.loopLength : buffer.playBegin + length;
    if (buffer.looped && (buffer.loopBegin < buffer.playBegin || loopEnd <= buffer.loopBegin || loopEnd > buffer.playBegin + length))
        return false;
    const std::lock_guard<std::recursive_mutex> lock(mutex);
    VoiceState *const state = Find(voice);
    if (!state || !master)
        return false;
    const std::uint16_t tag = buffer.floatingPoint ? FAUDIO_FORMAT_IEEE_FLOAT : FAUDIO_FORMAT_PCM;
    if (state->source && (state->formatTag != tag || state->voice.bitsPerSample != buffer.bitsPerSample))
        DestroySource(*state);
    if (state->source && !buffer.append) {
        FAudioSourceVoice_Stop(state->source, 0, 0);
        FAudioSourceVoice_FlushSourceBuffers(state->source);
        state->buffers.clear();
        state->playing = false;
        state->paused = false;
        state->playedBase = SamplesPlayed(*state);
    }
    if (state->source && state->voice.sampleRate != buffer.sampleRate) {
        if (FAudioSourceVoice_SetSourceSampleRate(state->source, buffer.sampleRate) == 0)
            state->voice.sampleRate = buffer.sampleRate;
        else
            DestroySource(*state);
    }
    if (!state->source && !CreateSource(*state, tag, buffer.bitsPerSample, buffer.sampleRate))
        return false;
    QueuedBuffers(*state);
    std::vector<std::byte> &copy = state->buffers.emplace_back(buffer.data, buffer.data + buffer.bytes);
    const FAudioBuffer native{.Flags = 0, .AudioBytes = buffer.bytes, .pAudioData = reinterpret_cast<const std::uint8_t *>(copy.data()),
        .PlayBegin = buffer.playBegin, .PlayLength = length, .LoopBegin = buffer.looped ? buffer.loopBegin : 0U,
        .LoopLength = buffer.looped ? loopEnd - buffer.loopBegin : 0U, .LoopCount = buffer.looped ? static_cast<std::uint32_t>(FAUDIO_LOOP_INFINITE) : 0U,
        .pContext = nullptr};
    if (FAudioSourceVoice_SubmitSourceBuffer(state->source, &native, nullptr) != 0) {
        state->buffers.pop_back();
        return false;
    }
    return true;
}

bool SubmitWave(Voice *voice, const void *format, const std::byte *data, std::uint32_t bytes, std::uint32_t loopBegin,
    std::uint32_t loopLength, bool looped) {
    if (!format)
        return false;
    shen_audio_wave_format wave{};
    std::memcpy(&wave, format, sizeof(wave));
    std::uint16_t tag = wave.format_tag;
    if (tag == 0xfffe && wave.extra_size >= 22)
        std::memcpy(&tag, static_cast<const std::byte *>(format) + 24, sizeof(tag));
    if (tag == 0x161 || tag == 0x162) {
        std::vector<float> samples;
        if (!DecodeWma(static_cast<const std::byte *>(format), data, bytes, samples))
            return false;
        return Submit(voice, {.data = reinterpret_cast<const std::byte *>(samples.data()), .bytes = static_cast<std::uint32_t>(samples.size() * sizeof(float)),
            .sampleRate = wave.sample_rate, .channels = wave.channels, .bitsPerSample = 32, .floatingPoint = true});
    }
    if (tag != 1 && tag != 3)
        return false;
    return Submit(voice, {.data = data, .bytes = bytes, .sampleRate = wave.sample_rate, .channels = wave.channels,
        .bitsPerSample = wave.bits_per_sample, .loopBegin = loopBegin, .loopLength = loopLength, .looped = looped, .floatingPoint = tag == 3});
}

bool Start(Voice *voice) {
    const std::lock_guard<std::recursive_mutex> lock(mutex);
    VoiceState *const state = Find(voice);
    if (!state || !state->source || !QueuedBuffers(*state))
        return false;
    FAudioSourceVoice_Start(state->source, 0, 0);
    state->playing = true;
    state->paused = false;
    return true;
}

void Stop(Voice *voice) {
    const std::lock_guard<std::recursive_mutex> lock(mutex);
    VoiceState *const state = Find(voice);
    if (!state || !state->source)
        return;
    FAudioSourceVoice_Stop(state->source, 0, 0);
    FAudioSourceVoice_FlushSourceBuffers(state->source);
    state->buffers.clear();
    state->playing = false;
    state->paused = false;
    state->playedBase = SamplesPlayed(*state);
}

void Pause(Voice *voice, bool paused) {
    const std::lock_guard<std::recursive_mutex> lock(mutex);
    VoiceState *const state = Find(voice);
    if (!state || !state->source || !state->playing || state->paused == paused)
        return;
    if (paused)
        FAudioSourceVoice_Stop(state->source, 0, 0);
    else
        FAudioSourceVoice_Start(state->source, 0, 0);
    state->paused = paused;
}

bool HasBuffer(const Voice *voice) {
    const std::lock_guard<std::recursive_mutex> lock(mutex);
    VoiceState *const state = Find(voice);
    return state && QueuedBuffers(*state) != 0;
}

bool IsComplete(const Voice *voice) {
    const std::lock_guard<std::recursive_mutex> lock(mutex);
    VoiceState *const state = Find(voice);
    return state && state->playing && !QueuedBuffers(*state);
}

bool GetPosition(const Voice *voice, std::uint64_t &samples, std::uint32_t &sampleRate) {
    const std::lock_guard<std::recursive_mutex> lock(mutex);
    VoiceState *const state = Find(voice);
    if (!state || !QueuedBuffers(*state))
        return false;
    samples = SamplesPlayed(*state) - state->playedBase;
    sampleRate = state->voice.sampleRate;
    return true;
}

void SetVolume(Voice *voice, float value) {
    const std::lock_guard<std::recursive_mutex> lock(mutex);
    VoiceState *const state = Find(voice);
    if (!state || !std::isfinite(value) || value < 0)
        return;
    state->volume = value;
    if (state->source)
        FAudioVoice_SetVolume(state->source, value, 0);
}

void SetFrequencyRatio(Voice *voice, float value) {
    const std::lock_guard<std::recursive_mutex> lock(mutex);
    VoiceState *const state = Find(voice);
    if (!state || !std::isfinite(value) || value <= 0)
        return;
    state->ratio = value < kMaxFrequencyRatio ? value : kMaxFrequencyRatio;
    if (state->source)
        FAudioSourceVoice_SetFrequencyRatio(state->source, state->ratio, 0);
}

void SetSampleRate(Voice *voice, std::uint32_t rate) {
    const std::lock_guard<std::recursive_mutex> lock(mutex);
    VoiceState *const state = Find(voice);
    if (!state || !rate || state->voice.sampleRate == rate)
        return;
    if (!state->source || FAudioSourceVoice_SetSourceSampleRate(state->source, rate) == 0)
        state->voice.sampleRate = rate;
}

bool SetLowPass(Voice *voice, float frequency, float oneOverQ) {
    if (!std::isfinite(frequency) || !std::isfinite(oneOverQ) || oneOverQ <= 0)
        return false;
    const std::lock_guard<std::recursive_mutex> lock(mutex);
    VoiceState *const state = Find(voice);
    if (!state)
        return false;
    state->filter = {.Type = FAudioLowPassFilter, .Frequency = frequency < 0.0f ? 0.0f : frequency > 1.0f ? 1.0f : frequency,
        .OneOverQ = oneOverQ > 1.5f ? 1.5f : oneOverQ};
    if (state->source)
        FAudioVoice_SetFilterParameters(state->source, &state->filter, 0);
    return true;
}

bool SetOutputMatrix(Voice *voice, const float *matrix, std::uint32_t sourceChannels, std::uint32_t outputChannels) {
    if (!voice || !matrix || sourceChannels != voice->channels || outputChannels != 6)
        return false;
    const std::lock_guard<std::recursive_mutex> lock(mutex);
    VoiceState *const state = Find(voice);
    if (!state)
        return false;
    for (std::uint32_t index = 0; index < sourceChannels * outputChannels; ++index)
        state->matrix[index] = matrix[index];
    ApplyMatrix(*state);
    return true;
}

void GetOutputMatrix(const Voice *voice, float *matrix, std::uint32_t sourceChannels, std::uint32_t outputChannels) {
    const std::lock_guard<std::recursive_mutex> lock(mutex);
    if (const VoiceState *const state = Find(voice); state && matrix && sourceChannels == voice->channels && outputChannels == 6)
        for (std::uint32_t index = 0; index < sourceChannels * outputChannels; ++index)
            matrix[index] = state->matrix[index];
}

} // namespace shenmue::platform::audio
