#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#include "s2/character_table_dc.hpp"
#include "s2/dynamic_tracks.hpp"
#include "s2/map_info.hpp"
#include "s2/pak_dc.hpp"

namespace shenmue {
namespace s2 {

static const char eventCameraChunkName[5] = "ECAM";
static const char dynamicChunkName[5] = "DYNA";
static const char sceneExtensionChunkName[5] = "SCEX";
static const char collisionChunkName[5] = "COLS";

// @verified - d
const std::uint32_t *ParseCharacterTableRecord(CharacterTableRecord *record, const char *const *tokens, const std::uint32_t *source) {
    record->source = source;
    const char *const token = reinterpret_cast<const char *>(source) + *source;
    ++source;
    std::uint32_t argumentMask = *source++;
    std::int32_t index = 0;
    while (*tokens && CompareCharacterTableTokens(token, *tokens)) {
        ++tokens;
        ++index;
    }
    record->tokenIndex = index;
    CharacterTableArgument *argument = record->arguments;
    index = 0;
    for (; argumentMask; argumentMask >>= 3) {
        argument->source = source;
        switch (argumentMask & 7U) {
        case 1:
            argument->type = CharacterTableArgumentType_Float;
            argument->value.floating = *reinterpret_cast<const float *>(source++);
            break;
        case 2:
            argument->type = CharacterTableArgumentType_Integer;
            argument->value.bits = *source++;
            break;
        case 3:
            argument->type = CharacterTableArgumentType_String;
            argument->value.string = reinterpret_cast<const char *>(source);
            argument->value.string += *source;
            ++source;
            break;
        case 4:
            argument->type = CharacterTableArgumentType_Records;
            argument->value.bits = *source++;
            source += argument->value.bits;
            break;
        }
        ++argument;
        ++index;
    }
    record->count = index;
    return source;
}

MapInfoChunk *GetCurrentEventCameraChunk() {
    return FindNativeChunk(eventCameraChunkName, GetCurrentMapInfo());
}

// @verified - d
MapInfoChunk *GetCurrentDynamicMap() {
    return FindNativeChunk(dynamicChunkName, GetCurrentMapInfo());
}

// @verified - d
const std::byte *dynaRead(const std::uint8_t name[4]) {
    const std::byte *const package = FindPackageDynamicMap(name);
    if (package)
        return package;
    MapInfoChunk *first = GetCurrentDynamicMap();
    ++first;
    return reinterpret_cast<const std::byte *>(FindNativeChunk(reinterpret_cast<const char *>(name), first));
}

MapInfoChunk *GetCurrentSceneExtensionChunk() {
    return FindNativeChunk(sceneExtensionChunkName, GetCurrentMapInfo());
}

MapInfoChunk *GetCurrentCollisionChunk() {
    return FindNativeChunk(collisionChunkName, GetCurrentMapInfo());
}

} // namespace s2
} // namespace shenmue

#endif
