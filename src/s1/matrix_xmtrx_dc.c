#include "shenmue_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "platform/dc/matrix_dc.h"
#include <umachine.h>

void Matrix4x4_StoreCurrent(Matrix4x4 *memory) {
    st_ext((float (*)[4])memory);
}

void Matrix4x4_StoreCurrentPairs(Matrix4x4 *memory) {
    st_ext((float (*)[4])memory);
}

void Matrix4x4_LoadCurrentPairs(const Matrix4x4 *memory) {
    ld_ext((float (*)[4])memory);
}

#if SHENMUE_IS_S1
void Matrix4x4_NoOp_0(void) {
}
#endif

#if SHENMUE_IS_S1
void Matrix4x4_NoOp_1(void) {
}
#endif
#endif
