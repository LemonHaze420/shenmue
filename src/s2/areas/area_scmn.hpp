#pragma once
#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/areas/common/et_street.h"
#include "s2/event_debug_dc.h"
#include "s2/event_queued_dc.h"
#define SCMN_TASK TASK_EVNT
#define SCMN_PLAYER SHEN_NAME4('R', 'Y', 'O', '_')
#define SCMN_CHUNYAN SHEN_NAME4('C', 'H', 'N', '_')
#define SCMN_BASE SHEN_NAME4('B', 'A', 'S', 'E')
#define SCMN_INVALID 0xffffffffU
#define SCMN_QTB1 SHEN_NAME4('Q', 'T', 'B', '1')
#define SCMN_QSFA SHEN_NAME4('Q', 'S', 'F', 'A')
#define SCMN_QSFB SHEN_NAME4('Q', 'S', 'F', 'B')
#define SCMN_QSFC SHEN_NAME4('Q', 'S', 'F', 'C')
#define SCMN_QSFD SHEN_NAME4('Q', 'S', 'F', 'D')
#define SCMN_QGBT SHEN_NAME4('Q', 'G', 'B', 'T')
#define SCMN_QJBT SHEN_NAME4('Q', 'J', 'B', 'T')
#define SCMN_QLBT SHEN_NAME4('Q', 'L', 'B', 'T')
#define SCMN_QR00 SHEN_NAME4('Q', 'R', '0', '0')
const shen_name SCMN_CHARACTERS[] = {SCMN_PLAYER, SCMN_CHUNYAN, SCMN_INVALID};
Vector3 scmnPlayerLocalPosition = {0, 0, 0};
int scmnPlayerLocalYaw = 0;
#else
#include "common/math.hpp"
#include "s2/area_event.hpp"
#include "s2/area_names.hpp"
#include "s2/event_characters.hpp"
#include <cstddef>
namespace shenmue::s2 {
inline constexpr shen_name SCMN_TASK{SHEN_NAME(EVNT)}, SCMN_PLAYER{SHEN_NAME(RYO_)};
inline constexpr shen_name SCMN_CHUNYAN{SHEN_NAME(CHN_)}, SCMN_BASE{SHEN_NAME(BASE)}, SCMN_INVALID{0xffffffffU};
inline constexpr shen_name SCMN_QTB1{SHEN_NAME(QTB1)}, SCMN_QSFA{SHEN_NAME(QSFA)}, SCMN_QSFB{SHEN_NAME(QSFB)};
inline constexpr shen_name SCMN_QSFC{SHEN_NAME(QSFC)}, SCMN_QSFD{SHEN_NAME(QSFD)}, SCMN_QGBT{SHEN_NAME(QGBT)};
inline constexpr shen_name SCMN_QJBT{SHEN_NAME(QJBT)}, SCMN_QLBT{SHEN_NAME(QLBT)}, SCMN_QR00{SHEN_NAME(QR00)};
inline constexpr shen_name SCMN_CHARACTERS[]{SCMN_PLAYER, SCMN_CHUNYAN, SCMN_INVALID};
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
Vector3 SCMN_CHUNYAN_LOCAL_POSITION =
#else
inline constexpr Vector3 SCMN_CHUNYAN_LOCAL_POSITION
#endif
    {-1.5F, 0.0F, -1.3F};
#if defined(SHENMUE_EVENT_OVERLAY)
int scmnChunyanLocalYaw = 270;
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
Vector3 SCMN_QTB1_POSITION =
#else
inline constexpr Vector3 SCMN_QTB1_POSITION
#endif
    {199.7F, 100.0F, 222.31F};
#if defined(SHENMUE_EVENT_OVERLAY)
int scmnQtb1Yaw = 0;
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
Vector3 SCMN_QSFA_POSITION =
#else
inline constexpr Vector3 SCMN_QSFA_POSITION
#endif
    {180.4F, 100.0F, 220.98F};
#if defined(SHENMUE_EVENT_OVERLAY)
int scmnQsfaYaw = 0;
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
Vector3 SCMN_QSFB_POSITION =
#else
inline constexpr Vector3 SCMN_QSFB_POSITION
#endif
    {310.12F, 100.0F, 108.88F};
#if defined(SHENMUE_EVENT_OVERLAY)
int scmnQsfbYaw = 180;
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
Vector3 SCMN_QSFC_POSITION =
#else
inline constexpr Vector3 SCMN_QSFC_POSITION
#endif
#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    {266.1F, 95.5F, 68.12F};
#else
    {264.72F, 94.83F, 52.57F};
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
int scmnQsfcYaw = 180;
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
Vector3 SCMN_QSFD_POSITION =
#else
inline constexpr Vector3 SCMN_QSFD_POSITION
#endif
    {162.62F, 103.6F, 120.37F};
#if defined(SHENMUE_EVENT_OVERLAY)
int scmnQsfdYaw = 270;
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
Vector3 SCMN_QGBT_POSITION =
#else
inline constexpr Vector3 SCMN_QGBT_POSITION
#endif
#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    {313.31F, 98.2F, 120.63F};
#else
    {354.8F, 77.27F, 120.85F};
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
int scmnQgbtYaw = 90;
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
Vector3 SCMN_QJBT_POSITION =
#else
inline constexpr Vector3 SCMN_QJBT_POSITION
#endif
    {280.1F, 96.4F, 221.65F};
#if defined(SHENMUE_EVENT_OVERLAY)
int scmnQjbtYaw = 0;
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
Vector3 SCMN_QLBT_POSITION =
#else
inline constexpr Vector3 SCMN_QLBT_POSITION
#endif
    {243.93F, 139.6F, 85.1F};
#if defined(SHENMUE_EVENT_OVERLAY)
int scmnQlbtYaw = 310;
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
typedef struct ScmnEventWork {
    HLibTask *self;
    char retained04[48];
    unsigned state;
    char retained38[8];
    unsigned motions[16];
    int previousNpcBatchCount;
    EventReadCharactersWork *characters;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    char retained88[164];
    unsigned changeScene;
#else
    char retained88[172];
    unsigned changeScene, retained138;
#endif
} ScmnEventWork;
struct DateTime {
    signed char year, month, day, week, hour, minute, second;
    unsigned char retained07;
    unsigned short flags;
};
void ScmnMain(unsigned argument);
void ScmnWaitVoiceCallback(void *data);
void ScmnFadeOutCallback(void *data);
void QueueScmnSceneCallback(void *data);
void LoadScmnScene(ScmnEventWork *work);
void PrepareScmnCharacters(ScmnEventWork *work);
ScmnEventWork *InitializeScmnWork(HLibTask *task);
void ScmnAbortCallback(void *data);
void ScmnCleanupCallback(void *data);
void ScmnMainCallback(void *data);
void ScmnEyeControlCallback(void *data);
int PlayScmnInvitationVoice(void *data);
int PlayScmnInvitationScene(void *data);
#else
struct ScmnEventWork {
    HLib::Task *self;
    std::byte reserved08[48];
    std::uint32_t state;
    std::byte reserved3c[8];
    std::uint32_t motions[16];
    std::int32_t previousNpcBatchCount;
    EventReadCharactersWork *characters;
    std::byte reserved90[232];
    std::uint32_t changeScene;
    std::uint32_t reserved17c;
};
static_assert(sizeof(ScmnEventWork) == 0x180);
static_assert(offsetof(ScmnEventWork, state) == 0x38);
static_assert(offsetof(ScmnEventWork, motions) == 0x44);
static_assert(offsetof(ScmnEventWork, previousNpcBatchCount) == 0x84);
static_assert(offsetof(ScmnEventWork, characters) == 0x88);
static_assert(offsetof(ScmnEventWork, changeScene) == 0x178);
extern Vector3 scmnSavedPlayerPosition;
extern Vector3i scmnSavedPlayerRotation;
extern std::uint32_t scmnSavedFloor;
extern std::int32_t scmnEntryMode;
extern std::int32_t scmnEyeFrame;
extern std::int32_t scmnSequenceFinished;
extern std::uint32_t scmnChoicePhase;
extern std::int32_t scmnDefaultYaw, scmnQjbtYaw, scmnQsfaYaw, scmnPlayerLocalYaw;
extern Vector3 scmnPlayerLocalPosition;
void ScmnInit();
void ScmnMain(std::uintptr_t argument);
void ScmnWaitVoiceCallback(void *);
void ScmnFadeOutCallback(void *);
void QueueScmnSceneCallback(void *);
void ScmnMainCallback(void *);
void LoadScmnScene();
void FinishScmnSequence();
void PrepareScmnCharacters();
std::int32_t PlayScmnInvitationVoice(void *);
std::int32_t PlayScmnInvitationScene(void *);
std::uint32_t PollScmnChoice(std::int32_t mode);
void ScmnEyeControlCallback(void *);
void ScmnCleanupCallback(void *);
extern const ScriptAreaDefinition scmnScriptDefinition;
} // namespace shenmue::s2
#endif
