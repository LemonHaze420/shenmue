#pragma once
#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/event_queued_dc.h"
#include "s2/event_debug_dc.h"
#include "s2/areas/common/et_thr.h"
#define GABT_TASK SHEN_NAME4('E', 'V', 'N', 'T')
#define GABT_RYO SHEN_NAME4('R', 'Y', 'O', '_')
#define GABT_GAI SHEN_NAME4('G', 'A', 'I', '2')
#define GABT_BASE SHEN_NAME4('B', 'A', 'S', 'E')
#define GABT_PIVOT SHEN_NAME4('P', 'D', 'B', 'G')
#define GABT_ATTACHMENT SHEN_NAME4('A', 'D', 'B', 'G')
#define GABT_INTRO SHEN_NAME4('A', 'U', '_', '2')
#define GABT_PRACTICE SHEN_NAME4('A', 'U', '_', '0')
#define GABT_RESULT SHEN_NAME4('A', 'U', '_', '1')
#define GABT_SCENERY SHEN_NAME4('a', '5', '5', '8')
#define GABT_REFLECTOR SHEN_NAME4('a', '3', '3', '3')

typedef struct GabtAuthorWork {
    HLibTask *task;
    int reserved04;
    shen_name author;
    short state, reserved0e;
} GabtAuthorWork;
typedef struct GabtAuthorLoopWork {
    GabtAuthorWork *owner;
    short frame, reserved06;
} GabtAuthorLoopWork;
typedef struct GabtEventWork {
    Thr *sequence;
    HLibTask *task;
    int active, state, frames, reserved14;
    unsigned int motions[16];
    EventReadCharactersWork *characters;
    int entry, reserved60, moveTimer, authorFrames;
} GabtEventWork;
typedef struct GabtMoleWork {
    HLibTask *task;
    EventReadCharactersWork *characters;
    int state, result, ticksLeft, remainingFrames, cooldown, currentDirection, previousDirection, targetDirection;
    int reserved28, inputState, opponentState;
    float orbitAngle, rotationOffset;
    int orbitSign, spinSign;
    float orbitSpeed, targetSpeed, radius;
    int sector, randomSector;
    float alpha, alphaThreshold;
    int enemyWait;
    float waitLimit;
    int previousOrbitSign, inputFrames, interpolationFrames;
    int framesElapsed;
    int voiceIndex;
    float difficulty;
    int entry;
} GabtMoleWork;
typedef char GabtEventSize[(sizeof(GabtEventWork) == 108) ? 1 : -1];
typedef char GabtMoleSize[(sizeof(GabtMoleWork) == 132) ? 1 : -1];
typedef char GabtAuthorSize[(sizeof(GabtAuthorWork) == 16) ? 1 : -1];
typedef char GabtAuthorLoopSize[(sizeof(GabtAuthorLoopWork) == 8) ? 1 : -1];

void RunGabtEvent(int argument) __attribute__((section(".text.entry")));
void QueueGabtAuthor(shen_name author);
void GabtAuthorMainCallback(void *data);
void GabtAuthorStart(GabtAuthorWork *work);
void GabtAuthorLoopCallback(void *data);
void GabtPrepareAuthorLighting(GabtAuthorWork *work);
void GabtAuthorExit(GabtAuthorWork *work);
void GabtPrepareAuthorCharacters(void);
void GabtRestoreAuthorCharacters(void);
void GabtPrepareAuthorCharacter(shen_name character);
void GabtRestoreAuthorCharacter(shen_name character);
void GabtPrepareAuthorProp(shen_name character);
void GabtRestoreAuthorProp(shen_name character);
void GabtPrepareReflectors(int flags);
void GabtFadeToAlpha(unsigned int frames, unsigned int alpha);
void GabtResultFadeToAlpha(unsigned int frames, unsigned int alpha);
void QueueGabtEvent(int entry);
void PrepareGabtResources(GabtEventWork *work);
void GabtDebugExit(void *data);
void RetireGabtEvent(GabtEventWork *work);
void GabtDetachCharacter(shen_name character);
void GabtRootCallback(void *data);
void GabtRootSequenceCallback(void *data);
void GabtBattleSequenceCallback(void *data);
int CycleGabtAdviceKey(const short *keys, unsigned short *index, int count);
int GabtCycleBattleAdviceKey(void *data);
void GabtSuccessChoreographyCallback(void *data);
void GabtFailureChoreographyCallback(void *data);
int QueueGabtSuccessChoreography(GabtEventWork *work);
int QueueGabtFailureChoreography(GabtEventWork *work);
void QueueGabtMoleAttack(int entry);
int GetGabtOutcome(void);
void PrepareGabtMole(HLibTask *task);
void RetireMole(void *data);
void GabtHalfwayAdvice(void);
void GabtMoleCallback(void *data);
void StartMoleCamera(void);
void PrepareMolePresentation(void);
void PrepareMolePositions(void);
void GabtUpdateMoleOrbit(GabtMoleWork *work);
void GabtDetachCharacterBases(void);
int GabtUpdateMoleOpponent(GabtMoleWork *work);
int GabtProcessMoleInput(GabtMoleWork *work);
int BeginMoleAttack(GabtMoleWork *work, unsigned int direction, unsigned int attack);
int GabtIsMoleAngleAligned(GabtMoleWork *work, int direction);
void GabtUpdateMoleReflector(GabtMoleWork *work);
void UpdateMoleCamera(GabtMoleWork *work);
void ResetGabtMoleInput(void);
unsigned int GabtLatchMoleInput(void);
void GabtSetSceneryVisible(shen_name character, int visible);

