#ifndef SHENMUE_S1_GZIP_DECODE_DC_H
#define SHENMUE_S1_GZIP_DECODE_DC_H

#include "shenmue_dc.h"

#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1

void decompress(void *source, void *destination, int32_t window, int32_t scratch, uint32_t bytes);
#define GZIP_DECOMPRESS(source, destination, window, scratch, bytes, compressedBytes) \
    decompress(source, destination, window, scratch, bytes)
#else
void decompress(void *source, void *destination, int32_t window, int32_t scratch, uint32_t bytes, int32_t reserved, uint32_t compressedBytes);
#define GZIP_DECOMPRESS(source, destination, window, scratch, bytes, compressedBytes) \
    decompress(source, destination, window, scratch, bytes, 0, compressedBytes)
#endif

#endif
