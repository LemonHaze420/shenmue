#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_CHAR_TYPES_HPP)
#define SHENMUE_S1_TASK_CHAR_TYPES_HPP
#include "shenmue_dc.h"
#include "common/math_dc.h"

#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

#pragma pack(push, 4)

struct CharacterNode {
    CharacterNode *child;
    Vector3 position;
    Vector3i rotation;
};

struct CharacterIdTransform {
    CharacterNode node;
    uint32_t layer;
    const void *collisionData;
};

struct CharacterEntity {
    uint32_t name;
    CharacterNode node;
};

struct CharacterComponentNode {
    CharacterComponentNode *greaterChild;
    CharacterComponentNode *lessChild;
    uint32_t componentId;
#if UINTPTR_MAX == UINT64_MAX
    uint32_t reserved_14;
#endif
    CharacterComponentNode *next;
    uint32_t flags;
#if UINTPTR_MAX == UINT64_MAX
    uint32_t reserved_24;
#endif
    void (*updateCallback)(Character *, void *);
    void (*destroyCallback)(Character *, void *);
    void (*drawCallback)(Character *, void *);
};

struct CharacterShadowState {
    SHEN_BYTE reserved_00[8];
    int32_t lightIndex[2];
    float fade[2];
    uint32_t flag[2];
};

union CharacterFlags {
    uint32_t value;
    SHEN_BYTE bytes[4];
};

struct CharacterBucketNode {
    CharacterBucketNode *next;
    Character *character;
    Task *task;
};

struct CharacterIdLookupNode {
    CharacterIdLookupNode *left;
    CharacterIdLookupNode *right;
    uint32_t id;
#if UINTPTR_MAX == UINT64_MAX
    uint32_t reserved_14;
#endif
    CharacterIdLookupNode *bucketNext;
    Character *character;
};

#pragma pack(pop)



#endif
