#if !defined(__cplusplus) && !defined(SHENMUE_S1_LINE_WALK_DC_HPP)
#define SHENMUE_S1_LINE_WALK_DC_HPP
#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/char_dc.h"
#include "s1/task/char_navigation_dc.h"

#define COMPONENT_LNWK ((shen_name)(SHEN_NAME4('L', 'N', 'W', 'K')))
enum SHEN_ENUM_CLASS LineWalkCommand SHEN_ENUM_BASE(uint32_t) {
    Begin = 0x4c570000,
    Advance = 0x4c570001,
    Status = 0x4c570002,
    Patch = 0x4c570003,
    YawBase = 0x4c570004
};
struct LineWalkControl {
    uint8_t state;
    uint8_t motionMode;
    uint8_t turnAnimationIndex;
    SHEN_BYTE retained03;
    uint16_t animationState;
    int16_t savedAnimationId;
    const uint16_t *turnAnimationTable;
    float savedAnimationRate;
    int32_t segmentIndex;
    int32_t segmentCount;
    uint32_t flags;
    int32_t yawBase;
    int32_t yawTarget;
    int32_t yawOffset;
    int32_t yawLimit;
    Vector3 motion;
    LineWalkPathNode *paths;
    Vector2 obstaclePosition;
    float collisionRadius;
    int32_t command;
    Vector2 position;
    LineWalkCircleConstraint constraint;
};
struct LineWalkObstacleQuery {
    Character *character;
    LineWalkControl *work;
};




void LNWK_Callback(Character *character, void *payload);
void LNWK_PromoteCharacter(Character *character);
LineWalkPathNode *LNWK_GetPathNode(LineWalkControl *work, int32_t index);
int32_t LNWK_Heading(const Vector2 *from, const Vector2 *to);
float LNWK_Distance(const Vector2 *first, const Vector2 *second);
void LNWK_UpdateState(Character *character, LineWalkControl *work);
void LNWK_UpdateMotion(Character *character, LineWalkControl *work);
void LNWK_ApplyMotion(Character *character, LineWalkControl *work, int32_t yaw, float step);
void LNWK_SetupNextSegment(Character *character, LineWalkControl *work);
void LNWK_InitializeCorner(Character *character, LineWalkControl *work);
bool LNWK_EnterCorner(Character *character, LineWalkControl *work);
bool LNWK_AdvanceCorner(Character *character, LineWalkControl *work);
void LNWK_UpdateLinearObstacles(Character *character, LineWalkControl *work);
int32_t LNWK_GetCircularHeading(Character *character, LineWalkControl *work);
void LNWK_UpdateCircularObstacles(Character *character, LineWalkControl *work);
void LNWK_UpdateLinearHeading(Character *character, LineWalkControl *work);
int32_t LNWK_CircleHeading(const LineWalkCircleConstraint *constraint, const Vector2 *from, const Vector2 *to);
void LNWK_InitializeCircle(LineWalkCircleConstraint *constraint, const Vector4 *corner, float radius);
int32_t LNWK_UnwrapAngle(int32_t start, int32_t end, uint16_t angle);
bool LNWK_AngleBetween(int32_t start, int32_t end, uint16_t angle);
void Script_LineWalkUtils(ScenarioContext *context, void *parameters);

#endif

#endif
