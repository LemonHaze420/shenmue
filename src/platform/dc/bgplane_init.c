#include "kamui.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

typedef union {
    KMDWORD word[16];
    KMFLOAT value[16];
} KMBACKGROUNDVERTEX;

#define PLANE(index) kmiDeviceExtension.backGroundPlane[index]

extern void kmiSetParameterControlWord(KMDWORD size, KMDWORD cache, KMDWORD shadow);
extern KMDWORD kmiGetVertexTextureSize(KMDWORD instruction);
extern KMDWORD kmiPutBaseColor(KMDWORD instruction, KMDWORD index, KMDWORD color);
extern KMDWORD kmiPutTextureCoordinate(KMDWORD instruction, KMDWORD index, KMDWORD coordinate);
extern KMDWORD kmiPutTextureCoordinatePair(KMDWORD instruction, KMDWORD index, KMDWORD u, KMDWORD v);

// @verified - d
KMSTATUS kmiInitializeBackGroundPlane(void) {
    PLANE(0) = 0x80800000;
    PLANE(1) = 0x20800000;
    PLANE(2) = 0;
    PLANE(3) = 0x40000000;
    PLANE(4) = 0x43820000;
    PLANE(5) = 0x3727c5ac;
    PLANE(6) = 0xff000000;
    PLANE(7) = 0x43160000;
    PLANE(8) = 0x40000000;
    PLANE(9) = 0x3727c5ac;
    PLANE(10) = 0xff000000;
    PLANE(11) = 0x440c0000;
    PLANE(12) = 0x43820000;
    PLANE(13) = 0x3727c5ac;
    PLANE(14) = 0xff000000;
    kmiDeviceExtension.x1b4 = PLANE(5);
    kmiDeviceExtension.x1b0 = 0x1000000;
    return 0;
}

#define PUT(value) \
    PLANE(index) = value; \
    ++index;

#define BEGIN_PLANE() \
    KMDWORD isp, tsp, texture; \
    KMDWORD index = 0; \
    KMBACKGROUNDVERTEX *vertex[3]; \
    vertex[0] = vertices[0]; \
    vertex[1] = vertices[1]; \
    vertex[2] = vertices[2]; \
    isp = kmiDeviceExtension.x1a4; \
    tsp = kmiDeviceExtension.x1a8; \
    texture = kmiDeviceExtension.x1ac; \
    PUT(isp) \
    PUT(tsp) \
    PUT(texture)

#define PUT_POSITION(number) \
    PUT(vertex[number]->word[1]) \
    PUT(vertex[number]->word[2]) \
    PUT(vertex[number]->word[3])

#define END_PLANE() \
    kmiDeviceExtension.x1a0 = index * 4; \
    kmiSetParameterControlWord(kmiGetVertexTextureSize(isp), 0, 0); \
    kmiDeviceExtension.x1b4 = vertex[0]->word[3]; \
    return 0;

#define PACK_COLOR(number, first) \
    ((KMINT32)(vertex[number]->value[first] * 255.0f) << 24 | (KMINT32)(vertex[number]->value[first + 1] * 255.0f) << 16 | \
     (KMINT32)(vertex[number]->value[first + 2] * 255.0f) << 8 | (KMINT32)(vertex[number]->value[first + 3] * 255.0f))

#define PACK_INTENSITY(number, field) \
    __extension__({ \
        KMINT32 intensity = vertex[number]->value[field] * 255.0f; \
        intensity << 24 | intensity << 16 | intensity << 8 | intensity; \
    })

#define PUT_UV(number) index = kmiPutTextureCoordinatePair(isp, index, vertex[number]->word[4], vertex[number]->word[5]);
#define PUT_UV16(number) index = kmiPutTextureCoordinate(isp, index, vertex[number]->word[4]);
#define PUT_OFFSET(number, value) index = kmiPutBaseColor(isp, index, value);

// @verified - d
KMSTATUS kmiProcessVertex_00(KMBACKGROUNDVERTEX **vertices) {
    BEGIN_PLANE()
    PUT_POSITION(0)
    PUT(vertex[0]->word[6])
    PUT_POSITION(1)
    PUT(vertex[1]->word[6])
    PUT_POSITION(2)
    PUT(vertex[2]->word[6])
    END_PLANE()
}

// @verified - d
KMSTATUS kmiProcessVertex_01(KMBACKGROUNDVERTEX **vertices) {
    BEGIN_PLANE()
    PUT_POSITION(0)
    PUT(PACK_COLOR(0, 4))
    PUT_POSITION(1)
    PUT(PACK_COLOR(1, 4))
    PUT_POSITION(2)
    PUT(PACK_COLOR(2, 4))
    END_PLANE()
}

