#include "shenmue_dc.h"
#include "s1/collision_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/ctrl_dc.h"
#include "s1/task/char_dc.h"
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include <mathf.h>
#include <string.h>

uint32_t g_collisionTransformEnabled = 0;
Matrix4x4 g_collisionTransform = SHEN_ZERO;

void COLS_ApplyParentQueryTransform(SHEN_CONST CharacterNode *node) {
    if (!node)
        return;
    if (((const CharacterIdTransform *)(node))->collisionData) {
        g_activeMapQuerySet = ((MapQuerySet *)(((void *)(((const CharacterIdTransform *)(node))->collisionData))));
        return;
    }
    COLS_ApplyParentQueryTransform(node->child);
    Matrix4x4_preTranslate(node->position.x, node->position.y, node->position.z);
    if (node->rotation.z)
        Matrix4x4_RotateAroundZ_Wrapper(node->rotation.z);
    if (node->rotation.y)
        Matrix4x4_RotateAroundY_Wrapper(node->rotation.y);
    if (node->rotation.x)
        Matrix4x4_RotateAroundX_Wrapper(node->rotation.x);
    g_collisionTransformEnabled = 1;
}

int32_t COLS_BindQueryGrids(const int32_t *offsets) {
    const SHEN_BYTE *base;
    int32_t index;
    int32_t present[6];
    int32_t count;
    memset(present, 0, sizeof(present));
    count = 0;
    if (g_activeMapQuerySet->collision) {
        present[count] = offsets[count];
        ++count;
    }
    if (g_activeMapQuerySet->height) {
        present[count] = offsets[count];
        ++count;
    }
    if (g_activeMapQuerySet->event) {
        present[count] = offsets[count];
        ++count;
    }
    if (g_activeMapQuerySet->undo) {
        present[count] = offsets[count];
        ++count;
    }
    if (g_activeMapQuerySet->sound) {
        present[count] = offsets[count];
        ++count;
    }
    if (g_activeMapQuerySet->property) {
        present[count] = offsets[count];
        ++count;
    }
    base = ((const SHEN_BYTE *)(offsets + count));
    for (index = 0; index < count; ++index) {
        if (present[index] != -1) {
            MapQueryGridBinding *binding;
            const MapQueryGridHeader *header;
            if (present[index] % 4)
                return 0;
            binding = ((MapQueryGridBinding *)(((SHEN_BYTE *)(g_collisionGridBindings)) + ((int8_t)(((uint32_t)(index)) * sizeof(MapQueryGridBinding)))));
            header = ((const MapQueryGridHeader *)(base + present[index]));
            binding->header = header;
            binding->cellOffsets = ((const int32_t *)(((const SHEN_BYTE *)(header)) + header->cellIndexOffset));
            binding->entries = binding->cellOffsets + (binding->header->cellCount + 1);
        } else {
            MapQueryGridBinding *binding =
                ((MapQueryGridBinding *)(((SHEN_BYTE *)(g_collisionGridBindings)) + ((int8_t)(((uint32_t)(index)) * sizeof(MapQueryGridBinding)))));
            binding->header = nullptr;
            binding->cellOffsets = nullptr;
            binding->entries = nullptr;
        }
    }
    return 1;
}

int32_t COLS_HasMapQueryData(int32_t section) {
    int32_t result;
    const MapQuerySet *set = g_activeMapQuerySet;
    if (!set)
        return 0;
    switch (section) {
    case 1:
        result = set->collision ? 1 : 0;
        break;
    case 2:
        result = set->height ? 1 : 0;
        break;
    case 3:
        result = set->event ? 1 : 0;
        break;
    case 4:
        result = set->undo ? 1 : 0;
        break;
    case 5:
        result = set->sound ? 1 : 0;
        break;
    case 6:
        result = set->property ? 1 : 0;
        break;
    default:
        result = 0;
        break;
    }
    return result;
}

