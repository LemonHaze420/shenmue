#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_TELM_HPP)
#define SHENMUE_S1_TASK_TELM_HPP

#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/fcv_dc.h"
#if SHENMUE_IS_S1
int32_t telmGetIsActive(Character *character, int32_t parameter);
int32_t telmIsAnyActive();

#endif

#endif

#endif