// @verified - d
KMSTATUS kmiProcessVertex_02(KMBACKGROUNDVERTEX **vertices) {
    BEGIN_PLANE()
    PUT_POSITION(0)
    PUT(PACK_INTENSITY(0, 6))
    PUT_POSITION(1)
    PUT(PACK_INTENSITY(1, 6))
    PUT_POSITION(2)
    PUT(PACK_INTENSITY(2, 6))
    END_PLANE()
}

// @verified - d
KMSTATUS kmiProcessVertex_03(KMBACKGROUNDVERTEX **vertices) {
    BEGIN_PLANE()
    PUT_POSITION(0)
    PUT_UV(0)
    PUT(vertex[0]->word[6])
    PUT_OFFSET(0, vertex[0]->word[7])
    PUT_POSITION(1)
    PUT_UV(1)
    PUT(vertex[1]->word[6])
    PUT_OFFSET(1, vertex[1]->word[7])
    PUT_POSITION(2)
    PUT_UV(2)
    PUT(vertex[2]->word[6])
    PUT_OFFSET(2, vertex[2]->word[7])
    END_PLANE()
}

// @verified - d
KMSTATUS kmiProcessVertex_04(KMBACKGROUNDVERTEX **vertices) {
    BEGIN_PLANE()
    PUT_POSITION(0)
    PUT_UV16(0)
    PUT(vertex[0]->word[6])
    PUT_OFFSET(0, vertex[0]->word[7])
    PUT_POSITION(1)
    PUT_UV16(1)
    PUT(vertex[1]->word[6])
    PUT_OFFSET(1, vertex[0]->word[7])
    PUT_POSITION(2)
    PUT_UV16(2)
    PUT(vertex[2]->word[6])
    PUT_OFFSET(2, vertex[0]->word[7])
    END_PLANE()
}

// @verified - d
KMSTATUS kmiProcessVertex_05(KMBACKGROUNDVERTEX **vertices) {
    BEGIN_PLANE()
    PUT_POSITION(0)
    PUT_UV(0)
    PUT(PACK_COLOR(0, 8))
    PUT_OFFSET(0, PACK_COLOR(0, 12))
    PUT_POSITION(1)
    PUT_UV(1)
    PUT(PACK_COLOR(1, 8))
    PUT_OFFSET(1, PACK_COLOR(1, 12))
    PUT_POSITION(2)
    PUT_UV(2)
    PUT(PACK_COLOR(2, 8))
    PUT_OFFSET(2, PACK_COLOR(2, 12))
    END_PLANE()
}

// @verified - d
KMSTATUS kmiProcessVertex_06(KMBACKGROUNDVERTEX **vertices) {
    BEGIN_PLANE()
    PUT_POSITION(0)
    PUT_UV16(0)
    PUT(PACK_COLOR(0, 8))
    PUT_OFFSET(0, PACK_COLOR(0, 12))
    PUT_POSITION(1)
    PUT_UV16(0)
    PUT(PACK_COLOR(1, 8))
    PUT_OFFSET(1, PACK_COLOR(1, 12))
    PUT_POSITION(2)
    PUT_UV16(0)
    PUT(PACK_COLOR(2, 8))
    PUT_OFFSET(2, PACK_COLOR(2, 12))
    END_PLANE()
}

// @verified - d
KMSTATUS kmiProcessVertex_07(KMBACKGROUNDVERTEX **vertices) {
    BEGIN_PLANE()
    PUT_POSITION(0)
    PUT_UV(0)
    PUT(PACK_INTENSITY(0, 6))
    PUT_OFFSET(0, PACK_INTENSITY(0, 7))
    PUT(PACK_INTENSITY(0, 7))
    PUT_POSITION(1)
    PUT_UV(1)
    PUT(PACK_INTENSITY(1, 6))
    PUT_OFFSET(1, PACK_INTENSITY(1, 7))
    PUT_POSITION(2)
    PUT_UV(2)
    PUT(PACK_INTENSITY(2, 6))
    PUT_OFFSET(2, PACK_INTENSITY(2, 7))
    END_PLANE()
}

// @verified - d
KMSTATUS kmiProcessVertex_08(KMBACKGROUNDVERTEX **vertices) {
    BEGIN_PLANE()
    PUT_POSITION(0)
    PUT_UV16(0)
    PUT(PACK_INTENSITY(0, 6))
    PUT_OFFSET(0, PACK_INTENSITY(0, 7))
    PUT_POSITION(1)
    PUT_UV16(0)
    PUT(PACK_INTENSITY(1, 6))
    PUT_OFFSET(1, PACK_INTENSITY(1, 7))
    PUT_POSITION(2)
    PUT_UV16(0)
    PUT(PACK_INTENSITY(2, 6))
    PUT_OFFSET(2, PACK_INTENSITY(2, 7))
    END_PLANE()
}