int32_t COLS_SelectMapQuerySection(int32_t section) {
    MapQuerySet *set = MAPCTRL_GetMapQuerySet(section);
    g_activeMapQuerySet = set;
    if (set && set->sectionOffsetTable && COLS_BindQueryGrids(((const int32_t *)(set->sectionOffsetTable))) == 1)
        return 1;
    return 0;
}

void COLS_SelectCharacterMapQuery(CharacterNode *node) {
    g_activeMapQuerySet = MAPCTRL_GetMapQuerySet(((const CharacterIdTransform *)(node))->layer);
    if (!g_activeMapQuerySet)
        return;
    g_collisionTransformEnabled = 0;
    PushUnitMatrix();
    COLS_ApplyParentQueryTransform(node->child);
    GetMatrix(&g_collisionTransform);
    MATRIX_CALL(Pop)(1);
    if (g_activeMapQuerySet->sectionOffsetTable) {
        if (COLS_BindQueryGrids(((const int32_t *)(g_activeMapQuerySet->sectionOffsetTable))) == 1)
            return;
    }
}

void COLS_NormalizeQuery(void *destination, const void *source) {
    CollisionQuery *output = ((CollisionQuery *)(destination));
    const CollisionQuery *input = ((const CollisionQuery *)(source));
    int32_t index;
    Vector3 point;
    switch (input->mode) {
    case CQ_Circle:
        point.x = input->shape.circle.center.x;
        point.y = 0.0f;
        point.z = input->shape.circle.center.y;
        if (g_collisionTransformEnabled) {
            Matrix4x4_Push(nullptr);
            LoadMatrix(&g_collisionTransform);
            Matrix4x4_TransformPoint(&point, &point);
            MATRIX_CALL(Pop)(1);
        }
        output->shape.circle.center.x = point.x;
        output->shape.circle.center.y = -point.z;
        output->shape.circle.radius = input->shape.circle.radius;
        output->mode = CQ_Circle;
        break;
    case CQ_Strip:
    case CQ_Capsule:
        output->shape.line.width = input->shape.line.width;
    case CQ_Line:
        if (g_collisionTransformEnabled) {
            Matrix4x4_Push(nullptr);
            LoadMatrix(&g_collisionTransform);
            point.x = input->shape.line.end.x;
            point.y = 0.0f;
            point.z = input->shape.line.end.y;
            Matrix4x4_TransformPoint(&point, &point);
            output->shape.line.end.x = point.x;
            output->shape.line.end.y = -point.z;
            point.x = input->shape.line.start.x;
            point.y = 0.0f;
            point.z = input->shape.line.start.y;
            Matrix4x4_TransformPoint(&point, &point);
            output->shape.line.start.x = point.x;
            output->shape.line.start.y = -point.z;
            MATRIX_CALL(Pop)(1);
        } else {
            output->shape.line.end.x = input->shape.line.end.x;
            output->shape.line.end.y = -input->shape.line.end.y;
            output->shape.line.start.x = input->shape.line.start.x;
            output->shape.line.start.y = -input->shape.line.start.y;
        }
        output->mode = input->mode;
        break;
    case CQ_Point:
        point.x = input->shape.point.x;
        point.y = 0.0f;
        point.z = input->shape.point.y;
        if (g_collisionTransformEnabled) {
            Matrix4x4_Push(nullptr);
            LoadMatrix(&g_collisionTransform);
            Matrix4x4_TransformPoint(&point, &point);
            MATRIX_CALL(Pop)(1);
        }
        output->shape.point.x = point.x;
        output->shape.point.y = -point.z;
        output->mode = CQ_Point;
        break;
    case CQ_Triangle:
        if (g_collisionTransformEnabled) {
            Matrix4x4_Push(nullptr);
            LoadMatrix(&g_collisionTransform);
            for (index = 0; index < 3; ++index) {
                point.x = input->shape.triangle[index].x;
                point.y = 0.0f;
                point.z = input->shape.triangle[index].y;
                Matrix4x4_TransformPoint(&point, &point);
                output->shape.triangle[index].x = point.x;
                output->shape.triangle[index].y = -point.z;
            }
            MATRIX_CALL(Pop)(1);
        } else {
            for (index = 0; index < 3; ++index) {
                output->shape.triangle[index].x = input->shape.triangle[index].x;
                output->shape.triangle[index].y = -input->shape.triangle[index].y;
            }
        }
        output->mode = CQ_Triangle;
        break;
    case CQ_Parallelogram:
        if (g_collisionTransformEnabled) {
            Matrix4x4_Push(nullptr);
            LoadMatrix(&g_collisionTransform);
            point.x = input->shape.parallelogram.origin.x;
            point.y = 0.0f;
            point.z = input->shape.parallelogram.origin.y;
            Matrix4x4_TransformPoint(&point, &point);
            output->shape.parallelogram.origin.x = point.x;
            output->shape.parallelogram.origin.y = -point.z;
            point.x = input->shape.parallelogram.edgeA.x;
            point.y = 0.0f;
            point.z = input->shape.parallelogram.edgeA.y;
            Matrix4x4_Transform(&point, &point);
            output->shape.parallelogram.edgeA.x = point.x;
            output->shape.parallelogram.edgeA.y = -point.z;
            point.x = input->shape.parallelogram.edgeB.x;
            point.y = 0.0f;
            point.z = input->shape.parallelogram.edgeB.y;
            Matrix4x4_Transform(&point, &point);
            output->shape.parallelogram.edgeB.x = point.x;
            output->shape.parallelogram.edgeB.y = -point.z;
            MATRIX_CALL(Pop)(1);
        } else {
            output->shape.parallelogram.origin.x = input->shape.parallelogram.origin.x;
            output->shape.parallelogram.origin.y = -input->shape.parallelogram.origin.y;
            output->shape.parallelogram.edgeA.x = input->shape.parallelogram.edgeA.x;
            output->shape.parallelogram.edgeA.y = -input->shape.parallelogram.edgeA.y;
            output->shape.parallelogram.edgeB.x = input->shape.parallelogram.edgeB.x;
            output->shape.parallelogram.edgeB.y = -input->shape.parallelogram.edgeB.y;
        }
        output->mode = CQ_Parallelogram;
        break;
    case CQ_Unknown9:
        if (g_collisionTransformEnabled) {
            Matrix4x4_Push(nullptr);
            LoadMatrix(&g_collisionTransform);
            point.x = input->shape.extended9.position.x;
            point.y = 0.0f;
            point.z = input->shape.extended9.position.y;
            Matrix4x4_TransformPoint(&point, &point);
            output->shape.extended9.position.x = point.x;
            output->shape.extended9.position.y = -point.z;
            point.x = input->shape.extended9.direction.x;
            point.y = 0.0f;
            point.z = input->shape.extended9.direction.y;
            Matrix4x4_Transform(&point, &point);
            output->shape.extended9.direction.x = point.x;
            output->shape.extended9.direction.y = -point.z;
            MATRIX_CALL(Pop)(1);
        } else {
            output->shape.extended9.position.x = input->shape.extended9.position.x;
            output->shape.extended9.position.y = -input->shape.extended9.position.y;
            output->shape.extended9.direction.x = input->shape.extended9.direction.x;
            output->shape.extended9.direction.y = -input->shape.extended9.direction.y;
        }
        output->shape.extended9.u.type = CQ_Unknown9;
        output->mode = CQ_Unknown9;
        output->shape.extended9.u1.result = input->shape.extended9.u1.result;
        break;
    case CQ_Unknown10:
        if (g_collisionTransformEnabled) {
            Matrix4x4_Push(nullptr);
            LoadMatrix(&g_collisionTransform);
            point.x = input->shape.extended10.position.x;
            point.y = 0.0f;
            point.z = input->shape.extended10.position.y;
            Matrix4x4_TransformPoint(&point, &point);
            output->shape.extended10.position.x = point.x;
            output->shape.extended10.position.y = -point.z;
            point.x = input->shape.extended10.direction.x;
            point.y = 0.0f;
            point.z = input->shape.extended10.direction.y;
            Matrix4x4_Transform(&point, &point);
            output->shape.extended10.direction.x = point.x;
            output->shape.extended10.direction.y = -point.z;
            MATRIX_CALL(Pop)(1);
        } else {
            output->shape.extended10.position.x = input->shape.extended10.position.x;
            output->shape.extended10.position.y = -input->shape.extended10.position.y;
            output->shape.extended10.direction.x = input->shape.extended10.direction.x;
            output->shape.extended10.direction.y = -input->shape.extended10.direction.y;
        }
        output->shape.extended10.width = input->shape.extended10.width;
        output->shape.extended10.u.type = CQ_Unknown10;
        output->mode = CQ_Unknown10;
        output->shape.extended10.u1.result = input->shape.extended10.u1.result;
        break;
    case CQ_Quad:
        if (g_collisionTransformEnabled) {
            Matrix4x4_Push(nullptr);
            LoadMatrix(&g_collisionTransform);
            for (index = 0; index < 4; ++index) {
                point.x = input->shape.polygon.vertices[index].x;
                point.y = 0.0f;
                point.z = input->shape.polygon.vertices[index].y;
                Matrix4x4_TransformPoint(&point, &point);
                output->shape.polygon.vertices[index].x = point.x;
                output->shape.polygon.vertices[index].y = -point.z;
            }
            MATRIX_CALL(Pop)(1);
        } else {
            for (index = 0; index < 4; ++index) {
                output->shape.polygon.vertices[index].x = input->shape.polygon.vertices[index].x;
                output->shape.polygon.vertices[index].y = -input->shape.polygon.vertices[index].y;
            }
        }
        output->shape.polygon.count = 4;
        output->mode = CQ_Polygon;
        break;
    default:
        break;
    }
}

