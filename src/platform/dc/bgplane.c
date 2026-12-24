#include "kamui.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#define TSP_16BIT_UV 0x00400000
#define TSP_OFFSET 0x01000000
#define TSP_TEXTURE 0x02000000

// @verified - d
void kmiSetParameterControlWord(KMDWORD size, KMDWORD cache, KMDWORD shadow) {
    kmiDeviceExtension.x1b0 = (size & 7) << 24;
    if (shadow) kmiDeviceExtension.x1b0 |= 0x10000000;
    if (cache) kmiDeviceExtension.x1b0 |= 0x08000000;
}

// @verified - d
KMDWORD kmiGetVertexTextureSize(KMDWORD instruction) {
    KMDWORD size = 1;
    if (instruction & TSP_TEXTURE) {
        size = 2;
        if (instruction & TSP_OFFSET) size = 3;
        if ((instruction & TSP_16BIT_UV) == 0) ++size;
    }
    return size;
}

// @verified - d
KMDWORD kmiPutBaseColor(KMDWORD instruction, KMDWORD index, KMDWORD color) {
    if (instruction & TSP_OFFSET) kmiDeviceExtension.backGroundPlane[index++] = color;
    return index;
}

// @verified - d
KMDWORD kmiPutTextureCoordinate(KMDWORD instruction, KMDWORD index, KMDWORD coordinate) {
    if (instruction & TSP_TEXTURE) {
        if (instruction & TSP_16BIT_UV) {
            kmiDeviceExtension.backGroundPlane[index++] = coordinate;
        } else {
            kmiDeviceExtension.backGroundPlane[index++] = coordinate & 0xffff0000;
            kmiDeviceExtension.backGroundPlane[index++] = coordinate << 16;
        }
    }
    return index;
}

// @verified - d
KMDWORD kmiPutTextureCoordinatePair(KMDWORD instruction, KMDWORD index, KMDWORD u, KMDWORD v) {
    if (instruction & TSP_TEXTURE) {
        kmiDeviceExtension.backGroundPlane[index++] = u;
        kmiDeviceExtension.backGroundPlane[index++] = v;
    }
    return index;
}

#endif
