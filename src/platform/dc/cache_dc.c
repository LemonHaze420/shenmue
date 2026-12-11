#include "shenmue_dc.h"


#include <stdint.h>

void syCacheInit_P2_(uint32_t control);

void shenmue_dc_configure_cpu_cache(uint32_t control) {
    typedef void (*CacheInitializer)(uint32_t);
#if MATCHING
    const CacheInitializer initialize = (CacheInitializer)((uintptr_t)(&syCacheInit_P2_) | 0xa0000000U);
#else
    const CacheInitializer initialize = syCacheInit_P2_;
#endif
    initialize(control);
}