// @verified - d
KMSTATUS kmiProcessVertex_09(KMBACKGROUNDVERTEX **vertices) {
    BEGIN_PLANE()
    PUT_POSITION(0)
    PUT(vertex[0]->word[4])
    PUT_POSITION(1)
    PUT(vertex[1]->word[4])
    PUT_POSITION(2)
    PUT(vertex[2]->word[4])
    END_PLANE()
}

// @verified - d
KMSTATUS kmiProcessVertex_10(KMBACKGROUNDVERTEX **vertices) {
    BEGIN_PLANE()
    PUT_POSITION(0)
    PUT(PACK_INTENSITY(0, 4))
    PUT_POSITION(1)
    PUT(PACK_INTENSITY(1, 4))
    PUT_POSITION(2)
    PUT(PACK_INTENSITY(2, 4))
    END_PLANE()
}

// @verified - d
KMSTATUS kmiProcessVertex_11(KMBACKGROUNDVERTEX **vertices) {
    BEGIN_PLANE()
    PUT_POSITION(0)
    PUT_UV(0)
    PUT(vertex[0]->word[6])
    PUT_OFFSET(0, vertex[0]->word[7])
    PUT_POSITION(1)
    PUT_UV(1)
    PUT(vertex[1]->word[6])
    PUT_OFFSET(1, vertex[1]->word[7])
    PUT_POSITION(2)
    PUT_UV(2)
    PUT(vertex[2]->word[6])
    PUT_OFFSET(2, vertex[2]->word[7])
    END_PLANE()
}

// @verified - d
KMSTATUS kmiProcessVertex_12(KMBACKGROUNDVERTEX **vertices) {
    BEGIN_PLANE()
    PUT_POSITION(0)
    PUT_UV16(0)
    PUT(vertex[0]->word[6])
    PUT_OFFSET(0, vertex[0]->word[7])
    PUT_POSITION(1)
    PUT_UV16(0)
    PUT(vertex[1]->word[6])
    PUT_OFFSET(1, vertex[1]->word[7])
    PUT_POSITION(2)
    PUT_UV16(2)
    PUT(vertex[2]->word[6])
    PUT_OFFSET(2, vertex[2]->word[7])
    END_PLANE()
}

// @verified - d
KMSTATUS kmiProcessVertex_13(KMBACKGROUNDVERTEX **vertices) {
    BEGIN_PLANE()
    PUT_POSITION(0)
    PUT_UV(0)
    PUT(PACK_INTENSITY(0, 6))
    PUT_OFFSET(0, PACK_INTENSITY(0, 7))
    PUT_POSITION(1)
    PUT_UV(1)
    PUT(PACK_INTENSITY(1, 6))
    PUT_OFFSET(1, PACK_INTENSITY(1, 7))
    PUT_POSITION(2)
    PUT_UV(2)
    PUT(PACK_INTENSITY(2, 6))
    PUT_OFFSET(2, PACK_INTENSITY(2, 7))
    END_PLANE()
}

// @verified - d
KMSTATUS kmiProcessVertex_14(KMBACKGROUNDVERTEX **vertices) {
    BEGIN_PLANE()
    PUT_POSITION(0)
    PUT_UV16(0)
    PUT(PACK_INTENSITY(0, 6))
    PUT_OFFSET(0, PACK_INTENSITY(0, 7))
    PUT_POSITION(1)
    PUT_UV16(1)
    PUT(PACK_INTENSITY(1, 6))
    PUT_OFFSET(1, PACK_INTENSITY(1, 7))
    PUT_POSITION(2)
    PUT_UV16(2)
    PUT(PACK_INTENSITY(2, 6))
    PUT_OFFSET(2, PACK_INTENSITY(2, 7))
    END_PLANE()
}

// @verified - d
KMSTATUS kmiProcessVertex_15(KMBACKGROUNDVERTEX **vertices) {
    return 10;
}

// @verified - d
KMSTATUS kmiProcessVertex_16(KMBACKGROUNDVERTEX **vertices) {
    return 10;
}

// @verified - d
KMSTATUS kmiProcessVertex_17(KMBACKGROUNDVERTEX **vertices) {
    return 10;
}

KMSTATUS (*kmiBackGroundPlaneFuncs[18])(KMBACKGROUNDVERTEX **) = {
    kmiProcessVertex_00, kmiProcessVertex_01, kmiProcessVertex_02, kmiProcessVertex_03, kmiProcessVertex_04, kmiProcessVertex_05,
    kmiProcessVertex_06, kmiProcessVertex_07, kmiProcessVertex_08, kmiProcessVertex_09, kmiProcessVertex_10, kmiProcessVertex_11,
    kmiProcessVertex_12, kmiProcessVertex_13, kmiProcessVertex_14, kmiProcessVertex_15, kmiProcessVertex_16, kmiProcessVertex_17
};

#endif
