#include "api/audio.h"
// S2-private encoded-handle arcade voice pool and actual XAudio/WAV primitives.
// No S1 dialogue archives, title admission, or SOND task lifecycle are linked.
#include "s1/d3t/namespace.hpp"
#include "s1/audio_stream.hpp"
#include "s1/d3t/settings.hpp"
#include "s2/areas/game/arcade/audio_host.hpp"
#include "s2/d3t_renderer.hpp"
#include <array>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <memory>
#include <mutex>
#include <cstdarg>
#include <cstdlib>
#include <cwchar>
#if defined(_WIN32)
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#include <xaudio2.h>
#include <xaudio2fx.h>
#include <xapofx.h>
#include <mmdeviceapi.h>
#include <initguid.h>
#include <functiondiscoverykeys_devpkey.h>
#elif defined(SHENMUE_GFX_DXVK_NATIVE)
#include "platform/audio.hpp"
#endif

namespace shenmue::s1 {

namespace {

std::array<std::byte *, kEncodedAudioBufferCount> g_encodedAudioBuffers{};
std::uint32_t g_nextEncodedAudioBuffer{};
void (*g_stopEnvelope)(std::uint32_t){};
bool (*g_releaseEnvelope)(std::uint32_t){};

#if defined(_WIN32)
std::array<IXAudio2SourceVoice *, kEncodedAudioVoiceCount> g_dialogueVoices{};
std::uint32_t g_nextDialogueVoice{};
std::unique_ptr<XA_VoiceContext[]> g_rawSoundEffectVoices;
std::array<AudioVoiceRouting, kXAudioVoiceCount> g_voiceRouting{};
AudioVoiceRouting &Routing(const XA_VoiceContext *owner) {
    return g_voiceRouting[owner->slotId];
}
std::array<std::array<wchar_t, 256>, 12> g_audioDeviceIds{};
std::array<std::array<char, 64>, 14> g_audioDeviceNames{};
std::uint32_t g_audioDeviceCount{};
std::int32_t g_audioDeviceIndex = 1;
bool g_audioDeviceSelected{};
std::array<std::int32_t, 6> g_audioDeviceRequests{};
std::uint32_t g_audioDeviceRequestCount{};

IXAudio2 *g_xaudio{};
IXAudio2MasteringVoice *g_masteringVoice{};
IXAudio2SubmixVoice *g_aicaSubmixVoice{};
IUnknown *g_aicaReverbEffect{};
IUnknown *g_masteringLimiterEffect{};
std::recursive_mutex &g_audioInitializationMutex = s2::aica::GetAudioBackendMutex();
bool g_audioComInitialized{};
std::uint32_t g_nextRawSoundEffectVoice{};
std::unique_ptr<AudioEngineCallbacks> g_audioEngineCallbacks;
#elif defined(SHENMUE_GFX_DXVK_NATIVE)
namespace host_audio = platform::audio;
std::array<XA_VoiceContext, kXAudioVoiceCount> g_hostRawVoices{};
std::uint32_t g_hostRawIndex{};
bool g_hostVoicePoolInitialized{};

host_audio::Voice *HostVoice(const XA_VoiceContext *owner) {
    return owner ? static_cast<host_audio::Voice *>(owner->voice) : nullptr;
}
#endif

XA_VoiceContext *ResolveRawVoice(const void *playback) {
#if defined(SHENMUE_GFX_DXVK_NATIVE)
    const std::uintptr_t handle = reinterpret_cast<std::uintptr_t>(playback);
    if (handle < 1 || handle > kXAudioVoiceCount || !g_hostVoicePoolInitialized)
        return nullptr;
    XA_VoiceContext &owner = g_hostRawVoices[handle - 1];
    if (owner.active && host_audio::IsComplete(HostVoice(&owner)) && owner.voice) {
        owner.active = 0;
        if (owner.state && owner.state->phase) {
            owner.state->phase = 0;
            if (g_stopEnvelope)
                g_stopEnvelope(owner.state->voiceId);
        }
    }
    return &owner;
#elif defined(_WIN32)
    const std::uintptr_t handle = reinterpret_cast<std::uintptr_t>(playback);
    return g_rawSoundEffectVoices && handle >= 1 && handle <= kXAudioVoiceCount ? &g_rawSoundEffectVoices[handle - 1] : nullptr;
#else
    (void)playback;
    return nullptr;
#endif
}

} // namespace

#if defined(_WIN32)
void STDMETHODCALLTYPE AudioEngineCallbacks::OnProcessingPassStart() {
}
void STDMETHODCALLTYPE AudioEngineCallbacks::OnProcessingPassEnd() {
}
void STDMETHODCALLTYPE AudioEngineCallbacks::OnCriticalError(HRESULT error) {
    if (static_cast<std::uint32_t>(error) == 0x88880001U) {
        effectFlag.store(1, std::memory_order_release);
        for (IXAudio2SourceVoice *&voice : g_dialogueVoices)
            voice = nullptr;
    }
}
#endif

bool g_audioFilterBypass{};

void ReleaseEncodedAudioBuffers() {
    for (std::byte *&buffer : g_encodedAudioBuffers) {
        std::free(buffer);
        buffer = nullptr;
    }
}

#if defined(_WIN32)
XA_VoiceContext::XA_VoiceContext() {
    event = CreateEventExA(nullptr, nullptr, 0, SYNCHRONIZE | EVENT_MODIFY_STATE);
}

XA_VoiceContext::~XA_VoiceContext() {
    CloseHandle(event);
    delete state;
}
void STDMETHODCALLTYPE XA_VoiceContext::OnVoiceProcessingPassStart(UINT32) {
}
void STDMETHODCALLTYPE XA_VoiceContext::OnVoiceProcessingPassEnd() {
}
void STDMETHODCALLTYPE XA_VoiceContext::OnStreamEnd() {
}
void STDMETHODCALLTYPE XA_VoiceContext::OnBufferStart(void *) {
}
void STDMETHODCALLTYPE XA_VoiceContext::OnLoopEnd(void *) {
}
void STDMETHODCALLTYPE XA_VoiceContext::OnVoiceError(void *, HRESULT) {
}
void STDMETHODCALLTYPE XA_VoiceContext::OnBufferEnd(void *) {
    if (state && state->phase) {
        d3t::debugLog("** EnvelopeGenerator::StopAndReset **");
        d3t::debugLog("Off %d", state->uid);
        state->phase = 0;
        if (g_stopEnvelope)
            g_stopEnvelope(state->voiceId);
    }
    active = 0;
}
#endif

bool InitializeXAudio() {
#if defined(SHENMUE_GFX_DXVK_NATIVE)
    if (!host_audio::Initialize())
        return false;
    if (!g_hostVoicePoolInitialized) {
        for (std::uint32_t index = 0; index < kXAudioVoiceCount; ++index) {
            XA_VoiceContext &owner = g_hostRawVoices[index];
            owner.slotId = index;
            owner.state = new AicaState{};
            owner.state->uid = index;
            owner.state->currentFilterLevel = 1.0f;
            owner.state->instantFilterAttack = 1;
            owner.state->linearVolume = 1.0f;
        }
        g_hostVoicePoolInitialized = true;
    }
    return true;
#elif defined(_WIN32)
    std::lock_guard<std::recursive_mutex> lock(g_audioInitializationMutex);
    if (g_xaudio)
        return true;
    if (!g_audioDeviceSelected) {
        g_audioDeviceIndex = s2::GetS2AudioSettings().device;
        g_audioDeviceSelected = true;
    }
    const HRESULT comResult = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    if (FAILED(comResult) && comResult != RPC_E_CHANGED_MODE) {
        return false;
    }
    g_audioComInitialized = SUCCEEDED(comResult);
    HRESULT result = XAudio2Create(&g_xaudio, 0, XAUDIO2_DEFAULT_PROCESSOR);
    if (FAILED(result)) {
        if (g_audioComInitialized) {
            CoUninitialize();
            g_audioComInitialized = false;
        }
        return false;
    }
    g_audioEngineCallbacks.reset(new AudioEngineCallbacks);
    g_xaudio->RegisterForCallbacks(g_audioEngineCallbacks.get());
    GetAudioDeviceDetails();
    if (g_audioDeviceIndex < 0 || static_cast<std::uint32_t>(g_audioDeviceIndex) >= g_audioDeviceCount)
        g_audioDeviceIndex = 0;
    if (!g_audioDeviceCount || !g_audioDeviceIndex)
        return false;
    result = g_xaudio->CreateMasteringVoice(&g_masteringVoice, 6, 48000, 0, g_audioDeviceIds[g_audioDeviceIndex - 1].data());

    if (SUCCEEDED(result))
        result = CreateFX(__uuidof(FXMasteringLimiter), &g_masteringLimiterEffect);
    if (SUCCEEDED(result)) {
        XAUDIO2_EFFECT_DESCRIPTOR limiterDescriptor{g_masteringLimiterEffect, TRUE, 6};
        const XAUDIO2_EFFECT_CHAIN limiterChain{1, &limiterDescriptor};
        const FXMASTERINGLIMITER_PARAMETERS limiter{FXMASTERINGLIMITER_DEFAULT_RELEASE, FXMASTERINGLIMITER_DEFAULT_LOUDNESS};
        result = g_masteringVoice->SetEffectChain(&limiterChain);
        if (SUCCEEDED(result))
            result = g_masteringVoice->SetEffectParameters(0, &limiter, sizeof(limiter));
    }
    if (SUCCEEDED(result))
        result = CreateAudioReverb(&g_aicaReverbEffect);
    XAUDIO2_EFFECT_DESCRIPTOR reverbDescriptor{};
    XAUDIO2_EFFECT_CHAIN reverbChain{};
    if (SUCCEEDED(result)) {
        reverbDescriptor.pEffect = g_aicaReverbEffect;
        reverbDescriptor.InitialState = TRUE;
        reverbDescriptor.OutputChannels = 1;
        reverbChain.EffectCount = 1;
        reverbChain.pEffectDescriptors = &reverbDescriptor;
        result = g_xaudio->CreateSubmixVoice(&g_aicaSubmixVoice, 1, 48000, 0, 0, nullptr, &reverbChain);
    }
    if (SUCCEEDED(result)) {
        result = shen_audio_voice_set_volume(g_aicaSubmixVoice, 5.0f, 0);
    }
    if (SUCCEEDED(result)) {
        XAUDIO2FX_REVERB_PARAMETERS reverb{};
        reverb.WetDryMix = 100.0f;
        reverb.ReflectionsDelay = 2;
        reverb.ReverbDelay = 10;
        reverb.RearDelay = 5;
        reverb.SideDelay = 5;
        reverb.PositionLeft = 6;
        reverb.PositionRight = 6;
        reverb.PositionMatrixLeft = 27;
        reverb.PositionMatrixRight = 27;
        reverb.EarlyDiffusion = 15;
        reverb.LateDiffusion = 15;
        reverb.LowEQGain = 8;
        reverb.LowEQCutoff = 4;
        reverb.HighEQGain = 8;
        reverb.HighEQCutoff = 6;
        reverb.RoomFilterFreq = 5000.0f;
        reverb.RoomFilterMain = -10.0f;
        reverb.RoomFilterHF = -2.0f;
        reverb.ReflectionsGain = 0.0f;
        reverb.ReverbGain = 0.0f;
        reverb.DecayTime = 1.3f;
        reverb.Density = 75.0f;
        reverb.RoomSize = 100.0f;
        reverb.DisableLateField = FALSE;
        result = g_aicaSubmixVoice->SetEffectParameters(0, &reverb, sizeof(reverb));
    }
    if (FAILED(result)) {
        if (g_aicaSubmixVoice) {
            shen_audio_voice_destroy(g_aicaSubmixVoice);
            g_aicaSubmixVoice = nullptr;
        }
        if (g_aicaReverbEffect) {
            g_aicaReverbEffect->Release();
            g_aicaReverbEffect = nullptr;
        }
        if (g_masteringLimiterEffect) {
            g_masteringLimiterEffect->Release();
            g_masteringLimiterEffect = nullptr;
        }
        if (g_masteringVoice) {
            shen_audio_voice_destroy(g_masteringVoice);
            g_masteringVoice = nullptr;
        }
        g_xaudio->UnregisterForCallbacks(g_audioEngineCallbacks.get());
        g_audioEngineCallbacks.reset();
        g_xaudio->Release();
        if (g_audioComInitialized) {
            CoUninitialize();
            g_audioComInitialized = false;
        }
        g_xaudio = nullptr;
        return false;
    }
    g_rawSoundEffectVoices.reset(new XA_VoiceContext[kXAudioVoiceCount]);
    for (std::uint32_t i = 0; i < kXAudioVoiceCount; ++i) {
        XA_VoiceContext &owner = g_rawSoundEffectVoices[i];
        owner.slotId = i;
        owner.state = new AicaState{};
        owner.state->uid = i;
        owner.state->currentFilterLevel = 1.0f;
        owner.state->instantFilterAttack = 1;
        owner.state->linearVolume = 1.0f;
    }
    return true;
#else
    return false;
#endif
}

namespace {
std::uint32_t WaveWord(const std::byte *bytes) {
    std::uint32_t value;
    std::memcpy(&value, bytes, sizeof(value));
    return value;
}
std::uint16_t WaveHalfWord(const std::byte *bytes) {
    std::uint16_t value;
    std::memcpy(&value, bytes, sizeof(value));
    return value;
}
std::int32_t FindRiffChunk(const std::byte *begin, std::size_t extent, std::size_t available, std::uint32_t wanted, RiffChunkView &result) {
    result = {};
    while (extent > 8 && available >= 8) {
        const std::uint32_t bytes = WaveWord(begin + 4);
        if (WaveWord(begin) == wanted) {
            if (bytes > available - 8)
                return kAudioEndOfFile;
            result = {.data = begin + 8, .size = bytes};
            return 0;
        }
        const std::size_t next = static_cast<std::size_t>(bytes) + 8;
        if (next > extent || next > available)
            return kAudioFormatError;
        begin += next;
        extent -= next;
        available -= next;
    }
    return kAudioFormatError;
}
std::int32_t FindWaveRiff(const std::byte *bytes, std::size_t size, RiffChunkView &riff) {
    while (size > 8) {
        const std::uint32_t count = WaveWord(bytes + 4);
        if (WaveWord(bytes) == SHEN_NAME(RIFF)) {
            if (count < 4)
                return kAudioFormatError;
            if (size < 12)
                return kAudioEndOfFile;
            const std::uint32_t kind = WaveWord(bytes + 8);
            if (kind != SHEN_NAME(WAVE) && kind != SHEN_NAME(XWMA))
                return kAudioFormatError;
            riff = {.data = bytes + 8, .size = count};
            return 0;
        }
        const std::size_t next = static_cast<std::size_t>(count) + 8;
        if (next > size)
            return kAudioFormatError;
        bytes += next;
        size -= next;
    }
    return kAudioFormatError;
}
std::int32_t ParseWaveLoop(const std::byte *bytes, std::size_t size, AudioWaveData &wave) {
    if (!bytes)
        return kAudioPointerError;
    if (size < 12)
        return kAudioFormatError;
    wave.loopBegin = 0;
    wave.loopLength = 0;
    RiffChunkView riff{};
    std::int32_t result = FindWaveRiff(bytes, size, riff);
    if (result < 0)
        return result;
    if (WaveWord(riff.data) == SHEN_NAME(XWMA))
        return 0;
    const std::byte *scan = riff.data + 4;
    std::size_t available = size - static_cast<std::size_t>(scan - bytes);
    if (available < 8)
        return kAudioEndOfFile;
    RiffChunkView loop{};
    result = FindRiffChunk(scan, riff.size, available, SHEN_NAME(wsmp), loop);
    if (result == kAudioEndOfFile)
        return result;
    if (result >= 0) {
        scan = loop.data;
        available = size - static_cast<std::size_t>(scan - bytes);
    }
    if (result >= 0 && loop.size >= 20) {
        const std::uint32_t headerSize = WaveWord(loop.data);
        const std::uint32_t count = WaveWord(loop.data + 16);
        if (headerSize <= loop.size && count <= (loop.size - headerSize) / 16) {
            for (std::uint32_t index = 0; index < count; ++index) {
                const std::byte *entry = loop.data + headerSize + index * 16;
                if (WaveWord(entry + 4) >= 2)
                    continue;
                wave.loopBegin = WaveWord(entry + 8);
                wave.loopLength = WaveWord(entry + 12);
                return 0;
            }
        }
    }
    result = FindRiffChunk(scan, riff.size, available, SHEN_NAME(smpl), loop);
    if (result == kAudioEndOfFile)
        return result;
    if (result >= 0 && loop.size >= 36) {
        const std::uint32_t count = WaveWord(loop.data + 28);
        if (count <= (loop.size - 36) / 24) {
            for (std::uint32_t index = 0; index < count; ++index) {
                const std::byte *entry = loop.data + 36 + index * 24;
                if (WaveWord(entry + 4))
                    continue;
                wave.loopBegin = WaveWord(entry + 8);
                wave.loopLength = WaveWord(entry + 8) + 1 + WaveWord(entry + 12);
                break;
            }
        }
    }
    return 0;
}
} // namespace

std::int32_t ParseXMA_Wave(const std::byte *bytes, std::size_t size, AudioWaveData &wave, bool &wma, bool &xma) {
    if (!bytes)
        return kAudioPointerError;
    wma = false;
    xma = false;
    if (size < 34)
        return kAudioFormatError;
    RiffChunkView riff{};
    std::int32_t result = FindWaveRiff(bytes, size, riff);
    if (result < 0)
        return result;
    const std::byte *scan = riff.data + 4;
    const std::size_t available = size - static_cast<std::size_t>(scan - bytes);
    if (available < 8)
        return kAudioEndOfFile;
    RiffChunkView format{};
    result = FindRiffChunk(scan, riff.size, available, make_shen_name('f', 'm', 't', ' '), format);
    if (result < 0)
        return result;
    if (format.size < 16)
        return kAudioFormatError;
    const std::uint16_t tag = WaveHalfWord(format.data);
    if (tag != 1 && tag != 3) {
        if (format.size < 18)
            return kAudioFormatError;
        const std::uint16_t extension = WaveHalfWord(format.data + 16);
        if (format.size < static_cast<std::uint32_t>(18 + extension))
            return kAudioFormatError;
        if (tag == 2) {
            if (format.size < 50 || extension < 32)
                return kAudioFormatError;
        } else if (tag == 0x161 || tag == 0x162) {
            wma = true;
        } else if (tag == 0x166) {
            if (format.size < 52 || extension < 34)
                return kAudioFormatError;
            xma = true;
        } else if (tag == 0xfffe) {
            if (format.size < 40 || extension < 22)
                return kAudioFormatError;
            constexpr std::uint8_t tail[]{0, 0, 0x10, 0, 0x80, 0, 0, 0xaa, 0, 0x38, 0x9b, 0x71};
            if (std::memcmp(format.data + 28, tail, sizeof(tail)) != 0)
                return kAudioUnsupportedFormat;
            const std::uint32_t subtype = WaveWord(format.data + 24);
            if (subtype == 0x161 || subtype == 0x162)
                wma = true;
            else if (subtype != 1 && subtype != 3)
                return kAudioUnsupportedFormat;
        } else {
            return kAudioUnsupportedFormat;
        }
    }
    RiffChunkView data{};
    result = FindRiffChunk(scan, riff.size, available, SHEN_NAME(data), data);
    if (result == kAudioFormatError || (result >= 0 && !data.size))
        return kAudioInvalidData;
    if (result < 0)
        return result;
    wave.format = format.data;
    wave.audio = data.data;
    wave.audioBytes = data.size;
    return 0;
}

std::int32_t ParseWAV(const std::byte *bytes, std::size_t size, std::uint32_t tag, const std::uint32_t *&values, std::uint32_t &count) {
    if (!bytes)
        return kAudioPointerError;
    if (size < 12)
        return kAudioFormatError;
    values = nullptr;
    count = 0;
    RiffChunkView riff{};
    const std::int32_t result = FindWaveRiff(bytes, size, riff);
    if (result < 0)
        return result;
    const std::byte *scan = riff.data + 4;
    const std::size_t available = size - static_cast<std::size_t>(scan - bytes);
    if (available < 8)
        return kAudioEndOfFile;
    RiffChunkView chunk{};
    const std::int32_t chunkResult = FindRiffChunk(scan, riff.size, available, tag, chunk);
    if (chunkResult == kAudioFormatError)
        return 0;
    if (chunkResult < 0)
        return chunkResult;
    if (chunk.size & 3U)
        return kAudioFormatError;
    values = reinterpret_cast<const std::uint32_t *>(chunk.data);
    count = chunk.size / 4;
    return 0;
}

std::int32_t ProcessWave(const std::byte *bytes, std::size_t size, AudioWaveData &wave) {
    if (!bytes)
        return kAudioInvalidArgument;
    wave = {};
    if (size < 34)
        return kAudioFormatError;
    bool wma{}, xma{};
    std::int32_t result = ParseXMA_Wave(bytes, size, wave, wma, xma);
    if (result < 0)
        return result;
    result = ParseWaveLoop(bytes, size, wave);
    if (result < 0)
        return result;
    if (wma || xma)
        return ParseWAV(bytes, size, wma ? SHEN_NAME(dpds) : SHEN_NAME(seek), wave.packetBytes, wave.packetCount);
    return 0;
}

void SetOutputAudioMatrix(void *playback, std::uint32_t sourceChannels) {
#if defined(SHENMUE_GFX_DXVK_NATIVE)
    host_audio::Voice *const voice = HostVoice(ResolveRawVoice(playback));
    if (sourceChannels == 2) {
        constexpr float matrix[]{1, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 1};
        host_audio::SetOutputMatrix(voice, matrix, 2, 6);
    } else {
        constexpr float matrix[]{0, 0, 1, 0, 0, 0};
        host_audio::SetOutputMatrix(voice, matrix, 1, 6);
    }
#elif defined(_WIN32)
    XA_VoiceContext *const owner = ResolveRawVoice(playback);
    IXAudio2SourceVoice *const voice = owner ? owner->voice : nullptr;
    if (!g_masteringVoice || !voice)
        return;
    if (sourceChannels == 2) {
        constexpr float matrix[]{1, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 1};
        shen_audio_voice_set_matrix(voice, g_masteringVoice, sourceChannels, 6, matrix, 0);
    } else {
        constexpr float matrix[]{0, 0, 1, 0, 0, 0};
        shen_audio_voice_set_matrix(voice, g_masteringVoice, sourceChannels, 6, matrix, 0);
    }
#else
    (void)playback;
    (void)sourceChannels;
#endif
}
void SetOutputMatrixVolumeAndChannels(void *playback, float volume, std::uint32_t sourceChannels) {
#if defined(_WIN32)
    XA_VoiceContext *const owner = ResolveRawVoice(playback);
    IXAudio2SourceVoice *const voice = owner ? owner->voice : nullptr;
    if (g_xaudio && g_masteringVoice && GetXAudioEffectFlagVal() != 1 && g_aicaSubmixVoice && voice) {
        const float matrix[]{volume, volume};
        shen_audio_voice_set_matrix(voice, g_aicaSubmixVoice, sourceChannels, 1, matrix, 0);
    }
#else
    (void)playback;
    (void)volume;
    (void)sourceChannels;
#endif
}

void StopSourceVoiceAndFlush(std::uint32_t physicalId) {
#if defined(SHENMUE_GFX_DXVK_NATIVE)
    host_audio::Stop(HostVoice(ResolveRawVoice(GetRawSoundEffectVoice(physicalId))));
#elif defined(_WIN32)
    XA_VoiceContext *const owner = ResolveRawVoice(GetRawSoundEffectVoice(physicalId));
    if (!g_xaudio || !g_masteringVoice || GetXAudioEffectFlagVal() == 1 || !owner || !owner->voice)
        return;
    shen_audio_source_exit_loop(owner->voice, 0);
    shen_audio_source_stop(owner->voice, 0, 0);
    shen_audio_source_flush(owner->voice);
#else
    (void)physicalId;
#endif
}
void CreateAndStartPlayingSourceVoice(std::uint32_t physicalId, const std::byte *bytes, std::size_t size) {
    AudioWaveData wave{};
    if (ProcessWave(bytes, size, wave) < 0 || !wave.format)
        return;
#if defined(SHENMUE_GFX_DXVK_NATIVE)
    host_audio::Voice *const voice = HostVoice(ResolveRawVoice(GetRawSoundEffectVoice(physicalId)));
    if (voice && host_audio::SubmitWave(voice, wave.format, wave.audio, wave.audioBytes, wave.loopBegin, wave.loopLength, true)) {
        host_audio::SetVolume(voice, 1.0f);
        host_audio::SetFrequencyRatio(voice, 1.0f);
        host_audio::Start(voice);
    }
#elif defined(_WIN32)
    std::lock_guard<std::recursive_mutex> lock(g_audioInitializationMutex);
    XA_VoiceContext *const owner = ResolveRawVoice(GetRawSoundEffectVoice(physicalId));
    if (!g_xaudio || !g_masteringVoice || GetXAudioEffectFlagVal() == 1 || !owner || !owner->voice)
        return;
    const WAVEFORMATEX *const format = static_cast<const WAVEFORMATEX *>(wave.format);
    shen_audio_source_set_sample_rate(owner->voice, format->nSamplesPerSec);
    shen_audio_voice_set_volume(owner->voice, 1.0f, 0);
    shen_audio_source_set_frequency_ratio(owner->voice, 1.0f, 0);
    SetOutputAudioMatrix(GetRawSoundEffectVoice(physicalId), format->nChannels);
    shen_audio_buffer buffer{};
    buffer.audio_bytes = wave.audioBytes;
    buffer.audio_data = reinterpret_cast<const uint8_t *>(wave.audio);
    buffer.play_length = wave.audioBytes / (format->nChannels * format->wBitsPerSample / 8);
    buffer.loop_begin = wave.loopBegin;
    buffer.loop_length = wave.loopLength;
    buffer.loop_count = SHEN_AUDIO_LOOP_INFINITE;
    shen_audio_source_submit(owner->voice, &buffer, nullptr);
    shen_audio_source_start(owner->voice, 0, 0);
#else
    (void)physicalId;
#endif
}
void ProcessWave_Wrapper_0(std::uint32_t physicalId, const std::byte *bytes, std::size_t size) {
    AudioWaveData wave{};
    if (ProcessWave(bytes, size, wave) < 0 || !wave.format)
        return;
#if defined(SHENMUE_GFX_DXVK_NATIVE)
    host_audio::Voice *const voice = HostVoice(ResolveRawVoice(GetRawSoundEffectVoice(physicalId)));
    if (voice && host_audio::SubmitWave(voice, wave.format, wave.audio, wave.audioBytes)) {
        host_audio::SetVolume(voice, 1.0f);
        host_audio::SetFrequencyRatio(voice, 1.0f);
        host_audio::Start(voice);
    }
#elif defined(_WIN32)
    std::lock_guard<std::recursive_mutex> lock(g_audioInitializationMutex);
    XA_VoiceContext *const owner = ResolveRawVoice(GetRawSoundEffectVoice(physicalId));
    if (!g_xaudio || !g_masteringVoice || GetXAudioEffectFlagVal() == 1 || !owner || !owner->voice)
        return;
    const WAVEFORMATEX *const format = static_cast<const WAVEFORMATEX *>(wave.format);
    shen_audio_buffer buffer{};
    buffer.flags = SHEN_AUDIO_END_OF_STREAM;
    buffer.audio_bytes = wave.audioBytes;
    buffer.audio_data = reinterpret_cast<const uint8_t *>(wave.audio);
    StopSourceVoiceAndFlush(physicalId);
    shen_audio_source_set_sample_rate(owner->voice, format->nSamplesPerSec);
    shen_audio_voice_set_volume(owner->voice, 1.0f, 0);
    shen_audio_source_set_frequency_ratio(owner->voice, 1.0f, 0);
    SetOutputAudioMatrix(GetRawSoundEffectVoice(physicalId), format->nChannels);
    SetOutputMatrixVolumeAndChannels(GetRawSoundEffectVoice(physicalId), 0.1f, format->nChannels);
    shen_audio_source_submit(owner->voice, &buffer, nullptr);
    shen_audio_source_start(owner->voice, 0, 0);
#else
    (void)physicalId;
#endif
}

bool Audio_HasMasteringVoice() {
#if defined(SHENMUE_GFX_DXVK_NATIVE)
    return g_hostVoicePoolInitialized && host_audio::IsInitialized();
#elif defined(_WIN32)
    return g_masteringVoice != nullptr;
#else
    return false;
#endif
}

void SetRawSoundEffectEnvelopeCallbacks(void (*stop)(std::uint32_t), bool (*release)(std::uint32_t)) {
    g_stopEnvelope = stop;
    g_releaseEnvelope = release;
}
std::uint32_t RawSoundEffectVoiceId(const void *playback) {
    const std::uintptr_t handle = reinterpret_cast<std::uintptr_t>(playback);
    return handle >= 1 && handle <= kXAudioVoiceCount ? static_cast<std::uint32_t>(handle - 1) : UINT32_MAX;
}
void *GetRawSoundEffectVoice(std::uint32_t physicalId) {
#if defined(SHENMUE_GFX_DXVK_NATIVE)
    return g_hostVoicePoolInitialized && physicalId < kXAudioVoiceCount ? reinterpret_cast<void *>(static_cast<std::uintptr_t>(physicalId + 1)) : nullptr;
#elif defined(_WIN32)
    return g_rawSoundEffectVoices && physicalId < kXAudioVoiceCount ? reinterpret_cast<void *>(static_cast<std::uintptr_t>(physicalId + 1)) : nullptr;
#else
    (void)physicalId;
    return nullptr;
#endif
}
AicaState *GetRawSoundEffectEnvelopeState(std::uint32_t physicalId) {
    XA_VoiceContext *const owner = ResolveRawVoice(GetRawSoundEffectVoice(physicalId));
    return owner ? owner->state : nullptr;
}
bool RawSoundEffectVoiceIsActive(const void *playback) {
    const XA_VoiceContext *const owner = ResolveRawVoice(playback);
    return Audio_HasMasteringVoice() && GetXAudioEffectFlagVal() != 1 && owner && owner->active;
}
bool RawSoundEffectVoiceIsReserved(const void *playback) {
    const XA_VoiceContext *const owner = ResolveRawVoice(playback);
    return owner && owner->reserved;
}
void ReleaseRawSoundEffectReservation(void *playback) {
    XA_VoiceContext *const owner = ResolveRawVoice(playback);
    if (owner)
        owner->reserved = 0;
}

std::uint32_t GetXAudioEffectFlagVal() {
#if defined(SHENMUE_GFX_DXVK_NATIVE)
    return host_audio::IsInitialized() ? 0 : 1;
#elif defined(_WIN32)
    return g_audioEngineCallbacks ? g_audioEngineCallbacks->effectFlag.load(std::memory_order_acquire) : 1;
#else
    return 1;
#endif
}

bool GetAudioDeviceDetails() {
#if defined(SHENMUE_GFX_DXVK_NATIVE)
    return host_audio::Initialize();
#elif defined(_WIN32)
    if (!g_xaudio)
        return false;
    g_audioDeviceCount = 0;
    std::strcpy(g_audioDeviceNames[0].data(), "UIOTGLOFF0"); // @text EN: "Off" | JA: "いいえ"
    IMMDeviceEnumerator *enumerator = nullptr;
    HRESULT result = CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL, IID_PPV_ARGS(&enumerator));
    if (FAILED(result))
        return false;
    IMMDeviceCollection *devices = nullptr;
    result = enumerator->EnumAudioEndpoints(eRender, DEVICE_STATE_ACTIVE, &devices);
    enumerator->Release();
    if (FAILED(result))
        return false;
    UINT count = 0;
    devices->GetCount(&count);
    if (count > 12)
        count = 12;
    for (UINT index = 0; index < count; ++index) {
        IMMDevice *device = nullptr;
        if (FAILED(devices->Item(index, &device)))
            continue;
        LPWSTR id = nullptr;
        if (SUCCEEDED(device->GetId(&id))) {
            std::wcsncpy(g_audioDeviceIds[index].data(), id, g_audioDeviceIds[index].size() - 1);
            CoTaskMemFree(id);
        }
        IPropertyStore *properties = nullptr;
        if (SUCCEEDED(device->OpenPropertyStore(STGM_READ, &properties))) {
            PROPVARIANT name{};
            if (SUCCEEDED(properties->GetValue(PKEY_Device_FriendlyName, &name)) && name.vt == VT_LPWSTR)
                std::wcstombs(g_audioDeviceNames[index + 1].data(), name.pwszVal, 64);
            PropVariantClear(&name);
            properties->Release();
        }
        device->Release();
    }
    devices->Release();
    if (!count)
        return false;
    g_audioDeviceCount = count + 1;
    return true;
#else
    return false;
#endif
}

