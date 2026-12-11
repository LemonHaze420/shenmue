#include "common/types_dc.h"
#include "shenmue_dc.h"
#include "s1/room_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/collision_dc.h"
#include "s1/file_loader_dc.h"
#include "s1/hlib_dc.h"
#include "s1/lighting_dc.h"
#include "s1/task/map_preview_dc.h"
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"

#include <mathf.h>

uint32_t g_roomRandomState = 0;
Vector3 g_roomOrigin = SHEN_ZERO;
Vector3 g_roomSize = SHEN_ZERO;
RoomModelGroup g_roomModelGroups[7] = {0};
RoomExclusion *g_roomExclusions = nullptr;
RoomExclusion *g_roomExclusionEnd = nullptr;
RoomBuffer *g_roomBuffers = nullptr;
RoomBuffer *g_roomCurrent = nullptr;
RoomBuffer *g_roomRetained = nullptr;
RoomLightParameters g_roomLight = {{1.0f, 1.0f, 1.0f, 1.0f}, 1.0f, 3.0f, 0.79999995f};
RoomModelGroup *const kRoomPlacementGroups[1] = {&g_roomModelGroups[6]};
uint8_t g_roomLzssWindow[0x1000] = {0};

void ROOM_Reset() {
    g_roomRetained = g_roomBuffers;
    for (g_roomCurrent = g_roomBuffers; g_roomCurrent < g_roomBuffers + 2; ++g_roomCurrent) {
        if (g_roomCurrent->query) {
            HLib_FreeTaskDataDefault(((TaskData *)(g_roomCurrent->query)));
            g_roomCurrent->query = nullptr;
        }
        g_roomCurrent->lightEnd = g_roomCurrent->lights;
        g_roomCurrent->instanceEnd = g_roomCurrent->instances;
    }
}

void ROOM_Decompress(SHEN_BYTE *output, const uint8_t *input, int32_t bytes) {
    int32_t index;
    uint32_t flags;
    uint32_t cursor;
    for (index = 0; index < 0xfee; ++index)
        g_roomLzssWindow[index] = 0x20;
    flags = 0;
    cursor = 0xfee;
    for (;;) {
        flags >>= 1;
        if (!(flags & 0x100)) {
            if (!bytes--)
                return;
            flags = *input++ | 0xff00U;
        }
        if (flags & 1U) {
            uint8_t value;
            if (!bytes--)
                return;
            value = *input++;
            *output++ = ((SHEN_BYTE)(value));
            g_roomLzssWindow[cursor] = value;
            cursor = (cursor + 1) & 0xfff;
        } else {
            uint8_t first;
            uint8_t second;
            uint32_t source;
            if (!bytes--)
                return;
            first = *input++;
            if (!bytes--)
                return;
            second = *input++;
            source = first | ((second & 0xf0U) << 4);
            { int32_t index = 0;
for (; index <= (second & 0xfU) + 2; ++index) {
                const uint8_t value = g_roomLzssWindow[source++ & 0xfff];
                *output++ = ((SHEN_BYTE)(value));
                g_roomLzssWindow[cursor] = value;
                cursor = (cursor + 1) & 0xfff;
            }
}
        }
    }
}

void ROOM_ParseModel(RoomModel *model, void *data, uint32_t size) {
    Vector3 offset;
    const float *const footer = ((const float *)(((const SHEN_BYTE *)(data)) + size - 0x30));
    model->radius = footer[7] * 0.5f;
    {
    offset.x = footer[0];
    offset.y = footer[1];
    offset.z = footer[2];
}
    {
    model->halfSize.x = footer[3] * 0.5f;
    model->halfSize.y = footer[4] * 0.5f;
    model->halfSize.z = footer[5] * 0.5f;
}
    model->model = PAKF_CreateModelFromChunk(((PakChunkHeader *)(data)), nullptr);
    model->model->position.x -= offset.x;
    model->model->position.y -= offset.y;
    model->model->position.z -= offset.z;
}

void ROOM_ReadModelGroup(FileState *file, int32_t count, RoomModel *models) {
    void *const headerAllocation = HLib_AllocHeapMemBlock(0x820, ROOM_ALLOCATION);
    RoomModelHeader *const header = ((RoomModelHeader *)((((uintptr_t)(headerAllocation)) + 31) & ~31U));
    void *const compressedAllocation = HLib_AllocHeapMemBlock(0x100000, ROOM_ALLOCATION);
    while (count--) {
        uint32_t size;
    void * data;

        OpenFile(file, header, 0x800);
        FileStatAndProcessIfExists(file);
        size = (header->compressedSize + 0x7ff) & ~0x7ffU;
        OpenFile(file, ((uint8_t *)((((uintptr_t)(compressedAllocation)) + 31) & ~31U)), size);
        FileStatAndProcessIfExists(file);
        size = header->size;
        data = HLib_AllocHeapMemBlock(size, ROOM_ALLOCATION);
        ROOM_Decompress(((SHEN_BYTE *)(data)), ((uint8_t *)((((uintptr_t)(compressedAllocation)) + 31) & ~31U)), ((int32_t)(header->compressedSize)));
        ROOM_ParseModel(models++, data, size);
    }
    HLib_FreeTaskDataDefault(((TaskData *)(compressedAllocation)));
    HLib_FreeTaskDataDefault(((TaskData *)(headerAllocation)));
}

