#if !defined(__cplusplus) && !defined(SHENMUE_S1_PVR_DECODER_HPP)
#define SHENMUE_S1_PVR_DECODER_HPP

#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include <stdbool.h>
#include <stdint.h>
#endif


#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#pragma pack(push, 1)
struct PvrHeader {
    uint32_t magic;
    int32_t dataSize;
    uint8_t pixelFormat;
    uint8_t dataFormat;
    uint16_t reserved_0a;
    uint16_t width;
    uint16_t height;
};
#pragma pack(pop)


#endif

void PVR_DecodeMain(void *destination, const void *pvrHeader);

#endif
