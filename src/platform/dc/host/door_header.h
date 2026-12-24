#ifndef S2_HOST_DOOR_HEADER_H
#define S2_HOST_DOOR_HEADER_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

int s2_host_bind_door_table(const void *table, uint32_t original_bytes);

uint32_t s2_host_lookup_door_table(const void *table, uint32_t map);

#ifdef __cplusplus
}
#endif

#endif