void ROOM_Load() {
    void *const headerAllocation = HLib_AllocHeapMemBlock(0x820, ROOM_ALLOCATION);
    uint32_t *const header = ((uint32_t *)((((uintptr_t)(headerAllocation)) + 31) & ~31U));
    FileState *const file = Archive_GetNextUnusedFileState();
    PrepareDirectoryPathForFile(file, "model/room", "ROOM.BIN");
    {
    int32_t arrayIndex0;
    for (arrayIndex0 = 0; arrayIndex0 < (int32_t)(sizeof(g_roomModelGroups) / sizeof(g_roomModelGroups[0])); ++arrayIndex0) {
        RoomModelGroup *group = &g_roomModelGroups[arrayIndex0];

        OpenFile(file, header, 0x800);
        FileStatAndProcessIfExists(file);
        (*group).count = ((int32_t)(header[0]));
        (*group).models = ((RoomModel *)(HLib_AllocHeapMemBlock((*group).count * sizeof(RoomModel), ROOM_ALLOCATION)));
        ROOM_ReadModelGroup(file, (*group).count, (*group).models);
    
    }
}
    CloseFile(file);
    HLib_FreeTaskDataDefault(((TaskData *)(headerAllocation)));
    g_roomExclusions = ((RoomExclusion *)(HLib_AllocHeapMemBlock(0x70, ROOM_ALLOCATION)));
    g_roomBuffers = ((RoomBuffer *)(HLib_AllocHeapMemBlock(0x1d0a0, ROOM_ALLOCATION)));
    for (g_roomCurrent = g_roomBuffers; g_roomCurrent < g_roomBuffers + 2; ++g_roomCurrent)
        g_roomCurrent->query = nullptr;
    ROOM_Reset();
}

void ROOM_RotateVector(float degrees, Vector3 *vector) {
    float z;
    const float radians = degrees * 0.017453276f;
    const float cosine = SHEN_COS(radians);
    const float sine = SHEN_SIN(radians);
    float x = sine * vector->z;
    x = __builtin_fmaf(cosine, vector->x, x);
    z = cosine * vector->z - sine * vector->x;
    vector->x = x;
    vector->z = z;
}

void ROOM_CopyVector(Vector3 *destination, const Vector3 *source) {
    *destination = *source;
}

void ROOM_SubtractVector(const Vector3 *first, const Vector3 *second, Vector3 *result) {
    result->x = first->x - second->x;
    result->y = first->y - second->y;
    result->z = first->z - second->z;
}

