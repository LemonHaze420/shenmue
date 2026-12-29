#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#if !defined(SHENMUE_GFX_OPENGL)
#include <windows.h>
#endif
#include <xaudio2.h>
#include <xaudio2fx.h>
#include "api/audio.h"
#include "common/aica_adpcm.hpp"
#include "platform/dc/host/audio/ahx.hpp"
#include "platform/dc/host/audio/backend.hpp"
#include "platform/dc/host/services/files.hpp"
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <vector>

namespace {
struct Stream {
    bool used{}, paused{};
    int status{}, volume{}, pan[2]{}, transpose{}, detune{}, effectChannel{}, effectLevel{};
    int headerLevel{-1};
    unsigned directLevel{15}, headerPan{};
    IXAudio2SourceVoice *voice{};
    std::vector<std::int16_t> samples;
    std::uint32_t rate{}, channels{};
};
Stream streams[8];
IXAudio2 *engine;
IXAudio2MasteringVoice *master;
float masterGain = 1.0f;
IXAudio2SubmixVoice *reverb;
void (*errorCallback)(void *, char *);
void *errorObject;
bool ready;

Stream *Find(void *handle) {
    for (Stream &stream : streams)
        if (handle == &stream && stream.used)
            return &stream;
    return nullptr;
}
void Report(const char *message) {
    std::fprintf(stderr, "ADX host: %s\n", message);
    if (errorCallback)
        errorCallback(errorObject, const_cast<char *>(message));
}
bool Initialize() {
    if (engine && master && reverb)
        return true;
    if (reverb)
        reverb->DestroyVoice();
    reverb = nullptr;
    if (master)
        master->DestroyVoice();
    master = nullptr;
    if (engine)
        engine->Release();
    engine = nullptr;
    if (FAILED(XAudio2Create(&engine, 0, XAUDIO2_DEFAULT_PROCESSOR))) {
        engine = nullptr;
        Report("XAudio2 initialization failed");
        return false;
    }
    if (FAILED(engine->CreateMasteringVoice(&master, 2, 44100))) {
        engine->Release();
        engine = nullptr;
        Report("No available audio output device");
        return false;
    }
    shen_audio_voice_set_volume(master, masterGain, 0);
    IUnknown *effect = nullptr;
    if (FAILED(XAudio2CreateReverb(&effect))) {
        Report("XAudio2 reverb creation failed");
        return false;
    }
    XAUDIO2_EFFECT_DESCRIPTOR descriptor{effect, TRUE, 2};
    const XAUDIO2_EFFECT_CHAIN chain{1, &descriptor};
    const HRESULT result = engine->CreateSubmixVoice(&reverb, 2, 44100, 0, 0, nullptr, &chain);
    effect->Release();
    if (FAILED(result)) {
        Report("XAudio2 reverb bus creation failed");
        return false;
    }
    XAUDIO2FX_REVERB_PARAMETERS parameters{};
    const XAUDIO2FX_REVERB_I3DL2_PARAMETERS room = XAUDIO2FX_I3DL2_PRESET_DEFAULT;
    ReverbConvertI3DL2ToNative(&room, &parameters);
    if (FAILED(reverb->SetEffectParameters(0, &parameters, sizeof(parameters)))) {
        Report("XAudio2 reverb parameters failed");
        return false;
    }
    return true;
}
std::uint32_t Be32(const std::uint8_t *p) {
    return static_cast<std::uint32_t>(p[0]) << 24 | static_cast<std::uint32_t>(p[1]) << 16 | static_cast<std::uint32_t>(p[2]) << 8 | p[3];
}
std::uint16_t Be16(const std::uint8_t *p) {
    return static_cast<std::uint16_t>(p[0]) << 8 | p[1];
}

// ADX prediction follows the public CRI format and FFmpeg's ADX decoder
// (BERO 2001/2003, Justin Ruggles 2011; LGPL-2.1-or-later).
bool DecodeAdx(const std::vector<std::uint8_t> &bytes, Stream &stream) {
    if (bytes.size() < 24 || Be16(bytes.data()) != 0x8000)
        return false;
    const std::uint32_t offset = Be16(bytes.data() + 2) + 4;
    const std::uint32_t rate = Be32(bytes.data() + 8), frames = Be32(bytes.data() + 12);
    const unsigned channels = bytes[7];
    if (bytes[4] != 3 || bytes[5] != 18 || bytes[6] != 4 || bytes[19] != 0 || !channels || channels > 2 || !rate || rate > 192000 || offset > bytes.size())
        return false;
    if (offset < 6 || std::memcmp(bytes.data() + offset - 6, "(c)CRI", 6))
        return false;
    const std::size_t groups = (bytes.size() - offset) / (18 * channels);
    if (frames > groups * 32 || frames > 16 * 1024 * 1024)
        return false;
    const double root2 = std::sqrt(2.0), a = root2 - std::cos(6.28318530717958647692 * Be16(bytes.data() + 16) / rate), b = root2 - 1.0;
    const double c = (a - std::sqrt((a + b) * (a - b))) / b;
    const int coefficient1 = static_cast<int>(std::lrintf(static_cast<float>(c * 8192.0)));
    const int coefficient2 = static_cast<int>(std::lrintf(static_cast<float>(-c * c * 4096.0)));
    std::int32_t history[2][2]{};
    stream.samples.assign(static_cast<std::size_t>(frames) * channels, 0);
    std::size_t frame = 0;
    for (std::size_t group = 0; group < groups && frame < frames; ++group) {
        const std::size_t count = std::min<std::size_t>(32, frames - frame);
        for (unsigned channel = 0; channel < channels; ++channel) {
            const auto *block = bytes.data() + offset + (group * channels + channel) * 18;
            const unsigned scale = Be16(block);
            if (scale & 0x8000)
                return false;
            for (std::size_t sample = 0; sample < 32; ++sample) {
                int residual = sample & 1 ? block[2 + sample / 2] & 15 : block[2 + sample / 2] >> 4;
                if (residual >= 8)
                    residual -= 16;
                const std::int32_t prediction = (coefficient1 * history[channel][0] + coefficient2 * history[channel][1]) >> 12;
                const int decoded = std::clamp(residual * static_cast<int>(scale) + prediction, -32768, 32767);
                history[channel][1] = history[channel][0];
                history[channel][0] = decoded;
                if (sample < count)
                    stream.samples[(frame + sample) * channels + channel] = static_cast<std::int16_t>(decoded);
            }
        }
        frame += count;
    }
    stream.channels = channels;
    stream.rate = rate;
    return true;
}
bool DecodeSpsd(const std::vector<std::uint8_t> &bytes, Stream &stream) {
    if (bytes.size() < 0x40 || std::memcmp(bytes.data(), "SPSD", 4) != 0)
        return false;
    std::uint32_t dataBytes;
    std::uint16_t sampleRate, interleave;
    std::memcpy(&dataBytes, bytes.data() + 0x0c, sizeof(dataBytes));
    std::memcpy(&sampleRate, bytes.data() + 0x2a, sizeof(sampleRate));
    std::memcpy(&interleave, bytes.data() + 0x0a, sizeof(interleave));
    if (bytes[8] != 3 || (bytes[9] & 3U) != 0 || interleave != 0 || dataBytes > bytes.size() - 0x40 || !sampleRate)
        return false;
    std::vector<std::uint8_t> pcm;
    shenmue::DecodeYamahaAdpcm(bytes.data() + 0x40, dataBytes, pcm);
    stream.samples.resize(pcm.size() / sizeof(std::int16_t));
    if (!pcm.empty())
        std::memcpy(stream.samples.data(), pcm.data(), pcm.size());
    stream.channels = 1;
    stream.rate = sampleRate;
    stream.directLevel = bytes[0x30] & 15;
    stream.headerLevel = bytes[0x31] & 127;
    stream.headerPan = bytes[0x32] & 31;
    return true;
}
bool Decode(const std::vector<std::uint8_t> &bytes, Stream &stream) {
    if (bytes.size() >= 4 && std::memcmp(bytes.data(), "SPSD", 4) == 0)
        return DecodeSpsd(bytes, stream);
    if (bytes.size() >= 24 && bytes[0] == 0x80 && bytes[1] == 0 && bytes[4] == 0x10)
        return dc_host_decode_ahx(bytes.data(), bytes.size(), stream.samples, stream.rate, stream.channels);
    return DecodeAdx(bytes, stream);
}
void Stop(Stream &stream) {
    if (stream.voice) {
        shen_audio_source_stop(stream.voice, 0, 0);
        shen_audio_source_flush(stream.voice);
        shen_audio_voice_destroy(stream.voice);
        stream.voice = nullptr;
    }
    stream.samples.clear();
    stream.status = 0;
}
void Volume(Stream &stream) {
    if (!stream.voice)
        return;
    shen_audio_voice_set_volume(stream.voice, dc_host_adx_gain(stream.volume, stream.headerLevel), 0);
    shen_audio_source_set_frequency_ratio(stream.voice, std::pow(2.0f, (stream.transpose * 100.0f + stream.detune) / 1200.0f), 0);
    float matrix[4]{}, effects[4]{};
    const float direct = dc_host_aica_send_gain(stream.directLevel);
    const float wet = stream.effectLevel <= -999 ? 0.0f : std::pow(10.0f, static_cast<float>(stream.effectLevel) / 20.0f);
    for (unsigned channel = 0; channel < stream.channels; ++channel) {
        unsigned pan = stream.channels == 2 ? (channel ? 15 : 31) : stream.headerPan;
        if (stream.pan[channel] != -128) {
            const int value = std::clamp(stream.pan[channel], -15, 15);
            pan = value < 0 ? 16 - value : value;
        }
        dc_host_aica_pan(matrix + channel, stream.channels, pan, direct);
        dc_host_aica_pan(effects + channel, stream.channels, pan, wet);
    }
    shen_audio_voice_set_matrix(stream.voice, master, stream.channels, 2, matrix, 0);
    shen_audio_voice_set_matrix(stream.voice, reverb, stream.channels, 2, effects, 0);
}
} // namespace

