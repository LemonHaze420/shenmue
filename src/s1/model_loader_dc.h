#if !defined(__cplusplus) && !defined(SHENMUE_S1_MODEL_LOADER_DC_HPP)
#define SHENMUE_S1_MODEL_LOADER_DC_HPP

#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "common/math_dc.h"
#include "s1/task/pack_base_dc.h"

#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

#define MT5_TEXD ((shen_name)(SHEN_NAME4('T', 'E', 'X', 'D')))
#define MT5_TEXL ((shen_name)(SHEN_NAME4('T', 'E', 'X', 'L')))
#define MT5_HRCM ((shen_name)(SHEN_NAME4('H', 'R', 'C', 'M')))
#define MT5_PTRL ((shen_name)(SHEN_NAME4('P', 'T', 'R', 'L')))
#define MT5_TEXN ((shen_name)(SHEN_NAME4('T', 'E', 'X', 'N')))
#define MT5_NAME ((shen_name)(SHEN_NAME4('N', 'A', 'M', 'E')))
#define MT5_MODEL ((shen_name)(SHEN_NAME4('M', 'D', 'L', ' ')))
#define MT5_MAI ((shen_name)(SHEN_NAME4('M', 'A', 'I', ' ')))
#define MODEL_INSTANCE ((shen_name)(SHEN_NAME4('H', 'M', 'D', 'L')))
enum { kModelCharacterTypeBase = 0x7001 };

struct Mt5Object {
    int16_t kind;
    uint16_t flags;
    void *mesh;
    Vector3i rotation;
    Vector3 scale;
    Vector3 position;
    Mt5Object *child;
    Mt5Object *sibling;
    Mt5Object *parent;
    Matrix4x4 *transform;
    void *attachment;
};

#if SHENMUE_IS_DEMO
struct ModelCharacterType {
    const char *prefix;
    int32_t type;
};

extern const ModelCharacterType kModelCharacterTypes[261];

#endif

PackModel *PAKF_Mallocs(PakChunkHeader *chunk, int32_t *textureIds, int32_t shrink);
PackModel *PAKF_ReadStandalone(PakChunkHeader *chunk);
#if SHENMUE_IS_DEMO
Mt5Object *PAKF_CloneModelRoot(PackModel *model);
#endif
Mt5Object *PAKF_CreateModelFromChunk(PakChunkHeader *chunk, PackModel **owner);
PackModel *PAKF_LoadCharacterModel(const char *directory, const char *filename);
void PAKF_SetModelName_char(PackModel *model, const char *name);
int32_t PAKF_GetCharacterType(const char *name);
void MT5_InitializeNodeBindings_Mt5Object_int32_t(Mt5Object *node, int32_t textureCount);
void MT5_InitializeModelBindings(Mt5Object *node, void *textures, int32_t textureCount);
#if SHENMUE_IS_S1
struct ModelClipParameters {
    float primaryDistance;
    float secondaryDistance;
    float horizontalTangent;
    float verticalTangent;
};
struct ModelSecondaryClipParameters {
    float distance;
    float horizontalTangent;
    float verticalTangent;
};