void ROOM_BuildCollision() {
    uint32_t index;
    uint32_t *cursor;
    RoomInstance *instance;
    uint32_t geometryOffset;
    uint32_t metadataOffset;
    uint32_t section;
    const float minimumX = g_roomOrigin.x;
    const float minimumZ = g_roomOrigin.z;
    const float maximumX = g_roomOrigin.x + g_roomSize.x;
    const float maximumZ = g_roomOrigin.z + g_roomSize.z;
    uint32_t *const collision = ((uint32_t *)(g_roomCurrent->collision));
    uint32_t * offsets;
    uint32_t * metadata;

    collision[0] = COLLISION_COLI;
    collision[1] = 0x38;
    collision[2] = 0;
    collision[3] = 2;
    collision[4] = 5;
    {
float floorPoints[10] = {0};
    floorPoints[0] = minimumX;
    floorPoints[1] = minimumZ;
    floorPoints[2] = maximumX;
    floorPoints[3] = minimumZ;
    floorPoints[4] = maximumX;
    floorPoints[5] = maximumZ;
    floorPoints[6] = minimumX;
    floorPoints[7] = maximumZ;
    floorPoints[8] = minimumX;
    floorPoints[9] = minimumZ;
    for (index = 0; index < 10; ++index)
        collision[index + 5] = ((uint32_t)floatAsU32(floorPoints[index]));
    collision[15] = 0xffffffffU;
    cursor = collision + 16;
    for (instance = g_roomCurrent->instances; instance < g_roomCurrent->instanceEnd; ++instance) {
        Vector3 corner;
        Vector3 width;
        Vector3 depth;
        if (!instance->model || (instance->flags & 1U))
            continue;

        ROOM_CopyVector(&corner, &instance->model->halfSize);
        ROOM_RotateVector(instance->rotation.y, &corner);
        ROOM_SubtractVector(&instance->position, &corner, &corner);
        {
    width.x = instance->model->halfSize.x + instance->model->halfSize.x;
    width.y = g_roomOrigin.y;
    width.z = g_roomOrigin.y;
}
        {
    depth.x = g_roomOrigin.y;
    depth.y = g_roomOrigin.y;
    depth.z = instance->model->halfSize.z + instance->model->halfSize.z;
}
        ROOM_RotateVector(instance->rotation.y, &width);
        ROOM_RotateVector(instance->rotation.y, &depth);
        cursor[0] = 0;
        cursor[1] = 5;
        cursor[2] = ((uint32_t)floatAsU32(corner.x));
        cursor[3] = ((uint32_t)floatAsU32(-corner.z));
        cursor[4] = ((uint32_t)floatAsU32(width.x));
        cursor[5] = ((uint32_t)floatAsU32(-width.z));
        cursor[6] = ((uint32_t)floatAsU32(depth.x));
        cursor[7] = ((uint32_t)floatAsU32(-depth.z));
        cursor[8] = 0xffffffffU;
        cursor += 9;
        collision[1] += 0x24;
    }
    cursor[0] = COLLISION_HGHT;
    cursor[1] = 4;
    cursor[2] = 0xffffffffU;
    cursor[3] = COLLISION_EVNT;
    cursor[4] = 4;
    cursor[5] = 0xffffffffU;
    cursor[6] = COLLISION_UNDU;
    cursor[7] = 0x30;
    { uint32_t index = 8;
for (; index < 12; ++index)
        cursor[index] = ((uint32_t)floatAsU32(g_roomOrigin.y));
}
    cursor[12] = 5;
    cursor[13] = ((uint32_t)floatAsU32(minimumX));
    cursor[14] = ((uint32_t)floatAsU32(minimumZ));
    cursor[15] = ((uint32_t)floatAsU32(g_roomSize.x));
    cursor[16] = 0;
    cursor[17] = 0;
    cursor[18] = ((uint32_t)floatAsU32(g_roomSize.z));
    cursor[19] = 0xffffffffU;
    cursor[20] = COLLISION_SOND;
    cursor[21] = 4;
    cursor[22] = 0xffffffffU;
    cursor[23] = COLLISION_PROP;
    cursor[24] = 4;
    cursor[25] = 0xffffffffU;
    cursor[26] = 0;
    cursor[27] = 0;
    offsets = cursor + 28;
    offsets[0] = 0;
    metadata = cursor + 34;
    {
uint32_t common[15] = {0};
    common[0] = 0x40;
    common[1] = 1;
    common[2] = 1;
    common[3] = 1;
    common[4] = ((uint32_t)floatAsU32(minimumX));
    common[5] = ((uint32_t)floatAsU32(maximumX));
    common[6] = ((uint32_t)floatAsU32(minimumZ));
    common[7] = ((uint32_t)floatAsU32(maximumZ));
    common[8] = ((uint32_t)floatAsU32(g_roomSize.x));
    common[9] = ((uint32_t)floatAsU32(g_roomSize.z));
    common[10] = ((uint32_t)floatAsU32(g_roomSize.x));
    common[11] = ((uint32_t)floatAsU32(g_roomSize.z));
    common[12] = 0xffffffffU;
    common[13] = 0xffffffffU;
    common[14] = 0xffffffffU;
    metadata[0] = (kRoomQueryTags[0]);
    { uint32_t index = 0;
for (; index < 15; ++index)
        metadata[index + 1] = common[index];
}
    metadata[16] = 0;
    metadata[17] = 0xffffffffU;
    metadata[18] = 8;
    cursor = metadata + 19;
    geometryOffset = 0x40;
    metadataOffset = 0x4c;
    { RoomInstance *instance = g_roomCurrent->instances;
for (; instance < g_roomCurrent->instanceEnd; ++instance) {
        if (instance->model && !(instance->flags & 1U)) {
            *cursor++ = geometryOffset;
            geometryOffset += 0x24;
            metadataOffset += 4;
        }
    }
}
    *cursor++ = 0xffffffffU;
    for (section = 1; section < 6; ++section) {
        offsets[section] = metadataOffset + 4;
        cursor[0] = (kRoomQueryTags[section]);
        { uint32_t index = 0;
for (; index < 15; ++index)
            cursor[index + 1] = common[index];
}
        cursor[16] = 0;
        cursor[17] = 0xffffffffU;
        cursor[18] = section == 3 ? 8 : 0xffffffffU;
        cursor += 19;
        metadataOffset += 0x4c;
        if (section == 3) {
            *cursor++ = 0xffffffffU;
            metadataOffset += 4;
        }
    }
    if (g_roomCurrent->query)
        HLib_FreeTaskDataDefault(((TaskData *)(g_roomCurrent->query)));
    g_roomCurrent->query = COLS_CreateMapQuerySet(((MapInfoSubchunk *)(g_roomCurrent->collision)));

}
}
}

void ROOM_MirrorX(RoomInstance *begin, RoomInstance *end, float width) {
    RoomInstance *instance;
    for (instance = begin; instance < end; ++instance) {
        float *const x = &instance->position.x;
        *x = width - *x;
        instance->rotation.y *= -1.0f;
    }
}

