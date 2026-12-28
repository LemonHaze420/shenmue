#include "kamui.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

typedef struct {
    KMDWORD majorVersion;
    KMDWORD localVersion;
    KMDWORD frameworkVersion;
    KMDWORD driverVersion;
    char *build;
} KMVERSIONINFO;

typedef struct {
    KMDWORD x0[28];
    struct {
        KMDWORD region;
        KMDWORD objectList;
        KMDWORD ispParameter;
        KMDWORD tspParameter;
    } area[2];
    KMDWORD x90[2];
} KMPARAMETERLAYOUT;

extern KMDWORD kmiGetProfileInt(const char *section, const char *key, KMDWORD value);
extern void kmiInitCallback(void);
extern void kmiInitializeBackGroundPlane(void);
extern void kmiInitState(void);
extern KMSTATUS kmiInitRenderer(void);
extern int kmiUnloadDevice(void);
extern void kmiModuleInitialize(void);
extern void kmiInitializeDevice(void);
extern void kmiInitializeTA(void);
extern void kmiFBinit(void);
extern void kmiInitInterrupt(void);
extern void kmiInitializeFog(void);
extern int kmiSetTAEnvironment(KMDWORD, KMDWORD, KMDWORD, KMDWORD, KMDWORD, KMDWORD);
extern void *memset(void *, int, unsigned int);
extern char kmiBtBuild[];
extern volatile KMDEVICEEXTENSION *volatile kmiHardwareResource;

#define ALIGN_PARAMETER_SIZE(size) (((size) >> 11) << 11)
#define PARAMETER_LAYOUT ((volatile KMPARAMETERLAYOUT *)&kmiDeviceExtension)

