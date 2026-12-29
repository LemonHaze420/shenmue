#if !defined(__cplusplus) && !defined(SHENMUE_S1_PATROL_DC_HPP)
#define SHENMUE_S1_PATROL_DC_HPP
#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/collision_dc.h"
#include "s1/task/char_dc.h"
#include "s1/task/char_navigation_dc.h"

#define COMPONENT_PATW ((shen_name)(SHEN_NAME4('P', 'A', 'T', 'W')))
enum PatrolFlag SHEN_ENUM_BASE(uint8_t) { PF_SkipTurn = 1, PF_TargetBlocked = 2, PF_AllowNearReposition = 4, PF_RejoinOnObstruction = 8, PF_RejoinLock = 16 };
struct PatrolEdge {
    uint32_t first;
    uint32_t second;
    uint8_t firstNext;
    SHEN_BYTE retained09[3];
    uint8_t secondNext;
    SHEN_BYTE retained0d[3];
};
struct PatrolCollisionQuery {
    CollisionLineQuery query;
    float radius;
    SHEN_BYTE retained18[0x10];
};
struct PatrolControl {
    PatrolState state;
    PatrolState pendingState;
    uint8_t recordedPointCount;
    uint8_t recordedPointCursor;
    uint8_t pathNodeIndex;
    uint8_t pathEdgeIndex;
    uint8_t pathNodeCount;
    uint8_t timer;
    uint8_t flags;
    uint8_t result;
    uint8_t phase;
    uint8_t initFlags;
    int32_t desiredFacing;
    int32_t arcFacing;
    float speed;
    PatrolPoint velocity;
    float distanceToTarget;
    const PatrolPathNode *pathNodes;
    const PatrolMotionParameters *motionParameters;
    const uint16_t *turnMotions;
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1

    union {
        struct {
            Vector3 arcAnchor;
            PatrolPoint recordedPoints[4];
        } route;
        struct {
            float arcX;
            PatrolPoint points[5];
        } history;
    } movement;
#else
    Vector3 arcAnchor;
#if SHENMUE_IS_S1
    PatrolPoint recordedPoints[4];
#else
    PatrolPoint recordedPoints[2];
#endif
#endif
};

#if SHENMUE_IS_DEMO
extern uint32_t g_patrolFlags;
#endif
void PATW_Callback(Character *character, void *payload);
void PATW_RequestMotion(Character *character, PatrolControl *work, int32_t slot);
void PATW_QueueMove(Character *character, PatrolControl *work, const PatrolPoint *target);
void PATW_ForceLinger(Character *character, PatrolControl *work);
void PATW_EnterArc(Character *character, PatrolControl *work);
#if SHENMUE_IS_DEMO
void PATW_AdvancePathNode(PatrolControl *work);
#endif
int32_t PATW_Query(const PatrolPoint *start, const PatrolPoint *end, float radius);
void PATW_ProbeForward(Character *character, PatrolControl *work);
void PATW_CheckPathNode(Character *character, PatrolControl *work);
void PATW_Linger(Character *character, PatrolControl *work);
void PATW_MoveToPathNode(Character *character, PatrolControl *work);
void PATW_ResolveTransition(Character *character, PatrolControl *work);
void PATW_Arc(Character *character, PatrolControl *work);
void PATW_FollowPoints(Character *character, PatrolControl *work);
void PATW_Initialize(Character *character, PatrolControl *work, const int32_t *arguments);
void Script_patrolUtils(ScenarioContext *context, void *parameters);

#endif

#endif
