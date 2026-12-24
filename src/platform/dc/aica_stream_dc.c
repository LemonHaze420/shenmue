#include "platform/dc/aica_stream_dc.h"
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1 || SHENMUE_IS_S2)
#include "platform/dc/runtime_arithmetic_dc.h"
#include <string.h>

#endif

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1 || SHENMUE_IS_S2))
const AicaStreamConfiguration kAicaStreamDefaultConfiguration = {SHEN_NAME4('S', 'P', 'S', 'D'), 0x04000100, 1, 0, 0, 0x00ffffff,
    {0x1ff7, 0x1ff7, 0x1ff7, 0x1ff7, 0x1ff7}, SHEN_ZERO, 4, 1, 0, 0x7800, {0xdf, 7, 0x1f, 0x3c, 0, 0}, 22050, SHEN_ZERO,
    {{15, 127, 0, 0}, {15, 127, 0, 0}, {15, 127, 0, 0}, {15, 127, 0, 0}}};
#endif
