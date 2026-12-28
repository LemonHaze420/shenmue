#include "kamui.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#define OBJECT_LIST_END 0x80000000

typedef struct {
    KMDWORD control;
    KMDWORD opaque;
    KMDWORD opaqueModifier;
    KMDWORD translucent;
    KMDWORD translucentModifier;
    KMDWORD punchThrough;
} KMREGIONENTRY;

extern const KMDWORD kmiObjectListSize[];
KMDWORD kmiSharePunchThrough = 0;

extern int kmiCopyToPVRMemory(KMDWORD destination, const void *source, KMDWORD size);
extern void kmiSetTARegisters(KMDWORD tilesX, KMDWORD tilesY, KMDWORD bank);
extern KMDWORD kmiCreateDummyTranslucentObject(KMDWORD address, KMDWORD base);
extern void kmiCreateDummyRegionforAvoidCacheBug(KMDWORD address);
extern KMDWORD kmiGetRegionObjectSize(KMDWORD tiles);

// @verified - d
void kmiCreateRegionArray(KMDWORD tilesX, KMDWORD tilesY, KMDWORD pass, KMDWORD passes, KMDWORD bank, KMDWORD order) {
    KMREGIONENTRY entry, opaque, translucent, last, flush;
    KMDWORD opaqueSize, opaqueModifierSize, translucentSize, translucentModifierSize;
    KMDWORD opaqueBase, opaqueModifierBase, translucentBase, translucentModifierBase;
    KMDWORD opaqueFlag, opaqueModifierFlag, translucentFlag, translucentModifierFlag;
    KMDWORD punchThroughSize, punchThroughBase, punchThroughFlag;
    KMDWORD address, x, y, presort, tiles, dummyTranslucent, dummyOpaque;
    KMDWORD i, tile, skip, size, destination;
    KMDWORD zClear, noFlush, control, opaqueControl, translucentControl, flushControl;
    dummyOpaque = 0;
    zClear = 0;
    noFlush = 0;
    presort = kmiDeviceExtension.x1c8 == 1;
    if (kmiDeviceExtension.x210 == 0) kmiSetTARegisters(tilesX, tilesY, bank);
    tiles = tilesX * tilesY;
    size = tiles * 24;
    address = kmiDeviceExtension.region[bank].x0 + pass * size;
    if ((kmiDeviceExtension.x8 & 32) && kmiDeviceExtension.x468) {
        dummyTranslucent = kmiCreateDummyTranslucentObject(kmiDeviceExtension.region[bank].x0 + size * 4, kmiDeviceExtension.region[bank].base);
        dummyOpaque = 0;
        if (kmiDeviceExtension.x4b4 == 0 && kmiDeviceExtension.x4bc) dummyOpaque = presort;
    }
    if (kmiDeviceExtension.x8 & 128) {
        kmiCreateDummyRegionforAvoidCacheBug(address);
        address += 24;
    }
    opaqueFlag = kmiDeviceExtension.x4b4 == 0 ? OBJECT_LIST_END : 0;
    opaqueModifierFlag = kmiDeviceExtension.x4b8 == 0 ? OBJECT_LIST_END : 0;
    translucentFlag = kmiDeviceExtension.x4bc == 0 ? OBJECT_LIST_END : 0;
    translucentModifierFlag = kmiDeviceExtension.x4c0 == 0 ? OBJECT_LIST_END : 0;
    punchThroughFlag = kmiDeviceExtension.x4c4 == 0 ? OBJECT_LIST_END : 0;
    opaqueSize = kmiObjectListSize[kmiDeviceExtension.x4b4] * 4;
    opaqueModifierSize = kmiObjectListSize[kmiDeviceExtension.x4b8] * 4;
    translucentSize = kmiObjectListSize[kmiDeviceExtension.x4bc] * 4;
    translucentModifierSize = kmiObjectListSize[kmiDeviceExtension.x4c0] * 4;
    punchThroughSize = kmiObjectListSize[kmiDeviceExtension.x4c4] * 4;
    opaqueBase = kmiDeviceExtension.region[bank].x8;
    opaqueModifierBase = opaqueBase + kmiObjectListSize[kmiDeviceExtension.x4b4] * (tiles << 2);
    translucentBase = opaqueModifierBase + kmiObjectListSize[kmiDeviceExtension.x4b8] * (tiles << 2);
    translucentModifierBase = translucentBase + kmiObjectListSize[kmiDeviceExtension.x4bc] * (tiles << 2);
    punchThroughBase = translucentModifierBase + kmiObjectListSize[kmiDeviceExtension.x4c0] * (tiles << 2);
    for (i = 0; i < tiles; ++i) {
        skip = 0;
        switch (order) {
        case 0:
            x = i / kmiDeviceExtension.x464;
            y = i % kmiDeviceExtension.x464;
            break;
        case 1:
            x = i % kmiDeviceExtension.x460;
            y = i / kmiDeviceExtension.x460;
            break;
        }
        if (kmiDeviceExtension.x1cc == 1 && (kmiDeviceExtension.x1d0 < x || kmiDeviceExtension.x1d4 < y)) skip = OBJECT_LIST_END;
        tile = y * kmiDeviceExtension.x460 + x;
        entry.control = (i == tiles - 1 ? 0x80000000 : 0) | ((zClear & 1) << 30) | ((presort & 1) << 29) | ((noFlush & 1) << 28) |
            ((y & 63) << 8) | ((x << 2) & 0xff);
        entry.opaque = opaqueFlag | skip | (tile * opaqueSize + opaqueBase);
        entry.opaqueModifier = opaqueModifierFlag | skip | (tile * opaqueModifierSize + opaqueModifierBase);
        entry.translucent = translucentFlag | skip | (tile * translucentSize + translucentBase);
        entry.translucentModifier = translucentModifierFlag | skip | (tile * translucentModifierSize + translucentModifierBase);
        if (kmiSharePunchThrough) entry.punchThrough = entry.translucent;
        else entry.punchThrough = punchThroughFlag | skip | (tile * punchThroughSize + punchThroughBase);
        if (kmiDeviceExtension.x1d8) {
            if (kmiDeviceExtension.x1dc == 1) entry.translucentModifier = entry.opaqueModifier;
            else entry.opaqueModifier = entry.translucentModifier;
        }
        if (kmiDeviceExtension.x8 & 32) {
            if (kmiDeviceExtension.x468) {
                last.control = translucent.control = opaque.control = entry.control;
                control = entry.control;
                control &= 0x7fffffff;
                opaqueControl = opaque.control & 0x7fffffff;
                translucentControl = translucent.control & 0x7fffffff;
                entry.control = control & 0xbfffffff;
                opaque.control = opaqueControl | 0x40000000;
                translucent.control = translucentControl | 0x40000000;
                last.control |= 0x40000000;
                entry.control |= 0x10000000;
                opaque.control |= 0x10000000;
                translucent.control |= 0x10000000;
                last.control &= 0xefffffff;
                opaque.control &= 0xdfffffff;
                if (dummyOpaque) entry.opaque = dummyTranslucent;
                opaque.opaque = OBJECT_LIST_END;
                opaque.opaqueModifier = OBJECT_LIST_END;
                opaque.translucent = dummyTranslucent;
                opaque.translucentModifier = OBJECT_LIST_END;
                opaque.punchThrough = OBJECT_LIST_END;
                translucent.opaque = OBJECT_LIST_END;
                translucent.opaqueModifier = OBJECT_LIST_END;
                translucent.translucent = entry.translucent;
                translucent.translucentModifier = entry.translucentModifier;
                translucent.punchThrough = OBJECT_LIST_END;
                entry.translucent = OBJECT_LIST_END;
                entry.translucentModifier = OBJECT_LIST_END;
                last.opaque = OBJECT_LIST_END;
                last.opaqueModifier = OBJECT_LIST_END;
                last.translucent = OBJECT_LIST_END;
                last.translucentModifier = OBJECT_LIST_END;
                last.punchThrough = OBJECT_LIST_END;
                destination = address + i * 96;
                kmiCopyToPVRMemory(destination, &entry, 24);
                kmiCopyToPVRMemory(destination + 24, &opaque, 24);
                kmiCopyToPVRMemory(destination + 48, &translucent, 24);
                kmiCopyToPVRMemory(destination + 72, &last, 24);
            } else {
                flush.control = entry.control;
                flushControl = entry.control;
                flushControl &= 0x7fffffff;
                flushControl &= 0xbfffffff;
                entry.control = flushControl | 0x10000000;
                flush.control = (flush.control | 0x40000000) & 0xefffffff;
                flush.opaque = OBJECT_LIST_END;
                flush.opaqueModifier = OBJECT_LIST_END;
                flush.translucent = OBJECT_LIST_END;
                flush.translucentModifier = OBJECT_LIST_END;
                flush.punchThrough = OBJECT_LIST_END;
                destination = address + i * 48;
                kmiCopyToPVRMemory(destination, &entry, 24);
                kmiCopyToPVRMemory(destination + 24, &flush, 24);
            }
        } else {
            kmiCopyToPVRMemory(address + i * 24, &entry, 24);
        }
    }
}