#pragma inline(COLS_GetQueryGridCell)
static uint32_t COLS_GetQueryGridCell(Vector2i *cell, float x, float z, int32_t section) {
    const MapQueryGridHeader *grid;
    Vector2 relative;
    int32_t cellX;
    int32_t cellZ;
    float margin;
    uint32_t outside = 0;
    const int8_t offset = ((int8_t)(((uint32_t)(section)) * sizeof(MapQueryGridBinding)));
    const MapQueryGridBinding *binding = ((const MapQueryGridBinding *)(((const SHEN_BYTE *)(g_collisionGridBindings)) + offset));
    grid = &(*binding->header);
    margin = grid->borderMargin;
    relative.x = x - grid->minX;
    if (relative.x < 1.1920929e-07f) {
        cellX = 0;
        if (relative.x + margin < 1.1920929e-07f)
            outside = 8;
    } else if (relative.x > grid->spanX) {
        cellX = grid->width - 1;
        if (relative.x - margin > grid->spanX)
            outside = 4;
    } else {
        cellX = ((int32_t)(relative.x / grid->cellSizeX));
        if (cellX < 0)
            cellX = 0;
        else if (cellX >= grid->width)
            --cellX;
    }
    cell->x = cellX;
    relative.y = z + grid->zOrigin;
    if (relative.y < 1.1920929e-07f) {
        cellZ = 0;
        if (relative.y + margin < 1.1920929e-07f)
            outside |= 2;
    } else if (relative.y > grid->spanZ) {
        cellZ = grid->height - 1;
        if (relative.y - margin > grid->spanZ)
            outside |= 1;
    } else {
        cellZ = ((int32_t)(relative.y / grid->cellSizeZ));
        if (cellZ < 0)
            cellZ = 0;
        else if (cellZ >= grid->height)
            --cellZ;
    }
    cell->y = cellZ;
    return outside;
}

