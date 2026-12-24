#ifndef SHENMUE_S2_SHADOW_CAST_DC_H
#define SHENMUE_S2_SHADOW_CAST_DC_H

/* GameJam builds the character shadow casting code (ComputeShadowLightSource through DrawCharacterShadowSprite) from a
   C source. This is that translation unit's view of the layouts it reads and of the C++ functions and globals it uses;
   character_dc.hpp and model_dc.hpp check the C++ layouts these mirror. */

typedef unsigned int shen_name;
typedef struct Vector3 {
    float x, y, z;
} Vector3;
typedef struct Vector3i {
    SHENMUE_DC_LONG x, y, z;
} Vector3i;
/* the plane a shadow is projected onto: a point on it and its normal, read as six consecutive floats */
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
typedef struct Vector4 {
    float x, y, z, w;
} Vector4;
#endif
typedef struct ShadowPlane {
    Vector3 point, normal;
} ShadowPlane;
typedef struct MT7Node {
    short id, kind;
    Vector3 position;
    Vector3i rotation;
    Vector3 scale;
    void * SHENMUE_DC_PTR32 mesh;
    struct MT7Node * SHENMUE_DC_PTR32 child, * SHENMUE_DC_PTR32 sibling, * SHENMUE_DC_PTR32 parent;
    const void * SHENMUE_DC_PTR32 transformOverride;
    void * SHENMUE_DC_PTR32 taskData;
} MT7Node;
typedef struct CharacterNode {
    struct CharacterNode * SHENMUE_DC_PTR32 parent;
    Vector3 position;
    Vector3i rotation;
    SHENMUE_DC_LONG layer;
    unsigned SHENMUE_DC_LONG collision;
} CharacterNode;
/* the leading members of Character; this code reads nothing past the shadow model */
typedef struct Character {
    shen_name name;
    CharacterNode node;
    Vector3 positionDelta, scale;
    MT7Node * SHENMUE_DC_PTR32 model, * SHENMUE_DC_PTR32 shadowModel;
} Character;
#define CHARACTER_LIGHT_COUNT 6
typedef struct CharacterLightControl {
    short state;
    signed char mode, fadeLimit;
    short ids[CHARACTER_LIGHT_COUNT];
    float weights[CHARACTER_LIGHT_COUNT], intensities[CHARACTER_LIGHT_COUNT];
} CharacterLightControl;
typedef void (* SHENMUE_DC_PTR32 CharacterUpdateCallback)(const MT7Node *root, float alpha);

typedef char ShadowCastLayout0[sizeof(MT7Node) == 0x40 ? 1 : -1];
typedef char ShadowCastLayout1[sizeof(CharacterNode) == 0x24 ? 1 : -1];
typedef char ShadowCastLayout2[sizeof(Character) == 0x48 ? 1 : -1];
typedef char ShadowCastLayout3[sizeof(CharacterLightControl) == 0x40 ? 1 : -1];

#define CHARACTER_SHADOW_THRESHOLD 0.003000000026077032f

#if !SHENMUE_DC_HOST
#define SHADOW_CAST_SYMBOL(dc, msvc, itanium) __asm__(dc)
#elif defined(_WIN32)
#define SHADOW_CAST_SYMBOL(dc, msvc, itanium) __asm__(msvc)
#else
#define SHADOW_CAST_SYMBOL(dc, msvc, itanium) __asm__(itanium)
#endif

extern SHENMUE_DC_LONG g_shadowVolumesDisabled SHADOW_CAST_SYMBOL("__Q27shenmue2s2.g_shadowVolumesDisabled",
    "?g_shadowVolumesDisabled@s2@shenmue@@3HA", "_ZN7shenmue2s223g_shadowVolumesDisabledE");
extern SHENMUE_DC_LONG g_shadowRenderingEnabled SHADOW_CAST_SYMBOL("__Q27shenmue2s2.g_shadowRenderingEnabled",
    "?g_shadowRenderingEnabled@s2@shenmue@@3HA", "_ZN7shenmue2s224g_shadowRenderingEnabledE");
extern float g_shadowDistanceFadeWidth SHADOW_CAST_SYMBOL("__Q27shenmue2s2.g_shadowDistanceFadeWidth",
    "?g_shadowDistanceFadeWidth@s2@shenmue@@3MA", "_ZN7shenmue2s225g_shadowDistanceFadeWidthE");
