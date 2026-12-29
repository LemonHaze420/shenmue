#include "platform/dc/sdk_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)

uint32_t g_modelCullXor = 0;

void SetModelCullMode(int32_t mode) {
    g_modelCullXor = mode ? 0xffffffffU : 0U;
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/model_types_dc.h"
#include "platform/dc/model_packets_dc.h"

int32_t g_modelTextureIds[kTextureSlots] = SHEN_ZERO;
uint32_t g_polygonContextMode = 0;
uint32_t g_modelTextureIdBase = 0;

static int32_t RemapModelTextures(BuiltInModel *model) {
    uint16_t *cursor = model->polygons;
    for (;;) {
        const uint16_t command = *cursor;
        if ((command >= 2 && command <= 7) || (command >= 12 && command <= 21) || (command >= 24 && command <= 29)) {
            cursor = (uint16_t *)((SHEN_BYTE *)(cursor) + (cursor[1] & ~1U) + 4);
        } else if (command == 9) {
            const int32_t texture = g_modelTextureIds[cursor[1]];
            if (texture != -1)
                cursor[1] = (uint16_t)(texture);
            cursor += 2;
        } else if (command == 8 || command == 10 || command == 11) {
            cursor += 2;
        } else if ((uint8_t)(command) >= 16 && (uint8_t)(command) <= 21) {
            cursor = (uint16_t *)((SHEN_BYTE *)(cursor) + (cursor[1] & ~1U) + 4);
        } else if (!command) {
            ++cursor;
        } else {
            return -1;
        }
    }
}

static int32_t BindModelContexts(BuiltInModel *model) {
    uint16_t *cursor = model->polygons;
    ModelPolygonContext *context = 0;
    int16_t texture = -1;
    for (;;) {
        const int16_t command = (int16_t)(*cursor);
        if (command < 0)
            return 0;
        {
const uint8_t opcode = (uint8_t)(command);
        if (opcode >= 2 && opcode <= 7) {
            context = (ModelPolygonContext *)(cursor + 2);
            cursor = (uint16_t *)((SHEN_BYTE *)(context) + cursor[1]);
            if (texture >= 0) {
                BindModelTexture(context, texture);
                context = 0;
                texture = -1;
            }
        } else if (opcode == 9) {
            texture = (int16_t)(cursor[1]);
            cursor += 2;
            if (context) {
                BindModelTexture(context, texture);
                texture = -1;
            }
        } else if (opcode == 8 || opcode == 11) {
            cursor += 2;
        } else if (opcode == 10) {
            cursor += 4;
        } else if ((opcode >= 12 && opcode <= 21) || (opcode >= 24 && opcode <= 29)) {
            cursor = (uint16_t *)((SHEN_BYTE *)(cursor) + cursor[1] + 4);
        } else if (!opcode) {
            ++cursor;
        } else {
            return -1;
        }

}
}
}

static void FinishUntexturedContext(ModelPolygonContext *context) {
    context->tsp &= 0xffffffc0U;
    context->texture &= 0xf8000000U;
    context->flags |= 0xdU;
    context->tsp = (context->tsp & 0xffffff3fU) | 0xc0U;
}

void SetPolygonContextMode(uint32_t mode) {
    mode &= 3;
    g_polygonContextMode = mode == 1 ? 0 : mode;
}

void SetModelTextureIndexOffset(int32_t offset) {
    g_modelPacketState.textureIndexOffset = (uint16_t)(offset);
}

void SetModelAlphaBlendModes(uint32_t source, uint32_t destination) {
    g_modelAlphaBlendMode = ((~source & 7U) << 5) + ((~destination & 7U) << 2);
}

void PrepareTexturedModel(void *data) {
    BuiltInModel *const model = (BuiltInModel *)(data);
    if (!(model->flags & 0x8000U)) {
        model->flags |= 0x8000U;
        RemapModelTextures(model);
        BindModelContexts(model);
    }
}
#elif SHENMUE_IS_DC && SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
#include "s1/model_types_dc.h"

uint32_t g_polygonContextMode = 0;
uint32_t g_modelTextureIdBase;

void BindDefaultModelTexture(ModelPolygonContext *context);

int32_t BindModelContexts(BuiltInModel *model) {
    ModelPolygonContext *context = 0;
    int32_t texture = -2;
    register int16_t *cursor = (int16_t *)model->polygons;
    for (;;) {
        const int32_t command = *cursor++;
        if (command < 0)
            break;
        switch ((uint8_t)command) {
        case 9:
            texture = *cursor++;
            if (context) {
                if (texture >= 0)
                    BindModelTexture(context, texture);
                else
                    BindDefaultModelTexture(context);
                texture = -2;
            }
            break;
        case 0:
            break;
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7: {
            const uint16_t length = (uint16_t)*cursor++;
            context = (ModelPolygonContext *)cursor;
            cursor = (int16_t *)((SHEN_BYTE *)cursor + length);
            if (texture > -2) {
                if (texture != -1)
                    BindModelTexture(context, texture);
                else
                    BindDefaultModelTexture(context);
                context = 0;
                texture = -2;
            }
            break;
        }
        case 12:
        case 13:
        case 14:
        case 15:
        case 16:
        case 17:
        case 18:
        case 19:
        case 20:
        case 21:
        case 24:
        case 25:
        case 26:
        case 27:
        case 28:
        case 29: {
            const uint16_t length = (uint16_t)(*cursor++);
            cursor = (int16_t *)((SHEN_BYTE *)(cursor) + length);
            break;
        }
        case 10:
            cursor += 3;
            break;
        case 8:
        case 11:
            ++cursor;
            break;
        default:
            return -1;
        }
    }
    return 0;
}

#pragma inline(FinishUntexturedContext)
static void FinishUntexturedContext(ModelPolygonContext *context) {
    BindDefaultModelTexture(context);
    context->flags |= 0xdU;
    context->tsp = (context->tsp & 0xffffff3fU) | 0xc0U;
}
#endif

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || (SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)))
int32_t PrepareUntexturedModel(void *data, void *textureIds, void *materialIds) {
    const uint32_t *const textures = textureIds ? *(const uint32_t *const *)(textureIds) : 0;
    const uint32_t *const materials = materialIds ? *(const uint32_t *const *)(materialIds) : 0;
    ModelPolygonContext *context = 0;
    int32_t texture = -1;
    int16_t *cursor = (int16_t *)(((BuiltInModel *)(data))->polygons);
    for (;;) {
        const int16_t command = *cursor++;
        if (!(command > 0))
            break;
        switch ((uint8_t)(command)) {
        case 0:
            break;
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7: {
            int16_t length;
            if (context)
                FinishUntexturedContext(context);
            length = *cursor++;
            context = (ModelPolygonContext *)(cursor);
            context->flags &= 0xfffcffffU;
            context->flags |= g_polygonContextMode << 16;
            cursor = (int16_t *)((SHEN_BYTE *)(cursor) + length);
            if (texture >= 0) {
                BindModelTexture(context, ((int32_t)((uint32_t)(texture) + g_modelTextureIdBase)));
                context = 0;
            }
            break;
        }
        case 8:
        case 11:
            ++cursor;
            break;
        case 9: {
            const uint32_t *const entry = &textures[*cursor++ * 3];
            if (context) {
                BindModelTexture(context, ((int32_t)(*entry + g_modelTextureIdBase)));
                texture = -1;
                context = 0;
            } else {
                texture = (int32_t)(*entry);
            }
            break;
        }
        case 10: {
            const uint32_t value = materials[*cursor++ * 3];
            ++cursor;
            *cursor = (int16_t)(value);
            ++cursor;
            break;
        }
        case 12:
        case 13:
        case 14:
        case 15:
        case 16:
        case 17:
        case 18:
        case 19:
        case 20:
        case 21:
        case 24:
        case 25:
        case 26:
        case 27:
        case 28:
        case 29: {
            const uint16_t length = (uint16_t)(*cursor++);
            cursor = (int16_t *)((SHEN_BYTE *)(cursor) + length);
            break;
        }
        default:
            return -1;
        }
    }
    if (context)
        FinishUntexturedContext(context);
    return 0;
}