extern ModelClipParameters g_modelClipParameters;
extern ModelSecondaryClipParameters g_modelSecondaryClipParameters;
void MT5_SetClipParameters(float primaryDistance, float secondaryDistance, float tertiaryDistance, float horizontalTangent, float verticalTangent);
enum { kStandaloneTextureIdCount = 0x280 };
enum { kModelTextureBindingCount = 0x601 };
void PAKF_SetModelName(PackModel *model, const char *name);
PackModel *PAKF_ReadCharacterModel(PakChunkHeader *data, const char *name);
void MT5_InitializeModelBindings_int32_t(Mt5Object *node, const int32_t *textureIds, int32_t textureCount);
void MT5_InitializeNodeBindings(Mt5Object *node, int32_t textureCount, const int32_t *textureIds);
void MT5_InitializeModelBindings_int32_tPtr_int32_t(Mt5Object *node, void *textures, const int32_t *packageTextureIds, int32_t textureCount);
#endif
void MT5_CountInstanceNodes(const Mt5Object *node);
uint32_t MT5_GetInstanceNodeCount(const Mt5Object *node);
Mt5Object *MT5_CopyInstanceNodes(Mt5Object *parent, const Mt5Object *source, Mt5Object *destination);
Mt5Object *MT5_CloneInstance(const Mt5Object *node);
Mt5Object *MT5_FindPart(Mt5Object *node, int32_t kind, int32_t occurrence);
Mt5Object *shenGetNodeByChildIdx(Mt5Object *node, int32_t kind);
void MT5_GetNodeMatrix(Matrix4x4 *output, Mt5Object *root, Mt5Object *node);
extern Matrix4x4 g_modelQueryBaseMatrix;
Mt5Object *PAKF_CreateModelInstance(PackModel *model, int32_t childIndex, int32_t kind, int32_t occurrence);
void PAKF_ReleaseModelInstance(void *model);
void PAKF_ReleaseCharacterModel(PackModel *model);
extern uint32_t g_modelInstanceNodeCount;
extern Matrix4x4 g_modelDrawBaseMatrix;
extern Matrix4x4 g_legacyModelDrawBaseMatrix;
void MT5_DrawLegacyNodeTree(Mt5Object *node);
void MT5_DrawLegacyOpaque(Mt5Object *node);
void MT5_DrawLegacyNodeTreeAlpha(Mt5Object *node, float opacity);
void MT5_DrawLegacyTransparent(Mt5Object *node, float opacity);
void MT5_DrawLegacyTreeOpaque(Mt5Object *node);
void MT5_DrawLegacyTreeTransparent(void *model, float opacity);
void SubmitCycleForDrawing(Mt5Object *node);
void SubmitCycleModel(Mt5Object *node);
extern Matrix4x4 g_motionDrawBaseMatrix;
enum MotionNodeDrawFlags SHEN_ENUM_BASE(uint32_t) { MNDF_SkipMesh = 1, MNDF_SkipChild = 2, MNDF_SkipSibling = 4 };
typedef uint32_t (*MotionNodeDrawCallback)(Mt5Object *, float);
enum { kMotionSpecialNodeBase = -64 };
void MOTM_DrawNodeNullsub(Mt5Object *node, float opacity);
uint32_t HND_DrawBodyNode(Mt5Object *node, float opacity);
uint32_t FACE_DrawBodyNode(Mt5Object *node, float opacity);
uint32_t hmdlDrawSkinnedNode(Mt5Object *node, float opacity);
extern const MotionNodeDrawCallback kMotionNodeDrawCallbacks[15];

void MOTM_DrawNodeTree(Mt5Object *node);
void MOTM_DrawNodeTreeAlpha(Mt5Object *node, float opacity);
void MOTM_DrawHuman(void *model, float opacity);
void MOTM_DrawPlayerHuman(void *model, float opacity);
void MT5_DrawNodeTree(Mt5Object *node);
void MT5_DrawBuiltInNodeTree(Mt5Object *node);
void MT5_DrawBuiltInOpaque(Mt5Object *node);
void MT5_DrawNodeTreeAlpha(Mt5Object *node, float opacity);
void MT5_DrawOrdinaryNodeTree(Mt5Object *node);
void MT5_DrawOrdinaryNodeTreeAlpha(Mt5Object *node, float opacity);
void MT5_DrawOrdinaryOpaque(Mt5Object *node);
void MT5_DrawOrdinaryTransparent(Mt5Object *node, float opacity);
void MT5_CopyModelTransforms(Mt5Object *source, Mt5Object *destination);
void MT5_DrawOrdinaryHierarchyOpaque(Mt5Object *node);
void MT5_DrawOrdinaryHierarchyTransparent(Mt5Object *node, float opacity);
void MT5_DrawOpaque(void *model, float opacity);
void MT5_DrawTransparent(void *model, float opacity);
void MT5_DrawAnimatedOpaque(void *model, float opacity);
#if SHENMUE_IS_S1
void MT5_DrawAnimatedSingleOpaque(Mt5Object *node);
#endif
void MT5_DrawAnimatedTransparent(void *model, float opacity);

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
enum { MT5_SLOT_COUNT = 256 };
#endif

#endif