void StopEngine(std::uint32_t voiceId) {
#if defined(SHENMUE_GFX_DXVK_NATIVE)
    host_audio::Pause(HostVoice(ResolveRawVoice(GetRawSoundEffectVoice(voiceId))), true);
#elif defined(_WIN32)
    XA_VoiceContext *const owner = ResolveRawVoice(GetRawSoundEffectVoice(voiceId));
    if (g_xaudio && g_masteringVoice && !GetXAudioEffectFlagVal() && owner && owner->voice)
        shen_audio_source_stop(owner->voice, 0, 0);
#else
    (void)voiceId;
#endif
}

void ConfigureAndSubmitXAudioBuffer(std::uint32_t voiceId, const RawAudioSubmission &submission) {
#if defined(SHENMUE_GFX_DXVK_NATIVE)
    host_audio::Voice *const voice = HostVoice(ResolveRawVoice(GetRawSoundEffectVoice(voiceId)));
    if (!voice)
        return;
    float ratio = submission.frequencyRatio;
    std::uint32_t rate = 44100;
    while (ratio > 4.0f) {
        ratio *= 0.5f;
        rate *= 2;
    }
    const host_audio::PcmBuffer buffer{.data = submission.audio, .bytes = submission.audioBytes, .sampleRate = rate, .channels = voice->channels,
        .bitsPerSample = voice->bitsPerSample, .loopBegin = submission.loopBegin, .loopLength = submission.loopLength, .looped = submission.loopLength != 0};
    if (host_audio::Submit(voice, buffer)) {
        host_audio::SetVolume(voice, submission.volume * (submission.music ? g_applicationSettings.savedMusicVolume : 1.0f));
        host_audio::SetFrequencyRatio(voice, ratio);
    }
#elif defined(_WIN32)
    XA_VoiceContext *const owner = ResolveRawVoice(GetRawSoundEffectVoice(voiceId));
    if (!g_xaudio || !g_masteringVoice || GetXAudioEffectFlagVal() == 1 || !owner || !owner->voice)
        return;
    shen_audio_buffer buffer{};
    buffer.flags = SHEN_AUDIO_END_OF_STREAM;
    buffer.audio_bytes = submission.audioBytes;
    buffer.audio_data = reinterpret_cast<const uint8_t *>(submission.audio);
    if (submission.loopLength) {
        buffer.loop_begin = submission.loopBegin;
        buffer.loop_length = submission.loopLength;
        buffer.loop_count = SHEN_AUDIO_LOOP_INFINITE;
    }
    const float volume = submission.volume * (submission.music ? g_applicationSettings.savedMusicVolume : 1.0f);
    float ratio = submission.frequencyRatio;
    std::uint32_t rate = 44100;
    while (ratio > 4.0f) {
        ratio *= 0.5f;
        rate *= 2;
    }
    shen_audio_source_flush(owner->voice);
    shen_audio_source_set_sample_rate(owner->voice, rate);
    shen_audio_voice_set_volume(owner->voice, volume, 0);
    shen_audio_source_set_frequency_ratio(owner->voice, ratio, 0);
    shen_audio_source_submit(owner->voice, &buffer, nullptr);
    const std::uint16_t channels = static_cast<const WAVEFORMATEX *>(submission.format)->nChannels;
    SetOutputMatrixVolumeAndChannels(GetRawSoundEffectVoice(voiceId), volume, channels);

#else
    (void)voiceId;
    (void)submission;
#endif
}
void SetLowPassFilterParamsForAudio(std::uint32_t voiceId, float frequency, float oneOverQ) {
    SetRawSoundEffectLowPassFrequency(GetRawSoundEffectVoice(voiceId), frequency, oneOverQ);
}
void StopSourceVoiceAndFlush_0(std::uint32_t voiceId, bool release) {
    StopRawSoundEffectPlayback(GetRawSoundEffectVoice(voiceId), release);
}

