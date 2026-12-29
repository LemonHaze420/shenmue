#if !defined(__cplusplus) && !defined(SHENMUE_S1_CHRD_HPP)
#define SHENMUE_S1_CHRD_HPP

#include "shenmue_dc.h"
#include "common/types_dc.h"
#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
enum SceneTokenArgumentType SHEN_ENUM_BASE(uint32_t) { SceneNumber = 1, SceneInteger = 2, SceneString = 3, SceneBlock = 4 };
struct SceneTokenArgument {
    SceneTokenArgumentType type;
    const uint32_t *source;
    union {
        uint32_t integer;
        float number;
        const char *string;
    } value;
};
struct SceneToken {
    const uint32_t *record;
    int32_t index;
    int32_t count;
    SceneTokenArgument arguments[10];
};
struct MapCollisionBinding {
    shen_name name;
    void *query;
};






#if !defined(SHENMUE_S1_SHC) || !SHENMUE_IS_S1 || defined(SHENMUE_CHRD_OWNER)
SHEN_INLINE SHEN_CONSTEXPR const char *kCharacterDocumentTokens[] = {"Character", "DefImage", "LocalPos", "PreLoad", nullptr};
SHEN_INLINE SHEN_CONSTEXPR const char *kCharacterAttributeTokens[] = {"Position", "Angle", "Layer", "Local", "HasColi", nullptr};
#endif
const uint32_t *CHRD_DecodeToken(SceneToken *token, const char *const *names, const uint32_t *cursor);
void *CHRD_FindCollisionBinding(shen_name name);
#if SHENMUE_IS_DEMO
const uint32_t *CHRD_ParseAttribute(CharacterNodePrefix *node, uint32_t *flags, const uint32_t *cursor);
#else
const uint32_t *CHRD_ParseAttribute(CharacterIdTransform *node, uint32_t *flags, const uint32_t *cursor);
#endif
void CHRD_ParseLocalPosition(const SceneTokenArgument *arguments);
void CHRD_ParseCharacter(const SceneTokenArgument *arguments, int32_t count, uint32_t entry, shen_name token);
void CHRD_ApplyCharacterDefinition(Character *character, const uint32_t *data, uint32_t words, uint32_t entry, shen_name token);
void CHRT_Parse(void *data, uint32_t entry, shen_name token);
#endif

struct ShadowModelCacheEntry {
    void *model;
    char name[SHENMUE_IS_DC && SHENMUE_IS_S1 ? 16 : SHENMUE_IS_DC ? 24 : 16];
};

extern SHEN_ARRAY(ShadowModelCacheEntry, 10, g_shadowModelCache);
extern int32_t g_shadowModelCacheCount;

void CHRD_Init(void *data, uint32_t entryPoint, int32_t allocationToken);
void CHRD_InitMapInfoChunk(void *data, uint32_t size, uint32_t entryPoint, int32_t allocationToken);
void CHRD_InitCurrentMapInfo();

#endif
