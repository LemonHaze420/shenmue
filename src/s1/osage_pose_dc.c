#include "shenmue_dc.h"
#include "s1/osage_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include "s1/collision_dc.h"
#include "s1/motion_dc.h"
#include "s1/task/char_dc.h"
#include "s1/task/paus_dc.h"
#if SHENMUE_IS_S1
#include "s1/task/came_dc.h"
#include "s1/task/scen/scen_dc.h"
#endif
#include <mathf.h>

float g_osageFrameDelta;
float g_osageInverseDelta;
float g_osageRandomX;
float g_osageRandomZ;
#if SHENMUE_IS_S1
float g_osageScaleControls[2];
float g_osageAngleOffsets[2][3];
float g_osageHairDelta;
float g_osageCameraDistanceSquared;
#else
float g_osageAngleControls[6];
#endif
float g_osageHairOffset;
int32_t g_osageHasTargetCollision;
Vector4 g_osageTargetCollisionPoints[28];
int32_t g_osageSharedStateReady;
float g_osageGroundHeight;

#if !SHENMUE_IS_S1
void OSAG_UpdatePose(Mt5Object *model, Character *character) {
    OsageWork *work;
    int16_t index;
    Vector3i rotation;
    Vector3 position;
    const uint16_t *ids;
    const OsageProfilePoint *profile;
    Vector4 *output;
    MotionInformationPrefix *const motion = MOTN_getMOTM(character);
    if (!motion)
        return;
    work = ((OsageWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_OSAG))));
    if (!work || !work->imageName)
        return;
    {
const int16_t referenceCount = 3;
    Matrix4x4_Push(nullptr);
    for (index = 0; index < referenceCount; ++index) {
        Vector3 origin;
        Vector3 endpoint;
        float y;
        const OsageReference *reference = &(kOsageReferences[index]);
        LoadMatrix(MOTN_GetNodeTransform(reference->nodeId, motion->previousNodes));

        GetTranslation(&origin);
        Matrix4x4_Push(nullptr);
        Matrix4x4_preTranslate(reference->base.x, reference->base.y, reference->base.z);
        GetTranslation(&endpoint);
        MATRIX_CALL(Pop)(1);
        y = endpoint.y - origin.y;
        if (y > 0.5f) {
            Matrix4x4_preTranslate(reference->positive.x, reference->positive.y, reference->positive.z);
            GetTranslation(&endpoint);
        }
        if (y < -0.5f) {
            Matrix4x4_preTranslate(reference->negative.x, reference->negative.y, reference->negative.z);
            GetTranslation(&endpoint);
        }
        work->referenceAngles[index] = Shenmue_Atan2Fixed(endpoint.x - origin.x, endpoint.z - origin.z);
    }
    ids = kOsageCollisionNodeIds;
    profile = work->profile;
    output = work->collisionPoints;
    index = 0;
    for (; index < 28; ++index) {
        LoadMatrix(MOTN_GetNodeTransform(*ids++, motion->previousNodes));
        Matrix4x4_preTranslate(((float)(profile->x)) * 0.01f, ((float)(profile->y)) * 0.01f, ((float)(profile->z)) * 0.01f);
        GetTranslation(((Vector3 *)(output)));
        (output++)->w = ((float)((profile++)->radius)) * 0.01f;
    }
    g_osageHasTargetCollision = 0;
    if (work->targetCharacter && work->targetProfile) {
        MotionInformationPrefix *const target = MOTN_getMOTM(work->targetCharacter);
        if (target) {
            ids = kOsageCollisionNodeIds;
            output = g_osageTargetCollisionPoints;
            profile = work->targetProfile;
            index = 0;
            for (; index < 28; ++index) {
                LoadMatrix(MOTN_GetNodeTransform(*ids++, target->previousNodes));
                Matrix4x4_preTranslate(((float)(profile->x)) * 0.01f, ((float)(profile->y)) * 0.01f, ((float)(profile->z)) * 0.01f);
                GetTranslation(((Vector3 *)(output)));
                (output++)->w = ((float)((profile++)->radius)) * 0.01f;
            }
            g_osageHasTargetCollision = 1;
        }
    }
    COLS_SelectCharacterMapQuery(CHAR_GetTransformNode(character));
    g_osageGroundHeight = -99999.999f;
    g_osageFrameDelta = work->deltaOverride;
    if (g_osageFrameDelta <= 0.0f) {
        g_osageFrameDelta = motion->playbackRate;
        if (g_osageFrameDelta <= 0.0f)
            g_osageFrameDelta = 1.0f;
    }
    g_osageInverseDelta = 1.0f / g_osageFrameDelta;
    g_osageSharedStateReady = 0;
    njUnitMatrix(nullptr);

    CHAR_GetPosition(character, &position);
    CHAR_GetWorldRotation(character, &rotation);
    Matrix4x4_preTranslate(position.x, position.y, position.z);
    Matrix4x4_SetViewMatrixFromEuler(rotation.x, rotation.y, rotation.z);
    OSAG_UpdateNodeTree(model);
    MATRIX_CALL(Pop)(1);

}
}
#endif

#if SHENMUE_IS_DEMO
#include "s1/osage_tree_dc.inc"
#endif

#endif