void *PrepareRawSoundEffect(const std::byte *samples, std::uint32_t audioBytes, std::uint32_t loopBegin, std::uint32_t loopLength, std::uint16_t channels,
    float volume, float frequencyRatio, std::uint32_t sampleRate, bool reclaimable, std::uint16_t bitsPerSample) {
#if defined(SHENMUE_GFX_DXVK_NATIVE)
    void *const playback = AllocateRawSoundEffectVoice(bitsPerSample, channels, reclaimable);
    XA_VoiceContext *const owner = ResolveRawVoice(playback);
    host_audio::Voice *const voice = HostVoice(owner);
    while (frequencyRatio > 4.0f) {
        sampleRate *= 2;
        frequencyRatio *= 0.5f;
    }
    const host_audio::PcmBuffer buffer{.data = samples, .bytes = audioBytes, .sampleRate = sampleRate, .channels = channels, .bitsPerSample = bitsPerSample,
        .loopBegin = loopBegin, .loopLength = loopLength, .looped = loopLength != 0};
    if (!voice || !host_audio::Submit(voice, buffer)) {
        if (owner) {
            owner->active = 0;
            owner->reserved = 0;
        }
        return nullptr;
    }
    host_audio::SetVolume(voice, volume);
    host_audio::SetFrequencyRatio(voice, frequencyRatio);
    return playback;
#elif defined(_WIN32)
    XA_VoiceContext *const owner = ResolveRawVoice(AllocateRawSoundEffectVoice(bitsPerSample, channels, reclaimable));
    if (!owner)
        return nullptr;
    WAVEFORMATEX format{};
    format.nChannels = channels;
    const RawAudioSubmission submission{.format = &format,
        .audio = samples,
        .audioBytes = audioBytes,
        .loopBegin = loopBegin,
        .loopLength = loopLength,
        .frequencyRatio = frequencyRatio,
        .volume = volume};
    ConfigureAndSubmitXAudioBuffer(owner->slotId, submission);
    if (owner->voice && sampleRate != 44100) {
        while (frequencyRatio > 4.0f) {
            sampleRate *= 2;
            frequencyRatio *= 0.5f;
        }
        shen_audio_source_set_sample_rate(owner->voice, sampleRate);
    }
    return GetRawSoundEffectVoice(owner->slotId);
#else
    (void)samples;
    (void)audioBytes;
    (void)loopBegin;
    (void)loopLength;
    (void)channels;
    (void)volume;
    (void)frequencyRatio;
    (void)sampleRate;
    (void)reclaimable;
    (void)bitsPerSample;
    return nullptr;
#endif
}

