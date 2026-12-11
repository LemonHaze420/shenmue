#pragma once

#include <cstdint>

extern "C" {
std::int32_t dc_host_aica_initialize(const std::uint32_t *, std::uint32_t);
std::int32_t dc_host_aica_main_command(std::uint32_t);
std::int32_t dc_host_aica_load_bank(const void *, std::uint32_t, std::uint32_t, std::uint32_t);
std::int32_t dc_host_aica_replace_bank(const void *, std::uint32_t, std::uint32_t, std::uint32_t);
std::int32_t dc_host_aica_unload_bank(std::uint32_t);
std::int32_t dc_host_aica_query_bank(std::uint32_t, std::uint32_t);
std::int32_t dc_host_aica_query_playback(std::uint32_t);
std::int32_t dc_host_aica_finish();
std::int32_t dc_host_aica_begin_bank_stream(std::uint32_t, std::uint32_t, std::uint32_t);
std::int32_t dc_host_aica_write_bank_stream(const void *, std::uint32_t);
std::int32_t dc_host_aica_stream_attach(unsigned, const void *, const void *, unsigned);
std::int32_t dc_host_aica_stream_configure(unsigned, const void *);
std::int32_t dc_host_aica_stream_play(unsigned);
std::int32_t dc_host_aica_stream_stop(unsigned);
unsigned dc_host_aica_stream_position(unsigned);
void *dc_host_aica_ram();
std::int32_t dc_host_aica_stream_command(std::uint32_t command);
}
