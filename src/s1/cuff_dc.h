#if !defined(__cplusplus) && !defined(SHENMUE_S1_CUFF_DC_HPP)
#define SHENMUE_S1_CUFF_DC_HPP
#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/model_loader_dc.h"
#include "s1/motion_dc.h"
#include "s1/task/char_dc.h"

#define TASK_TEJO ((shen_name)(SHEN_NAME4('T', 'E', 'J', 'O')))
#if SHENMUE_IS_S1
typedef MotionInformationWork CuffMotionWork;
extern const int32_t kCuffMotionNodes[11];
#else
typedef MotionInformationPrefix CuffMotionWork;
extern const int32_t kCuffMotionNodes[12];
#endif
struct TejoMotionCommand {
    TejoMotionCommand *other;
    Character *character;
    int32_t nodeSelector;
    float maximumDistance;
    Vector3 constrainedTarget;
    int32_t mode;
    Mt5Object *model;
    SHEN_BYTE retained24[0x24];
};
struct TejoTaskData {
    Mt5Object *model;
    Mt5Object *segment;
    int32_t active;
    int32_t segmentCount;
    TejoMotionCommand source;
    TejoMotionCommand target;
    Vector3 segmentOffset;
    SHEN_BYTE retainedac[4];
};
struct TejoCurve {
    int32_t angle;
    float radius;
    float height;
};





extern Task *g_tejoTask;
extern TejoCurve g_tejoCurve;
extern Vector3 g_tejoTrackedPosition;
extern Vector3 g_tejoMidpoint;
extern float g_tejoAccumulatedOffset;
extern int32_t g_tejoRelativeYaw;
void TEJO_Initialize();
void TEJO_Callback(TaskData *data);
void TEJO_Draw(void *data);
void TEJO_ConstrainMotion(CuffMotionWork *motion, void *data);
void Script_cuffUtils(ScenarioContext *context, void *parameters);
void Script_ComputeBoneMidpoint(ScenarioContext *context, void *parameters);
int32_t TEJO_Attach(Character *source, int32_t sourceNode, Character *target, int32_t targetNode, float maximumDistance);
void TEJO_CalculateCurve(float distance, TejoCurve *curve);
void TEJO_BuildSegmentTransform(const Vector3 *first, const Vector3 *second, Matrix4x4 *matrix);
Mt5Object *MT5_DetachLastLeaf(Mt5Object *node);

#endif

#endif
