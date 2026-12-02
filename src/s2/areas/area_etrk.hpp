#pragma once
#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/event_queued_dc.h"
#include "s2/event_utility_dc.h"
#define ETRK_AREA SHEN_NAME4('E','T','R','K')
#define ETRK_TASK SHEN_NAME4('E','V','N','T')
#define ETRK_RYO SHEN_NAME4('R','Y','O','_')
#define ETRK_HAND SHEN_NAME4('e','l','v','y')
#define ETRK_CAMERA SHEN_NAME4('e','l','v','d')
#define ETRK_KEY_BASE SHEN_NAME4('_','k','d','m')
#define ETRK_QF00 SHEN_NAME4('Q','F','0','0')
#define ETRK_QUG0 SHEN_NAME4('Q','U','G','0')
#define ETRK_BOARD SHEN_NAME4('S','W','B','0')
#define ETRK_QF_BOARD SHEN_NAME4('_','h','0','9')
#define ETRK_QUG_BOARD SHEN_NAME4('_','h','1','0')
#define ETRK_QF_PROP SHEN_NAME4('F','0','8','0')
#define ETRK_QUG_PROP SHEN_NAME4('F','0','0','1')
#define ETRK_INVALID 0xffffffffU
#define ETRK_NONE 0
#define ETRK_ACCEPT SHEN_NAME4('B','T','E','V')
#define ETRK_CANCEL SHEN_NAME4('B','T','C','C')
#define ETRK_IDLE_MOTION 0xf003
#define ETRK_TURN_MOTION 0x2c41
#define ETRK_OPEN_MOTION 0x2c42
#define ETRK_KEY_MOTION 0x2c43
#define ETRK_WRONG_KEY_MOTION 0x2c44
#define ETRK_MOTION_FLAGS 0x40000000U

#else
#include "s2/area_event.hpp"
#include "s2/hlib.hpp"
#include "common/math.hpp"
#include <cstddef>
#include <cstdint>

namespace shenmue::s2::areas {
inline constexpr shen_name ETRK_AREA{SHEN_NAME(ETRK)}, ETRK_TASK{SHEN_NAME(EVNT)}, ETRK_RYO{SHEN_NAME(RYO_)};
inline constexpr shen_name ETRK_HAND{SHEN_NAME(elvy)}, ETRK_CAMERA{SHEN_NAME(elvd)}, ETRK_KEY_BASE{SHEN_NAME(_kdm)};
inline constexpr shen_name ETRK_QF00{SHEN_NAME(QF00)}, ETRK_QUG0{SHEN_NAME(QUG0)}, ETRK_BOARD{SHEN_NAME(SWB0)};
inline constexpr shen_name ETRK_QF_BOARD{SHEN_NAME(_h09)}, ETRK_QUG_BOARD{SHEN_NAME(_h10)};
inline constexpr shen_name ETRK_QF_PROP{SHEN_NAME(F080)}, ETRK_QUG_PROP{SHEN_NAME(F001)}, ETRK_INVALID{0xffffffffU}, ETRK_NONE{0};
inline constexpr shen_name ETRK_ACCEPT{SHEN_NAME(BTEV)}, ETRK_CANCEL{SHEN_NAME(BTCC)};
using HLibTask = HLib::Task;
#endif

typedef struct EtrkKey {
    shen_name area;
    int flag, item;
    shen_name character;
} EtrkKey;
typedef struct EtrkSwitch {
    Vector3 position;
    Vector3i rotation;
    int offPart, onPart, flag;
    Vector3 pressedPosition;
    shen_name elevator;
} EtrkSwitch;
typedef struct EtrkKeyAvailability {
    int available, ordinal;
} EtrkKeyAvailability;
typedef struct EtrkWork {
    HLibTask *task;
    int entry, state, reserved10, direction, keyCount, key, selection, disabledSelection, moving, remaining;
    const EtrkKey *keys;
    const EtrkSwitch *switches;
    EtrkKeyAvailability available[6];
    shen_name board;
} EtrkWork;
typedef struct EtrkOpenWork {
    shen_name character;
    int remaining;
} EtrkOpenWork;
typedef struct EtrkPartWork {
    shen_name character;
    int part;
    Vector3 position;
    Vector3i rotation;
} EtrkPartWork;
typedef struct EtrkLightWork {
    int operation, enabled;
} EtrkLightWork;
#if defined(SHENMUE_EVENT_OVERLAY)
typedef char EtrkWorkSize[sizeof(EtrkWork) == 104 ? 1 : -1];
#else
static_assert(sizeof(EtrkKey) == 16 && sizeof(EtrkSwitch) == 52 && offsetof(EtrkSwitch, flag) == 32 && offsetof(EtrkSwitch, elevator) == 48);
static_assert(sizeof(EtrkWork) == 0x78 && offsetof(EtrkWork, keys) == 0x30 && offsetof(EtrkWork, available) == 0x40 && offsetof(EtrkWork, board) == 0x70);
static_assert(sizeof(EtrkOpenWork) == 8 && sizeof(EtrkPartWork) == 32 && sizeof(EtrkLightWork) == 8);
extern const EtrkKey etrkKeys[6];
extern const EtrkSwitch etrkSwitches[4];
extern const Vector3i etrkOpenRotations[30], etrkSelectorHandRotation;
extern Vector3i etrkPlayerHandRotation;
extern std::int32_t etrkRelaxedHand[19][3], etrkOpenHand[19][3], etrkKeyHand[19][3], etrkPressHand[19][3], etrkReturnHand[19][3];
void InitializeEtrk();
void RunEtrk(std::uintptr_t entry);
void EtrkMain(void *data);
void EtrkSetParts(EtrkWork &work, std::int32_t delay);
void EtrkPressSwitch(EtrkWork &work);
inline constexpr ScriptAreaDefinition etrkScriptDefinition{.areaId = ETRK_AREA, .field04 = 0, .init = InitializeEtrk, .main = RunEtrk};
} // namespace shenmue::s2::areas

#endif
