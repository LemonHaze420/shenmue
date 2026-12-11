#if !defined(__cplusplus) && !defined(SHENMUE_PLATFORM_DC_MODEL_PACKETS_HPP)
#define SHENMUE_PLATFORM_DC_MODEL_PACKETS_HPP
#include "shenmue_dc.h"
#include "platform/dc/model_render_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)

struct ModelPacketState {
    uint16_t retained00;
    uint16_t textureIndexOffset;
    uint16_t retained04;
    int16_t workspaceDepth;
    uint32_t textureAddressBias;
    const uint32_t *dispatch;
    Callback vertexConverter;
    Callback lightPreparation;
    const uint16_t *textureTable;
    float nearClip;
    float farClip;
    float inverseNearClip;
    float modelScale;
    float inverseModelScale;
    SHEN_BYTE retained30[0x14];
    Callback unlitConverter;
    SHEN_BYTE *front;
    SHEN_BYTE *frontSaved;
    SHEN_BYTE *frontBase;
    SHEN_BYTE *back;
    SHEN_BYTE *backSaved;
    SHEN_BYTE *backBase;
    uint32_t pretransformed;
    uint32_t opaqueCursor;
    uint32_t retained68;
    uint32_t transparentCursor;
    uint32_t retained70;
    uint32_t punchThroughCursor;
    uint32_t retained78;
    uint32_t materialColour;
};
struct ModelPacketMaterial {
    Vector4 diffuse;
    Vector4 specular;
    uint32_t packedAlpha;
    float alpha;
};
enum SHEN_ENUM_CLASS PacketVertexForm {
    SingleLitTextured,
    PrecolouredTextured,
    StreamColouredTextured,
    SingleLitEnvironment,
    PrecolouredEnvironment,
    SingleLitUntextured,
    PrecolouredUntextured,
    StreamColouredUntextured
};

struct PacketVertex {
    float x, y, inverseDepth, luminance;
    float u, v, specularDot;
    uint32_t colour;
};

struct PacketStream {
    const uint16_t *source;
    const ModelProjectedVertex *vertices;
    float uvDivisor;
    uint32_t inverseNearBits;
    uint32_t *selectedCursor;
    uint32_t cursor;
    bool multipleLights;
};

struct PacketClipWeights {
    float first, second;
};

#if SHENMUE_IS_DEMO
struct BumpPacketVertex {
    int16_t index;
    int16_t u, v;
    uint16_t basisX[3], basisY[3], basisZ[3];
};

struct BumpVertex {
    PacketVertex projected;
    const BumpPacketVertex *record;
};
#endif








extern ModelPacketState g_modelPacketState;
extern ModelPacketMaterial g_modelPacketMaterial;
extern uint32_t g_modelSpecularPowerOffset;
extern uint32_t g_modelAlphaBlendMode;
extern const uint32_t g_modelPacketSingleDispatch[32];
extern const uint32_t g_modelPacketMultipleDispatch[32];
void ExecuteModelPacketStream(const uint16_t *packets);
void SetModelTextureIndexOffset(int32_t offset);
void SetModelAlphaBlendModes(uint32_t source, uint32_t destination);

#endif

#endif
