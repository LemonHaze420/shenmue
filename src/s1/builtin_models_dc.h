#if !defined(__cplusplus) && !defined(SHENMUE_S1_BUILTIN_MODELS_DC_HPP)
#define SHENMUE_S1_BUILTIN_MODELS_DC_HPP

#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/model_types_dc.h"
#include <stdbool.h>
#include <stdint.h>

BuiltInModel *GetBuiltInModel(int32_t index);
void DrawBuiltInModel_int32_t_float(int32_t index, float opacity);
void DrawColouredBuiltInSphere(const float *colour, float opacity);

#endif

#endif
