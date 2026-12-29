#if !defined(__cplusplus) && !defined(SHENMUE_S1_MOTION_CONSTRAINTS_DC_HPP)
#define SHENMUE_S1_MOTION_CONSTRAINTS_DC_HPP

#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "common/types_dc.h"
#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

union MotionConstraintPoint {
    Vector4 point;
    Vector3 position;
    float components[4];
};

struct SequenceNodeConstraintRecord {
    uint32_t characterId;
    uint32_t sourceId;
    uint8_t endpointNode[2];
    uint8_t stateNode[2];
    int16_t endpointRadius[2];
    int16_t stateRadiusBias[2];
    uint16_t startFrame;
    uint16_t endFrame;
    SHEN_BYTE retained18[2];
    uint8_t stateMode[2];
};



extern const int32_t kSequenceEndpointNodeMap[16];
extern const int32_t kSequenceStateNodeMap[6];
void AnimateObjects();
void MOTM_ApplySequenceNodeConstraints(const void *payload);
void MOTM_UpdateSequenceNodeConstraints(const SequenceNodeConstraintRecord *records, int32_t count);
void MOTM_SequenceConstraintDiagnostic(uint32_t characterId);
void DecodeSequenceConstraintRecord(const SequenceNodeConstraintRecord *record, MotionNodeConstraintWorkspace *output);

struct MotionNodeConstraintState {
    int32_t nodeId;
    Vector3 correction;
    Vector3 previousEffectorPosition;
    Vector3 persistentOffset;
    float radiusBias;
    uint8_t flags;
    uint8_t mode;
    SHEN_BYTE retained2e[2];
};
struct MotionConstraintEndpoint {
    uint32_t sourceId;
    int32_t nodeId;
    Vector3 position;
    float radius;
    uint16_t flags;
    SHEN_BYTE retained1a[2];
};
struct MotionNodeConstraintWorkspace {
    MotionNodeConstraintState states[2];
    MotionConstraintEndpoint endpoints[2];
};













#endif

#endif