#endif

#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
#include "platform/dc/screen_dc.h"

#define STRIP_COLOURS(shading, alpha, specular) \
    {KM_OPAQUE_POLYGON, KM_FLOATINGCOLOR, shading, alpha, specular}, \
    {KM_TRANS_POLYGON, KM_FLOATINGCOLOR, shading, alpha, specular}, \
    {KM_OPAQUE_POLYGON, KM_PACKEDCOLOR, shading, alpha, specular}, \
    {KM_TRANS_POLYGON, KM_PACKEDCOLOR, shading, alpha, specular}

static ScreenStripMode screenStripModes[] = {
    STRIP_COLOURS(KM_NOTEXTUREGOURAUD, KM_FALSE, KM_FALSE),
    STRIP_COLOURS(KM_NOTEXTUREGOURAUD, KM_TRUE, KM_FALSE),
    STRIP_COLOURS(KM_NOTEXTUREGOURAUD, KM_FALSE, KM_TRUE),
    STRIP_COLOURS(KM_NOTEXTUREGOURAUD, KM_TRUE, KM_TRUE),
    STRIP_COLOURS(KM_TEXTUREGOURAUD, KM_FALSE, KM_FALSE),
    STRIP_COLOURS(KM_TEXTUREGOURAUD, KM_TRUE, KM_FALSE),
    STRIP_COLOURS(KM_TEXTUREGOURAUD, KM_FALSE, KM_TRUE),
    STRIP_COLOURS(KM_TEXTUREGOURAUD, KM_TRUE, KM_TRUE),
};
#undef STRIP_COLOURS

ScreenStripMode g_screenStripMode;

void SetScreenStripMode(int16_t index) {
    g_ninjaCurrentContext->RenderState = KM_LISTTYPE | KM_COLORTYPE | KM_SHADINGMODE | KM_USEALPHA | KM_USESPECULAR;
    g_ninjaCurrentContext->ListType = screenStripModes[index].list;
    g_ninjaCurrentContext->ColorType = screenStripModes[index].colour;
    g_ninjaCurrentContext->ShadingMode = screenStripModes[index].shading;
    g_ninjaCurrentContext->bUseAlpha = screenStripModes[index].alpha;
    g_ninjaCurrentContext->bUseSpecular = screenStripModes[index].specular;
    g_screenStripMode.list = screenStripModes[index].list;
    g_screenStripMode.colour = screenStripModes[index].colour;
    g_screenStripMode.shading = screenStripModes[index].shading;
    g_screenStripMode.alpha = screenStripModes[index].alpha;
    g_screenStripMode.specular = screenStripModes[index].specular;
    kmProcessVertexRenderState(g_ninjaCurrentContext);
}
#endif