extern shen_name gabtAdmittedCharacters[];
extern const shen_name gabtEventCharacters[], gabtMoleCharacters[];
extern const int areaLoopHandPoses[52][57];
#define gabtChestHandPose ((void *)areaLoopHandPoses[18])
extern Vector3 gabtPlayerPosition, gabtOpponentPosition;
#if defined(SHENMUE_GABT_MAIN)
static int choreographyFrame;
#else
extern int choreographyFrame;
#endif
extern float gabtAuthorReflector[4], gabtPlayerReflector[4], gabtOpponentReflector[4];
extern int gabtOutcome, gabtInputPenalty;
#if defined(SHENMUE_GABT_MOLE)
static float gabtPlayerEndFrame, gabtOpponentEndFrame, gabtCameraEyeHeight, gabtCameraTargetHeight;
static float gabtSavedGlobalLighting[4];
static int gabtHalfwayAdvice, gabtLatchedButtons, gabtInputArmed;
#else
extern int gabtHalfwayAdvice, gabtLatchedButtons, gabtInputArmed;
extern float gabtPlayerEndFrame, gabtOpponentEndFrame, gabtCameraEyeHeight, gabtCameraTargetHeight;
extern float gabtSavedGlobalLighting[4];
#endif
extern float gabtMoleAngles[5];
extern unsigned int gabtMoleDirections[5];
float sqrtf(float value);
#define gabtOpponentLeftHandPose ((void *)areaLoopHandPoses[35])
extern Vector3 gabtSuccessPivotPosition, gabtFailurePivotPosition, gabtSuccessPlayerPosition, gabtSuccessOpponentPosition, gabtFailurePlayerPosition,
    gabtFailureOpponentPosition, gabtSceneryPosition;
extern Vector3i gabtSceneryAngle;
#define GABT_PART_AUTHOR_QUEUE 1
#define GABT_PART_ENTRY 2
#define GABT_PART_REFLECTORS 3
#define GABT_PART_LIFECYCLE 4
#define GABT_PART_CHOREOGRAPHY 5
#else
#include "s2/area_event.hpp"
#include "s2/areas/gabt_authored.hpp"
#include "s2/areas/gabt_mole.hpp"
#include "s2/seqp_event.hpp"
#include <cstddef>
#include <cstdint>
namespace shenmue::s2::areas {
inline constexpr shen_name GABT_AREA{SHEN_NAME(GABT)}, GABT_SEQUENCE{SHEN_NAME(SEQP)}, GABT_BATTLE{SHEN_NAME(BSBT)};
inline constexpr shen_name GABT_PIVOT{SHEN_NAME(PDBG)}, GABT_ATTACHMENT{SHEN_NAME(ADBG)}, GABT_RETURN{SHEN_NAME(QE00)};
inline constexpr Vector3 GABT_PLAYER_POSITION{.x = 287, .y = 118, .z = 76.300003f};
inline constexpr Vector3 GABT_OPPONENT_POSITION{.x = 289.100006f, .y = 118, .z = 74.9000015f};
inline constexpr Vector3 GABT_SCENERY_POSITION{.x = 287.549988f, .y = 118, .z = 73.8649979f};
inline constexpr Vector3 GABT_SUCCESS_PIVOT_POSITION{.x = 287.779999f, .y = 118, .z = 76.8700027f};
inline constexpr Vector3 GABT_FAILURE_PIVOT_POSITION{.x = 287.870026f, .y = 118, .z = 76.7600021f};
inline constexpr Vector3 GABT_SUCCESS_OPPONENT_POSITION{.x = .212799996f, .y = 0, .z = 1.55840003f};
inline constexpr Vector3 GABT_FAILURE_OPPONENT_POSITION{.x = .547510028f, .y = 0, .z = 1.87778997f};
inline std::int32_t gabtOpponentLeftHandPose[19][3]{{0, 542, 57167}, {0, 1638, 3820}, {0, 60987, 4547}, {0, 0, 58619}, {0, 65172, 59895}, {0, 1820, 1638},
    {0, 65354, 1820}, {0, 0, 59713}, {0, 726, 58076}, {0, 64628, 730}, {0, 182, 1638}, {0, 0, 59349}, {0, 908, 58622}, {0, 62807, 1639}, {0, 364, 1272},
    {0, 0, 56619}, {0, 1091, 59350}, {0, 62623, 365}, {0, 0, 908}};
struct GabtEventWork {
    CompiledSequenceWork *sequence;
    HLib::Task *task;
    std::int32_t active, state, frames;
    std::uint32_t reserved1c;
    std::uint32_t motions[16];
    EventReadCharactersWork *characters;
    std::int32_t entry;
    std::uint32_t reserved6c;
    std::int32_t reserved70, moveTimer, authorFrames, reserved7c;
};
static_assert(sizeof(GabtEventWork) == 0x80 && offsetof(GabtEventWork, entry) == 0x68);
std::int32_t QueueGabtSuccessChoreography();
std::int32_t QueueGabtFailureChoreography();
void GabtSuccessChoreographyCallback(void *);
void GabtFailureChoreographyCallback(void *);
void GabtPrepareReflectors();
void GabtBattleSequenceCallback(void *);
void GabtRootSequenceCallback(void *);
void GabtRootCallback(void *);
void QueueGabtEvent(std::int32_t entry);
void InitializeGabtEvent();
void RunGabtEvent(std::uintptr_t argument);
extern const ScriptAreaDefinition gabtScriptDefinition;
} // namespace shenmue::s2::areas
#endif
