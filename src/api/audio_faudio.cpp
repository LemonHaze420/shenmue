#include "api/audio.h"

#include <FAudio.h>

static_assert(SHEN_AUDIO_END_OF_STREAM == FAUDIO_END_OF_STREAM);
static_assert(SHEN_AUDIO_NO_SAMPLES_PLAYED == FAUDIO_VOICE_NOSAMPLESPLAYED);
static_assert(SHEN_AUDIO_PLAY_TAILS == FAUDIO_PLAY_TAILS);
static_assert(SHEN_AUDIO_LOOP_INFINITE == FAUDIO_LOOP_INFINITE);

namespace {
int32_t Result(uint32_t result) {
    return result ? static_cast<int32_t>(0x80004005U) : 0;
}
}

extern "C" {

void shen_audio_voice_destroy(void *voice) {
    FAudioVoice_DestroyVoice(static_cast<FAudioVoice *>(voice));
}

void shen_audio_voice_get_details(void *voice, shen_audio_voice_details *details) {
    FAudioVoiceDetails native{};
    FAudioVoice_GetVoiceDetails(static_cast<FAudioVoice *>(voice), &native);
    details->creation_flags = native.CreationFlags;
    details->active_flags = native.ActiveFlags;
    details->input_channels = native.InputChannels;
    details->input_sample_rate = native.InputSampleRate;
}

void shen_audio_voice_get_volume(void *voice, float *volume) {
    FAudioVoice_GetVolume(static_cast<FAudioVoice *>(voice), volume);
}

int32_t shen_audio_voice_set_volume(void *voice, float volume, uint32_t operation_set) {
    return Result(FAudioVoice_SetVolume(static_cast<FAudioVoice *>(voice), volume, operation_set));
}

int32_t shen_audio_voice_set_matrix(
    void *voice, void *output, uint32_t source_channels, uint32_t output_channels, const float *matrix, uint32_t operation_set) {
    return Result(FAudioVoice_SetOutputMatrix(static_cast<FAudioVoice *>(voice), static_cast<FAudioVoice *>(output), source_channels, output_channels,
        matrix, operation_set));
}

int32_t shen_audio_voice_set_filter(void *voice, const shen_audio_filter *filter, uint32_t operation_set) {
    const FAudioFilterParameters native{static_cast<FAudioFilterType>(filter->type), filter->frequency, filter->one_over_q};
    return Result(FAudioVoice_SetFilterParameters(static_cast<FAudioVoice *>(voice), &native, operation_set));
}

int32_t shen_audio_source_start(void *voice, uint32_t flags, uint32_t operation_set) {
    return Result(FAudioSourceVoice_Start(static_cast<FAudioSourceVoice *>(voice), flags, operation_set));
}

int32_t shen_audio_source_stop(void *voice, uint32_t flags, uint32_t operation_set) {
    return Result(FAudioSourceVoice_Stop(static_cast<FAudioSourceVoice *>(voice), flags, operation_set));
}

int32_t shen_audio_source_flush(void *voice) {
    return Result(FAudioSourceVoice_FlushSourceBuffers(static_cast<FAudioSourceVoice *>(voice)));
}

int32_t shen_audio_source_exit_loop(void *voice, uint32_t operation_set) {
    return Result(FAudioSourceVoice_ExitLoop(static_cast<FAudioSourceVoice *>(voice), operation_set));
}

int32_t shen_audio_source_set_sample_rate(void *voice, uint32_t sample_rate) {
    return Result(FAudioSourceVoice_SetSourceSampleRate(static_cast<FAudioSourceVoice *>(voice), sample_rate));
}

int32_t shen_audio_source_set_frequency_ratio(void *voice, float ratio, uint32_t operation_set) {
    return Result(FAudioSourceVoice_SetFrequencyRatio(static_cast<FAudioSourceVoice *>(voice), ratio, operation_set));
}

int32_t shen_audio_source_submit(void *voice, const shen_audio_buffer *buffer, const shen_audio_wma_buffer *packets) {
    const FAudioBuffer native{buffer->flags, buffer->audio_bytes, buffer->audio_data, buffer->play_begin, buffer->play_length, buffer->loop_begin,
        buffer->loop_length, buffer->loop_count, buffer->context};
    FAudioBufferWMA native_packets{};
    if (packets) {
        native_packets.pDecodedPacketCumulativeBytes = packets->decoded_packet_bytes;
        native_packets.PacketCount = packets->packet_count;
    }
    return Result(FAudioSourceVoice_SubmitSourceBuffer(static_cast<FAudioSourceVoice *>(voice), &native, packets ? &native_packets : nullptr));
}

void shen_audio_source_get_state(void *voice, shen_audio_voice_state *state, uint32_t flags) {
    FAudioVoiceState native{};
    FAudioSourceVoice_GetState(static_cast<FAudioSourceVoice *>(voice), &native, flags);
    state->buffer_context = native.pCurrentBufferContext;
    state->buffers_queued = native.BuffersQueued;
    state->samples_played = native.SamplesPlayed;
}
}
