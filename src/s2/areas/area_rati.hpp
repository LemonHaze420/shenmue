#pragma once
#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/event_queued_dc.h"
#include "s2/event_utility_dc.h"
typedef struct RatiDateTime {
    signed char year, month, day, week;
    unsigned char hour, minute, second, reserved;
    unsigned short flags;
} RatiDateTime;
typedef int RatiQteResult;
#define RATI_TASK SHEN_NAME4('r', 'a', 't', 'i')
#define RATI_TITLE_TASK SHEN_NAME4('t', 'i', 't', 'l')
#define RATI_RYO SHEN_NAME4('R', 'Y', 'O', '_')
#define RATI_REN SHEN_NAME4('R', 'E', 'N', '_')
#define RATI_CHR SHEN_NAME4('C', 'H', 'R', '_')
#define RATI_AUT0 SHEN_NAME4('A', 'U', 'T', '0')
#define RATI_AUT1 SHEN_NAME4('A', 'U', 'T', '1')
#define RATI_AUT2 SHEN_NAME4('A', 'U', 'T', '2')
#define RATI_AUT3 SHEN_NAME4('A', 'U', 'T', '3')
#define RATI_AUT4 SHEN_NAME4('A', 'U', 'T', '4')
#define RATI_AUT5 SHEN_NAME4('A', 'U', 'T', '5')
#define RATI_AUT6 SHEN_NAME4('A', 'U', 'T', '6')
#define RATI_AUT7 SHEN_NAME4('A', 'U', 'T', '7')
#define RATI_TITLE_ONE_DAY SHEN_NAME4('2', 'K', 'A', 'M')
#define RATI_TITLE_TWO_DAYS SHEN_NAME4('3', 'K', 'A', 'M')
#define RATI_TITLE_OPENING SHEN_NAME4('Q', 'A', 'E', 'N')
#define RATI_INVALID 0xffffffffU
extern const shen_name RATI_CHARACTERS[], RATI_RELEASE_CHARACTERS[], RATI_SEQUENCES[], ratiTitles[];
extern HLibTask *ratiTask;
extern int ratiMode, ratiQteStarted, ratiQteFrames;
extern RatiDateTime ratiStartDate;
extern int ratiTitle;
extern const shen_name *ratiSequence;
void RatiSetup(int mode);
void PrepareRatiCharacters(void);
void RatiPlayImprisonmentCallback(void *taskData);
void RatiTitleCallback(void *taskData);
void RatiPlayAuthorCallback(void *taskData);
void RatiWaitQteCallback(void *taskData);
void RatiWaitAuthorCallback(void *taskData);
void RatiWaitFailureAuthorCallback(void *taskData);
void RatiSetDate(int days);
void EndRatiEvent(void);
void ReleaseRatiCharacters(void);
void RatiNullsub1(int mode);
void RatiNullsub0(int mode, void (*callback)(void), int flags, int limit);
int RatiUnused0(int first, int second);
void RatiDormantSkip(void);
#else

#include "common/math.hpp"
#include "s2/area_event.hpp"
#include "s2/area_names.hpp"
#include "s2/date_time.hpp"
#include "s2/hlib.hpp"

namespace shenmue::s2 {
using RatiQteResult = std::int64_t;

inline constexpr shen_name RATI_TASK{SHEN_NAME(rati)}, RATI_TITLE_TASK{SHEN_NAME(titl)};
inline constexpr shen_name RATI_RYO{SHEN_NAME(RYO_)}, RATI_REN{SHEN_NAME(REN_)}, RATI_CHR{SHEN_NAME(CHR_)};
inline constexpr shen_name RATI_INVALID{0xffffffffU};
inline constexpr shen_name RATI_AUT0{SHEN_NAME(AUT0)}, RATI_AUT1{SHEN_NAME(AUT1)}, RATI_AUT2{SHEN_NAME(AUT2)};
inline constexpr shen_name RATI_AUT3{SHEN_NAME(AUT3)}, RATI_AUT4{SHEN_NAME(AUT4)}, RATI_AUT5{SHEN_NAME(AUT5)};
inline constexpr shen_name RATI_AUT6{SHEN_NAME(AUT6)}, RATI_AUT7{SHEN_NAME(AUT7)};
inline constexpr shen_name RATI_TITLE_ONE_DAY{SHEN_NAME(2KAM)}, RATI_TITLE_TWO_DAYS{SHEN_NAME(3KAM)}, RATI_TITLE_OPENING{SHEN_NAME(QAEN)};
inline constexpr shen_name RATI_CHARACTERS[]{RATI_REN, RATI_CHR, RATI_INVALID};
inline constexpr shen_name RATI_SEQUENCES[]{RATI_AUT0, RATI_AUT4, RATI_INVALID, RATI_INVALID, RATI_INVALID, RATI_AUT1, RATI_AUT2, RATI_AUT4, RATI_AUT5,
    RATI_INVALID, RATI_AUT2, RATI_AUT4, RATI_AUT5, RATI_INVALID, RATI_INVALID, RATI_AUT3, RATI_AUT2, RATI_AUT7, RATI_INVALID, RATI_INVALID, RATI_AUT2,
    RATI_AUT7, RATI_INVALID, RATI_INVALID, RATI_INVALID};
inline constexpr Vector4 RATI_REFLECTOR{.x = 1.0f, .y = 0.3f, .z = 0.3f, .w = 0.3f};
extern HLib::Task *ratiTask;
extern std::int32_t ratiMode;
extern std::int32_t ratiQteFrames;
extern DateTime ratiStartDate;
extern std::int32_t ratiTitle;
extern std::int32_t ratiQteStarted;
extern const shen_name *ratiSequence;
void RatiInit();
void RatiMain(std::uintptr_t argument);
void PrepareRatiCharacters();
void RatiPlayImprisonmentCallback(void *taskData);
void RatiTitleCallback(void *taskData);
void RatiPlayAuthorCallback(void *taskData);
void RatiWaitQteCallback(void *taskData);
void RatiWaitAuthorCallback(void *taskData);
void RatiWaitFailureAuthorCallback(void *taskData);
HLib::Task *EndRatiEvent();
extern const ScriptAreaDefinition ratiScriptDefinition;

} // namespace shenmue::s2
#endif