void ROOM_MirrorZ(RoomInstance *begin, RoomInstance *end, float depth) {
    for (; begin < end; ++begin) {
        begin->position.z = depth - begin->position.z;
        begin->rotation.y = 180.0f - begin->rotation.y;
    }
}

void ROOM_ExchangeAxes(RoomInstance *begin, RoomInstance *end) {
    RoomInstance *instance;
    for (instance = begin; instance < end; ++instance) {
        float halfWidth;
        Vector3 *const position = &instance->position;
        const float x = position->x;
        position->x = position->z;
        instance->position.z = x;
        instance->rotation.y += 90.0f;
        halfWidth = instance->halfSize.x;
        instance->halfSize.x = instance->halfSize.y;
        instance->halfSize.y = halfWidth;
    }
}

void ROOM_Translate(RoomInstance *begin, RoomInstance *end, float x, float z) {
    RoomInstance *instance;
    for (instance = begin; instance < end; ++instance) {
        instance->position.x += x;
        instance->position.z += z;
    }
}

void ROOM_GenerateFloor(int32_t leftTiles, int32_t rightTiles, int32_t width, int32_t depth) {
    uint32_t wallIndex;
    uint32_t floorIndex;
    uint32_t ceilingIndex;
    float back;
    int32_t index;
    float right;
    int32_t row;
    float z;
    RoomModel *frontDoor;
    RoomModel *backDoor;
    RoomModel *wall;
    RoomModel *floor;
    RoomModel *ceiling;
    float x;
    RoomModel *light;

    g_roomRandomState = g_roomRandomState * 0x41c64e6dU + 0x3039;
    wallIndex = g_roomRandomState % ((uint32_t)(g_roomModelGroups[2].count));
    g_roomRandomState = g_roomRandomState * 0x41c64e6dU + 0x3039;
    floorIndex = g_roomRandomState % ((uint32_t)(g_roomModelGroups[3].count));
    g_roomRandomState = g_roomRandomState * 0x41c64e6dU + 0x3039;
    ceilingIndex = g_roomRandomState % ((uint32_t)(g_roomModelGroups[4].count));
    frontDoor = g_roomModelGroups[0].models + wallIndex;
    backDoor = g_roomModelGroups[1].models + wallIndex;
    wall = g_roomModelGroups[2].models + wallIndex;
    floor = g_roomModelGroups[3].models + floorIndex;
    ceiling = g_roomModelGroups[4].models + ceilingIndex;

    x = g_roomOrigin.x + 0.45f;
    back = g_roomOrigin.z + g_roomSize.z;
    for (index = 1; index < leftTiles; ++index) {
        if (g_roomCurrent->instanceEnd < g_roomCurrent->instances + 256) {
            g_roomCurrent->instanceEnd->model = wall;
            g_roomCurrent->instanceEnd->position.x = x;
            g_roomCurrent->instanceEnd->position.y = 1.3499999f;
            g_roomCurrent->instanceEnd->position.z = g_roomOrigin.z;
            g_roomCurrent->instanceEnd->rotation.x = 0.0f;
            g_roomCurrent->instanceEnd->rotation.y = 0.0f;
            g_roomCurrent->instanceEnd->rotation.z = 0.0f;
            g_roomCurrent->instanceEnd->halfSize.x = -1.0f;
            g_roomCurrent->instanceEnd->halfSize.y = -1.0f;
            g_roomCurrent->instanceEnd->flags = 1;
            ++g_roomCurrent->instanceEnd;
            if (g_roomCurrent->instanceEnd < g_roomCurrent->instances + 256) {
                g_roomCurrent->instanceEnd->model = wall;
                g_roomCurrent->instanceEnd->position.x = x;
                g_roomCurrent->instanceEnd->position.y = 1.3499999f;
                g_roomCurrent->instanceEnd->position.z = back;
                g_roomCurrent->instanceEnd->rotation.x = 0.0f;
                g_roomCurrent->instanceEnd->rotation.y = 180.0f;
                g_roomCurrent->instanceEnd->rotation.z = 0.0f;
                g_roomCurrent->instanceEnd->halfSize.x = -1.0f;
                g_roomCurrent->instanceEnd->halfSize.y = -1.0f;
                g_roomCurrent->instanceEnd->flags = 1;
                ++g_roomCurrent->instanceEnd;
            }
        }
        x += 0.9f;
    }
    x += 0.45f;
    back += backDoor->halfSize.z;
    if (g_roomCurrent->instanceEnd < g_roomCurrent->instances + 256) {
        g_roomCurrent->instanceEnd->model = frontDoor;
        g_roomCurrent->instanceEnd->position.x = x;
        g_roomCurrent->instanceEnd->position.y = 1.3499999f;
        g_roomCurrent->instanceEnd->position.z = g_roomOrigin.z;
        g_roomCurrent->instanceEnd->rotation.x = 0.0f;
        g_roomCurrent->instanceEnd->rotation.y = 0.0f;
        g_roomCurrent->instanceEnd->rotation.z = 0.0f;
        g_roomCurrent->instanceEnd->halfSize.x = -1.0f;
        g_roomCurrent->instanceEnd->halfSize.y = -1.0f;
        g_roomCurrent->instanceEnd->flags = 1;
        ++g_roomCurrent->instanceEnd;
        if (g_roomCurrent->instanceEnd < g_roomCurrent->instances + 256) {
            g_roomCurrent->instanceEnd->model = backDoor;
            g_roomCurrent->instanceEnd->position.x = x;
            g_roomCurrent->instanceEnd->position.y = 1.3499999f;
            g_roomCurrent->instanceEnd->position.z = back;
            g_roomCurrent->instanceEnd->rotation.x = 0.0f;
            g_roomCurrent->instanceEnd->rotation.y = 0.0f;
            g_roomCurrent->instanceEnd->rotation.z = 0.0f;
            g_roomCurrent->instanceEnd->halfSize.x = -1.0f;
            g_roomCurrent->instanceEnd->halfSize.y = -1.0f;
            g_roomCurrent->instanceEnd->flags = 1;
            ++g_roomCurrent->instanceEnd;
        }
    }
    x += 1.3499999f;
    back -= backDoor->halfSize.z;
    for (index = 1; index < rightTiles; ++index) {
        if (g_roomCurrent->instanceEnd < g_roomCurrent->instances + 256) {
            g_roomCurrent->instanceEnd->model = wall;
            g_roomCurrent->instanceEnd->position.x = x;
            g_roomCurrent->instanceEnd->position.y = 1.3499999f;
            g_roomCurrent->instanceEnd->position.z = g_roomOrigin.z;
            g_roomCurrent->instanceEnd->rotation.x = 0.0f;
            g_roomCurrent->instanceEnd->rotation.y = 0.0f;
            g_roomCurrent->instanceEnd->rotation.z = 0.0f;
            g_roomCurrent->instanceEnd->halfSize.x = -1.0f;
            g_roomCurrent->instanceEnd->halfSize.y = -1.0f;
            g_roomCurrent->instanceEnd->flags = 1;
            ++g_roomCurrent->instanceEnd;
            if (g_roomCurrent->instanceEnd < g_roomCurrent->instances + 256) {
                g_roomCurrent->instanceEnd->model = wall;
                g_roomCurrent->instanceEnd->position.x = x;
                g_roomCurrent->instanceEnd->position.y = 1.3499999f;
                g_roomCurrent->instanceEnd->position.z = back;
                g_roomCurrent->instanceEnd->rotation.x = 0.0f;
                g_roomCurrent->instanceEnd->rotation.y = 180.0f;
                g_roomCurrent->instanceEnd->rotation.z = 0.0f;
                g_roomCurrent->instanceEnd->halfSize.x = -1.0f;
                g_roomCurrent->instanceEnd->halfSize.y = -1.0f;
                g_roomCurrent->instanceEnd->flags = 1;
                ++g_roomCurrent->instanceEnd;
            }
        }
        x += 0.9f;
    }
    z = g_roomOrigin.z + 0.45f;
    right = g_roomOrigin.x + g_roomSize.x;
    for (index = 0; index < depth; ++index) {
        if (g_roomCurrent->instanceEnd < g_roomCurrent->instances + 256) {
            g_roomCurrent->instanceEnd->model = wall;
            g_roomCurrent->instanceEnd->position.x = g_roomOrigin.x;
            g_roomCurrent->instanceEnd->position.y = 1.3499999f;
            g_roomCurrent->instanceEnd->position.z = z;
            g_roomCurrent->instanceEnd->rotation.x = 0.0f;
            g_roomCurrent->instanceEnd->rotation.y = 90.0f;
            g_roomCurrent->instanceEnd->rotation.z = 0.0f;
            g_roomCurrent->instanceEnd->halfSize.x = -1.0f;
            g_roomCurrent->instanceEnd->halfSize.y = -1.0f;
            g_roomCurrent->instanceEnd->flags = 1;
            ++g_roomCurrent->instanceEnd;
            if (g_roomCurrent->instanceEnd < g_roomCurrent->instances + 256) {
                g_roomCurrent->instanceEnd->model = wall;
                g_roomCurrent->instanceEnd->position.x = right;
                g_roomCurrent->instanceEnd->position.y = 1.3499999f;
                g_roomCurrent->instanceEnd->position.z = z;
                g_roomCurrent->instanceEnd->rotation.x = 0.0f;
                g_roomCurrent->instanceEnd->rotation.y = 270.0f;
                g_roomCurrent->instanceEnd->rotation.z = 0.0f;
                g_roomCurrent->instanceEnd->halfSize.x = -1.0f;
                g_roomCurrent->instanceEnd->halfSize.y = -1.0f;
                g_roomCurrent->instanceEnd->flags = 1;
                ++g_roomCurrent->instanceEnd;
            }
        }
        z += 0.9f;
    }
    z = g_roomOrigin.z + 0.45f;
    for (row = 0; row < depth; ++row) {
        int32_t column;
        x = g_roomOrigin.x + 0.45f;
        for (column = 0; column < width; ++column) {
            if (g_roomCurrent->instanceEnd < g_roomCurrent->instances + 256) {
                g_roomCurrent->instanceEnd->model = floor;
                g_roomCurrent->instanceEnd->position.x = x;
                g_roomCurrent->instanceEnd->position.y = 0.0f;
                g_roomCurrent->instanceEnd->position.z = z;
                g_roomCurrent->instanceEnd->rotation.x = 0.0f;
                g_roomCurrent->instanceEnd->rotation.y = 0.0f;
                g_roomCurrent->instanceEnd->rotation.z = 0.0f;
                g_roomCurrent->instanceEnd->halfSize.x = -1.0f;
                g_roomCurrent->instanceEnd->halfSize.y = -1.0f;
                g_roomCurrent->instanceEnd->flags = 1;
                ++g_roomCurrent->instanceEnd;
            }
            if (g_roomCurrent->instanceEnd < g_roomCurrent->instances + 256) {
                g_roomCurrent->instanceEnd->model = ceiling;
                g_roomCurrent->instanceEnd->position.x = x;
                g_roomCurrent->instanceEnd->position.y = 2.6999998f;
                g_roomCurrent->instanceEnd->position.z = z;
                g_roomCurrent->instanceEnd->rotation.x = 0.0f;
                g_roomCurrent->instanceEnd->rotation.y = 0.0f;
                g_roomCurrent->instanceEnd->rotation.z = 0.0f;
                g_roomCurrent->instanceEnd->halfSize.x = -1.0f;
                g_roomCurrent->instanceEnd->halfSize.y = -1.0f;
                g_roomCurrent->instanceEnd->flags = 1;
                ++g_roomCurrent->instanceEnd;
            }
            x += 0.9f;
        }
        z += 0.9f;
    }
    g_roomRandomState = g_roomRandomState * 0x41c64e6dU + 0x3039;
    light = g_roomModelGroups[5].models + g_roomRandomState % ((uint32_t)(g_roomModelGroups[5].count));
    if (g_roomCurrent->instanceEnd < g_roomCurrent->instances + 256) {
        g_roomCurrent->instanceEnd->model = light;
        g_roomCurrent->instanceEnd->position.x = SHEN_FMA(0.5f, g_roomSize.x, g_roomOrigin.x);
        g_roomCurrent->instanceEnd->position.y = -light->halfSize.y + 2.6999998f;
        g_roomCurrent->instanceEnd->position.z = SHEN_FMA(0.5f, g_roomSize.z, g_roomOrigin.z);
        g_roomCurrent->instanceEnd->rotation.x = 0.0f;
        g_roomCurrent->instanceEnd->rotation.y = 0.0f;
        g_roomCurrent->instanceEnd->rotation.z = 0.0f;
        g_roomCurrent->instanceEnd->halfSize.x = -1.0f;
        g_roomCurrent->instanceEnd->halfSize.y = -1.0f;
        g_roomCurrent->instanceEnd->flags = 1;
        ++g_roomCurrent->instanceEnd;
    }
}