void StartRawSoundEffectPlayback(void *playback) {
#if defined(SHENMUE_GFX_DXVK_NATIVE)
    host_audio::Start(HostVoice(ResolveRawVoice(playback)));
#elif defined(_WIN32)
    XA_VoiceContext *const owner = ResolveRawVoice(playback);
    if (g_xaudio && g_masteringVoice && GetXAudioEffectFlagVal() != 1 && owner && owner->voice)
        shen_audio_source_start(owner->voice, 0, 0);
#else
    (void)playback;
#endif
}
void *StartRawSoundEffect(const std::byte *samples, std::uint32_t audioBytes, std::uint32_t loopBegin, std::uint32_t loopLength, std::uint16_t channels,
    float volume, float frequencyRatio, std::uint32_t sampleRate, bool routeThroughAica) {
    void *const voice = PrepareRawSoundEffect(samples, audioBytes, loopBegin, loopLength, channels, volume, frequencyRatio, sampleRate, routeThroughAica);
    StartRawSoundEffectPlayback(voice);
    return voice;
}

void *AllocateRawSoundEffectVoice(std::uint16_t bitsPerSample, std::uint16_t channels, bool reclaimable) {
#if defined(SHENMUE_GFX_DXVK_NATIVE)
    if (!InitializeXAudio() || !channels || channels > 2 || (bitsPerSample != 8 && bitsPerSample != 16))
        return nullptr;
    for (std::uint32_t attempt = 0; attempt < kXAudioVoiceCount; ++attempt) {
        g_hostRawIndex = (g_hostRawIndex + 1U) % kXAudioVoiceCount;
        XA_VoiceContext *const owner = ResolveRawVoice(GetRawSoundEffectVoice(g_hostRawIndex));
        if (!owner || owner->active || owner->reserved || host_audio::HasBuffer(HostVoice(owner)))
            continue;
        host_audio::DestroyVoice(HostVoice(owner));
        owner->voice = host_audio::CreateVoice(channels, bitsPerSample);
        if (!owner->voice)
            return nullptr;
        owner->active = 1;
        owner->reserved = !reclaimable;
        return GetRawSoundEffectVoice(owner->slotId);
    }
    return nullptr;
#elif defined(_WIN32)
    if (!InitializeXAudio() || !g_masteringVoice || !g_rawSoundEffectVoices)
        return nullptr;
    std::lock_guard<std::recursive_mutex> lock(g_audioInitializationMutex);
    XA_VoiceContext *owner = nullptr;
    for (std::uint32_t attempt = 0; attempt < kXAudioVoiceCount && !owner; ++attempt) {
        g_nextRawSoundEffectVoice = (g_nextRawSoundEffectVoice + 1U) % static_cast<std::uint32_t>(kXAudioVoiceCount);
        XA_VoiceContext &candidate = g_rawSoundEffectVoices[g_nextRawSoundEffectVoice];
        if (candidate.active || candidate.reserved)
            continue;
        if (candidate.voice) {
            shen_audio_voice_state state{};
            shen_audio_source_get_state(candidate.voice, &state, SHEN_AUDIO_NO_SAMPLES_PLAYED);
            if (state.buffers_queued != 0)
                continue;
        }
        owner = &candidate;
    }
    if (!owner)
        return nullptr;
    owner->active = true;
    owner->reserved = !reclaimable;
    if (owner->voice)
        shen_audio_voice_destroy(owner->voice);

    Routing(owner) = {};

    WAVEFORMATEX format{};
    format.wFormatTag = WAVE_FORMAT_PCM;
    format.nChannels = channels;
    format.nSamplesPerSec = 48000;
    format.wBitsPerSample = bitsPerSample;
    format.nBlockAlign = static_cast<WORD>(channels * bitsPerSample / 8);
    format.nAvgBytesPerSec = format.nSamplesPerSec * format.nBlockAlign;
    std::array<XAUDIO2_SEND_DESCRIPTOR, 2> sendDescriptors{{{XAUDIO2_SEND_USEFILTER, g_masteringVoice}, {XAUDIO2_SEND_USEFILTER, g_aicaSubmixVoice}}};
    const XAUDIO2_VOICE_SENDS sends{.SendCount = static_cast<UINT32>(sendDescriptors.size()), .pSends = sendDescriptors.data()};
    g_xaudio->CreateSourceVoice(&owner->voice, &format, XAUDIO2_VOICE_USEFILTER, 4.0f, owner, &sends, nullptr);
    Routing(owner).channels = channels;

    Routing(owner).dryOutputVoice = g_masteringVoice;
    Routing(owner).dryOutputChannels = 6;
    Routing(owner).reverbOutputVoice = g_aicaSubmixVoice;
    Routing(owner).reverbOutputChannels = 1;
    return GetRawSoundEffectVoice(owner->slotId);
#else
    static_cast<void>(bitsPerSample);
    static_cast<void>(channels);
    static_cast<void>(reclaimable);
    return nullptr;
#endif
}

