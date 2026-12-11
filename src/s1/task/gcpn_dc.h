#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_GCPN_HPP)
#define SHENMUE_S1_TASK_GCPN_HPP

#include "shenmue_dc.h"
#include "common/math_dc.h"
#include "common/types_dc.h"

#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

#pragma pack(push, 4)
struct GCPNWork {
    PackModel *modelOwner;
    Vector3 cameraTarget;
    Vector3 actorPosition;
    float horizontalOffset;
    float verticalOffset;
    float directionX;
    float directionZ;
    float fovOffset;
    float reserved30;
    float reserved34;
    float reserved38;
    uint32_t noisePhaseX;
    uint32_t noisePhaseY;
    uint32_t noisePhaseZ;
    uint16_t cameraActive;
    int16_t field4E;
};

struct GCPNScriptParameters {
    int32_t mode;
    int32_t characterOrTableOffset;
    int32_t modelIndexOrVectorOffset;
};
#pragma pack(pop)

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#define COMPONENT_GCPN ((shen_name)(SHEN_NAME4('G', 'C', 'P', 'N')))








void GCPN_ResetModelTable();
#else









#endif

GCPNWork *GCPN_Find(Character *character);

#endif