void ROOM_AddRandomModel(RoomModelGroup *group, float *width, float *depth) {
    RoomModel * model;

    g_roomRandomState = g_roomRandomState * 0x41c64e6dU + 0x3039;
    model = group->models + g_roomRandomState % ((uint32_t)(group->count));
    if (g_roomCurrent->instanceEnd < g_roomCurrent->instances + 256) {
        RoomInstance *const instance = g_roomCurrent->instanceEnd;
        instance->model = model;
        instance->position = model->halfSize;
        {
    instance->rotation.x = 0.0f;
    instance->rotation.y = 0.0f;
    instance->rotation.z = 0.0f;
}
        {
    instance->halfSize.x = model->halfSize.x;
    instance->halfSize.y = model->halfSize.z;
}
        instance->flags = 0;
        ++g_roomCurrent->instanceEnd;
    }
    *width = model->halfSize.x + model->halfSize.x;
    *depth = model->halfSize.z + model->halfSize.z;
}

float ROOM_TryPlaceModel(float x, float width, float depth, RoomModelGroup *group, float *modelDepth) {
    float sizeX;
    float sizeZ;
    RoomInstance *const begin = g_roomCurrent->instanceEnd;

    ROOM_AddRandomModel(group, &sizeX, &sizeZ);
    if (x + sizeX < width && sizeZ < depth) {
        ROOM_Translate(begin, g_roomCurrent->instanceEnd, x, 0.0f);
        *modelDepth = sizeZ;
        return x + sizeX;
    }
    g_roomCurrent->instanceEnd = begin;
    return -1.0f;
}

