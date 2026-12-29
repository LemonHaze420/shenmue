#include "shenmue_dc.h"
#include "s1/cloth_model_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)

#include <mathf.h>
#include "common/math_dc.h"

#if   SHENMUE_IS_S1
#define CLMD_COLUMNS(chain, row) ((chain)->columns)
#define CLMD_NODE(chain, row, column) ((chain)->nodes[(chain)->columns * (row) + (column)])
#else
#define CLMD_COLUMNS(chain, row) ((chain)->columns[row])
#define CLMD_NODE(chain, row, column) ((chain)->nodes[row][column])
#endif

void CLMD_InitializeGrid(ClothChain *chain) {
#if SHENMUE_IS_S1
#else
    float tolerance;
#endif
    uint8_t row;
    uint8_t index;
    uint8_t first;
    uint8_t passes;
    uint8_t lastRow;
    uint8_t minimumIndex[2];
#if SHENMUE_IS_S1
    uint8_t columns[9];
#endif
#if SHENMUE_IS_S1
    float tolerance;
    uint8_t irregular;
    float previous;
#endif
    uint8_t cursor;
    uint8_t useZ;
    int16_t indices[180];
    float heights[180];
#if SHENMUE_IS_S1
    Vector2 maximum;
    Vector2 minimum;
    Vector3 edge;
    Vector3 delta;
#endif
    int16_t nodeKind;
    const uint8_t count = ((uint8_t)(chain->vertexCount));
    for (index = 0; index < count; ++index) {
        heights[index] = chain->current[index].position.y;
        indices[index] = index;
    }
    passes = count - 1;
    for (first = 0; first < passes; ++first) {
        uint8_t index;
        for (index = count - 1; index > first; --index) {
            if (heights[index - 1] < heights[index]) {
                uint8_t vertex;
                const float height = heights[index];
                heights[index] = heights[index - 1];
                heights[index - 1] = height;
                vertex = indices[index];
                indices[index] = indices[index - 1];
                indices[index - 1] = vertex;
            }
        }
    }

#if SHENMUE_IS_S1
    tolerance = 0.049999998f;
#else
    tolerance = 0.05f;
#endif
    for (;;) {
#if SHENMUE_IS_S1
        lastRow = 0;
        irregular = 0;
        previous = heights[0];
        for (row = 0; row < 9; ++row)
            columns[row] = 0;
#else
        uint8_t row;
        uint8_t index;
        bool irregular;
        float previous;
        lastRow = 0;
        previous = heights[0];
#endif
        for (index = 0; index < count; ++index) {
            if (SHEN_FABS(heights[index] - previous) > tolerance)
                ++lastRow;
            previous = heights[index];
#if SHENMUE_IS_S1
            ++columns[lastRow];
#else
            ++chain->columns[lastRow];
#endif
        }
#if SHENMUE_IS_S1
        for (row = 0; row <= lastRow; ++row) {
            if (columns[row] > 20)
                irregular = 1;
            if (row && columns[row] != columns[row - 1])
                irregular = 1;
        }
        if (irregular != 1 || tolerance != 0.049999998f)
            break;
        tolerance = 0.03f;
#else
        irregular = CLMD_COLUMNS(chain, lastRow) > 20 || (lastRow && CLMD_COLUMNS(chain, lastRow) != CLMD_COLUMNS(chain, lastRow - 1));
        if (!irregular || tolerance != 0.05f)
            break;
        tolerance = 0.03f;
        for (row = 0; row < 9; ++row)
            chain->columns[row] = 0;
#endif
    }
    chain->rows = lastRow + 1;
#if SHENMUE_IS_S1
    chain->columns = columns[0];
#endif
    cursor = 0;
    for (row = 0; row < chain->rows; ++row) {
        uint8_t column;
        uint8_t selected;
#if SHENMUE_IS_S1
#else
        Vector2 maximum;
        Vector2 minimum;
#endif
        maximum.x = maximum.y = -10000.0f;
        minimum.x = minimum.y = 10000.0f;
        for (column = 0; column < CLMD_COLUMNS(chain, row); ++column) {
            const Vector3 *point = &(chain->current[indices[cursor]].position);
            if (point->x > maximum.x)
                maximum.x = point->x;
            if (minimum.x > point->x) {
                minimum.x = point->x;
                minimumIndex[0] = cursor;
            }
            if (point->z > maximum.y)
                maximum.y = point->z;
            if (minimum.y > point->z) {
                minimum.y = point->z;
                minimumIndex[1] = cursor;
            }
            ++cursor;
        }
        if (!row) {
            if ((maximum.x - minimum.x) > (maximum.y - minimum.y)) {
                selected = minimumIndex[0];
                useZ = 0;
            } else {
                selected = minimumIndex[1];
                useZ = 1;
            }
        } else
            selected = minimumIndex[useZ];
        CLMD_NODE(chain, row, 0).vertexIndex = indices[selected];
        CLMD_NODE(chain, row, 1).left.vertexIndex = indices[selected];
        indices[selected] = -1;
    }
    for (row = 0; row < chain->rows; ++row) {
        uint8_t column;
        for (column = 1; column < CLMD_COLUMNS(chain, row); ++column) {
            uint8_t candidate;
            float distance;
            const Vector3 *from = &(chain->current[CLMD_NODE(chain, row, column - 1).vertexIndex].position);
            float nearest = 10.0f;
            uint8_t selected = 255;
            for (candidate = 0; candidate < CLMD_COLUMNS(chain, row); ++candidate) {
                const Vector3 *to;
                float distance;
                const uint8_t index = row * CLMD_COLUMNS(chain, row) + candidate;
                if (indices[index] == -1)
                    continue;
                to = &(chain->current[indices[index]].position);
                distance = CalculateDistanceSquaredBetweenPoints(from, to);
                if (!(distance < nearest))
                    continue;
                if (row) {
#if SHENMUE_IS_S1
#else
                    Vector3 edge;
                    Vector3 delta;
#endif
                    float dotProduct;
                    const Vector3 *aboveLeft = &(chain->current[CLMD_NODE(chain, row - 1, column - 1).vertexIndex].position);
                    const Vector3 *above = &(chain->current[CLMD_NODE(chain, row - 1, column).vertexIndex].position);
                    edge.x = above->x - aboveLeft->x;
                    edge.y = above->y - aboveLeft->y;
                    edge.z = above->z - aboveLeft->z;
                    delta.x = to->x - from->x;
                    delta.y = to->y - from->y;
                    delta.z = to->z - from->z;
                    dotProduct = SHEN_FMA(delta.z, edge.z, SHEN_FMA(delta.x, edge.x, edge.y * delta.y));
                    if (dotProduct < 0.0f)
                        continue;
                }
                nearest = distance;
                selected = index;
            }
            distance = SHEN_SQRT(nearest);
            CLMD_NODE(chain, row, column).vertexIndex = indices[selected];
            CLMD_NODE(chain, row, column).left.restLength = distance;
            CLMD_NODE(chain, row, column - 1).right.vertexIndex = indices[selected];
            CLMD_NODE(chain, row, column - 1).right.restLength = distance;
#if SHENMUE_IS_S1
            if (column < ((uint8_t)(chain->columns - 1)))
#else
            if (column < CLMD_COLUMNS(chain, row))
#endif
                CLMD_NODE(chain, row, column + 1).left.vertexIndex = indices[selected];
            indices[selected] = -1;
        }
    }
    nodeKind = chain->nodeKind;
    if (nodeKind == -75 || nodeKind == -76 || nodeKind == -77 || nodeKind == -78 || nodeKind == -70) {
        uint8_t row;
        for (row = 0; row < chain->rows; ++row) {
            const uint8_t firstVertex = CLMD_NODE(chain, row, 0).vertexIndex;
            const uint8_t lastVertex = CLMD_NODE(chain, row, CLMD_COLUMNS(chain, row) - 1).vertexIndex;
            const float distance = CalculateDistanceBetweenPoints(&chain->current[firstVertex].position, &chain->current[lastVertex].position);
            CLMD_NODE(chain, row, 0).left.vertexIndex = lastVertex;
            CLMD_NODE(chain, row, 0).left.restLength = distance;
            CLMD_NODE(chain, row, CLMD_COLUMNS(chain, row) - 1).right.vertexIndex = firstVertex;
            CLMD_NODE(chain, row, CLMD_COLUMNS(chain, row) - 1).right.restLength = distance;
        }
    }
    for (row = 0; row < chain->rows; ++row) {
        uint8_t column;
        for (column = 0; column < CLMD_COLUMNS(chain, row); ++column) {
            const Vector3 *point = &(chain->current[CLMD_NODE(chain, row, column).vertexIndex].position);
            float distance;
            if (row) {
                distance = CalculateDistanceBetweenPoints(point, &(chain->current[CLMD_NODE(chain, row - 1, column).vertexIndex].position));
                CLMD_NODE(chain, row - 1, column).below.vertexIndex = CLMD_NODE(chain, row, column).vertexIndex;
                CLMD_NODE(chain, row - 1, column).below.restLength = distance;
            }
#if SHENMUE_IS_S1
            if (row < ((uint8_t)(chain->rows - 1))) {
#else
            if (row < chain->rows) {
#endif
                distance = CalculateDistanceBetweenPoints(point, &(chain->current[CLMD_NODE(chain, row + 1, column).vertexIndex].position));
                CLMD_NODE(chain, row + 1, column).above.vertexIndex = CLMD_NODE(chain, row, column).vertexIndex;
                CLMD_NODE(chain, row + 1, column).above.restLength = distance;
            }
        }
    }
    for (row = 0; row < chain->rows; ++row) {
        uint8_t column;
        for (column = 0; column < CLMD_COLUMNS(chain, row); ++column) {
            CLMD_NODE(chain, row, column).current = chain->current + CLMD_NODE(chain, row, column).vertexIndex;
            CLMD_NODE(chain, row, column).previous = chain->previous + CLMD_NODE(chain, row, column).vertexIndex;
            CLMD_NODE(chain, row, column).above.current = chain->current + CLMD_NODE(chain, row, column).above.vertexIndex;
            CLMD_NODE(chain, row, column).above.previous = chain->previous + CLMD_NODE(chain, row, column).above.vertexIndex;
            CLMD_NODE(chain, row, column).below.current = chain->current + CLMD_NODE(chain, row, column).below.vertexIndex;
            CLMD_NODE(chain, row, column).below.previous = chain->previous + CLMD_NODE(chain, row, column).below.vertexIndex;
            CLMD_NODE(chain, row, column).left.current = chain->current + CLMD_NODE(chain, row, column).left.vertexIndex;
            CLMD_NODE(chain, row, column).left.previous = chain->previous + CLMD_NODE(chain, row, column).left.vertexIndex;
            CLMD_NODE(chain, row, column).right.current = chain->current + CLMD_NODE(chain, row, column).right.vertexIndex;
            CLMD_NODE(chain, row, column).right.previous = chain->previous + CLMD_NODE(chain, row, column).right.vertexIndex;
        }
    }
}

#endif