extern MT7Node *g_shadowSprite SHADOW_CAST_SYMBOL("__Q27shenmue2s2.g_shadowSprite",
    "?g_shadowSprite@s2@shenmue@@3PAUMT7Node@12@A", "_ZN7shenmue2s214g_shadowSpriteE");

unsigned long GetLightRuntimeKind(unsigned long index) SHADOW_CAST_SYMBOL("_GetLightRuntimeKind__Q27shenmue2s2Ul",
    "?GetLightRuntimeKind@s2@shenmue@@YAII@Z", "_ZN7shenmue2s219GetLightRuntimeKindEj");
void GetLightRuntimeDirection(unsigned long index, Vector3 *direction) SHADOW_CAST_SYMBOL("_GetLightRuntimeDirection__Q27shenmue2s2UlPQ27shenmuet8Vector3T1Zf",
    "?GetLightRuntimeDirection@s2@shenmue@@YAXIPAU?$Vector3T@M@2@@Z", "_ZN7shenmue2s224GetLightRuntimeDirectionEjPNS_8Vector3TIfEE");
void GetLightRuntimePosition(unsigned long index, Vector3 *position) SHADOW_CAST_SYMBOL("_GetLightRuntimePosition__Q27shenmue2s2UlPQ27shenmuet8Vector3T1Zf",
    "?GetLightRuntimePosition@s2@shenmue@@YAXIPAU?$Vector3T@M@2@@Z", "_ZN7shenmue2s223GetLightRuntimePositionEjPNS_8Vector3TIfEE");
void PrepareCharacterShadowLighting(void) SHADOW_CAST_SYMBOL("_PrepareCharacterShadowLighting__Q27shenmue2s2v",
    "?PrepareCharacterShadowLighting@s2@shenmue@@YAXXZ", "_ZN7shenmue2s230PrepareCharacterShadowLightingEv");
void RestoreCharacterShadowLighting(void) SHADOW_CAST_SYMBOL("_RestoreCharacterShadowLighting__Q27shenmue2s2v",
    "?RestoreCharacterShadowLighting@s2@shenmue@@YAXXZ", "_ZN7shenmue2s230RestoreCharacterShadowLightingEv");
Vector3 *camCtrlGetNextCamPos(Vector3 *position) SHADOW_CAST_SYMBOL("_camCtrlGetNextCamPos__Q27shenmue2s2PQ27shenmuet8Vector3T1Zf",
    "?camCtrlGetNextCamPos@s2@shenmue@@YAPAU?$Vector3T@M@2@PAU32@@Z", "_ZN7shenmue2s220camCtrlGetNextCamPosEPNS_8Vector3TIfEE");
float CalculatePlanarDistanceBetweenPoints(const Vector3 *first, const Vector3 *second) SHADOW_CAST_SYMBOL(
    "_CalculatePlanarDistanceBetweenPoints__7shenmuePCQ27shenmuet8Vector3T1ZfT1",
    "?CalculatePlanarDistanceBetweenPoints@shenmue@@YAMPBU?$Vector3T@M@1@0@Z", "_ZN7shenmue36CalculatePlanarDistanceBetweenPointsEPKNS_8Vector3TIfEES3_");
float GetShadowRange(void) SHADOW_CAST_SYMBOL("_GetShadowRange__Q27shenmue2s2v", "?GetShadowRange@s2@shenmue@@YAMXZ", "_ZN7shenmue2s214GetShadowRangeEv");
float GetCharacterAlpha(const Character *character) SHADOW_CAST_SYMBOL("_GetCharacterAlpha__Q27shenmue2s2PCQ37shenmue2s29Character",
    "?GetCharacterAlpha@s2@shenmue@@YAMPBUCharacter@12@@Z", "_ZN7shenmue2s217GetCharacterAlphaEPKNS0_9CharacterE");
CharacterLightControl *GetControllerForNode(Character *character) SHADOW_CAST_SYMBOL("_GetControllerForNode__Q27shenmue2s2PQ37shenmue2s29Character",
    "?GetControllerForNode@s2@shenmue@@YAPAIPAUCharacter@12@@Z", "_ZN7shenmue2s220GetControllerForNodeEPNS0_9CharacterE");
void flddPushIntersectionFlag(unsigned short flags) SHADOW_CAST_SYMBOL("_flddPushIntersectionFlag__Q27shenmue2s2Us",
    "?flddPushIntersectionFlag@s2@shenmue@@YAXG@Z", "_ZN7shenmue2s224flddPushIntersectionFlagEt");
