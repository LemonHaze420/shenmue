#pragma once
#if defined(SHENMUE_GFX_OPENGL)
#include "audio_types.hpp"
#else
#include <windows.h>
#endif
#include <FAudio.h>
#include <FAudioFX.h>
#include <FAPO.h>

#define XAUDIO2_DEFAULT_PROCESSOR FAUDIO_DEFAULT_PROCESSOR
#define XAUDIO2_DEFAULT_FREQ_RATIO FAUDIO_DEFAULT_FREQ_RATIO
#define XAUDIO2_VOICE_USEFILTER FAUDIO_VOICE_USEFILTER
#define WAVE_FORMAT_PCM FAUDIO_FORMAT_PCM

typedef FAudioWaveFormatEx WAVEFORMATEX;

struct IXAudio2Voice;
struct XAUDIO2_SEND_DESCRIPTOR {
    UINT32 Flags;
    IXAudio2Voice *pOutputVoice;
};
struct XAUDIO2_VOICE_SENDS {
    UINT32 SendCount;
    XAUDIO2_SEND_DESCRIPTOR *pSends;
};
struct XAUDIO2_EFFECT_DESCRIPTOR {
    IUnknown *pEffect;
    BOOL InitialState;
    UINT32 OutputChannels;
};
struct XAUDIO2_EFFECT_CHAIN {
    UINT32 EffectCount;
    const XAUDIO2_EFFECT_DESCRIPTOR *pEffectDescriptors;
};

struct HostFAudioEffect : IUnknown {
    FAPO *effect;
    ULONG references = 1;
    explicit HostFAudioEffect(FAPO *value) : effect(value) {
    }
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID, void **object) override {
        *object = nullptr;
        return E_NOINTERFACE;
    }
    ULONG STDMETHODCALLTYPE AddRef() override {
        return ++references;
    }
    ULONG STDMETHODCALLTYPE Release() override {
        const ULONG remaining = --references;
        if (!remaining) {
            effect->Release(effect);
            delete this;
        }
        return remaining;
    }
};

inline HRESULT XAudio2CreateReverb(IUnknown **effect) {
    FAPO *native = nullptr;
    *effect = nullptr;
    if (FAudioCreateReverb9(&native, 0))
        return E_FAIL;
    *effect = new HostFAudioEffect(native);
    return S_OK;
}

struct HostFAudioRouting {
    FAudioSendDescriptor sends[8];
    FAudioVoiceSends voiceSends;
    FAudioEffectDescriptor effects[4];
    FAudioEffectChain chain;
    const FAudioVoiceSends *Sends(const XAUDIO2_VOICE_SENDS *source) {
        if (!source)
            return nullptr;
        for (UINT32 index = 0; index < source->SendCount && index < 8; ++index)
            sends[index] = {source->pSends[index].Flags, reinterpret_cast<FAudioVoice *>(source->pSends[index].pOutputVoice)};
        voiceSends = {source->SendCount, sends};
        return &voiceSends;
    }
    const FAudioEffectChain *Effects(const XAUDIO2_EFFECT_CHAIN *source) {
        if (!source)
            return nullptr;
        for (UINT32 index = 0; index < source->EffectCount && index < 4; ++index) {
            const XAUDIO2_EFFECT_DESCRIPTOR &item = source->pEffectDescriptors[index];
            effects[index] = {static_cast<HostFAudioEffect *>(item.pEffect)->effect, static_cast<int32_t>(item.InitialState), item.OutputChannels};
        }
        chain = {source->EffectCount, effects};
        return &chain;
    }
};

struct IXAudio2Voice {
    void DestroyVoice() {
        FAudioVoice_DestroyVoice(reinterpret_cast<FAudioVoice *>(this));
    }
    HRESULT SetEffectParameters(UINT32 index, const void *parameters, UINT32 bytes, UINT32 operationSet = 0) {
        return FAudioVoice_SetEffectParameters(reinterpret_cast<FAudioVoice *>(this), index, parameters, bytes, operationSet) ? E_FAIL : S_OK;
    }
};
struct IXAudio2SourceVoice : IXAudio2Voice {};
struct IXAudio2SubmixVoice : IXAudio2Voice {};
struct IXAudio2MasteringVoice : IXAudio2Voice {};

