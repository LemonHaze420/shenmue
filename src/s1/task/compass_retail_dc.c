#include "shenmue_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/compass_dc.h"

void Compass_ReservedNoOp0() {
}

int32_t Compass_ReservedQuery() {
    return 0;
}

void Compass_Enable() {
}

void Compass_Disable() {
}

int32_t Compass_IsEnabled() {
    return 0;
}

void Compass_ReservedNoOp1() {
}

#endif
