#pragma once
#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/event_utility_dc.h"
#define GATE_NAME(a, b, c, d) SHEN_NAME4(a, b, c, d)
#define GATE_RYO GATE_NAME('R', 'Y', 'O', '_')
#define GATE_REN GATE_NAME('R', 'E', 'N', '_')
#define GATE_KEEP GATE_NAME('K', 'E', 'E', 'P')
#define GATE_KEEP2 GATE_NAME('K', 'E', 'P', '2')
#define GATE_KT1 GATE_NAME('K', 'T', '1', '_')
#define GATE_KU6 GATE_NAME('K', 'U', '6', '_')
#define GATE_KK6 GATE_NAME('K', 'K', '6', '_')
#define GATE_KK3 GATE_NAME('K', 'K', '3', '_')
#define GATE_KT3 GATE_NAME('K', 'T', '3', '_')
#define GATE_KK1 GATE_NAME('K', 'K', '1', '_')
#define GATE_AUT0 GATE_NAME('A', 'U', 'T', '0')
#define GATE_AUT1 GATE_NAME('A', 'U', 'T', '1')
#define GATE_AUT2 GATE_NAME('A', 'U', 'T', '2')
#define GATE_AUT3 GATE_NAME('A', 'U', 'T', '3')
#define GATE_AUT4 GATE_NAME('A', 'U', 'T', '4')
#define GATE_INVALID 0xffffffffU
typedef struct GateEventWork {
    HLibTask *task;
    int state, entry;
    int reserved0c[2];
    float offsets[6];
    unsigned char reserved2c[68];
    const char *voices[8];
    int durations[8], cameras[8];
    int reservedD0;
} GateEventWork;
void GATE_main_func(int argument);
void GateEventCallback(void *data);
void GateAuthorWhiteCallback(void *data);
void GateAuthorWhiteCompleteCallback(void *data);
#else
#include "s2/area_event.hpp"
#include "s2/hlib.hpp"
#include <cstddef>
#include <cstdint>
namespace shenmue::s2 {
inline constexpr shen_name GATE_EVENT_TASK{SHEN_NAME(gate)};
inline constexpr shen_name GATE_WHITE_TASK{SHEN_NAME(whit)};
struct GateEventWork {
    HLib::Task *task;
    std::uint32_t state, entry;
    std::byte reserved10[0x10];
    float offsets[6];
    std::byte reserved38[0x48];
    const char *voices[8];
    std::int32_t durations[8], cameras[8];
    std::byte reserved100[8];
};
static_assert(sizeof(GateEventWork) == 0x108);
static_assert(offsetof(GateEventWork, offsets) == 0x20);
static_assert(offsetof(GateEventWork, voices) == 0x80);
static_assert(offsetof(GateEventWork, durations) == 0xc0);
static_assert(offsetof(GateEventWork, cameras) == 0xe0);
void GATE_init_func();
void GATE_main_func(std::uintptr_t entry);
void GateEventCallback(void *);
void GateAuthorWhiteCallback(void *);
void GateAuthorWhiteCompleteCallback(void *);
extern const ScriptAreaDefinition areaGATEScriptDefinition;
} // namespace shenmue::s2
#endif