float FindFieldIntersectionHeight(const Vector3 *position) SHADOW_CAST_SYMBOL("_FindFieldIntersectionHeight__Q27shenmue2s2PCQ27shenmuet8Vector3T1Zf",
    "?FindFieldIntersectionHeight@s2@shenmue@@YAMPBU?$Vector3T@M@2@@Z", "_ZN7shenmue2s227FindFieldIntersectionHeightEPKNS_8Vector3TIfEE");
void PublishSharedShadowNodeTransforms(MT7Node *model, MT7Node *shadow) SHADOW_CAST_SYMBOL(
    "_PublishSharedShadowNodeTransforms__Q27shenmue2s2PQ37shenmue2s27MT7NodeT1",
    "?PublishSharedShadowNodeTransforms@s2@shenmue@@YAXPAUMT7Node@12@0@Z", "_ZN7shenmue2s233PublishSharedShadowNodeTransformsEPNS0_7MT7NodeES2_");
void mtUpdateTransparencyCallback(const MT7Node *root, float alpha) SHADOW_CAST_SYMBOL("_mtUpdateTransparencyCallback__Q27shenmue2s2PCQ37shenmue2s27MT7Nodef",
    "?mtUpdateTransparencyCallback@s2@shenmue@@YAXPBUMT7Node@12@M@Z", "_ZN7shenmue2s228mtUpdateTransparencyCallbackEPKNS0_7MT7NodeEf");
void PopCurrentMatrix(long count) SHADOW_CAST_SYMBOL("_PopCurrentMatrix__Q27shenmue2s2l",
    "?PopCurrentMatrix@s2@shenmue@@YA_NH@Z", "_ZN7shenmue2s216PopCurrentMatrixEi");
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
long GetCharacterType(const Character *character) SHADOW_CAST_SYMBOL("_GetCharacterType__Q27shenmue2s2PCQ37shenmue2s29Character",
    "?GetCharacterType@s2@shenmue@@YAHPBUCharacter@12@@Z", "_ZN7shenmue2s216GetCharacterTypeEPKNS0_9CharacterE");
void SetCurrentActiveLight(long mode) SHADOW_CAST_SYMBOL("_SetCurrentActiveLight__Q27shenmue2s2l",
    "?SetCurrentActiveLight@s2@shenmue@@YAXH@Z", "_ZN7shenmue2s221SetCurrentActiveLightEi");
void UpdateGlobalLighting(const Vector4 *colour) SHADOW_CAST_SYMBOL("_UpdateGlobalLighting__Q27shenmue2s2RCQ27shenmue7Vector4",
    "?UpdateGlobalLighting@s2@shenmue@@YAXABUVector4@2@@Z", "_ZN7shenmue2s220UpdateGlobalLightingERKNS_7Vector4E");
void SetSelectedLightEnabled(unsigned long index, unsigned long enabled) SHADOW_CAST_SYMBOL("_SetSelectedLightEnabled__Q27shenmue2s2UlUl",
    "?SetSelectedLightEnabled@s2@shenmue@@YAXII@Z", "_ZN7shenmue2s223SetSelectedLightEnabledEjj");
void PublishGlobalLighting(void) SHADOW_CAST_SYMBOL("_PublishGlobalLighting__Q27shenmue2s2v",
    "?PublishGlobalLighting@s2@shenmue@@YAXXZ", "_ZN7shenmue2s221PublishGlobalLightingEv");
void SetModelDrawScale(float scale) SHADOW_CAST_SYMBOL("_SetModelDrawScale__Q27shenmue2s2f",
    "?SetModelDrawScale@s2@shenmue@@YAXM@Z", "_ZN7shenmue2s217SetModelDrawScaleEf");
#endif
void Matrix4x4_Push(const void *matrix) SHADOW_CAST_SYMBOL("_Matrix4x4_Push__Q27shenmue12matrix_stackPCQ27shenmue9Matrix4x4",
    "?Matrix4x4_Push@matrix_stack@shenmue@@YA_NPBUMatrix4x4@2@@Z", "_ZN7shenmue12matrix_stack14Matrix4x4_PushEPKNS_9Matrix4x4E");
void Matrix4x4_preTranslate(float x, float y, float z) SHADOW_CAST_SYMBOL("_preTranslate__Q27shenmue9Matrix4x4fff",
    "?preTranslate@Matrix4x4@shenmue@@SAXMMM@Z", "_ZN7shenmue9Matrix4x412preTranslateEfff");
