#if !defined(__cplusplus) && !defined(SHENMUE_S1_CLOTH_MODEL_DC_HPP)
#define SHENMUE_S1_CLOTH_MODEL_DC_HPP

#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/model_loader_dc.h"
#include "s1/motion_dc.h"

SHEN_INLINE constexpr Matrix4x4 kClothBindTransform = {{{-1.0f, 0.0f, 0.0f, 0.0f}, {0.0f, 0.999365f, 0.035634f, 0.0f}, {0.0f, 0.035634f, -0.999365f, 0.0f},
#if SHENMUE_IS_S1
    {6.79999971f, 1.11239994f, 4.59999990f, 1.0f}}};
#else
    {6.80000019f, 1.11240005f, 4.59999990f, 1.0f}}};
#endif

struct ClothChain;
struct ClothModelWork;
#if SHENMUE_IS_S1
struct MotionInformationWork;
#endif
#define COMPONENT_CLMD ((shen_name)(SHEN_NAME4('C', 'L', 'M', 'D')))
#define CLOTH_CHAIN_DATA ((shen_name)(SHEN_NAME4('C', 'L', 'T', 'H')))
#define CLOTH_CURRENT_VERTICES ((shen_name)(SHEN_NAME4('C', 'L', 'V', 'B')))
#define CLOTH_PREVIOUS_VERTICES ((shen_name)(SHEN_NAME4('C', 'L', 'V', 'O')))
#define CLOTH_RENDER_LINK ((shen_name)(SHEN_NAME4('C', 'L', 'U', 'R')))
#define CLOTH_COLLISION_DATA ((shen_name)(SHEN_NAME4('C', 'L', 'C', 'B')))
#if SHENMUE_IS_S1
#define CLOTH_SIMULATION_DATA ((shen_name)(SHEN_NAME4('C', 'L', 'I', 'D')))
#define CLOTH_RENDER_VERTEX_LINKS ((shen_name)(SHEN_NAME4('C', 'L', 'U', 'I')))
extern const shen_name kClothFlag08ExemptModels[3];
extern const uint16_t kClothPlayerSuspendedMotions[7];
#endif
extern const int16_t kClothNodeKinds[9];
struct ClothVertex {
    Vector3 position;
    Vector3 normal;
};
struct ClothMesh {
    void *polygonData;
    ClothVertex *vertices;
    int32_t vertexCount;
    SHEN_BYTE retained0c[20];
};
struct ClothNeighbor {
    int16_t vertexIndex;
    SHEN_BYTE retained02[2];
    float restLength;
    ClothVertex *current;
    ClothVertex *previous;
};
struct ClothSimulationNode {
    int16_t vertexIndex;
    int8_t collisionIndex;
    SHEN_BYTE retained03;
    uint32_t groundContact;
    uint8_t pinFlags;
    SHEN_BYTE retained09[3];
    ClothVertex *current;
    ClothVertex *previous;
    ClothNeighbor above;
    ClothNeighbor below;
    ClothNeighbor left;
    ClothNeighbor right;
};
struct ClothRenderVertexLink {
    uint8_t vertexIndex;
    SHEN_BYTE retained01[3];
    ClothVertex *vertex;
};
struct ClothRenderLink {
    SHEN_BYTE retained00[4];
    int32_t vertexCount;
    ClothVertex *current;
    ClothVertex *originalVertices;
    Mt5Object *model;
#if SHENMUE_IS_S1
    ClothMesh *originalMesh;
#endif
    ClothMesh mesh;
    int16_t nodeKind;
#if SHENMUE_IS_S1
    SHEN_BYTE retained3a[2];
#else
    SHEN_BYTE retained36[2];
#endif
#if SHENMUE_IS_S1
    ClothRenderVertexLink *links;
#else
    ClothRenderVertexLink links[9][20];
#endif
};
struct ClothSphereSource {
    Vector3s position;
    int16_t radius;
    uint8_t node;
    uint8_t group;
};
struct ClothCollisionSphere {
    Vector3 position;
    float radius;
    uint8_t node;
    SHEN_BYTE retained11;
    uint16_t groupMask;
};
struct ClothModelWork {
    uint8_t flags;
#if SHENMUE_IS_S1
    uint8_t previousFlags;
    uint8_t sphereCount;
#else
    uint8_t sphereCount;
    uint8_t presetIndex;
#endif
    uint8_t rig;
    uint8_t meshCount;
    uint8_t updateCount;
    uint8_t mode;
    uint8_t setupCountdown;
    Character *character;
#if SHENMUE_IS_S1
    MotionInformationWork *motion;
#else
    MotionInformationPrefix *motion;
#endif
    ClothCollisionSphere *spheres;
    const ClothSphereSource *sphereSources;
    Mt5Object *model;
    ClothChain *meshParts[4];
    uint32_t nameFlags;
    float maximumRowLength;
    Vector3 wind;
#if SHENMUE_IS_S1
    uint16_t presetIndex;
    SHEN_BYTE retained42[2];
#endif
};
struct ClothChain {
    uint8_t flags;
    uint8_t rows;
#if SHENMUE_IS_DEMO
    uint8_t columns[9];
    SHEN_BYTE retained0b;
#else
    uint8_t columns;
    SHEN_BYTE retained03;
#endif
    int16_t nodeKind;
    uint16_t collisionMask;
    int32_t vertexCount;
    ClothVertex *current;
    ClothVertex *previous;
    ClothVertex *originalVertices;
    ClothCollisionSphere *collisionSpheres;
#if SHENMUE_IS_DEMO
    ClothMesh mesh;
    Mt5Object *model;
    ClothSimulationNode nodes[9][20];
    int16_t pivotColumns[9];
    SHEN_BYTE retained3b6a[2];
#else
    ClothMesh *originalMesh;
    ClothMesh mesh;
    Mt5Object *model;
    ClothSimulationNode *nodes;
    int16_t pivotColumns[9];
    SHEN_BYTE retained5a[2];
#endif
    float rowRestLengths[9];
    ClothModelWork *owner;
    ClothRenderLink *renderLink;
};
SHEN_INLINE uint8_t ClothChain_ColumnCount(const ClothChain *chain, uint8_t row) {
#if SHENMUE_IS_S1
    return chain->columns;
#else
    return chain->columns[row];
#endif
}