float ROOM_PlaceRow(RoomPlacement *placement) {
    float width;
    float depth;
    float maximumDepth;
    float x;
    float next;
    float modelDepth;
    RoomInstance *const begin = g_roomCurrent->instanceEnd;
    width = placement->flags & 4U ? placement->size.y : placement->size.x;
    depth = placement->flags & 4U ? placement->size.x : placement->size.y;
    maximumDepth = 0.0f;
    x = 0.0f;
    for (;;) {
        RoomModelGroup *group;
        g_roomRandomState = g_roomRandomState * 0x41c64e6dU + 0x3039;
        group = placement->groups[g_roomRandomState % ((uint32_t)(placement->groupCount))];
        next = ROOM_TryPlaceModel(x, width, depth, group, &modelDepth);
        if (next < 0.0f)
            break;
        x = next;
        if (maximumDepth < modelDepth)
            maximumDepth = modelDepth;
    }
    if (placement->flags & 4U)
        ROOM_ExchangeAxes(begin, g_roomCurrent->instanceEnd);
    if (placement->flags & 8U)
        ROOM_MirrorX(begin, g_roomCurrent->instanceEnd, placement->size.x);
    if (placement->flags & 0x10U)
        ROOM_MirrorZ(begin, g_roomCurrent->instanceEnd, placement->size.y);
    ROOM_Translate(begin, g_roomCurrent->instanceEnd, placement->position.x, placement->position.y);
    return maximumDepth;
}

