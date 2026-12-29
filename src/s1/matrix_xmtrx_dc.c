#include "shenmue_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "platform/dc/matrix_dc.h"
#include <umachine.h>

#include "s1/matrix_xmtrx_dc.inc"

#if !defined(SHENMUE_S1_SHC)
void Matrix4x4_NoOp_0(void) {
}

void Matrix4x4_NoOp_1(void) {
}
#endif
#endif