void Matrix4x4_RotateAroundX(long angle) SHADOW_CAST_SYMBOL("_RotateAroundX_Wrapper__Q27shenmue9Matrix4x4l",
    "?RotateAroundX_Wrapper@Matrix4x4@shenmue@@SAXH@Z", "_ZN7shenmue9Matrix4x421RotateAroundX_WrapperEi");
void Matrix4x4_RotateAroundY(long angle) SHADOW_CAST_SYMBOL("_RotateAroundY_Wrapper__Q27shenmue9Matrix4x4l",
    "?RotateAroundY_Wrapper@Matrix4x4@shenmue@@SAXH@Z", "_ZN7shenmue9Matrix4x421RotateAroundY_WrapperEi");
void Matrix4x4_RotateAroundZ(long angle) SHADOW_CAST_SYMBOL("_RotateAroundZ_Wrapper__Q27shenmue9Matrix4x4l",
    "?RotateAroundZ_Wrapper@Matrix4x4@shenmue@@SAXH@Z", "_ZN7shenmue9Matrix4x421RotateAroundZ_WrapperEi");
void Matrix4x4_Scale(float x, float y, float z) SHADOW_CAST_SYMBOL("_Scale__Q27shenmue9Matrix4x4fff",
    "?Scale@Matrix4x4@shenmue@@SAXMMM@Z", "_ZN7shenmue9Matrix4x45ScaleEfff");
void Matrix4x4_RotateYSinCos(float sine, float cosine) SHADOW_CAST_SYMBOL("_RotateYSinCos__Q27shenmue12matrix_stackff",
    "?RotateYSinCos@matrix_stack@shenmue@@YAXMM@Z", "_ZN7shenmue12matrix_stack13RotateYSinCosEff");
void SetModelScale(float scale) SHADOW_CAST_SYMBOL("_SetModelScale__Q37shenmue2dc3sdkf",
    "?SetModelScale@sdk@dc@shenmue@@YAXM@Z", "_ZN7shenmue2dc3sdk13SetModelScaleEf");
void DrawSingleLightMT7Mesh(void *mesh) SHADOW_CAST_SYMBOL("_DrawSingleLightMT7Mesh__Q37shenmue2dc3sdkPv",
    "?DrawSingleLightMT7Mesh@sdk@dc@shenmue@@YAXPAX@Z", "_ZN7shenmue2dc3sdk22DrawSingleLightMT7MeshEPv");
void DrawSingleLightMT7MeshAlpha(void *mesh, float alpha) SHADOW_CAST_SYMBOL("_DrawSingleLightMT7MeshAlpha__Q37shenmue2dc3sdkPvf",
    "?DrawSingleLightMT7MeshAlpha@sdk@dc@shenmue@@YAXPAXM@Z", "_ZN7shenmue2dc3sdk27DrawSingleLightMT7MeshAlphaEPvf");
float am2Vector3NormalizeInPlace(Vector3 *value);
void am2MultiplyPlaneProjection(const ShadowPlane *plane, const Vector3 *direction);

float ComputeShadowLightSource(const Vector3 *position, Vector3 *source, float strength, unsigned long lightIndex);
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
void ApplyDirectionAlignedShadowProjection(Vector3 position, Vector3 source, ShadowPlane plane);
float GetCharacterShadowDistanceFade(const Vector3 *position, const Character *character);
#else
void ApplyDirectionAlignedShadowProjection(Vector3 position, Vector3 source, ShadowPlane plane, float ratio);
float GetCharacterShadowDistanceFade(const Vector3 *position, const Character *character, long extendedRange);
#endif
void DrawMotionCharacterShadow(const Vector3 *position, float groundY, MT7Node *model, MT7Node *shadow, float strength, Character *character);
void DrawProjectedSharedCharacterShadow(const Vector3 *position, unsigned long lightIndex, float groundY, Character *character, float opacity);
void DrawProjectedCharacterShadow(CharacterUpdateCallback callback, const Vector3 *position, const Vector3i *rotation, const Vector3 *scale, float groundY,
    float strength, const MT7Node *sourceRoot, const MT7Node *shadowRoot, Character *character);
void DrawProjectedFixedShadow(
    const Vector3 *position, const Vector3i *rotation, const Vector3 *scale, float groundY, void *mesh, float strength, Character *character);
void DrawCharacterShadowSprite(const Vector3 *position, float groundY, Character *character);

#endif