RoomExclusion *ROOM_FindExclusion(RoomInstance *instance) {
    RoomExclusion *exclusion;
    const float minimumX = instance->position.x - instance->halfSize.x;
    const float maximumX = instance->position.x + instance->halfSize.x;
    const float minimumZ = instance->position.z - instance->halfSize.y;
    const float maximumZ = instance->position.z + instance->halfSize.y;
    for (exclusion = g_roomExclusions; exclusion < g_roomExclusionEnd; ++exclusion) {
        if (minimumX < exclusion->position.x + exclusion->halfSize.x && exclusion->position.x - exclusion->halfSize.x < maximumX &&
            minimumZ < exclusion->position.y + exclusion->halfSize.y && exclusion->position.y - exclusion->halfSize.y < maximumZ)
            return exclusion;
    }
    return nullptr;
}

MapQuerySet *ROOM_GetQuery() {
    return g_roomCurrent->query;
}

void ROOM_DrawModels(const Matrix4x4 *matrix) {
    RoomInstance *instance;
    Matrix4x4_Push(nullptr);
    for (instance = g_roomCurrent->instances; instance < g_roomCurrent->instanceEnd; ++instance) {
        if (instance->model) {
            LoadMatrix(matrix);
            Matrix4x4_Multiply(&instance->transform);
            MT5_DrawBuiltInOpaque(instance->model->model);
        }
    }
    Matrix4x4_Pop(1);
}

void ROOM_InitializeTransforms(const Matrix4x4 *matrix) {
    RoomLight *light;
    uint32_t index;
    RoomInstance *instance;
    uint32_t lightIndex = 12;
    for (light = g_roomCurrent->lights; light < g_roomCurrent->lightEnd; ++light, ++lightIndex) {
        Vector3 position;
        Vector4 transformed;
        TransformPosition(&light->position, &transformed);
        {
    position.x = transformed.x;
    position.y = transformed.y;
    position.z = transformed.z;
}
        SetLightDirectionVectorByIndex(lightIndex, &position);
        SetLightBaseType(lightIndex, 3);
        SetRGBStruct(lightIndex, &light->parameters->colour);
        SetLightIntensity(lightIndex, light->parameters->intensity);
        SetLightFalloffRangeByIndex(lightIndex, light->parameters->range);
        SetLightFalloff(lightIndex, light->parameters->falloff);
        lightSetSlotEnabled(lightIndex, 1);
    }
    for (index = 0; index < 4; ++index)
        lightSetSlotEnabled(lightIndex++, 0);
    for (instance = g_roomCurrent->instances; instance < g_roomCurrent->instanceEnd; ++instance) {
        int32_t yaw;
        int32_t pitch;
        Matrix4x4_Push(nullptr);
        Matrix4x4_preTranslate(instance->position.x, instance->position.y + 0.0009999999f, instance->position.z);
        yaw = ((int32_t)((instance->rotation.y * 8192.0f) / 45.0f));
        Matrix4x4_RotateAroundY_Wrapper(yaw & 0xffff);
        pitch = ((int32_t)((instance->rotation.x * 8192.0f) / 45.0f));
        Matrix4x4_RotateAroundX_Wrapper(pitch & 0xffff);
        GetMatrix(&instance->transform);
        Matrix4x4_Pop(1);
    }
    g_mapPreviewCallback = ROOM_DrawModels;
    ROOM_DrawModels(matrix);
}