void StartRawSoundEffectVoice(void *playback) {
    XA_VoiceContext *const owner = ResolveRawVoice(playback);
#if defined(SHENMUE_GFX_DXVK_NATIVE)
    host_audio::SetSampleRate(HostVoice(owner), 48000);
    host_audio::SetVolume(HostVoice(owner), 1.0f);
    host_audio::Start(HostVoice(owner));
#elif defined(_WIN32)
    std::lock_guard lock(g_audioInitializationMutex);
    if (!g_xaudio || !g_masteringVoice || GetXAudioEffectFlagVal() == 1 || !owner || !owner->voice)
        return;
    shen_audio_source_set_sample_rate(owner->voice, 48000);

    shen_audio_voice_set_volume(owner->voice, 1.0f, 0);

    SetOutputAudioMatrix(playback, Routing(owner).channels);
    shen_audio_source_start(owner->voice, 0, 0);
#else
    static_cast<void>(owner);
#endif
}

void SubmitRawSoundEffectBuffer(void *playback, const std::byte *samples, std::uint32_t audioBytes, std::uint32_t playLength) {
    XA_VoiceContext *const owner = ResolveRawVoice(playback);
#if defined(SHENMUE_GFX_DXVK_NATIVE)
    host_audio::Voice *const voice = HostVoice(owner);
    if (voice) {
        const host_audio::PcmBuffer buffer{.data = samples, .bytes = audioBytes, .sampleRate = voice->sampleRate, .channels = voice->channels,
            .bitsPerSample = voice->bitsPerSample, .playLength = playLength, .append = true};
        if (host_audio::Submit(voice, buffer))
            host_audio::Start(voice);
    }
#elif defined(_WIN32)
    std::lock_guard lock(g_audioInitializationMutex);
    if (!g_xaudio || !g_masteringVoice || GetXAudioEffectFlagVal() == 1 || !owner || !owner->voice)
        return;
    shen_audio_buffer buffer{};
    buffer.audio_bytes = audioBytes;
    buffer.audio_data = reinterpret_cast<const uint8_t *>(samples);
    buffer.play_length = playLength;
    shen_audio_source_submit(owner->voice, &buffer, nullptr);
#else
    static_cast<void>(owner);
    static_cast<void>(samples);
    static_cast<void>(audioBytes);
    static_cast<void>(playLength);
#endif
}

