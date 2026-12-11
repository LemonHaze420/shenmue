#include "shenmue_dc.h"
#include "s1/cloth_model_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)

#if SHENMUE_IS_S1
#include "s1/cloth_presets_retail_dc.h"
#endif

void CLMD_ConfigurePins(ClothChain *chain) {
#if SHENMUE_IS_S1
    const ClothNamePreset *preset;
#endif
#if SHENMUE_IS_S1
    uint8_t pattern;
#endif
#if SHENMUE_IS_S1
    uint32_t pivot;
#else
    uint32_t name;
    int32_t pattern;
    int16_t pivot;
#endif
#if SHENMUE_IS_S1
    {
    uint8_t column = 0;
    for (; column < chain->columns; ++column)
        chain->nodes[column].pinFlags = 0x10;
    }
    preset = &(kClothNamePresets[chain->owner->presetIndex]);
    pattern = preset->pinMode;
    pivot = 0x54;
    if (pattern == 3) {
        uint8_t row;
        uint8_t seam = 0;
        for (row = 1; row <= 4; ++row) {
            chain->nodes[((uint32_t)(row)) * chain->columns].pinFlags = seam++ | 0x20U;
            chain->nodes[((uint32_t)(row)) * chain->columns + chain->columns - 1].pinFlags = seam++ | 0x20U;
        }
    } else if (pattern == 8 && (chain->nodeKind == -74 || chain->nodeKind == -73)) {
        chain->nodes[chain->columns].pinFlags = 0x20;
        chain->nodes[((uint32_t)(chain->columns)) * 2 - 1].pinFlags = 0x21;
        chain->nodes[((uint32_t)(chain->columns)) * 2].pinFlags = 0x22;
        pivot = chain->columns;
        chain->nodes[pivot * 3 - 1].pinFlags = 0x23;
    } else {
        uint8_t row;
        const uint8_t end = pattern == 4 || pattern == 8 ? ((uint8_t)(chain->rows - 1)) : chain->rows;
        for (row = 1; row < end; ++row) {
            const uint32_t first = ((uint32_t)(row)) * chain->columns;
            if (pattern == 1)
                chain->nodes[first].pinFlags = (row - 1) | 0x20U;
            else if (pattern == 2 || pattern == 4 || (pattern == 7 && chain->nodeKind != -70))
                chain->nodes[first + chain->columns - 1].pinFlags = (row - 1) | 0x20U;
            else if (pattern == 8)
                chain->nodes[first + chain->columns - 1].pinFlags = (row + 4) | 0x20U;
            else if (pattern == 5 || pattern == 6) {
                if (chain->nodeKind == -74)
                    chain->nodes[first + (pattern == 5 ? 3 : chain->columns - 1)].pinFlags = row | 0x20U;
                else if (chain->nodeKind == -73)
                    chain->nodes[first].pinFlags = row | 0x20U;
            }
        }
    }
    {
    uint8_t row = 0;
    for (; row < chain->rows; ++row) {
        switch (preset->pivotMode) {
        case -5:
            if (chain->nodeKind == -73)
                pivot = 1;
            else if (chain->nodeKind == -74)
                pivot = chain->columns - 1;
            break;
        case -4:
            pivot = chain->nodeKind == -70 ? 6 : chain->columns >> 1;
            break;
        case -3:
            if (chain->nodeKind == -73)
                pivot = 0;
            else if (chain->nodeKind == -74)
                pivot = 3;
            break;
        case -2:
            pivot = chain->columns >> 1;
            break;
        case -1:
            pivot = chain->columns - 1;
            break;
        default:
            pivot = ((uint8_t)(preset->pivotMode));
            break;
        }
        chain->pivotColumns[row] = ((int16_t)(pivot));
    }
    }
#else
    { uint8_t column = 0;
for (; column < chain->columns[0]; ++column)
        chain->nodes[0][column].pinFlags = 0x10;
}
    name = chain->owner->nameFlags;
    pattern = 0;
    switch (name) {
    case SHEN_NAME4('U', 'B', 'A', ' '):
    case SHEN_NAME4('Y', 'K', 'W', ' '):
        pattern = 6;
        break;
    case SHEN_NAME4('C', 'H', 'A', ' '):
        pattern = 5;
        break;
    case SHEN_NAME4('S', 'Y', 'J', ' '):
        pattern = 8;
        break;
    case SHEN_NAME4('S', 'Y', 'P', ' '):
        pattern = 3;
        break;
    case SHEN_NAME4('N', 'A', 'T', ' '):
        pattern = chain->nodeKind == -70 ? 0 : 2;
        break;
    case SHEN_NAME4('T', 'A', 'T', ' '):
        pattern = 4;
        break;
    case SHEN_NAME4('N', 'I', 'A', ' '):
    case SHEN_NAME4('A', 'S', 'O', ' '):
    case SHEN_NAME4('Y', 'W', 'T', ' '):
    case SHEN_NAME4('S', 'E', 'U', ' '):
    case SHEN_NAME4('M', 'R', 'U', ' '):
        pattern = 1;
        break;
    case SHEN_NAME4('Y', 'A', 'A', ' '):
    case SHEN_NAME4('R', 'F', 'A', ' '):
    case SHEN_NAME4('Q', 'H', 'A', ' '):
    case SHEN_NAME4('Y', 'A', 'B', ' '):
    case SHEN_NAME4('T', 'B', 'B', ' '):
    case SHEN_NAME4('Y', 'K', 'B', ' '):
    case SHEN_NAME4('J', 'M', 'B', ' '):
    case SHEN_NAME4('B', 'O', 'B', ' '):
    case SHEN_NAME4('R', 'F', 'C', ' '):
    case SHEN_NAME4('H', 'G', 'C', ' '):
    case SHEN_NAME4('Y', 'K', 'C', ' '):
    case SHEN_NAME4('R', 'F', 'D', ' '):
    case SHEN_NAME4('S', 'N', 'D', ' '):
    case SHEN_NAME4('H', 'P', 'D', ' '):
    case SHEN_NAME4('R', 'V', 'D', ' '):
    case SHEN_NAME4('Y', 'K', 'E', ' '):
    case SHEN_NAME4('J', 'M', 'E', ' '):
    case SHEN_NAME4('S', 'F', 'F', ' '):
    case SHEN_NAME4('H', 'P', 'F', ' '):
    case SHEN_NAME4('T', 'V', 'F', ' '):
    case SHEN_NAME4('Q', 'H', 'G', ' '):
    case SHEN_NAME4('T', 'O', 'G', ' '):
    case SHEN_NAME4('S', 'Y', 'G', ' '):
    case SHEN_NAME4('T', 'V', 'H', ' '):
    case SHEN_NAME4('Q', 'H', 'J', ' '):
    case SHEN_NAME4('H', 'P', 'J', ' '):
    case SHEN_NAME4('T', 'V', 'J', ' '):
    case SHEN_NAME4('M', 'N', 'K', ' '):
    case SHEN_NAME4('P', 'A', 'L', ' '):
    case SHEN_NAME4('G', 'R', 'L', ' '):
    case SHEN_NAME4('S', 'A', 'N', ' '):
    case SHEN_NAME4('R', 'K', 'N', ' '):
    case SHEN_NAME4('W', 'H', 'O', ' '):
    case SHEN_NAME4('S', 'C', 'S', ' '):
    case SHEN_NAME4('S', 'F', 'S', ' '):
    case SHEN_NAME4('B', 'A', 'U', ' '):
    case SHEN_NAME4('F', 'U', 'U', ' '):
    case SHEN_NAME4('Y', 'K', 'V', ' '):
    case SHEN_NAME4('H', 'G', 'Y', ' '):
        pattern = 2;
        break;
    }
    if (pattern == 3) {
        uint8_t seam = 0;
        { uint8_t row = 1;
for (; row <= 4; ++row) {
            chain->nodes[row][0].pinFlags = seam++ | 0x20U;
            chain->nodes[row][chain->columns[row] - 1].pinFlags = seam++ | 0x20U;
        }
}
    } else if (pattern == 8 && (chain->nodeKind == -74 || chain->nodeKind == -73)) {
        chain->nodes[1][0].pinFlags = 0x20;
        chain->nodes[1][chain->columns[1] - 1].pinFlags = 0x21;
        chain->nodes[2][0].pinFlags = 0x22;
        chain->nodes[2][chain->columns[2] - 1].pinFlags = 0x23;
    } else {
        const uint8_t end = pattern == 4 || pattern == 8 ? ((uint8_t)(chain->rows - 1)) : chain->rows;
        { uint8_t row = 1;
for (; row < end; ++row) {
            if (pattern == 1)
                chain->nodes[row][0].pinFlags = (row - 1) | 0x20U;
            else if (pattern == 2 || pattern == 4)
                chain->nodes[row][chain->columns[row] - 1].pinFlags = (row - 1) | 0x20U;
            else if (pattern == 8)
                chain->nodes[row][chain->columns[row] - 1].pinFlags = (row + 4) | 0x20U;
            else if (pattern == 5 || pattern == 6) {
                if (chain->nodeKind == -74)
                    chain->nodes[row][pattern == 5 ? 3 : chain->columns[row] - 1].pinFlags = row | 0x20U;
                else if (chain->nodeKind == -73)
                    chain->nodes[row][0].pinFlags = row | 0x20U;
            }
        }
}
    }
    pivot = pattern == 5 || pattern == 6 ? (chain->rows > 1 ? chain->rows : 1) : 255;
    { uint8_t row = 0;
for (; row < chain->rows; ++row) {
        switch (name) {
        case SHEN_NAME4('C', 'H', 'A', ' '):
            if (chain->nodeKind == -73)
                pivot = 0;
            else if (chain->nodeKind == -74)
                pivot = 3;
            break;
        case SHEN_NAME4('Y', 'A', 'B', ' '):
        case SHEN_NAME4('H', 'G', 'C', ' '):
        case SHEN_NAME4('T', 'O', 'G', ' '):
        case SHEN_NAME4('S', 'Y', 'G', ' '):
        case SHEN_NAME4('T', 'V', 'H', ' '):
        case SHEN_NAME4('H', 'P', 'J', ' '):
        case SHEN_NAME4('T', 'V', 'J', ' '):
        case SHEN_NAME4('S', 'A', 'N', ' '):
        case SHEN_NAME4('S', 'C', 'S', ' '):
        case SHEN_NAME4('N', 'A', 'T', ' '):
        case SHEN_NAME4('T', 'A', 'T', ' '):
            pivot = chain->columns[row] - 1;
            break;
        case SHEN_NAME4('Y', 'K', 'B', ' '):
        case SHEN_NAME4('Y', 'K', 'C', ' '):
        case SHEN_NAME4('Y', 'K', 'E', ' '):
        case SHEN_NAME4('K', 'O', 'E', ' '):
        case SHEN_NAME4('K', 'O', 'U', ' '):
        case SHEN_NAME4('Y', 'K', 'V', ' '):
            pivot = 3;
            break;
        case SHEN_NAME4('J', 'M', 'D', ' '):
            pivot = 4;
            break;
        case SHEN_NAME4('S', 'D', 'J', ' '):
            pivot = chain->nodeKind == -70 ? 6 : chain->columns[row] >> 1;
            break;
        case SHEN_NAME4('Y', 'A', 'N', ' '):
            pivot = 7;
            break;
        case SHEN_NAME4('S', 'I', 'H', ' '):
        case SHEN_NAME4('S', 'I', 'N', ' '):
        case SHEN_NAME4('H', 'G', 'R', ' '):
        case SHEN_NAME4('S', 'I', 'X', ' '):
            pivot = 6;
            break;
        case SHEN_NAME4('H', 'O', 'B', ' '):
        case SHEN_NAME4('H', 'I', 'R', ' '):
        case SHEN_NAME4('S', 'Y', 'W', ' '):
            pivot = 2;
            break;
        case SHEN_NAME4('A', 'S', 'O', ' '):
        case SHEN_NAME4('S', 'Y', 'P', ' '):
        case SHEN_NAME4('Y', 'W', 'T', ' '):
        case SHEN_NAME4('S', 'E', 'U', ' '):
        case SHEN_NAME4('M', 'R', 'U', ' '):
            pivot = 0;
            break;
        case SHEN_NAME4('Y', 'K', 'W', ' '):
            if (chain->nodeKind == -73)
                pivot = 1;
            else if (chain->nodeKind == -74)
                pivot = chain->columns[row] - 1;
            break;
        default:
            pivot = chain->columns[row] >> 1;
            break;
        }
        chain->pivotColumns[row] = pivot;
    }
}
#endif
    switch (chain->nodeKind) {
    case -78:
        chain->collisionMask = 0xc000;
        break;
    case -77:
        chain->collisionMask = 0x1800;
        break;
    case -76:
        chain->collisionMask = 0x80;
        break;
    case -75:
        chain->collisionMask = 0x10;
        break;
    default:
        chain->collisionMask = 0xffff;
        break;
    }
}

#endif
