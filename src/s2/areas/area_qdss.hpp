#pragma once
#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/event_queued_dc.h"
#include "s2/event_utility_dc.h"
#define QDSS_UNIFORM SHEN_NAME4('_', 'd', 'o', 'i')
#define QDSS_JAR SHEN_NAME4('_', 't', 'u', 'b')
#define QDSS_FRAME SHEN_NAME4('_', 'g', 'a', 'k')
#define QDSS_DIAGRAM SHEN_NAME4('_', '_', 'z', 'u')
#define QDSS_RYO SHEN_NAME4('R', 'Y', 'O', '_')
#define QDSS_REN SHEN_NAME4('R', 'E', 'N', '_')
#define QDSS_BASE SHEN_NAME4('_', 'd', 'u', 'm')
#define QDSS_HAND SHEN_NAME4('_', 'u', 'd', 'e')
#define QDSS_KEYS_BASE SHEN_NAME4('_', 'k', 'd', 'm')
#define QDSS_CAMERA_BASE SHEN_NAME4('_', 'd', 'u', '2')
#define QDSS_INVALID 0xffffffffU
#define QDSS_TASK SHEN_NAME4('_', 'S', 'H', 'U')
#define QDSS_MOTION_BASE 0x40000000U
#define QDSS_WORLD 0x78000000U
#define QDSS_LOCAL 0x38000000U
typedef struct QdssKey {
    Vector3 position;
    Vector3i rotation;
    int flag, item;
    shen_name character;
} QdssKey;
typedef struct QdssAvailableKey {
    int owned, ordinal;
} QdssAvailableKey;
typedef struct QdssWork {
    HLibTask *self;
    unsigned int inserted;
    int state, direction, itemCount, selected, hole, slide, remaining;
    QdssKey *keys;
    QdssAvailableKey available[8];
    int selector;
    unsigned int savedSeconds;
} QdssWork;
typedef struct QdssDateTime {
    signed char year, month, day, week, hour, minute, second;
    unsigned char retained07;
    unsigned short flags;
} QdssDateTime;
extern QdssKey qdssKeys[8];
extern shen_name shrineActors[];
extern Vector3i qdssHandRotation, qdssOtherHandRotation;
extern int keyGrip[19][3];
extern int leftUniformPose[19][3], rightUniformPose[19][3];
extern Vector3i qdssLeftTigerHandRotation, qdssRightTigerHandRotation;
void RunQdss(int selector);
void PrepareShrineOwner(void);
void SaveShrineTime(QdssWork *work);
void RestoreShrineTime(QdssWork *work);
void RemoveShrineItems(QdssWork *work);
void ShrineCallback(void *data);
void PrepareShrineReturn(QdssWork *work);
void RestoreShrineControls(QdssWork *work);
void ShrineIntroduction(QdssWork *work);
void PlaceCarouselKey(shen_name character, float fraction, int delay);
int PrepareQdssKeySelection(QdssWork *work);
int UpdateQdssKeySelection(QdssWork *work);
void PrepareQdssHoleSelection(QdssWork *work);
int UpdateQdssHoleSelection(QdssWork *work);
void PrepareQdssInsertion(QdssWork *work);
void RunQdssInsertion(QdssWork *work);
void PrepareQdssDiscovery(QdssWork *work);
void RunQdssDiscovery(QdssWork *work);
int BeginQdsaAuthor(HLibTask *parent, int selector);
int UpdateQdsaAuthor(void);

int DiagramDiscovery(QdssWork *work, int delay);
int RenAdvice(QdssWork *work, int delay);
int RenReminder(QdssWork *work, int delay);
int DragonDiscovery(QdssWork *work, int delay);
int JarDiscovery(QdssWork *work, int delay);
int TigerDiscovery(QdssWork *work, int delay);
int DecoyDiscovery(QdssWork *work, int delay);
int DecoyRoosterDiscovery(QdssWork *work, int delay);
int JarDecoyDiscovery(QdssWork *work, int delay);
int DecoyFishDiscovery(QdssWork *work, int delay);