extern "C" void dc_host_adx_set_master_gain(float gain) {
    masterGain = gain;
    if (master)
        shen_audio_voice_set_volume(master, gain, 0);
}
extern "C" void ADXT_Init() {
    ready = Initialize();
}
extern "C" void ADXT_EntryErrFunc(void (*callback)(void *, char *), void *object) {
    errorCallback = callback;
    errorObject = object;
}
extern "C" void *ADXT_Create(long channels, void *, long) {
    if (!ready || channels < 1 || channels > 2)
        return nullptr;
    for (Stream &stream : streams)
        if (!stream.used) {
            stream = {};
            stream.used = true;
            stream.pan[0] = stream.pan[1] = -128;
            stream.effectLevel = -999;
            return &stream;
        }
    return nullptr;
}
extern "C" void ADXT_Stop(void *handle) {
    if (Stream *stream = Find(handle))
        Stop(*stream);
}
extern "C" void ADXT_Destroy(void *handle) {
    if (Stream *stream = Find(handle)) {
        Stop(*stream);
        stream->used = false;
    }
}
extern "C" void ADXT_DestroyAll() {
    for (Stream &stream : streams) {
        Stop(stream);
        stream.used = false;
    }
}
extern "C" void ADXT_Finish() {
    ADXT_DestroyAll();
    if (reverb)
        reverb->DestroyVoice();
    reverb = nullptr;
    if (master)
        master->DestroyVoice();
    master = nullptr;
    if (engine)
        engine->Release();
    engine = nullptr;
    ready = false;
}
extern "C" void ADXT_StartAfs(void *handle, long partition, long entry) {
    Stream *stream = Find(handle);
    if (!stream)
        return;
    Stop(*stream);
    stream->status = 1;
    stream->directLevel = 15;
    stream->headerLevel = -1;
    stream->headerPan = 0;
    std::vector<std::uint8_t> bytes;
    const bool read = dc_host_read_afs(partition, entry, &bytes) != 0;
    if (!read || !Decode(bytes, *stream)) {
        stream->status = 0;
        Report("Unsupported or invalid AFS stream; ADX, mono SPSD or unencrypted DC AHX required");
        return;
    }
    WAVEFORMATEX format{};
    format.wFormatTag = WAVE_FORMAT_PCM;
    format.nChannels = static_cast<WORD>(stream->channels);
    format.nSamplesPerSec = stream->rate;
    format.wBitsPerSample = 16;
    format.nBlockAlign = format.nChannels * 2;
    format.nAvgBytesPerSec = format.nSamplesPerSec * format.nBlockAlign;
    XAUDIO2_SEND_DESCRIPTOR sends[] = {{0, master}, {0, reverb}};
    const XAUDIO2_VOICE_SENDS routing{2, sends};
    if (FAILED(engine->CreateSourceVoice(&stream->voice, &format, 0, XAUDIO2_DEFAULT_FREQ_RATIO, nullptr, &routing))) {
        stream->status = 0;
        Report("ADX source voice creation failed");
        return;
    }
    const shen_audio_buffer buffer{
        SHEN_AUDIO_END_OF_STREAM, static_cast<std::uint32_t>(stream->samples.size() * 2), reinterpret_cast<const std::uint8_t *>(stream->samples.data())};
    if (shen_audio_source_submit(stream->voice, &buffer, nullptr) < 0) {
        Stop(*stream);
        Report("ADX PCM submission failed");
        return;
    }
    Volume(*stream);
    if (shen_audio_source_start(stream->voice, 0, 0) < 0) {
        Stop(*stream);
        Report("ADX PCM playback failed");
        return;
    }
    stream->status = 3;
}
extern "C" long ADXT_GetStat(void *handle) {
    Stream *stream = Find(handle);
    if (!stream)
        return 0;
    if (stream->status == 3 && stream->voice) {
        shen_audio_voice_state state{};
        shen_audio_source_get_state(stream->voice, &state, SHEN_AUDIO_NO_SAMPLES_PLAYED);
        if (!state.buffers_queued)
            stream->status = 5;
    }
    return stream->status;
}
extern "C" void ADXT_Pause(void *handle, long paused) {
    Stream *stream = Find(handle);
    if (!stream || !stream->voice)
        return;
    stream->paused = paused != 0;
    if (paused)
        shen_audio_source_stop(stream->voice, 0, 0);
    else
        shen_audio_source_start(stream->voice, 0, 0);
}
extern "C" long ADXT_GetOutVol(void *handle) {
    const Stream *stream = Find(handle);
    return stream ? stream->volume : 0;
}
extern "C" void ADXT_SetOutVol(void *handle, long value) {
    if (Stream *stream = Find(handle)) {
        stream->volume = value;
        stream->headerLevel = -1;
        Volume(*stream);
    }
}
extern "C" void ADXT_SetOutPan(void *handle, long channel, long value) {
    if (Stream *stream = Find(handle); stream && channel >= 0 && channel < 2) {
        stream->pan[channel] = value;
        Volume(*stream);
    }
}
extern "C" void ADXT_SetTranspose(void *handle, long value, long detune) {
    if (Stream *stream = Find(handle)) {
        stream->transpose = value;
        stream->detune = detune;
        Volume(*stream);
    }
}
extern "C" void ADXT_SetFx(void *handle, long channel, long value) {
    if (Stream *stream = Find(handle)) {
        stream->effectChannel = channel;
        stream->effectLevel = value;
        Volume(*stream);
    }
}
extern "C" void ADXT_SetReloadSct(void *, long) {
}
extern "C" void ADXT_ExecServer() {
    for (Stream &stream : streams)
        if (stream.used)
            ADXT_GetStat(&stream);
}
extern "C" void ADXT_ResetLibrary() {
    ADXT_DestroyAll();
}
extern "C" void ADXT_ConfigVsyncSvr(long) {
}
extern "C" void ADXT_VsyncProc() {
}
extern "C" long ADXT_GetNumSctIbuf(void *) {
    return 0;
}
extern "C" void ADXT_GetTime(void *handle, long *count, long *scale) {
    const Stream *stream = Find(handle);
    *count = 0;
    *scale = 1;
    if (!stream || !stream->voice)
        return;
    shen_audio_voice_state state{};
    shen_audio_source_get_state(stream->voice, &state, 0);
    *count = static_cast<long>(state.samples_played);
    *scale = static_cast<long>(stream->rate);
}
