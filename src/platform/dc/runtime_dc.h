#if !defined(__cplusplus) && !defined(SHENMUE_PLATFORM_DC_RUNTIME_HPP)
#define SHENMUE_PLATFORM_DC_RUNTIME_HPP

#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)

#include <stdbool.h>
#include <stdint.h>

    int32_t
    shenmue_sdk_vsprintf(char *destination, const char *format, const void *arguments);

#endif

#endif