typedef struct EyeWork {
    shen_name character, target;
    unsigned int part;
} EyeWork;
typedef struct ScaleWork {
    shen_name character;
    Vector3 scale;
} ScaleWork;
typedef struct PropWork {
    shen_name prop;
    int enabled;
} PropWork;
void ScaleCallback(void *data);
void QueueQdssScale(shen_name character, Vector3 *scale, int delay);
void DescribeSelectedKey(QdssWork *work);
void AwardCallback(void *data);
void QueueQdssAward(int item, int delay);
void PropCallback(void *data);
void QueueQdssProp(shen_name prop, int enabled, int delay);
void EyeCallback(void *data);
void QueueQdssEye(shen_name character, shen_name target, int delay);
void EyePartCallback(void *data);
void QueueQdssEyePart(shen_name character, shen_name target, unsigned int bone, int delay);
void KeyHands(void *data);
void QueueQdssKeyHands(int delay);
void UniformHands(void *data);
void QueueQdssUniformHands(int delay);
#else
#include "s2/area_event.hpp"
#include "common/math.hpp"
#include <cstddef>
#include <cstdint>
namespace shenmue::s2::areas {
inline constexpr shen_name QDSS_RYO{SHEN_NAME(RYO_)}, QDSS_REN{SHEN_NAME(REN_)}, QDSS_BASE{SHEN_NAME(_dum)}, QDSS_HAND{SHEN_NAME(_ude)},
    QDSS_KEYS_BASE{SHEN_NAME(_kdm)}, QDSS_CAMERA_BASE{SHEN_NAME(_du2)}, QDSS_DIAGRAM{SHEN_NAME(__zu)}, QDSS_INVALID{0xffffffffU}, QDSS_EVENT{SHEN_NAME(EVNT)};
struct QdssKey {
    Vector3 position;
    Vector3i rotation;
    std::int32_t flag, item;
    shen_name character;
};
static_assert(sizeof(QdssKey) == 36);
struct QdssAvailableKey {
    std::int32_t owned, ordinal;
};
struct QdssWork {
    HLib::Task *self;
    std::uint32_t inserted;
    std::int32_t state, direction, itemCount, selected, hole, slide, remaining;
    QdssKey *keys;
    QdssAvailableKey available[8];
    std::int32_t selector;
    std::uint32_t savedSeconds;
    std::int32_t authorRemaining, nextState;
};
static_assert(sizeof(QdssWork) == 0x80);
static_assert(offsetof(QdssWork, keys) == 0x28);
static_assert(offsetof(QdssWork, selector) == 0x70);
extern QdssKey qdssKeys[8];
void PrepareQdssHands(const Vector3i &left, const Vector3i &right);
void ApplyQdssKeyGrip(shen_name character, std::int32_t side);
void QueueQdssCling(
    shen_name target, shen_name character, std::int32_t bone, const Vector3 *position, const Vector3i *rotation, std::uint32_t mode, std::int32_t delay);
void QueueQdssEye(shen_name target, std::int32_t delay);
void QueueQdssEyePart(std::int32_t delay);
void QueueQdssAward(std::uint32_t item, std::int32_t delay);
void QueueQdssProp(shen_name prop, std::uint32_t enabled, std::int32_t delay);
void QueueQdssScale(shen_name character, const Vector3 &scale, std::int32_t delay);
void QdssFade(std::int32_t frames, bool opaque, std::int32_t delay);
std::int32_t RunQdssDiscovery(QdssWork &work, std::int32_t selector, std::int32_t delay = 0);
std::int32_t RunQdssInsertion(QdssWork &work);
void QdssFinishInsertion(QdssWork &work);
bool PrepareQdssKeySelection(QdssWork &work);
std::int32_t UpdateQdssKeySelection(QdssWork &work);
void PrepareQdssHoleSelection(QdssWork &work);
std::int32_t UpdateQdssHoleSelection(QdssWork &work);
extern const ScriptAreaDefinition qdssScriptDefinition;
} // namespace shenmue::s2::areas
#endif
