#pragma once
#include <FAudioFX.h>

typedef FAudioFXReverbParameters9 XAUDIO2FX_REVERB_PARAMETERS;
typedef FAudioFXReverbI3DL2Parameters XAUDIO2FX_REVERB_I3DL2_PARAMETERS;
#define XAUDIO2FX_I3DL2_PRESET_DEFAULT FAUDIOFX_I3DL2_PRESET_DEFAULT

inline void ReverbConvertI3DL2ToNative(const FAudioFXReverbI3DL2Parameters *source, FAudioFXReverbParameters9 *native, int32_t sevenDotOne = 1) {
    ReverbConvertI3DL2ToNative9(source, native, sevenDotOne);
}