// @verified - d
void kmiSetTAEnvironment(KMDWORD x4, KMDWORD x5, KMDWORD x6, KMDWORD x7, KMDWORD config) {
    KMDWORD order, size;
    int i;
    kmiDeviceExtension.x6c = config;
    order = 0;
    if (!(config & 1)) order = 1;
    do {
        kmiDeviceExtension.x4b0 = (config >> 16) & 1;
        kmiDeviceExtension.x4b4 = (config >> 17) & 3;
        kmiDeviceExtension.x4b8 = (config & 0x180000) >> 19;
        kmiDeviceExtension.x4bc = (config & 0x600000) >> 21;
        kmiDeviceExtension.x4c0 = (config & 0x1800000) >> 23;
        kmiDeviceExtension.x4c4 = (config & 0x6000000) >> 25;
        kmiDeviceExtension.x450 = (kmiDeviceExtension.x45c >> 2) * 3;
    } while (0);
    size = kmiGetRegionObjectSize(kmiDeviceExtension.x460 * kmiDeviceExtension.x464);
    for (i = 0; i < 2; ++i) {
        kmiDeviceExtension.region[i].x0 = kmiDeviceExtension.region[i].base + kmiDeviceExtension.x45c;
        if (kmiDeviceExtension.x8 & 32) {
            if (kmiDeviceExtension.x468) {
                kmiDeviceExtension.region[i].x0 -= 68;
                kmiDeviceExtension.region[i].x0 -= kmiDeviceExtension.x460 * kmiDeviceExtension.x464 * 96;
            } else {
                kmiDeviceExtension.region[i].x0 -= kmiDeviceExtension.x460 * kmiDeviceExtension.x464 * 48;
            }
        } else {
            kmiDeviceExtension.region[i].x0 -= kmiDeviceExtension.x460 * kmiDeviceExtension.x464 * 24;
        }
        if (kmiDeviceExtension.x8 & 128) kmiDeviceExtension.region[i].x0 -= 24;
        if (kmiDeviceExtension.x4b0 == 0) {
            kmiDeviceExtension.region[i].x8 = (kmiDeviceExtension.region[i].base + kmiDeviceExtension.x450) & ~31;
            kmiDeviceExtension.region[i].xc = (kmiDeviceExtension.region[i].x0 - size) & ~127;
            kmiDeviceExtension.region[i].x10 = kmiDeviceExtension.region[i].x8 + size;
        } else {
            kmiDeviceExtension.region[i].x8 = (kmiDeviceExtension.region[i].x0 - size) & ~127;
            kmiDeviceExtension.region[i].xc = (kmiDeviceExtension.region[i].base + kmiDeviceExtension.x450) & ~31;
            kmiDeviceExtension.region[i].x10 = kmiDeviceExtension.region[i].x8;
        }
        kmiDeviceExtension.region[i].x14 = kmiDeviceExtension.region[i].base;
        kmiDeviceExtension.region[i].x18 = kmiDeviceExtension.region[i].base + kmiDeviceExtension.x450 - 256;
    }
    kmiCreateRegionArray(kmiDeviceExtension.x460, kmiDeviceExtension.x464, 0, 1, 0, order);
    kmiCreateRegionArray(kmiDeviceExtension.x460, kmiDeviceExtension.x464, 0, 1, 1, order);
}

#endif