// @verified - d
KMSTATUS kmiInitializeDriver(void) {
    KMVERSIONINFO *version;
    KMDWORD regionSize, listSize, polygonSize, textureSize;
    KMDWORD region, objectList, ispParameter, tspParameter;
    int i;

    if (kmiHardwareResource == 0) {
        kmiHardwareResource = &kmiDeviceExtension;
        memset((void *)kmiHardwareResource, 0, 0x4f4);
    }
    version = (KMVERSIONINFO *)&kmiDeviceExtension.x4f4;
    version->majorVersion = 2;
    version->localVersion = 1;
    version->frameworkVersion = 6;
    version->driverVersion = 1;
    version->build = kmiBtBuild;
    kmiDeviceExtension.x0 = (KMDWORD)version;
    kmiDeviceExtension.x38 = 0;
    kmiDeviceExtension.x3c = 0;
    kmiDeviceExtension.x40 = 0;
    kmiDeviceExtension.x54 = 0;
    kmiDeviceExtension.x58 = 0;
    kmiDeviceExtension.x4dc[0] = 496;
    kmiDeviceExtension.x4dc[1] = 512;
    kmiDeviceExtension.x4dc[2] = 528;
    kmiDeviceExtension.x4dc[3] = 544;
    kmiDeviceExtension.x4ec = 560;
    kmiInitCallback();
    kmiDeviceExtension.x20c = 0;
    kmiDeviceExtension.x210 = 0;
    kmiDeviceExtension.x1e8 = kmiGetProfileInt("RENDER", "VSYNCCount", 1) - 1;
    kmiDeviceExtension.x1e4 = kmiDeviceExtension.x1e8;
    kmiDeviceExtension.x14 = 0x10000;
    kmiDeviceExtension.x18 = 0x800000;
    kmiDeviceExtension.x1c = 0x800000;
    kmiDeviceExtension.x1cc = 0;
    kmiDeviceExtension.x1c8 = 0;
    kmiDeviceExtension.x1c4 = 0;
    kmiDeviceExtension.x1e0 = 3;
    kmiDeviceExtension.x2ac = 1;
    kmiInitializeBackGroundPlane();
    regionSize = kmiGetProfileInt("RENDER", "RegionSize", 0x6000);
    listSize = kmiGetProfileInt("RENDER", "ObjListSize", 0x7a000);
    polygonSize = kmiGetProfileInt("RENDER", "ISPParamSize", 0x180000);
    textureSize = kmiGetProfileInt("RENDER", "TSPParamSize", 0x180000);
    regionSize = ALIGN_PARAMETER_SIZE(regionSize);
    listSize = ALIGN_PARAMETER_SIZE(listSize);
    polygonSize = ALIGN_PARAMETER_SIZE(polygonSize);
    textureSize = ALIGN_PARAMETER_SIZE(textureSize);
    kmiDeviceExtension.x98 = polygonSize;
    kmiDeviceExtension.x9c = textureSize;
    region = 0;
    objectList = region + regionSize;
    ispParameter = objectList + listSize;
    tspParameter = ispParameter + polygonSize;
    for (i = 0; i <= 1; ++i) {
        PARAMETER_LAYOUT->area[i].region = i * 0x400000 + region;
        PARAMETER_LAYOUT->area[i].objectList = i * 0x400000 + objectList;
        PARAMETER_LAYOUT->area[i].ispParameter = i * 0x400000 + ispParameter;
        PARAMETER_LAYOUT->area[i].tspParameter = i * 0x400000 + tspParameter;
        PARAMETER_LAYOUT->x90[i] = 0x7d0000 - i * 0x400000;
    }
    kmiDeviceExtension.x348 = 0;
    kmiDeviceExtension.x424 = 0;
    kmiDeviceExtension.x350[0] = 0;
    kmiDeviceExtension.x350[1] = -1;
    kmiDeviceExtension.x350[2] = -1;
    kmiDeviceExtension.x350[3] = -1;
    kmiDeviceExtension.x360 = 0;
    kmiDeviceExtension.x364 = 0;
    kmiDeviceExtension.x368 = 0;
    kmiDeviceExtension.x430 = 0;
    kmiDeviceExtension.x438 = 0;
    kmiDeviceExtension.x434 = 1;
    kmiDeviceExtension.x444 = kmiGetProfileInt("VertexBuffer", "BufferBase", 0xacc00000);
    kmiDeviceExtension.x448 = kmiGetProfileInt("VertexBuffer", "BufferSize", 0x400000);
    kmiDeviceExtension.x68 = kmiGetProfileInt("RENDER", "PoolingTAStatus", 0);
    kmiDeviceExtension.x228 = kmiGetProfileInt("RENDER", "RenderTimeOut", 10);
    kmiDeviceExtension.x22c = kmiGetProfileInt("RENDER", "VertexTimeOut", 10);
    kmiDeviceExtension.x230 = kmiGetProfileInt("RENDER", "VSYNCTimeOut", 10);
    kmiDeviceExtension.x1d8 = 0;
    kmiDeviceExtension.x1dc = 1;
    kmiDeviceExtension.x6c = 15;
    kmiDeviceExtension.x6c = kmiDeviceExtension.x6c;
    kmiDeviceExtension.x21c = 0;
    kmiDeviceExtension.x220 = 0;
    kmiInitState();
    return kmiInitRenderer();
}

// @verified - d
int kmiReleaseHardware(void) {
    if (kmiHardwareResource) {
        kmiUnloadDevice();
        kmiHardwareResource = 0;
    }
}

// @verified - d
int kmiInitializeHardware(void) {
    kmiModuleInitialize();
    kmiInitializeDevice();
    kmiInitializeTA();
    kmiFBinit();
    kmiInitInterrupt();
    kmiInitializeFog();
    do {
        kmiDeviceExtension.x45c = 0x100000;
    } while (0);
    kmiDeviceExtension.x460 = 0;
    kmiDeviceExtension.x464 = 0;
    kmiDeviceExtension.x468 = 0;
    kmiSetTAEnvironment(kmiDeviceExtension.x70 >> 7, kmiDeviceExtension.x74 >> 7, kmiDeviceExtension.x78 >> 7, kmiDeviceExtension.x7c >> 7,
        kmiDeviceExtension.x6c, 0);
}

#endif