struct IXAudio2EngineCallback {
    virtual void STDMETHODCALLTYPE OnProcessingPassStart() noexcept = 0;
    virtual void STDMETHODCALLTYPE OnProcessingPassEnd() noexcept = 0;
    virtual void STDMETHODCALLTYPE OnCriticalError(HRESULT error) noexcept = 0;
};

struct HostFAudioEngineCallback : FAudioEngineCallback {
    IXAudio2EngineCallback *target;
};

struct IXAudio2 {
    FAudio *Native() {
        return reinterpret_cast<FAudio *>(this);
    }
    HRESULT RegisterForCallbacks(IXAudio2EngineCallback *callback) {
        HostFAudioEngineCallback *const adapter = new HostFAudioEngineCallback{};
        adapter->target = callback;
        adapter->OnCriticalError = [](FAudioEngineCallback *self, uint32_t error) {
            static_cast<HostFAudioEngineCallback *>(self)->target->OnCriticalError(static_cast<HRESULT>(error));
        };
        adapter->OnProcessingPassEnd = [](FAudioEngineCallback *self) {
            static_cast<HostFAudioEngineCallback *>(self)->target->OnProcessingPassEnd();
        };
        adapter->OnProcessingPassStart = [](FAudioEngineCallback *self) {
            static_cast<HostFAudioEngineCallback *>(self)->target->OnProcessingPassStart();
        };
        Adapter() = adapter;
        return FAudio_RegisterForCallbacks(Native(), adapter) ? E_FAIL : S_OK;
    }
    void UnregisterForCallbacks(IXAudio2EngineCallback *) {
        if (Adapter()) {
            FAudio_UnregisterForCallbacks(Native(), Adapter());
            delete Adapter();
            Adapter() = nullptr;
        }
    }
    static HostFAudioEngineCallback *&Adapter() {
        static HostFAudioEngineCallback *adapter;
        return adapter;
    }
    ULONG Release() {
        return FAudio_Release(Native());
    }
    HRESULT CreateMasteringVoice(IXAudio2MasteringVoice **voice, UINT32 channels, UINT32 rate) {
        return FAudio_CreateMasteringVoice(Native(), reinterpret_cast<FAudioMasteringVoice **>(voice), channels, rate, 0, 0, nullptr) ? E_FAIL : S_OK;
    }
    HRESULT CreateSubmixVoice(IXAudio2SubmixVoice **voice, UINT32 channels, UINT32 rate, UINT32 flags, UINT32 stage,
        const XAUDIO2_VOICE_SENDS *sends = nullptr, const XAUDIO2_EFFECT_CHAIN *chain = nullptr) {
        HostFAudioRouting routing;
        return FAudio_CreateSubmixVoice(Native(), reinterpret_cast<FAudioSubmixVoice **>(voice), channels, rate, flags, stage, routing.Sends(sends),
            routing.Effects(chain)) ? E_FAIL : S_OK;
    }
    HRESULT CreateSourceVoice(IXAudio2SourceVoice **voice, const WAVEFORMATEX *format, UINT32 flags = 0, float ratio = XAUDIO2_DEFAULT_FREQ_RATIO,
        void *callback = nullptr, const XAUDIO2_VOICE_SENDS *sends = nullptr, const XAUDIO2_EFFECT_CHAIN *chain = nullptr) {
        HostFAudioRouting routing;
        return FAudio_CreateSourceVoice(Native(), reinterpret_cast<FAudioSourceVoice **>(voice), format, flags, ratio,
            static_cast<FAudioVoiceCallback *>(callback), routing.Sends(sends), routing.Effects(chain)) ? E_FAIL : S_OK;
    }
};

inline HRESULT XAudio2Create(IXAudio2 **engine, UINT32 flags, FAudioProcessor processor) {
    return FAudioCreate(reinterpret_cast<FAudio **>(engine), flags, processor) ? E_FAIL : S_OK;
}