bool RawSoundEffectIsPlaying(const void *playback) {
    const XA_VoiceContext *const owner = ResolveRawVoice(playback);
#if defined(SHENMUE_GFX_DXVK_NATIVE)
    return host_audio::HasBuffer(HostVoice(owner));
#elif defined(_WIN32)
    if (!owner || !owner->voice)
        return false;
    shen_audio_voice_state state{};
    shen_audio_source_get_state(owner->voice, &state, SHEN_AUDIO_NO_SAMPLES_PLAYED);
    return state.buffers_queued != 0;
#else
    static_cast<void>(owner);
    return false;
#endif
}

void SetRawSoundEffectVolume(void *playback, float volume) {
    XA_VoiceContext *const owner = ResolveRawVoice(playback);
#if defined(SHENMUE_GFX_DXVK_NATIVE)
    host_audio::SetVolume(HostVoice(owner), volume);
#elif defined(_WIN32)
    if (g_xaudio && g_masteringVoice && GetXAudioEffectFlagVal() == 0 && owner && owner->voice) {

        shen_audio_voice_set_volume(owner->voice, volume, 0);
    }
#else
    static_cast<void>(owner);
    static_cast<void>(volume);
#endif
}
void SetRawSoundEffectFrequencyRatio(void *playback, float frequencyRatio) {
    XA_VoiceContext *const owner = ResolveRawVoice(playback);
#if defined(SHENMUE_GFX_DXVK_NATIVE)
    host_audio::SetFrequencyRatio(HostVoice(owner), frequencyRatio);
#elif defined(_WIN32)
    if (g_xaudio && g_masteringVoice && GetXAudioEffectFlagVal() != 1 && owner && owner->voice)
        shen_audio_source_set_frequency_ratio(owner->voice, frequencyRatio, 0);
#else
    static_cast<void>(owner);
    static_cast<void>(frequencyRatio);
#endif
}
bool SetRawSoundEffectLowPassFrequency(void *playback, float normalizedFrequency, float oneOverQ) {
    XA_VoiceContext *const owner = ResolveRawVoice(playback);
#if defined(SHENMUE_GFX_DXVK_NATIVE)
    return !g_audioFilterBypass && host_audio::SetLowPass(HostVoice(owner), normalizedFrequency, oneOverQ);
#elif defined(_WIN32)
    if (g_audioFilterBypass || !g_xaudio || !g_masteringVoice || GetXAudioEffectFlagVal() == 1 || !owner || !owner->voice)
        return false;
    shen_audio_filter filter{};
    filter.type = SHEN_AUDIO_LOW_PASS;
    filter.frequency = std::fmin(1.0f, normalizedFrequency);
    filter.one_over_q = std::fmin(1.5f, oneOverQ);
    return SUCCEEDED(shen_audio_voice_set_filter(owner->voice, &filter, 0));
#else
    static_cast<void>(owner);
    static_cast<void>(normalizedFrequency);
    static_cast<void>(oneOverQ);
    return false;
#endif
}

