#include "s2/model_render_dc.hpp"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

namespace shenmue {
namespace s2 {

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// Texture animation and motion decoding share these words.
Vector2 modelTextureOffset asm("_shenmue_s2_texanim_pose_word") = {0.0f, 0.0f};
asm(".global __Q27shenmue2s2.g_motionKeyData\n.set __Q27shenmue2s2.g_motionKeyData, _shenmue_s2_texanim_pose_word + 4");
#else
static Vector2 modelTextureOffset = {0.0f, 0.0f};
#endif

// @verified - d
void nlSetTexanimUV(float u, float v) {
    modelTextureOffset.x = u;
    modelTextureOffset.y = v;
}

// @verified - d
void ApplyTexAnimUVs(void *mesh) {
    MT7MeshHeader *const header = static_cast<MT7MeshHeader *>(mesh);
    float u = modelTextureOffset.x, v = modelTextureOffset.y;
    std::uint32_t *flags = &header->flags;
    if (header->flags & 0x200U)
        u += header->flags & 0x100U ? 1.0f : -1.0f;
    if (*flags & 0x2000U)
        v += *flags & 0x1000U ? 1.0f : -1.0f;
    std::uint32_t vRange = 0, uRange = 0;
    *flags &= 0xffff00ffU;
    std::uint32_t *cursor = reinterpret_cast<std::uint32_t *>(header + 1);
    for (;;) {
        std::uint32_t primitive = *cursor;
        if (!primitive)
            break;
        if (static_cast<std::int32_t>(primitive) < 0) {
            cursor[2] &= 0xfffe7fffU;
            cursor += sizeof(MT7MeshMaterialCommand) / sizeof(*cursor);
            primitive = *cursor++;
        } else {
            ++cursor;
        }
        std::uint32_t count = *cursor++;
        do {
            if (primitive & MT7PrimitiveTriangleList)
                count *= 3U;
        } while (0);
        while (count-- > 0) {
            MT7PacketVertex *vertex = reinterpret_cast<MT7PacketVertex *>(cursor);
            std::uint32_t *data = cursor;
            do {
                if (*cursor & 1U) {
                    vertex->u += u;
                    uRange |= vertex->u < 0.0f ? 0x100U : vertex->u < 1.0f ? 0x10U : 1U;
                    vertex->v += v;
                    vRange |= vertex->v < 0.0f ? 0x100U : vertex->v < 1.0f ? 0x10U : 1U;
                    data[7] |= 1U;
                    cursor += sizeof(MT7PacketVertex) / sizeof(*cursor);
                } else {
                    cursor += 2;
                }
            } while (0);
        }
    }
    if (uRange == 0x100U)
        *flags |= 0x300U;
    else if (uRange == 1U)
        *flags |= 0x200U;
    if (vRange == 0x100U)
        *flags |= 0x3000U;
    else if (vRange == 1U)
        *flags |= 0x2000U;
}

// @verified - d
void RecursiveApplyTexAnimUVs(MT7Node *node) {
    if (!(node->kind & 0x10U) && (node->mesh || node->child)) {
        if (node->mesh)
            ApplyTexAnimUVs(node->mesh);
        if (node->child)
            RecursiveApplyTexAnimUVs(node->child);
    }
    if (node->sibling)
        RecursiveApplyTexAnimUVs(node->sibling);
}

// @verified - d
void UpdateModelTextureCoordinates(MT7ModelChunk *model) {
    if (model->name == SHEN_NAME4('M', 'D', 'L', '7') || model->name == SHEN_NAME4('M', 'D', 'O', '7'))
        RecursiveApplyTexAnimUVs(model->root);
}

} // namespace s2
} // namespace shenmue

#endif
