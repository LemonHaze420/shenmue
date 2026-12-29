#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#if !defined(SHENMUE_GFX_OPENGL)
#include <windows.h>
#endif
#if !defined(SHENMUE_GFX_OPENGL)
#include <objbase.h>
#endif
#include <xaudio2.h>
#include <xaudio2fx.h>
#include <atomic>
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <mutex>
#include <vector>
#include "api/audio.h"
#include "common/aica_adpcm.hpp"
#include "s2/aica_middleware.hpp"
#include "s2/audio_data.hpp"
#include "s2/d3t_renderer.hpp"
#include "platform/dc/host/audio/backend.hpp"

namespace shenmue::s2 {
namespace {
std::recursive_mutex audioMutex;
S2AudioSettings settings;
AicaBackendRequestSink requestSink;
IXAudio2 *engine;
IXAudio2MasteringVoice *master;
float masterGain = 1.0f;
IXAudio2SubmixVoice *wetOutput;
std::atomic<HRESULT> criticalError{};
struct EngineCallback : IXAudio2EngineCallback {
    void STDMETHODCALLTYPE OnProcessingPassStart() noexcept override {
    }
    void STDMETHODCALLTYPE OnProcessingPassEnd() noexcept override {
    }
    void STDMETHODCALLTYPE OnCriticalError(HRESULT error) noexcept override {
        criticalError = error;
    }
} engineCallback;
struct Voice {
    IXAudio2SourceVoice *voice{};
    aica::AicaState envelope{};
    bool reserved{}, active{}, paused{};
    std::uint16_t channels{};
};
Voice voices[160];
struct NativeStream {
    IXAudio2SourceVoice *voice{};
    const std::uint8_t *input[2]{};
    std::uint32_t bytes{}, channels{}, rate{}, format{};
    std::uint8_t configuration[64]{};
    std::vector<std::int16_t> pcm;
    std::vector<std::uint8_t> decoded[2];
    bool attached{}, configured{}, playing{};
};
NativeStream nativeStreams[8];
std::uint8_t streamLevels[128];
struct BankUpload {
    std::vector<std::uint8_t> data;
    std::uint32_t bank{}, reserved{}, copied{};
    bool active{};
} bankUpload;
unsigned nextVoice;
void (*stopEnvelope)(std::uint32_t);
bool (*releaseEnvelope)(std::uint32_t);
Voice *Find(const void *playback) {
    const std::uintptr_t index = reinterpret_cast<std::uintptr_t>(playback);
    return index >= 1 && index <= 160 ? voices + index - 1 : nullptr;
}
bool InitializeOutput() {
    if (engine && master && wetOutput && !criticalError)
        return true;
    const HRESULT com = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    if (FAILED(com) && com != RPC_E_CHANGED_MODE)
        return false;
    if (FAILED(XAudio2Create(&engine, 0, XAUDIO2_DEFAULT_PROCESSOR))) {
        engine = nullptr;
        return false;
    }
    engine->RegisterForCallbacks(&engineCallback);
    if (FAILED(engine->CreateMasteringVoice(&master, 2, 48000))) {
        engine->UnregisterForCallbacks(&engineCallback);
        engine->Release();
        engine = nullptr;
        return false;
    }
    shen_audio_voice_set_volume(master, masterGain, 0);
    IUnknown *effect = nullptr;
    if (FAILED(XAudio2CreateReverb(&effect)))
        return false;
    XAUDIO2_EFFECT_DESCRIPTOR descriptor{effect, TRUE, 1};
    const XAUDIO2_EFFECT_CHAIN chain{1, &descriptor};
    const HRESULT result = engine->CreateSubmixVoice(&wetOutput, 1, 48000, 0, 0, nullptr, &chain);
    effect->Release();
    if (FAILED(result))
        return false;
    shen_audio_voice_set_volume(wetOutput, 5, 0);
    XAUDIO2FX_REVERB_PARAMETERS parameters{};
    parameters.WetDryMix = 100;
    parameters.ReflectionsDelay = 2;
    parameters.ReverbDelay = 10;
    parameters.RearDelay = 5;
    parameters.SideDelay = 5;
    parameters.PositionLeft = 6;
    parameters.PositionRight = 6;
    parameters.PositionMatrixLeft = 27;
    parameters.PositionMatrixRight = 27;
    parameters.EarlyDiffusion = 15;
    parameters.LateDiffusion = 15;
    parameters.LowEQGain = 8;
    parameters.LowEQCutoff = 4;
    parameters.HighEQGain = 8;
    parameters.HighEQCutoff = 6;
    parameters.RoomFilterFreq = 5000;
    parameters.RoomFilterMain = -10;
    parameters.RoomFilterHF = -2;
    parameters.DecayTime = 1.3f;
    parameters.Density = 75;
    parameters.RoomSize = 100;
    if (FAILED(wetOutput->SetEffectParameters(0, &parameters, sizeof(parameters))))
        return false;
    return true;
}
void DestroyOutput() {
    for (NativeStream &stream : nativeStreams) {
        if (stream.voice)
            shen_audio_voice_destroy(stream.voice);
        stream = {};
    }
    for (Voice &voice : voices) {
        if (voice.voice)
            shen_audio_voice_destroy(voice.voice);
        voice = {};
    }
    if (wetOutput)
        wetOutput->DestroyVoice();
    wetOutput = nullptr;
    if (master)
        master->DestroyVoice();
    master = nullptr;
    if (engine) {
        engine->UnregisterForCallbacks(&engineCallback);
        engine->Release();
    }
    engine = nullptr;
    criticalError = S_OK;
}
void RefreshStreamData(NativeStream &stream) {
    if (!stream.configured)
        return;
    std::uint32_t frames = stream.bytes / (stream.format == 0 ? 2 : 1);
    if (stream.format >= 2) {
        frames = stream.bytes * 2;
        for (unsigned channel = 0; channel < stream.channels; ++channel)
            DecodeYamahaAdpcm(stream.input[channel], stream.bytes, stream.decoded[channel]);
    }
    stream.pcm.resize(static_cast<std::size_t>(frames) * stream.channels);
    for (unsigned channel = 0; channel < stream.channels; ++channel) {
        for (unsigned frame = 0; frame < frames; ++frame) {
            std::int16_t value;
            if (stream.format == 0)
                std::memcpy(&value, stream.input[channel] + frame * 2, 2);
            else if (stream.format == 1)
                value = ExpandAicaPcm8(stream.input[channel][frame]);
            else
                std::memcpy(&value, stream.decoded[channel].data() + frame * 2, 2);
            stream.pcm[static_cast<std::size_t>(frame) * stream.channels + channel] = value;
        }
    }
}
float StreamGain(unsigned level) {
    level &= 127;
    const unsigned attenuation = 255 - (streamLevels[127] ? streamLevels[level] : level * 2);
    return attenuation == 255 ? 0 : std::pow(10.0f, -static_cast<float>(attenuation) * 0.375f / 20.0f);
}
void StreamLevels(NativeStream &stream) {
    if (!stream.voice)
        return;
    float matrix[4]{};
    for (unsigned channel = 0; channel < stream.channels; ++channel) {
        const auto *send = &stream.configuration[48 + channel * 4];
        dc_host_aica_pan(matrix + channel, stream.channels, send[2], StreamGain(send[1]) * dc_host_aica_send_gain(send[0]));
    }
    shen_audio_voice_set_matrix(stream.voice, master, stream.channels, 2, matrix, 0);
}
void Stop(Voice &voice, bool release) {
    const unsigned index = static_cast<unsigned>(&voice - voices);
    if (release && releaseEnvelope && releaseEnvelope(index))
        return;
    if (voice.voice) {
        shen_audio_source_stop(voice.voice, 0, 0);
        shen_audio_source_flush(voice.voice);
    }
    voice.active = false;
    voice.reserved = false;
    voice.envelope.phase = aica::AICA_ENVELOPE_OFF;
}
} // namespace
float g_s2CurrentMusicVolume = 1;
float g_s2CurrentSfxVolume = 1;
const S2AudioSettings &GetS2AudioSettings() noexcept {
    return settings;
}
bool IsDialogueAudioActive() noexcept {
    return engine && master && !criticalError;
}
void SetAicaBackendRequestSink(AicaBackendRequestSink sink) noexcept {
    requestSink = sink;
}
std::int32_t SubmitAicaBackendRequest(const AicaBackendRequest &request) noexcept {
    return requestSink ? requestSink(request) : -1;
}
void RecoverS2AudioOutputIfNeeded() {
    {
        const std::lock_guard<std::recursive_mutex> lock(audioMutex);
        for (NativeStream &stream : nativeStreams)
            if (stream.playing)
                RefreshStreamData(stream);
    }
    if (!criticalError)
        return;
    const std::lock_guard<std::recursive_mutex> lock(audioMutex);
    const HRESULT error = criticalError.load();
    std::fprintf(stderr, "AICA host output device failed: %08x\n", static_cast<unsigned>(error));
    DestroyOutput();
    if (!InitializeOutput())
        criticalError = error;
}
namespace aica {
std::recursive_mutex &GetAudioBackendMutex() noexcept {
    return audioMutex;
}
void ResetPlatformVoices() noexcept {
    DestroyOutput();
}
void *GetRawSoundEffectVoice(std::uint32_t index) {
    return index < 160 ? reinterpret_cast<void *>(static_cast<std::uintptr_t>(index + 1)) : nullptr;
}
AicaState *GetRawSoundEffectEnvelopeState(std::uint32_t index) {
    return index < 160 ? &voices[index].envelope : nullptr;
}
std::uint32_t RawSoundEffectVoiceId(void *handle) {
    const Voice *voice = Find(handle);
    return voice ? static_cast<unsigned>(voice - voices) : UINT32_MAX;
}
bool RawSoundEffectVoiceIsActive(void *handle) {
    Voice *voice = Find(handle);
    if (!voice || !voice->voice || !voice->active)
        return false;
    shen_audio_voice_state state{};
    shen_audio_source_get_state(voice->voice, &state, SHEN_AUDIO_NO_SAMPLES_PLAYED);
    if (!state.buffers_queued)
        voice->active = false;
    return voice->active;
}
void ReleaseRawSoundEffectReservation(void *handle) {
    if (Voice *voice = Find(handle))
        voice->reserved = false;
}
void *PrepareRawSoundEffect(const std::byte *samples, std::uint32_t bytes, std::uint32_t loopBegin, std::uint32_t loopLength, std::uint16_t channels,
    float volume, float ratio, std::uint32_t rate, bool reclaimable, std::uint16_t bits) {
    if (!samples || !bytes || !rate || !channels || channels > 2 || (bits != 8 && bits != 16) || !InitializeOutput())
        return nullptr;
    for (unsigned attempt = 0; attempt < 160; ++attempt) {
        nextVoice = (nextVoice + 1) % 160;
        Voice &voice = voices[nextVoice];
        const void *handle = reinterpret_cast<void *>(static_cast<std::uintptr_t>(nextVoice + 1));
        if (voice.reserved || RawSoundEffectVoiceIsActive(const_cast<void *>(handle)))
            continue;
        if (voice.voice)
            shen_audio_voice_destroy(voice.voice);
        voice = {};
        WAVEFORMATEX format{};
        format.wFormatTag = WAVE_FORMAT_PCM;
        format.nChannels = channels;
        format.nSamplesPerSec = rate;
        format.wBitsPerSample = bits;
        format.nBlockAlign = channels * (bits / 8);
        format.nAvgBytesPerSec = rate * format.nBlockAlign;
        XAUDIO2_SEND_DESCRIPTOR descriptors[] = {{0, master}, {0, wetOutput}};
        const XAUDIO2_VOICE_SENDS sends{2, descriptors};
        if (FAILED(engine->CreateSourceVoice(&voice.voice, &format, XAUDIO2_VOICE_USEFILTER, 1024, nullptr, &sends)))
            return nullptr;
        shen_audio_buffer buffer{};
        buffer.flags = SHEN_AUDIO_END_OF_STREAM;
        buffer.audio_bytes = bytes;
        buffer.audio_data = reinterpret_cast<const std::uint8_t *>(samples);
        buffer.loop_begin = loopBegin;
        buffer.loop_length = loopLength;
        buffer.loop_count = loopLength ? SHEN_AUDIO_LOOP_INFINITE : 0;
        if (shen_audio_source_submit(voice.voice, &buffer, nullptr) < 0) {
            shen_audio_voice_destroy(voice.voice);
            voice = {};
            return nullptr;
        }
        const float noWet[2]{};
        shen_audio_voice_set_matrix(voice.voice, wetOutput, channels, 1, noWet, 0);
        shen_audio_voice_set_volume(voice.voice, volume, 0);
        shen_audio_source_set_frequency_ratio(voice.voice, ratio, 0);
        voice.channels = channels;
        voice.reserved = !reclaimable;
        voice.envelope.uid = nextVoice;
        voice.envelope.voiceId = nextVoice;
        voice.envelope.currentFilterLevel = 1;
        voice.envelope.instantFilterAttack = 1;
        voice.envelope.linearVolume = 1;
        return const_cast<void *>(handle);
    }
    return nullptr;
}
void StartRawSoundEffectPlayback(void *handle) {
    if (Voice *voice = Find(handle); voice && voice->voice) {
        voice->active = shen_audio_source_start(voice->voice, 0, 0) >= 0;
        voice->paused = false;
    }
}
void StopRawSoundEffectPlayback(void *handle, bool release) {
    if (Voice *voice = Find(handle))
        Stop(*voice, release);
}
void SetRawSoundEffectPaused(void *handle, bool paused) {
    if (Voice *voice = Find(handle); voice && voice->voice) {
        if (paused)
            shen_audio_source_stop(voice->voice, 0, 0);
        else
            shen_audio_source_start(voice->voice, 0, 0);
        voice->paused = paused;
    }
}
void SetRawSoundEffectVolume(void *handle, float volume) {
    if (Voice *voice = Find(handle); voice && voice->voice)
        shen_audio_voice_set_volume(voice->voice, volume, 0);
}
void SetRawSoundEffectFrequencyRatio(void *handle, float ratio) {
    if (Voice *voice = Find(handle); voice && voice->voice)
        shen_audio_source_set_frequency_ratio(voice->voice, ratio, 0);
}
void SetRawSoundEffectLowPassFrequency(void *handle, float frequency, float q) {
    if (Voice *voice = Find(handle); voice && voice->voice) {
        const shen_audio_filter filter{SHEN_AUDIO_LOW_PASS, std::clamp(frequency, 0.0f, 1.0f), q};
        shen_audio_voice_set_filter(voice->voice, &filter, 0);
    }
}
void SetRawSoundEffectOutputMatrix(void *handle, const float *matrix, std::uint32_t source, std::uint32_t output) {
    if (Voice *voice = Find(handle); voice && voice->voice && source == voice->channels && (output == 1 || output == 6))
        shen_audio_voice_set_matrix(voice->voice, output == 1 ? static_cast<IXAudio2Voice *>(wetOutput) : master, source, output == 1 ? 1 : 2, matrix, 0);
}
void SetDialogueStreamsPaused(bool paused) {
    for (Voice &voice : voices)
        if (voice.active && voice.voice) {
            if (paused)
                shen_audio_source_stop(voice.voice, 0, 0);
            else
                shen_audio_source_start(voice.voice, 0, 0);
            voice.paused = paused;
        }
}
} // namespace aica
} // namespace shenmue::s2
namespace shenmue::s1 {
void SetRawSoundEffectEnvelopeCallbacks(void (*stop)(std::uint32_t), bool (*release)(std::uint32_t)) {
    s2::stopEnvelope = stop;
    s2::releaseEnvelope = release;
}
void StopSourceVoiceAndFlush_0(std::uint32_t index, bool release) {
    s2::aica::StopRawSoundEffectPlayback(s2::aica::GetRawSoundEffectVoice(index), release);
}
} // namespace shenmue::s1
extern "C" void dc_host_aica_load_stream_levels(const std::uint32_t *driver) {
    using namespace shenmue::s2;
    const std::uint32_t version = driver[0xc4 / 4];
    const unsigned offset = version == 0x6cc ? 0x750c : version == 0x6f4 ? 0x7e4c : 0;
    const auto *data = reinterpret_cast<const std::uint8_t *>(driver);
    if (offset && driver[0x54 / 4] >= offset + sizeof(streamLevels) && data[offset] == 0 && data[offset + 127] == 254)
        std::memcpy(streamLevels, data + offset, sizeof(streamLevels));
    else
        std::memset(streamLevels, 0, sizeof(streamLevels));
}
extern "C" float dc_host_aica_send_gain(unsigned level) {
    level &= 15;
    return level ? std::exp2((static_cast<int>(level) - 15) * 0.5f) : 0.0f;
}
extern "C" void dc_host_aica_pan(float *matrix, unsigned channels, unsigned pan, float gain) {
    const float attenuated = gain * dc_host_aica_send_gain(15 - (pan & 15));
    matrix[0] = (pan & 16) ? gain : attenuated;
    matrix[channels] = (pan & 16) ? attenuated : gain;
}
extern "C" float dc_host_adx_gain(std::int32_t volume, int headerLevel) {
    if (headerLevel >= 0)
        return shenmue::s2::StreamGain(headerLevel);
    const int attenuation = -std::clamp(volume, -959, 0);
    const int level = 127 - 2 * ((attenuation * 255 + 128) / 959);
    return shenmue::s2::StreamGain(std::max(0, level));
}
extern "C" int dc_host_aica_initialize(const std::uint32_t *driver, std::uint32_t mode) {
    if (!driver || driver[0xc4 / 4] < 0x6f4 || (mode != 0 && mode != 0x200))
        return -1;
    if (!shenmue::s2::InitializeOutput())
        return -2;
    dc_host_aica_load_stream_levels(driver);
    return shenmue::s2::InitializeS2AicaMiddleware() ? 0 : -3;
}
extern "C" int dc_host_aica_main_command(std::uint32_t command) {
    if ((command & 0xff) == 0xa1 || (command & 0xff) == 0xa2)
        return dc_host_aica_stream_command(command);
    const shenmue::s2::AicaBackendRequest request{.operation = shenmue::s2::AicaBackendOperation::MainCommand, .command = command};
    const int result = shenmue::s2::SubmitAicaBackendRequest(request);
    if (result == 0 && (command & 0xffff) == 0x1ba0) {
        using namespace shenmue::s2;
        const std::lock_guard<std::recursive_mutex> lock(audioMutex);
        masterGain = dc_host_aica_send_gain(command >> 16);
        if (master)
            shen_audio_voice_set_volume(master, masterGain, 0);
        dc_host_adx_set_master_gain(masterGain);
    }
    return result;
}
extern "C" int dc_host_aica_load_bank(const void *data, std::uint32_t bytes, std::uint32_t bank, std::uint32_t reserved) {
    using namespace shenmue::s2;
    if (!data || bank >= 8 || bytes < 0x64 || std::memcmp(data, "DTPK", 4))
        return -2;
    const std::uint32_t allocation = (std::max(bytes, reserved) + 31) & ~31U;
    const AicaBackendRequest allocate{.operation = AicaBackendOperation::SetBankAllocation, .bank = bank, .value = static_cast<std::int32_t>(allocation)};
    int result = SubmitAicaBackendRequest(allocate);
    if (result)
        return result;
    const AicaBackendRequest load{.operation = AicaBackendOperation::LoadBank, .bank = bank, .data = static_cast<const std::byte *>(data), .dataSize = bytes};
    return SubmitAicaBackendRequest(load);
}
extern "C" int dc_host_aica_unload_bank(std::uint32_t bank) {
    const shenmue::s2::AicaBackendRequest request{.operation = shenmue::s2::AicaBackendOperation::UnloadBank, .bank = bank};
    return shenmue::s2::SubmitAicaBackendRequest(request);
}
extern "C" int dc_host_aica_query_bank(std::uint32_t bank, std::uint32_t command) {
    const shenmue::s2::AicaBackendRequest request{.operation = shenmue::s2::AicaBackendOperation::QueryBankVolume, .command = command, .bank = bank};
    return shenmue::s2::SubmitAicaBackendRequest(request);
}
extern "C" int dc_host_aica_query_playback(std::uint32_t bank) {
    const shenmue::s2::AicaBackendRequest request{.operation = shenmue::s2::AicaBackendOperation::QueryBankSequenceState, .bank = bank};
    return shenmue::s2::SubmitAicaBackendRequest(request);
}
extern "C" int dc_host_aica_finish() {
    shenmue::s2::ReleaseS2AicaMiddleware();
    return 0;
}
extern "C" int dc_host_aica_replace_bank(const void *data, std::uint32_t bytes, std::uint32_t bank, std::uint32_t reserved) {
    const int unloaded = dc_host_aica_unload_bank(bank);
    if (unloaded && unloaded != -2)
        return unloaded;
    return dc_host_aica_load_bank(data, bytes, bank, reserved);
}
extern "C" int dc_host_aica_begin_bank_stream(std::uint32_t bank, std::uint32_t bytes, std::uint32_t reserved) {
    using namespace shenmue::s2;
    if (bank >= 8 || bytes < 0x64 || bytes > 0x800000 || bankUpload.active)
        return -1;
    bankUpload = {};
    bankUpload.bank = bank;
    bankUpload.reserved = reserved;
    bankUpload.data.resize(bytes);
    bankUpload.active = true;
    return 0;
}
extern "C" int dc_host_aica_write_bank_stream(const void *data, std::uint32_t bytes) {
    using namespace shenmue::s2;
    if (!bankUpload.active || !data || bytes > bankUpload.data.size() - bankUpload.copied)
        return -1;
    std::memcpy(bankUpload.data.data() + bankUpload.copied, data, bytes);
    bankUpload.copied += bytes;
    if (bankUpload.copied < bankUpload.data.size())
        return 1;
    const int result =
        dc_host_aica_replace_bank(bankUpload.data.data(), static_cast<std::uint32_t>(bankUpload.data.size()), bankUpload.bank, bankUpload.reserved);
    bankUpload.active = false;
    return result;
}
extern "C" int dc_host_aica_stream_attach(unsigned index, const void *left, const void *right, unsigned bytes) {
    using namespace shenmue::s2;
    const std::lock_guard<std::recursive_mutex> lock(audioMutex);
    if (index >= 8 || !left || !bytes)
        return -1;
    NativeStream &stream = nativeStreams[index];
    if (stream.voice)
        shen_audio_voice_destroy(stream.voice);
    stream = {};
    stream.input[0] = static_cast<const std::uint8_t *>(left);
    stream.input[1] = static_cast<const std::uint8_t *>(right);
    stream.channels = right ? 2 : 1;
    stream.bytes = bytes;
    stream.attached = true;
    return 0;
}
extern "C" int dc_host_aica_stream_configure(unsigned index, const void *configuration) {
    using namespace shenmue::s2;
    const std::lock_guard<std::recursive_mutex> lock(audioMutex);
    if (index >= 8 || !configuration || !nativeStreams[index].attached)
        return -1;
    NativeStream &stream = nativeStreams[index];
    std::memcpy(stream.configuration, configuration, 64);
    stream.format = stream.configuration[8];
    if (stream.format > 3)
        return -2;
    const unsigned pitch = stream.configuration[34] | static_cast<unsigned>(stream.configuration[35]) << 8;
    int octave = pitch >> 11 & 15;
    if (octave & 8)
        octave -= 16;
    stream.rate = static_cast<unsigned>(std::ldexp(44100.0 * (1.0 + (pitch & 1023) / 1024.0), octave));
    stream.configured = true;
    RefreshStreamData(stream);
    return 0;
}
extern "C" int dc_host_aica_stream_play(unsigned index) {
    using namespace shenmue::s2;
    const std::lock_guard<std::recursive_mutex> lock(audioMutex);
    if (index >= 8 || !nativeStreams[index].configured || !InitializeOutput())
        return -1;
    NativeStream &stream = nativeStreams[index];
    if (stream.voice)
        shen_audio_voice_destroy(stream.voice);
    WAVEFORMATEX format{};
    format.wFormatTag = WAVE_FORMAT_PCM;
    format.nChannels = static_cast<WORD>(stream.channels);
    format.nSamplesPerSec = stream.rate;
    format.wBitsPerSample = 16;
    format.nBlockAlign = format.nChannels * 2;
    format.nAvgBytesPerSec = format.nSamplesPerSec * format.nBlockAlign;
    if (FAILED(engine->CreateSourceVoice(&stream.voice, &format, 0, 1024)))
        return -1;
    shen_audio_buffer buffer{};
    buffer.flags = SHEN_AUDIO_END_OF_STREAM;
    buffer.audio_bytes = static_cast<unsigned>(stream.pcm.size() * 2);
    buffer.audio_data = reinterpret_cast<const std::uint8_t *>(stream.pcm.data());
    buffer.loop_count = SHEN_AUDIO_LOOP_INFINITE;
    buffer.loop_length = static_cast<unsigned>(stream.pcm.size() / stream.channels);
    if (shen_audio_source_submit(stream.voice, &buffer, nullptr) < 0)
        return -1;
    StreamLevels(stream);
    stream.playing = shen_audio_source_start(stream.voice, 0, 0) >= 0;
    return stream.playing ? 0 : -1;
}
extern "C" int dc_host_aica_stream_stop(unsigned index) {
    using namespace shenmue::s2;
    const std::lock_guard<std::recursive_mutex> lock(audioMutex);
    if (index >= 8)
        return -1;
    NativeStream &stream = nativeStreams[index];
    if (stream.voice) {
        shen_audio_source_stop(stream.voice, 0, 0);
        shen_audio_source_flush(stream.voice);
        shen_audio_voice_destroy(stream.voice);
    }
    stream.voice = nullptr;
    stream.playing = false;
    return 0;
}
extern "C" unsigned dc_host_aica_stream_position(unsigned index) {
    using namespace shenmue::s2;
    const std::lock_guard<std::recursive_mutex> lock(audioMutex);
    if (index >= 8 || !nativeStreams[index].voice)
        return 0;
    NativeStream &stream = nativeStreams[index];
    shen_audio_voice_state state{};
    shen_audio_source_get_state(stream.voice, &state, 0);
    const unsigned frames = static_cast<unsigned>(stream.pcm.size() / stream.channels);
    return frames ? static_cast<unsigned>(state.samples_played % frames) : 0;
}
extern "C" int dc_host_aica_stream_command(std::uint32_t command) {
    using namespace shenmue::s2;
    if ((command & 0xffff) == 0xa1)
        return 0;
    const unsigned index = command >> 12 & 15;
    if (index >= 8 || !nativeStreams[index].attached)
        return -2;
    const unsigned operation = command >> 8 & 7, channel = command >> 11 & 1, value = command >> 16 & 127;
    if ((command & 255) == 0xa1) {
        if (operation == 1)
            return dc_host_aica_stream_play(index);
        if (operation == 2)
            return dc_host_aica_stream_stop(index);
        return -2;
    }
    const std::lock_guard<std::recursive_mutex> lock(audioMutex);
    NativeStream &stream = nativeStreams[index];
    if (operation == 0)
        stream.configuration[49 + channel * 4] = value;
    else if (operation == 1)
        stream.configuration[50 + channel * 4] = value;
    else if (operation == 2)
        for (unsigned i = 0; i < 2; ++i)
            stream.configuration[51 + i * 4] = static_cast<std::uint8_t>((stream.configuration[51 + i * 4] & 15) | (value << 4));
    else if (operation == 3)
        for (unsigned i = 0; i < 2; ++i)
            stream.configuration[51 + i * 4] = static_cast<std::uint8_t>((stream.configuration[51 + i * 4] & 240) | (value & 15));
    else if (operation == 4)
        for (unsigned i = 0; i < 2; ++i)
            stream.configuration[48 + i * 4] = value;
    else
        return -2;
    StreamLevels(stream);
    return 0;
}
