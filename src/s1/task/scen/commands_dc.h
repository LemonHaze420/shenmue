#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_SCEN_COMMANDS_HPP)
#define SHENMUE_S1_TASK_SCEN_COMMANDS_HPP

#include <stdbool.h>
#include <stdint.h>
#include "shenmue_dc.h"

#define SCENARIO_ENUM_BEGIN(name) enum name SHEN_ENUM_BASE(int32_t) {
#define SCENARIO_ENUM_VALUE(table, name, value) name = value,
#define SCENARIO_ENUM_END(name) name##_EnumEnd }; typedef int32_t name;
#include "s1/task/scen/commands_dc.def"
#undef SCENARIO_ENUM_BEGIN
#undef SCENARIO_ENUM_VALUE
#undef SCENARIO_ENUM_END

#endif