int32_t COLS_GetQueryGridBounds(Vector2i *minimum, Vector2i *maximum, const void *query, int32_t section) {
    int32_t result = 0;
    const MapQueryGridHeader *grid;
    float border;
    Vector2 high;
    Vector2 low;
    COLS_GetQueryBounds(query, &low, &high);
    {
    const int8_t offset = ((int8_t)(((uint32_t)(section)) * sizeof(MapQueryGridBinding)));
    const MapQueryGridBinding *binding = ((const MapQueryGridBinding *)(((const SHEN_BYTE *)(g_collisionGridBindings)) + offset));
    grid = &(*binding->header);
    }
    border = grid->borderMargin + grid->borderMargin;
    if (border > high.x - low.x && border > high.y - low.y) {
        if (COLS_GetQueryGridCell(minimum, (low.x + high.x) * 0.5f, -((low.y + high.y) * 0.5f), section))
            result = -1;
        *maximum = *minimum;
    } else {
        uint32_t first = COLS_GetQueryGridCell(minimum, low.x, -high.y, section);
        uint32_t second = COLS_GetQueryGridCell(maximum, high.x, -low.y, section);
        if (first | second) {
            if ((second & 12) && (second & 12) == (first & 12))
                result = -1;
            if ((second & 3) && (second & 3) == (first & 3))
                result = -1;
        }
    }
    return result;
}

