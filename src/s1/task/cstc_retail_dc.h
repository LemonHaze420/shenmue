#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_CSTC_RETAIL_DC_HPP)
#define SHENMUE_S1_TASK_CSTC_RETAIL_DC_HPP

#include "shenmue_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1 && (SHENMUE_DC_HOST || defined(SHENMUE_TARGET_S1_DC_US_SHENMUE))
#include "s1/hlib_dc.h"

#include <stdbool.h>
#include <stdint.h>

enum { kCstcLanguageToggleButton = 0x0800U };
enum { kCstcLanguageToggleSoundCommand = 0xabU };

void CSTC_Callback(TaskData *parameter);

#endif

#endif
