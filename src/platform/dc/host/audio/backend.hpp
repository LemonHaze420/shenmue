#pragma once

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif
#if SHENMUE_DC_HOST_AICA
int32_t dc_host_aica_start_driver(uint32_t ramBytes);
int32_t dc_host_aica_dispatch(uint32_t command);
int32_t dc_host_aica_complete_transfer(uint32_t bank, const uint32_t *data, uint32_t bankBytes);
int32_t dc_host_aica_consume_event(void);
#endif
int32_t dc_host_aica_initialize(const uint32_t *, uint32_t);
void dc_host_aica_load_stream_levels(const uint32_t *driver);
float dc_host_adx_gain(int32_t volume, int headerLevel);
float dc_host_aica_send_gain(unsigned level);
void dc_host_aica_pan(float *matrix, unsigned channels, unsigned pan, float gain);
void dc_host_adx_set_master_gain(float gain);
int32_t dc_host_aica_main_command(uint32_t);
int32_t dc_host_aica_load_bank(const void *, uint32_t, uint32_t, uint32_t);
int32_t dc_host_aica_replace_bank(const void *, uint32_t, uint32_t, uint32_t);
int32_t dc_host_aica_unload_bank(uint32_t);
int32_t dc_host_aica_query_bank(uint32_t, uint32_t);
int32_t dc_host_aica_query_playback(uint32_t);
int32_t dc_host_aica_finish(void);
int32_t dc_host_aica_begin_bank_stream(uint32_t, uint32_t, uint32_t);
int32_t dc_host_aica_write_bank_stream(const void *, uint32_t);
int32_t dc_host_aica_stream_attach(unsigned, const void *, const void *, unsigned);
int32_t dc_host_aica_stream_configure(unsigned, const void *);
int32_t dc_host_aica_stream_play(unsigned);
int32_t dc_host_aica_stream_stop(unsigned);
unsigned dc_host_aica_stream_position(unsigned);
void *dc_host_aica_ram(void);
int32_t dc_host_aica_stream_command(uint32_t command);
#ifdef __cplusplus
}
#endif