void ROOM_Initialize(uint32_t seed, int32_t width, int32_t depth) {
    const int32_t left = width >> 1;
    const int32_t right = width - left;
    {
    g_roomOrigin.x = -(((float)(left)) * 0.9f);
    g_roomOrigin.y = 0.0f;
    g_roomOrigin.z = -(((float)(depth - (depth >> 1))) * 0.9f);
}
    {
    g_roomSize.x = ((float)(width)) * 0.9f;
    g_roomSize.y = kRoomHeight;
    g_roomSize.z = ((float)(depth)) * 0.9f;
}
    g_roomCurrent = g_roomBuffers;
    g_roomCurrent->lightEnd = g_roomCurrent->lights;
    if (g_lightStateMode == 2) {
        float *channel;
        Vector4 ambient;
        GetGlobalSceneLighting(&ambient);
        g_roomLight.colour.y = ambient.y * 3.0f;
        g_roomLight.colour.z = ambient.z * 3.0f;
        g_roomLight.colour.w = ambient.w * 3.0f;
        for (channel = &g_roomLight.colour.y; channel <= &g_roomLight.colour.w; ++channel) {
            if (*channel < 0.0f)
                *channel = 0.0f;
            else if (*channel > 1.0f)
                *channel = 1.0f;
        }
        if (g_roomCurrent->lightEnd < g_roomCurrent->lights + 4) {
            float x;
            float z;
            float half;
            RoomLight *const light = g_roomCurrent->lightEnd;
            light->parameters = &g_roomLight;
            x = g_roomOrigin.x;
            z = g_roomOrigin.z;
            half = 0.5f;
            {
    float fmaValue0 = x;
    float fmaValue1 = z;
    float fmaValue2 = half;
    float fmaValue3 = g_roomSize.x;
    float fmaValue4 = g_roomSize.z;
    fmaValue0 = SHEN_FMA(fmaValue2, fmaValue3, fmaValue0);
    fmaValue1 = SHEN_FMA(fmaValue2, fmaValue4, fmaValue1);
    x = fmaValue0;
    z = fmaValue1;
}
            {
    light->position.x = x;
    light->position.y = 1.3499999f;
    light->position.z = z;
}
            ++g_roomCurrent->lightEnd;
        }
    }
    g_roomRandomState = seed;
    g_roomCurrent->instanceEnd = g_roomCurrent->instances;
    ROOM_GenerateFloor(left, right, width, depth);
    g_roomExclusionEnd = g_roomExclusions;
    {
    g_roomExclusionEnd->position.x = 0.0f;
    g_roomExclusionEnd->position.y = g_roomOrigin.z;
}
    {
    g_roomExclusionEnd->halfSize.x = g_roomSize.x;
    g_roomExclusionEnd->halfSize.y = 0.45f;
}
    ++g_roomExclusionEnd;
}

void ROOM_Finish() {
    float occupied;
    RoomInstance *instance;
    RoomPlacement placement = {0};
    placement.position.x = g_roomOrigin.x;
    placement.position.y = g_roomOrigin.z;
    placement.size.x = g_roomSize.x;
    placement.size.y = g_roomSize.z;
    placement.flags = 0x1a;
    placement.groups = kRoomPlacementGroups;
    placement.groupCount = 1;
    occupied = ROOM_PlaceRow(&placement);
    placement.size.y -= occupied;
    placement.flags = 0x14;
    occupied = ROOM_PlaceRow(&placement);
    placement.position.x += occupied;
    placement.size.x -= occupied;
    placement.flags = 2;
    occupied = ROOM_PlaceRow(&placement);
    placement.position.y += occupied;
    placement.size.y -= occupied;
    placement.flags = 0x1c;
    ROOM_PlaceRow(&placement);
    for (instance = g_roomCurrent->instances; instance < g_roomCurrent->instanceEnd; ++instance) {
        if (ROOM_FindExclusion(instance))
            instance->model = nullptr;
    }
    ROOM_BuildCollision();
    g_mapPreviewCallback = ROOM_InitializeTransforms;
}

void ROOM_Generate(uint32_t seed, int32_t width, int32_t depth) {
    ROOM_Reset();
    ROOM_Initialize(seed, width, depth);
    ROOM_Finish();
}

void ROOM_GenerateWithExclusion(uint32_t seed, int32_t width, int32_t depth, const Vector2 *first, const Vector2 *second) {
    float delta;
    float halfWidth;
    float halfDepth;
    delta = (first->x - second->x) * 0.5f;
    halfWidth = delta < 0.0f ? -delta : delta;
    delta = (first->y - second->y) * 0.5f;
    halfDepth = delta < 0.0f ? -delta : delta;
    ROOM_Initialize(seed, width, depth);
    g_roomExclusionEnd->position.x = (first->x < second->x ? first->x : second->x) + halfWidth;
    g_roomExclusionEnd->position.y = (first->y < second->y ? first->y : second->y) + halfDepth;
    g_roomExclusionEnd->halfSize.x = halfWidth;
    g_roomExclusionEnd->halfSize.y = halfDepth;
    ++g_roomExclusionEnd;
    ROOM_Finish();
}

#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_DEMO)
const shen_name kRoomQueryTags[] = {SHEN_NAME4('c', 'o', 'l', 'i'), SHEN_NAME4('h', 'g', 'h', 't'), SHEN_NAME4('e', 'v', 'n', 't'),
    SHEN_NAME4('u', 'n', 'd', 'u'), SHEN_NAME4('s', 'o', 'n', 'd'), SHEN_NAME4('p', 'r', 'o', 'p')};
#endif
