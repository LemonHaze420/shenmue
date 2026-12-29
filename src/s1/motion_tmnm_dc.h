#if !defined(__cplusplus) && !defined(SHENMUE_S1_MOTION_TMNM_DC_HPP)
#define SHENMUE_S1_MOTION_TMNM_DC_HPP

#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/model_loader_dc.h"

#define COMPONENT_TMNM ((shen_name)(SHEN_NAME4('T', 'M', 'N', 'M')))

struct TmnmSequenceHeader {
    int16_t frameCount;
    uint16_t marker;
    int16_t defaultFrameStep;
    uint16_t formatFlags;
    int16_t nodeCount;
    uint16_t retained0a;
};

struct TmnmScalarChannel {
    uint16_t offset;
    int16_t value;
};

struct TmnmNodeRecord {
    uint16_t scaleOffset;
    int16_t scale[3];
    TmnmScalarChannel rotation[3];
    TmnmScalarChannel position[3];
};

struct TmnmWork {
    int32_t state;
    const TmnmSequenceHeader *sequence;
    Mt5Object *model;
    float frame;
    float frameStep;
    float startFrame;
    float endFrame;
    uint16_t flags;
    uint16_t retained1e;
};

int32_t TMNM_ApplyPose(float fraction, const TmnmSequenceHeader *sequence, Mt5Object *node, int32_t frame, int32_t recordIndex);
void TMNM_ApplyIntegerPose(float frame, const void *data, Mt5Object *node);
void TMNM_BindSequence(TmnmWork *work, Mt5Object *model, const TmnmSequenceHeader *sequence);
void TMNM_ClampFrame(TmnmWork *work, const TmnmSequenceHeader *sequence);
int32_t TMNM_Update(TmnmWork *work);
TmnmWork *TMNM_GetWork(Character *character);
void TMNM_Callback(Character *character, void *payload);
void TMNM_Allocate(Character *character);
void TMNM_SetParameters(Character *character, uint32_t animationId, float startFrame, float endFrame, float currentFrame, float frameStep, int32_t flags);

#endif

#if defined(SHENMUE_S1_SHC)
typedef struct TimedMotionNodeKeys {
    Vector3 *scale;
    int32_t *rotationX, *rotationY, *rotationZ;
    Vector3 *position;
} TimedMotionNodeKeys;

typedef struct TimedMotion {
    TimedMotionNodeKeys **nodes;
    float speed;
    float frameCount;
    uint32_t flags;
} TimedMotion;

enum { TIMED_MOTION_LOOP = 4 };

enum { TIMED_MOTION_IDLE, TIMED_MOTION_PLAYING, TIMED_MOTION_FINISHED };

typedef struct TimedMotionState {
    int32_t status;
    const TimedMotion *motion;
    Mt5Object *node;
    float time;
    float speed;
    uint32_t retained14;
} TimedMotionState;
#endif

#endif
