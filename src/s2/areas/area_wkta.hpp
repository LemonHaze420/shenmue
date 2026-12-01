#pragma once
#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/event_queued_dc.h"
#define WKTA_RYO SHEN_NAME4('R', 'Y', 'O', '_')
#define WKTA_KKI SHEN_NAME4('K', 'K', 'I', '_')
#define WKTA_DOOR_BASE SHEN_NAME4('D', 'O', 'A', '_')
#define WKTA_PLAYER_BASE SHEN_NAME4('D', 'A', 'M', 'Y')
#define WKTA_DOOR SHEN_NAME4('R', '1', '1', '2')
typedef struct WktaWork {
    HLibTask *self;
    int phase;
    unsigned int savedAnimation;
    Vector3 originalPosition;
    unsigned char reserved18[0x24];
    int response;
} WktaWork;
void WktaMain(unsigned int argument);
void FinishWkta(WktaWork *work);
void WktaOpeningCallback(void *data);
void WktaClosingCallback(void *data);
#else
#include "s2/area_event.hpp"
#include "common/math.hpp"
#include <cstddef>
#include <cstdint>
#include "s2/area_names.hpp"
namespace shenmue::s2 {
inline constexpr shen_name WKTA_EVENT{SHEN_NAME(EVNT)}, WKTA_RYO{SHEN_NAME(RYO_)};
inline constexpr shen_name WKTA_KKI{SHEN_NAME(KKI_)}, WKTA_DOOR_BASE{0x5f414f44U}, WKTA_PLAYER_BASE{0x594d4144U};
inline constexpr shen_name WKTA_DOOR{842084690U};
struct WktaWork {
    HLib::Task *self;
    std::int32_t phase;
    std::uint32_t savedAnimation;
    Vector3 originalPosition;
    std::byte reserved1c[0x24];
    std::int32_t response;
    std::uint32_t reserved44;
};
static_assert(sizeof(WktaWork) == 0x48);
static_assert(offsetof(WktaWork, originalPosition) == 0x10);
static_assert(offsetof(WktaWork, response) == 0x40);
void WktaInit();
void WktaMain(std::uintptr_t argument);
void WktaOpeningCallback(void *data);
void WktaClosingCallback(void *data);
void FinishWkta(WktaWork *work);
extern const ScriptAreaDefinition wktaScriptDefinition;
} // namespace shenmue::s2

#endif