SHEN_INLINE ClothSimulationNode *ClothChain_Node(ClothChain *chain, uint8_t row, uint8_t column) {
#if SHENMUE_IS_S1
    return &chain->nodes[((uint32_t)(row)) * chain->columns + column];
#else
    return &chain->nodes[row][column];
#endif
}








#if SHENMUE_IS_DEMO







#else






















#endif




#if SHENMUE_IS_S1




#else

#endif




void CLMD_UpdateCollisionSpheres(ClothModelWork *work, const ClothSphereSource *source);
void CLMD_ApplyMotionPose(Mt5Object *model, Character *character);
void CLMD_Flag(Character *character);
void CLMD_Allocate(Character *character, uint8_t mode);
void CLMD_Setup(Character *character, uint8_t mode);
#if SHENMUE_IS_S1
void CLMD_RestoreVertexBindings(Character *character);
void CLMD_ReleaseChains(ClothModelWork *work);
void CLMD_AllocateRenderLink(ClothChain *chain, Mt5Object *model, int16_t kind);
extern uint8_t g_clothPlayerAnimationLatch;
extern int32_t g_clothPreviousControlBlocked;
#endif
void CLMD_InitializeChains(ClothModelWork *work);
void CLMD_InitializeCollisionData(ClothModelWork *work);
void CLMD_AllocateChain(ClothModelWork *work, Mt5Object *model, int16_t kind);
void CLMD_Callback(Character *character, void *payload);
void CLMD_Cleanup(Character *character, void *payload);
void CLMD_UpdateWind(ClothModelWork *work);
void CLMD_InitializeGrid(ClothChain *chain);
void CLMD_ConfigurePins(ClothChain *chain);
void CLMD_InitializeRenderLink(ClothChain *chain);
void CLMD_UpdateRenderLink(ClothChain *chain);
void CLMD_SimulateChain(ClothChain *chain);
void CLMD_UpdateNormals(ClothChain *chain);
void CLMD_JoinSeams(Mt5Object *first, Mt5Object *second);
#if SHENMUE_IS_S1
int32_t CLMD_UpdateMesh(Mt5Object *model);
#else
void CLMD_UpdateMesh(Mt5Object *model);
#endif
void CLMD_TransformBindVertices(ClothVertex *vertices, int32_t count);
void CLMD_TransformWorldVertices(ClothVertex *vertices, int32_t count);
void CLMD_TransformLocalVertices(ClothVertex *vertices, int32_t count);

#endif

#endif
