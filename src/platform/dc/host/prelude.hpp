#pragma once
#include "shenmue.h"
#undef SHENMUE_S2_GCC295
#define SHENMUE_S2_GCC295 1
#if !SHENMUE_DC_HOST_S1
#undef SHENMUE_DC_PTR32
#define SHENMUE_DC_PTR32
#endif
#ifdef __cplusplus
#include "common/legacy_types.hpp"
#include <cstring>
#include <cstdlib>
#include <cmath>
#endif
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
uint32_t s2_host_get_status();
void s2_host_set_status(uint32_t status);
void s2_host_flush_store_queue(const volatile void *address);
void s2_host_flush_code_cache();
void s2_host_set_cache_control(uint32_t control);
#ifdef __cplusplus
}
#endif
#pragma pack(push, 4)