bool SetRawSoundEffectOutputMatrix(void *playback, const float *levelMatrix, std::uint32_t sourceChannels, std::uint32_t destinationChannels) {
    XA_VoiceContext *const owner = ResolveRawVoice(playback);
#if defined(SHENMUE_GFX_DXVK_NATIVE)
    return host_audio::SetOutputMatrix(HostVoice(owner), levelMatrix, sourceChannels, destinationChannels);
#elif defined(_WIN32)
    if (!g_xaudio || !g_masteringVoice || GetXAudioEffectFlagVal() == 1 || !owner || !owner->voice || !levelMatrix ||
        sourceChannels != Routing(owner).channels) {
        return false;
    }
    IXAudio2Voice *outputVoice = nullptr;
    if (destinationChannels == Routing(owner).dryOutputChannels) {
        outputVoice = Routing(owner).dryOutputVoice;
    } else if (destinationChannels == Routing(owner).reverbOutputChannels) {
        outputVoice = Routing(owner).reverbOutputVoice;
    }
    if (!outputVoice)
        return false;
    if (destinationChannels == 1) {
        std::array<float, 2> repeated{};
        repeated.fill(levelMatrix[0]);
        return SUCCEEDED(shen_audio_voice_set_matrix(owner->voice, outputVoice, sourceChannels, 1, repeated.data(), 0));
    }
    return SUCCEEDED(shen_audio_voice_set_matrix(owner->voice, outputVoice, sourceChannels, destinationChannels, levelMatrix, 0));
#else
    static_cast<void>(owner);
    static_cast<void>(levelMatrix);
    static_cast<void>(sourceChannels);
    static_cast<void>(destinationChannels);
    return false;
#endif
}
void StopRawSoundEffectPlayback(void *playback, bool release) {
    XA_VoiceContext *const owner = ResolveRawVoice(playback);
#if defined(SHENMUE_GFX_DXVK_NATIVE)
    if (!owner)
        return;
    if (release && g_releaseEnvelope && g_releaseEnvelope(owner->slotId))
        return;
    host_audio::Stop(HostVoice(owner));
    owner->reserved = 0;
#elif defined(_WIN32)
    if (!owner || !g_xaudio || !g_masteringVoice || GetXAudioEffectFlagVal() == 1 || !owner->active)
        return;
    if (release && g_releaseEnvelope && g_releaseEnvelope(owner->slotId))
        return;
    if (RawSoundEffectIsPlaying(playback)) {
        shen_audio_source_exit_loop(owner->voice, 0);
        shen_audio_source_stop(owner->voice, SHEN_AUDIO_PLAY_TAILS, 0);
        shen_audio_source_flush(owner->voice);
    }
    owner->reserved = false;
#else
    (void)owner;
    (void)release;
#endif
}

void SetRawSoundEffectPaused(void *playback, bool paused) {
    XA_VoiceContext *const owner = ResolveRawVoice(playback);
#if defined(SHENMUE_GFX_DXVK_NATIVE)
    host_audio::Pause(HostVoice(owner), paused);
#elif defined(_WIN32)
    if (paused && g_xaudio && g_masteringVoice && GetXAudioEffectFlagVal() != 1 && owner && owner->voice)
        shen_audio_source_stop(owner->voice, 0, 0);
#else
    static_cast<void>(owner);
    static_cast<void>(paused);
#endif
}

