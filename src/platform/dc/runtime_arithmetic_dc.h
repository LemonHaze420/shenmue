#if !defined(__cplusplus) && !defined(SHENMUE_PLATFORM_DC_RUNTIME_ARITHMETIC_HPP)
#define SHENMUE_PLATFORM_DC_RUNTIME_ARITHMETIC_HPP

#include "shenmue_dc.h"
#include "common/types_dc.h"

int32_t SignedDivide(int32_t numerator, int32_t denominator);
int32_t SignedModulo(int32_t numerator, int32_t denominator);

#if SHENMUE_IS_DEMO || SHENMUE_IS_S1
    void
    shenmue_dc_signed_divide();
    void
    shenmue_dc_signed_modulo();
    int32_t
    shenmue_dc_execute_scn3(void *entrypoint, void *context, void *functionInfo, void *stack, void *window);

#endif

#endif