int32_t COLS_GetPointGridCell(float x, float z, int32_t section) {
    Vector2i cell;
    COLS_GetQueryGridCell(&cell, x, z, section);
    if (cell.x < 0 ||
        ((const MapQueryGridBinding *)(((const SHEN_BYTE *)(g_collisionGridBindings)) + ((int8_t)(((uint32_t)(section)) * sizeof(MapQueryGridBinding)))))->header->width <= cell.x ||
        cell.y < 0 ||
        ((const MapQueryGridBinding *)(((const SHEN_BYTE *)(g_collisionGridBindings)) + ((int8_t)(((uint32_t)(section)) * sizeof(MapQueryGridBinding)))))->header->height <= cell.y)
        return -1;
    return ((const MapQueryGridBinding *)(((const SHEN_BYTE *)(g_collisionGridBindings)) + ((int8_t)(((uint32_t)(section)) * sizeof(MapQueryGridBinding)))))->header->width * cell.y + cell.x;
}

void COLS_GetQueryBounds(const void *source, Vector2 *minimum, Vector2 *maximum) {
    const CollisionQuery *query = ((const CollisionQuery *)(source));
    Vector2 corners[3];
    CollisionParallelogram strip;
    CollisionBounds bounds;
    const SHEN_BYTE *shape = ((const SHEN_BYTE *)(&query->shape));
    switch (query->mode) {
    case CQ_Point: {
        const Vector2 *point = ((const Vector2 *)(shape));
        *maximum = *point;
        *minimum = *point;
        COLS_OrderQueryBounds(minimum, maximum);
        break;
    }
    case CQ_Line: {
        const CollisionQueryLine *line = ((const CollisionQueryLine *)(shape));
        *minimum = line->end;
        *maximum = line->start;
        COLS_OrderQueryBounds(minimum, maximum);
        break;
    }
    case CQ_Polyline:
    case CQ_Polygon: {
        const CollisionPolygon *polygon = ((const CollisionPolygon *)(shape));
        uint32_t index;
        *maximum = polygon->vertices[0];
        *minimum = polygon->vertices[0];
        for (index = 1; index < polygon->count; ++index) {
            if (minimum->x > polygon->vertices[index].x)
                minimum->x = polygon->vertices[index].x;
            else if (polygon->vertices[index].x > maximum->x)
                maximum->x = polygon->vertices[index].x;
            if (minimum->y > polygon->vertices[index].y)
                minimum->y = polygon->vertices[index].y;
            else if (polygon->vertices[index].y > maximum->y)
                maximum->y = polygon->vertices[index].y;
        }
        break;
    }
    case CQ_Circle: {
        const CollisionCircle *circle = ((const CollisionCircle *)(shape));
        minimum->x = circle->center.x - circle->radius;
        minimum->y = circle->center.y - circle->radius;
        maximum->x = circle->center.x + circle->radius;
        maximum->y = circle->center.y + circle->radius;
        break;
    }
    case CQ_Triangle: {
        const Vector2 *triangle = ((const Vector2 *)(shape));
        *maximum = triangle[0];
        *minimum = triangle[0];
        if (minimum->x > triangle[1].x)
            minimum->x = triangle[1].x;
        else if (triangle[1].x > maximum->x)
            maximum->x = triangle[1].x;
        if (minimum->y > triangle[1].y)
            minimum->y = triangle[1].y;
        else if (triangle[1].y > maximum->y)
            maximum->y = triangle[1].y;
        break;
    }
    case CQ_Parallelogram: {
        const CollisionParallelogram *box = ((const CollisionParallelogram *)(shape));
        int32_t index;
        *maximum = box->origin;
        *minimum = box->origin;
        corners[0].x = box->origin.x + box->edgeA.x;
        corners[0].y = box->origin.y + box->edgeA.y;
        corners[1].x = box->origin.x + box->edgeB.x;
        corners[1].y = box->origin.y + box->edgeB.y;
        corners[2].x = corners[1].x + box->edgeA.x;
        corners[2].y = corners[1].y + box->edgeA.y;
        for (index = 0; index < 3; ++index) {
            if (minimum->x > corners[index].x)
                minimum->x = corners[index].x;
            else if (corners[index].x > maximum->x)
                maximum->x = corners[index].x;
            if (minimum->y > corners[index].y)
                minimum->y = corners[index].y;
            else if (corners[index].y > maximum->y)
                maximum->y = corners[index].y;
        }
        break;
    }
    case CQ_Capsule: {
        const CollisionQueryLine *line = ((const CollisionQueryLine *)(shape));
        if (line->start.x > line->end.x) {
            minimum->x = line->end.x - line->width;
            maximum->x = line->start.x + line->width;
        } else {
            minimum->x = line->start.x - line->width;
            maximum->x = line->end.x + line->width;
        }
        if (line->start.y > line->end.y) {
            minimum->y = line->end.y - line->width;
            maximum->y = line->start.y + line->width;
        } else {
            minimum->y = line->start.y - line->width;
            maximum->y = line->end.y + line->width;
        }
        break;
    }
    case CQ_Strip: {
        const CollisionQueryLine *line = ((const CollisionQueryLine *)(shape));
        COLS_BuildStripParallelogram(line, &strip);
        COLS_GetParallelogramBounds(&strip, &bounds);
        *minimum = bounds.minimum;
        *maximum = bounds.maximum;
        break;
    }
    case CQ_Unknown9: {
        const CollisionRayQuery *ray = ((const CollisionRayQuery *)(shape));
        if (0.0f > ray->direction.x) {
            minimum->x = SHEN_FMA(ray->direction.x, 1.0f, ray->position.x);
            maximum->x = ray->position.x;
        } else {
            minimum->x = ray->position.x;
            maximum->x = SHEN_FMA(ray->direction.x, 1.0f, ray->position.x);
        }
        if (0.0f > ray->direction.y) {
            minimum->y = SHEN_FMA(ray->direction.y, 1.0f, ray->position.y);
            maximum->y = ray->position.y;
        } else {
            minimum->y = ray->position.y;
            maximum->y = SHEN_FMA(ray->direction.y, 1.0f, ray->position.y);
        }
        break;
    }
    case CQ_Unknown10: {
        const CollisionCircleSweepQuery *sweep = ((const CollisionCircleSweepQuery *)(shape));
        if (0.0f > sweep->direction.x) {
            minimum->x = SHEN_FMA(sweep->direction.x, 1.0f, sweep->position.x - sweep->width);
            maximum->x = sweep->position.x + sweep->width;
        } else {
            minimum->x = sweep->position.x - sweep->width;
            maximum->x = SHEN_FMA(sweep->direction.x, 1.0f, sweep->position.x + sweep->width);
        }
        if (0.0f > sweep->direction.y) {
            minimum->y = SHEN_FMA(sweep->direction.y, 1.0f, sweep->position.y - sweep->width);
            maximum->y = sweep->position.y + sweep->width;
        } else {
            minimum->y = sweep->position.y - sweep->width;
            maximum->y = SHEN_FMA(sweep->direction.y, 1.0f, sweep->position.y + sweep->width);
        }
        break;
    }
    default:
        break;
    }
}

#endif