void StopRawSoundEffect(void *&playback) {
    StopRawSoundEffectPlayback(playback);
    playback = nullptr;
}

void EnvelopeGenerator_StopAndReset() {
#if defined(SHENMUE_GFX_DXVK_NATIVE)
    for (XA_VoiceContext &owner : g_hostRawVoices) {
        if (owner.state && owner.state->phase) {
            owner.state->phase = 0;
            if (g_stopEnvelope)
                g_stopEnvelope(owner.state->voiceId);
        }
        host_audio::DestroyVoice(HostVoice(&owner));
        delete owner.state;
        owner = {};
    }
    g_hostVoicePoolInitialized = false;
#elif defined(_WIN32)
    if (g_xaudio) {
        if (g_rawSoundEffectVoices) {
            std::unique_ptr<XA_VoiceContext[]> contexts;
            contexts.swap(g_rawSoundEffectVoices);
            for (std::uint32_t i = 0; i < kXAudioVoiceCount; ++i) {
                XA_VoiceContext &owner = contexts[i];
                if (owner.state && owner.state->phase) {
                    d3t::debugLog("** EnvelopeGenerator::StopAndReset **");
                    d3t::debugLog("Off %d", owner.state->uid);
                    owner.state->phase = 0;
                    if (g_stopEnvelope)
                        g_stopEnvelope(owner.state->voiceId);
                }
                if (owner.voice) {
                    shen_audio_voice_destroy(owner.voice);
                    owner.voice = nullptr;
                }
                delete owner.state;
                owner.state = nullptr;
                owner.active = 0;
            }
            contexts.reset();
        }
        g_xaudio->UnregisterForCallbacks(g_audioEngineCallbacks.get());
        for (IXAudio2SourceVoice *&voice : g_dialogueVoices) {
            if (voice)
                shen_audio_voice_destroy(voice);
            voice = nullptr;
        }
        g_audioEngineCallbacks.reset();
        if (g_aicaSubmixVoice)
            shen_audio_voice_destroy(g_aicaSubmixVoice);
        if (g_masteringVoice)
            shen_audio_voice_destroy(g_masteringVoice);
        g_xaudio->Release();
    }
    g_aicaSubmixVoice = nullptr;
    g_masteringVoice = nullptr;
    g_xaudio = nullptr;
    g_voiceRouting = {};
#endif
}

void ShutdownXAudio() {
#if defined(SHENMUE_GFX_DXVK_NATIVE)
    EnvelopeGenerator_StopAndReset();
#elif defined(_WIN32)
    std::lock_guard<std::recursive_mutex> lock(g_audioInitializationMutex);
    EnvelopeGenerator_StopAndReset();
    if (g_aicaReverbEffect)
        g_aicaReverbEffect->Release();
    g_aicaReverbEffect = nullptr;
    if (g_masteringLimiterEffect)
        g_masteringLimiterEffect->Release();
    g_masteringLimiterEffect = nullptr;
    if (g_audioComInitialized)
        CoUninitialize();
    g_audioComInitialized = false;
    g_audioDeviceSelected = false;
#endif
    ReleaseEncodedAudioBuffers();
}

namespace {
std::int32_t g_aicaDebugLogEnabled = 0;
}
namespace d3t {
void debugLog(const char *format, ...) {
    std::va_list arguments;
    va_start(arguments, format);
    if (g_aicaDebugLogEnabled != 0) {
        char buffer[1024];
        std::vsprintf(buffer, format, arguments);
    }
    va_end(arguments);
}
} // namespace d3t

} // namespace shenmue::s1

namespace shenmue::s2 {
#if defined(SHENMUE_GFX_DXVK_NATIVE)
namespace host_audio = platform::audio;
#endif

void SubmitArcadePcmVoice(std::uint32_t voiceId, std::uint32_t channels, std::uint32_t sampleRate, const std::byte *data, std::uint32_t size,
    std::uint32_t begin, std::uint32_t end, bool looped) {
#if defined(SHENMUE_GFX_DXVK_NATIVE)
    host_audio::Voice *const voice = s1::HostVoice(s1::ResolveRawVoice(s1::GetRawSoundEffectVoice(voiceId)));
    if (!voice || channels != voice->channels)
        return;
    const host_audio::PcmBuffer buffer{.data = data, .bytes = size, .sampleRate = sampleRate, .channels = voice->channels, .bitsPerSample = voice->bitsPerSample,
        .playBegin = begin, .playLength = end - begin, .loopBegin = begin, .loopLength = end - begin, .looped = looped};
    if (!host_audio::Submit(voice, buffer))
        return;
    host_audio::SetVolume(voice, 1.0f);
    host_audio::SetFrequencyRatio(voice, 1.0f);
    s1::SetOutputAudioMatrix(s1::GetRawSoundEffectVoice(voiceId), channels);
    host_audio::Start(voice);
#elif defined(_WIN32)
    std::lock_guard lock(s1::g_audioInitializationMutex);
    s1::XA_VoiceContext *const owner = s1::ResolveRawVoice(s1::GetRawSoundEffectVoice(voiceId));
    IXAudio2SourceVoice *const voice = owner ? owner->voice : nullptr;
    if (!s1::g_xaudio || !s1::g_masteringVoice || s1::GetXAudioEffectFlagVal() == 1 || !voice)
        return;
    shen_audio_buffer buffer{};
    buffer.audio_bytes = size;
    buffer.audio_data = reinterpret_cast<const uint8_t *>(data);
    buffer.play_begin = begin;
    buffer.play_length = end - begin;
    if (looped) {
        buffer.loop_begin = begin;
        buffer.loop_length = end - begin;
        buffer.loop_count = 255;
    }
    shen_audio_source_exit_loop(voice, 0);
    shen_audio_source_stop(voice, 0, 0);
    shen_audio_source_flush(voice);
    shen_audio_source_set_sample_rate(voice, sampleRate);
    shen_audio_voice_set_volume(voice, 1.0f, 0);
    shen_audio_source_set_frequency_ratio(voice, 1.0f, 0);
    s1::SetOutputAudioMatrix(s1::GetRawSoundEffectVoice(voiceId), channels);
    shen_audio_source_submit(voice, &buffer, nullptr);
    shen_audio_source_start(voice, 0, 0);
#else
    static_cast<void>(voiceId);
    static_cast<void>(channels);
    static_cast<void>(sampleRate);
    static_cast<void>(data);
    static_cast<void>(size);
    static_cast<void>(begin);
    static_cast<void>(end);
    static_cast<void>(looped);
#endif
}

void GetArcadePcmVoiceOutputMatrix(std::uint32_t voiceId, float *matrix) {
#if defined(SHENMUE_GFX_DXVK_NATIVE)
    host_audio::GetOutputMatrix(s1::HostVoice(s1::ResolveRawVoice(s1::GetRawSoundEffectVoice(voiceId))), matrix, 1, 6);
#elif defined(_WIN32)
    s1::XA_VoiceContext *const owner = s1::ResolveRawVoice(s1::GetRawSoundEffectVoice(voiceId));
    if (!s1::g_xaudio || !s1::g_masteringVoice || s1::GetXAudioEffectFlagVal() == 1 || !owner || !owner->voice)
        return;
    owner->voice->GetOutputMatrix(s1::g_masteringVoice, 1, 6, matrix);
#else
    static_cast<void>(voiceId);
    static_cast<void>(matrix);
#endif
}

} // namespace shenmue::s2
