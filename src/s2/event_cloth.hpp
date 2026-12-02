#pragma once
#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/events/event_dc.h"
#else
#include "shenmue.h"
#include "s2/event_transform_flags.hpp"

#include "common/math.hpp"
#include "s2/hlib.hpp"
#include "s2/conversation.hpp"
#include "s2/flag.hpp"
#include "common/types.hpp"

#include <cstdint>
#include <array>
#include <cstddef>
#include <span>

#include "s2/scenario.hpp"

namespace shenmue::s2 {
using HLibTask = HLib::Task;
#endif

typedef struct ClothControlParamEntry {
    int frame;
    shen_name character;
    unsigned int flag;
    int enabled;
} ClothControlParamEntry;
typedef struct ClothControlTaskData {
    HLibTask *task;
    const ClothControlParamEntry *entries;
    int frame;
} ClothControlTaskData;

#if defined(SHENMUE_EVENT_OVERLAY)
#define EVENT_CLOTH_END 0xffffffffU
void CreateClothControlTask(const ClothControlParamEntry *entries);
void ET_ClothControl_Callback(void *);
#else
static_assert(sizeof(ClothControlParamEntry) == 0x10);
static_assert(sizeof(ClothControlTaskData) == 0x18);
inline constexpr shen_name EVENT_CLOTH_RYO{SHEN_NAME(RYO_)};
inline constexpr shen_name EVENT_CLOTH_END{0xffffffffU};
inline constexpr ClothControlParamEntry EVENT_CLOTH_PARAMETERS[]{{.frame = 0, .character = EVENT_CLOTH_RYO, .flag = 4, .enabled = 1},
    {.frame = 24, .character = EVENT_CLOTH_RYO, .flag = 4, .enabled = 0}, {.frame = 24, .character = EVENT_CLOTH_RYO, .flag = 16, .enabled = 1},
    {.frame = -1, .character = EVENT_CLOTH_END, .flag = 0, .enabled = 0}};
void CreateClothControlTask();
void ET_ClothControl_Callback(void *);

} // namespace shenmue::s2
#endif
