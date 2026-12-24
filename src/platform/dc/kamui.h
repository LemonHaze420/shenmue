#ifndef SHENMUE_DC_KAMUI_H
#define SHENMUE_DC_KAMUI_H

#include "shenmue.h"

typedef unsigned char KMBYTE;
typedef unsigned short KMWORD;
typedef unsigned int KMDWORD;
typedef short KMINT16;
typedef int KMINT32;
typedef unsigned int KMUINT32;
typedef float KMFLOAT;
typedef int KMBOOLEAN;
typedef int KMSTATUS;
typedef void (*PKMCALLBACKFUNC)(void *arguments);

enum {
    KMSTATUS_SUCCESS = 0
};

typedef struct {
    KMDWORD SurfaceType;
    KMDWORD BitDepth;
    KMDWORD PixelFormat;
    KMDWORD Width;
    KMDWORD Height;
    KMDWORD dwTextureSize;
    KMDWORD fSurfaceFlags;
    KMDWORD *pSurface;
    KMDWORD *pVirtual;
    void *pPhysical;
} KMSURFACEDESC;

typedef struct {
    KMDWORD RenderState;
    KMDWORD ParamType;
    KMDWORD ListType;
    KMDWORD ColorType;
    KMDWORD UVFormat;
    KMDWORD DepthMode;
    KMDWORD CullingMode;
    KMDWORD ScreenCoordination;
    KMDWORD ShadingMode;
    KMDWORD SelectModifier;
    KMDWORD bZWriteDisable;
    KMDWORD SRCBlendingMode;
    KMDWORD DSTBlendingMode;
    KMDWORD bSRCSel;
    KMDWORD bDSTSel;
    KMDWORD FogMode;
    KMDWORD bUseSpecular;
    KMDWORD bUseAlpha;
    KMDWORD bIgnoreTextureAlpha;
    KMDWORD ClampUV;
    KMDWORD FlipUV;
    KMDWORD FilterMode;
    KMDWORD bSuperSample;
    KMDWORD MipMapAdjust;
    KMDWORD TextureShadingMode;
    KMDWORD bColorClamp;
    KMDWORD PaletteBank;
    KMSURFACEDESC *pTextureSurfaceDesc;
    KMFLOAT fFaceColorAlpha;
    KMFLOAT fFaceColorRed;
    KMFLOAT fFaceColorGreen;
    KMFLOAT fFaceColorBlue;
    KMFLOAT fOffsetColorAlpha;
    KMFLOAT fOffsetColorRed;
    KMFLOAT fOffsetColorGreen;
    KMFLOAT fOffsetColorBlue;
    KMDWORD GBD_PCW;
    KMDWORD GBD_ISP;
    KMDWORD GBD_TSP;
    KMDWORD GBD_TEX;
    KMDWORD ModifierInstruction;
    KMFLOAT fBoundingBoxXmin;
    KMFLOAT fBoundingBoxYmin;
    KMFLOAT fBoundingBoxXmax;
    KMFLOAT fBoundingBoxYmax;
    KMDWORD bDCalcControl;
    KMDWORD StripLength;
    KMDWORD UserClipMode;
} KMVERTEXCONTEXT;

typedef struct {
    KMDWORD ListType;
    KMDWORD GlobalParamSize;
    KMDWORD VertexType;
    KMDWORD VertexBank;
} KMCURRENTLISTSTATE;

typedef struct {
    KMDWORD *pListBase[5];
} KMVERTEXBUFFERPOINTER;

typedef struct {
    KMDWORD **pCurrentPtr;
    KMDWORD *pGlobalParam;
    KMCURRENTLISTSTATE *pCurrentListState;
    KMVERTEXBUFFERPOINTER **ppBuffer;
    KMDWORD listMask;
} KMVERTEXBUFFDESC;

typedef struct {
    PKMCALLBACKFUNC function;
    void *arguments;
} KMCALLBACK;

typedef struct {
    KMDWORD base;
    KMDWORD x0;
    KMDWORD x4;
    KMDWORD x8;
    KMDWORD xc;
    KMDWORD x10;
    KMDWORD x14;
    KMDWORD x18;
} KMREGIONSET;

typedef struct {
    KMDWORD x0;
    KMDWORD x4;
    KMDWORD x8;
    KMDWORD xc;
    KMDWORD x10;
    KMDWORD x14;
    KMDWORD x18;
    KMDWORD x1c;
    KMDWORD x20;
    KMDWORD x24;
    KMDWORD x28;
    KMDWORD x2c;
    KMDWORD x30;
    KMDWORD x34;
    KMDWORD x38;
    KMDWORD x3c;
    KMDWORD x40;
    KMDWORD x44;
    KMDWORD x48;
    KMDWORD x4c;
    KMDWORD x50;
    KMDWORD x54;
    KMDWORD x58;
    KMDWORD x5c;
    KMDWORD x60;
    KMDWORD x64;
    KMDWORD x68;
    KMDWORD x6c;
    KMDWORD x70;
    KMDWORD x74;
    KMDWORD x78;
    KMDWORD x7c;
    KMDWORD x80;
    KMDWORD x84;
    KMDWORD x88;
    KMDWORD x8c;
    KMDWORD x90;
    KMDWORD x94;
    KMDWORD x98;
    KMDWORD x9c;
    KMDWORD xa0;
    KMDWORD xa4;
    KMDWORD backGroundPlane[62];
    KMDWORD x1a0;
    KMDWORD x1a4;
    KMDWORD x1a8;
    KMDWORD x1ac;
    KMDWORD x1b0;
    KMDWORD x1b4;
    KMDWORD x1b8;
    KMDWORD x1bc;
    KMDWORD x1c0;
    KMDWORD x1c4;
    KMDWORD x1c8;
    KMDWORD x1cc;
    KMDWORD x1d0;
    KMDWORD x1d4;
    KMDWORD x1d8;
    KMDWORD x1dc;
    KMDWORD x1e0;
    KMDWORD x1e4;
    KMDWORD x1e8;
    KMDWORD x1ec;
    KMDWORD x1f0;
    KMDWORD x1f4;
    KMDWORD x1f8;
    KMDWORD x1fc;
    KMDWORD x200;
    KMDWORD x204;
    KMDWORD x208;
    KMDWORD x20c;
    KMDWORD x210;
    KMDWORD x214;
    KMDWORD x218;
    KMDWORD x21c;
    KMDWORD x220;
    KMDWORD x224;
    KMDWORD x228;
    KMDWORD x22c;
    KMDWORD x230;
    KMCALLBACK callback[10];
    KMDWORD x284;
    KMDWORD x288;
    KMDWORD x28c;
    KMDWORD x290;
    KMDWORD x294;
    KMDWORD x298;
    KMDWORD x29c;
    KMDWORD x2a0;
    KMDWORD x2a4;
    KMDWORD x2a8;
    KMDWORD x2ac;
    KMDWORD x2b0;
    KMDWORD x2b4;
    KMDWORD x2b8;
    KMDWORD x2bc;
    KMDWORD x2c0;
    KMDWORD x2c4;
    KMDWORD x2c8;
    KMDWORD x2cc;
    KMDWORD x2d0;
    KMDWORD x2d4;
    KMDWORD x2d8;
    KMDWORD x2dc;
    KMDWORD x2e0;
    KMDWORD x2e4;
    KMDWORD x2e8;
    KMDWORD x2ec;
    KMDWORD x2f0;
    KMDWORD x2f4;
    KMDWORD x2f8;
    KMDWORD x2fc;
    KMDWORD x300;
    KMDWORD x304;
    KMDWORD x308;
    KMDWORD x30c;
    KMDWORD x310;
    KMDWORD x314;
    KMDWORD x318;
    KMDWORD x31c;
    KMDWORD x320;
    KMDWORD x324;
    KMDWORD x328;
    KMDWORD x32c;
    KMDWORD x330;
    KMDWORD x334;
    KMDWORD x338[2];
    KMDWORD x340;
    KMDWORD x344;
    KMDWORD x348;
    KMDWORD x34c;
    KMDWORD x350[4];
    KMDWORD x360;
    KMDWORD x364;
    KMDWORD x368;
    KMDWORD x36c;
    KMDWORD x370;
    KMDWORD x374;
    KMDWORD x378;
    KMDWORD x37c;
    KMDWORD x380;
    KMDWORD *x384[5][4];
    KMDWORD x3d4[5][4];
    KMDWORD x424;
    KMDWORD x428;
    KMDWORD x42c;
    KMDWORD x430;
    KMDWORD x434;
    KMDWORD x438;
    KMDWORD *x43c;
    KMDWORD x440;
    KMDWORD x444;
    KMDWORD x448;
    KMDWORD x44c;
    KMDWORD x450;
    KMDWORD x454;
    KMDWORD x458;
    KMDWORD x45c;
    KMDWORD x460;
    KMDWORD x464;
    KMDWORD x468;
    KMDWORD x46c;
    KMREGIONSET region[2];
    KMDWORD x4b0;
    KMDWORD x4b4;
    KMDWORD x4b8;
    KMDWORD x4bc;
    KMDWORD x4c0;
    KMDWORD x4c4;
    KMDWORD x4c8[5];
    KMDWORD x4dc[4];
    KMDWORD x4ec;
    KMDWORD x4f0;
    KMDWORD x4f4;
    KMDWORD x4f8;
    KMDWORD x4fc;
    KMDWORD x500;
    KMDWORD x504;
    KMDWORD x508;
    KMDWORD x50c;
    KMDWORD x510;
    KMDWORD x514;
    KMDWORD x518;
    KMDWORD x51c;
    KMDWORD x520;
    KMDWORD x524;
    KMDWORD x528;
    KMDWORD x52c;
    KMDWORD x530;
    KMDWORD x534[5];
    KMDWORD x548;
    KMDWORD x54c;
    KMDWORD x550;
    KMDWORD x554;
} KMDEVICEEXTENSION;

typedef struct {
    KMDWORD renderBusy;
    KMDWORD x4;
    KMDWORD x8;
    KMDWORD xc;
    KMDWORD objectOverflowPending;
    KMDWORD parameterOverflowPending;
    KMDWORD x18;
    KMDWORD objectOverflowCount;
    KMDWORD parameterOverflowCount;
    KMDWORD parameterEnd[2];
    KMDWORD x2c[5];
    KMDWORD renderStart;
    KMDWORD renderTime;
    KMDWORD transferStart;
    KMDWORD transferTime;
} KMINTSTATISTICDATA;

typedef struct {
    KMDWORD writeControl;
    KMDWORD lineStride;
    KMDWORD address;
    KMDWORD clipX;
    KMDWORD clipY;
    KMDWORD reserved;
} KMTEXTURERENDERPARAM;

typedef struct {
    KMSURFACEDESC *surface;
    KMDWORD width;
    KMDWORD height;
    KMDWORD clear;
} KMFRAMEBUFFERREQUEST;

typedef struct {
    KMVERTEXBUFFDESC *vertexBuffer;
    KMDWORD listSize[4];
    KMDWORD x14;
    KMDWORD stripBuffer;
    KMFRAMEBUFFERREQUEST request[2];
    KMSURFACEDESC *front;
    KMSURFACEDESC *back;
    KMDWORD waitVsync;
    KMDWORD width;
    KMDWORD height;
    KMDWORD stride;
    KMDWORD config;
    KMDWORD bufferSize;
    KMDWORD x5c;
    KMDWORD frameBufferSize;
    KMDWORD regionSize;
} KMSYSTEMCONFIG;

typedef struct KMFBBLOCK {
    KMWORD flags;
    struct KMFBBLOCK *previous;
    struct KMFBBLOCK *next;
    KMINT32 address;
    KMINT32 size;
    void *owner;
} KMFBBLOCK;

typedef struct {
    KMFBBLOCK *head;
    KMFBBLOCK *tail;
} KMFBLIST;

typedef struct {
    KMFBLIST used;
    KMFBLIST free;
    KMDWORD freeSize;
} KMFBBANK;

typedef struct KMVQBLOCK {
    KMWORD flags;
    struct KMVQBLOCK *next;
    KMDWORD *address;
    KMSURFACEDESC *slot[16];
} KMVQBLOCK;

typedef struct {
    KMDWORD type;
    KMDWORD stride;
    KMDWORD textureSize;
    KMDWORD size;
    KMDWORD count;
} KMVQINFO;

extern KMTEXTURERENDERPARAM kmiTextureRenderParam;
extern KMDWORD **kmiCurrentVertexBuff;
extern KMDWORD **kmiDstVertexBuffer;
extern KMDWORD kmiCurrentListType;
extern KMSYSTEMCONFIG kmiSystemConfig;
extern KMDWORD **kmiVertexBuff;
extern KMCURRENTLISTSTATE kmiCurrentListState;
extern KMDWORD kmiBorderColor;
extern volatile KMDEVICEEXTENSION kmiDeviceExtension;
extern volatile KMINTSTATISTICDATA kmiIntStatisticData;
extern KMDWORD kmiCurrentFrameBuffer;
extern KMDWORD kmiRenderDirectFlag;

extern void kmiPurgeMemory(KMDWORD address, KMDWORD size);
extern int kmiWriteRegister(KMDWORD address, KMDWORD value);
extern KMDWORD kmiReadRegister(KMDWORD address);
extern void kmiMemCopy4(void *destination, const void *source, KMDWORD size);
extern void kmyMemCopy(void *destination, const void *source, KMDWORD size);

extern KMDWORD kmiFBUnifiedBank;
extern KMINT32 kmiFBMemorySize;
extern KMINT32 kmiFBFirstBankBase;
extern KMINT32 kmiFBBankSize;
extern KMINT32 kmiFBSecondBankBase;
extern KMINT32 kmiFBSecondBankSize;
extern KMFBBANK kmiFBBank[2];
extern KMVQBLOCK *kmiVQHead;
extern KMDWORD kmiFBPairAddress;
extern KMINT32 kmiFBPairSize;
extern KMINT32 kmiFBfindFreeOffset(KMINT32 size);
extern KMDWORD kmiConvertAddress64To32(KMDWORD address);
extern KMDWORD kmiConvertAddress32To64(KMDWORD address);
extern KMSTATUS kmiFBreset(void);
extern KMSTATUS kmiFBalloc(KMINT32 size, KMSURFACEDESC *surface);
extern KMSTATUS kmiFBallocEx(KMINT32 size, KMSURFACEDESC *front, KMSURFACEDESC *back);
extern KMSTATUS kmiTAallocEx(KMINT32 size, KMDWORD *first, KMDWORD *second);
extern KMSTATUS kmiTXalloc(KMINT32 size, KMSURFACEDESC *surface);
extern KMSTATUS kmiCBalloc(KMINT32 size, KMSURFACEDESC *front, KMSURFACEDESC *back);
extern KMSTATUS kmiABSalloc(KMINT32 size, KMSURFACEDESC *surface);
extern KMSTATUS kmiMIPalloc(KMINT32 size, KMSURFACEDESC *surface);
extern KMSTATUS kmiVQalloc(KMSURFACEDESC *surface);
extern KMSTATUS kmiFBfree(KMINT32 address);
extern KMSTATUS kmiFBfreeEx(KMDWORD first, KMDWORD second);
extern KMSTATUS kmiVQFBfree(KMSURFACEDESC *surface);
extern KMSTATUS kmiFBgetfreemem(KMINT32 *frontFree, KMINT32 *backFree, KMINT32 *vqFree, KMINT32 *largest);
extern KMSTATUS kmiFBgetfreememEx(KMINT32 *front, KMINT32 *back);
extern KMSTATUS kmiFBSortQueue(void);
extern KMINT32 kmiFBGetBoundaryAddress(KMFBBLOCK *block, KMDWORD size, KMSURFACEDESC *surface);
extern KMINT32 kmiFBFindPairAddress(KMINT32 size, KMSURFACEDESC *surface);
extern KMSTATUS kmiFBCheckFreeRange(KMINT16 bank, KMINT32 address, KMINT32 size);
extern KMSTATUS kmiFBAllocAddress(KMINT16 bank, KMINT32 address, KMINT32 size, KMSURFACEDESC *surface, KMINT32 paired, KMINT32 held);
extern KMSTATUS kmiFBAllocFirstFit(KMINT16 bank, KMINT32 size, void *owner, KMINT16 kind);
extern KMSTATUS kmiFBAllocBestFit(KMINT16 bank, KMINT32 size, KMSURFACEDESC *surface);
extern KMSTATUS kmiFBAllocBoundary(KMINT16 bank, KMINT32 size, KMSURFACEDESC *surface);
extern KMSTATUS kmiVQAllocBoundary(KMINT16 bank, KMINT32 size, KMVQBLOCK *vq);
extern KMFBBLOCK *kmiFBFindHalf(KMINT16 bank, KMINT32 size, KMSURFACEDESC *surface);
extern KMFBBLOCK *kmiFBFindUsed(KMINT32 address, KMINT16 *bank);
extern KMSTATUS kmiFBReleaseUsed(KMINT16 bank, KMFBBLOCK *block);
extern KMFBBLOCK *kmiFBGetBlock(void);
extern void kmiFBPutBlock(KMFBBLOCK *block);
extern void kmiFBLinkHead(KMFBBLOCK **head, KMFBBLOCK **tail, KMFBBLOCK *block);
extern void kmiFBLinkAfter(KMFBBLOCK **tail, KMFBBLOCK *block, KMFBBLOCK *after);
extern void kmiFBUnlink(KMFBBLOCK **head, KMFBBLOCK **tail, KMFBBLOCK *block);
extern void kmiFBMoveMemory(KMINT32 destination, KMINT32 source, KMDWORD size);
extern void kmiFBSortList(KMFBBLOCK **head, KMFBBLOCK **tail);
extern KMSTATUS kmiFBCompact(KMFBBLOCK **freeHead, KMFBBLOCK **freeTail, KMFBBLOCK **usedHead, KMFBBLOCK **usedTail);
extern KMSTATUS kmiVQAllocAddress(KMINT16 bank, KMINT32 address, KMINT32 size, KMVQBLOCK *vq, KMINT32 paired, KMINT32 held);
extern KMSTATUS kmiVQAllocHalf(KMINT32 size, KMVQBLOCK *vq);
extern KMBOOLEAN kmiVQGetInfo(KMVQINFO *info, KMSURFACEDESC *surface);
extern KMVQBLOCK *kmiVQGetBlock(void);
extern void kmiVQPutBlock(KMVQBLOCK *block);
extern void kmiVQLinkHead(KMVQBLOCK **head, KMVQBLOCK *block);
extern void kmiVQUnlink(KMVQBLOCK **head, KMVQBLOCK *block);
extern KMFBBLOCK *kmiVQFindHalf(KMINT16 bank, KMINT32 size, KMVQBLOCK *vq);

extern KMDWORD kmiGetTextureSizeIndex(KMDWORD width, KMDWORD height);
extern KMSTATUS kmiCopyToFrameBuffer(void *destination, const void *source, KMDWORD size);
extern KMSTATUS kmiCopyFromFrameBuffer(void *destination, const void *source, KMDWORD size);
extern void kmiVerifyWriteRegister(KMDWORD address, KMDWORD value);
extern void kmiWaitAccurate(float milliseconds);
extern void kmiFatalErrorEntry(KMDWORD error);
extern void kmiGetVQTexture(KMBYTE *destination, KMDWORD source, KMDWORD width, KMDWORD mipmapped);
extern KMSTATUS kmiReLoadMipmap4BPP(KMSURFACEDESC *surface, KMBYTE *texture, KMINT32 width);
extern KMSTATUS kmiReLoadMipmap8BPP(KMSURFACEDESC *surface, KMBYTE *texture, KMINT32 width);
extern KMSTATUS kmiReLoadMipmap16BPP(KMSURFACEDESC *surface, KMBYTE *texture, KMINT32 width);
extern KMSTATUS kmiReLoadMipmapVQ(KMSURFACEDESC *surface, KMBYTE *texture, KMINT32 width);

extern const KMDWORD kmiCodebookSize[7];
extern const KMDWORD kmiCodebookSizeMipmap[7];
extern const KMDWORD kmiMipmapOffset16BPP[11];
extern const KMDWORD kmiMipmapSize16BPP[11];
extern const KMDWORD kmiMipmapHeaderSize[11];
extern const KMDWORD kmiMipmapParity[11];
extern const KMDWORD kmiVQSize[11];
extern const KMDWORD kmiVQMipmapOffset[11];
extern const KMDWORD kmiMipmapOffset8BPP[11];
extern const KMDWORD kmiMipmapSize8BPP[11];
extern const KMDWORD kmiMipmapOffset4BPP[11];
extern const KMDWORD kmiMipmapSize4BPP[11];

#define RESET_TA(bank) \
    { \
        kmiWriteRegister(8, 1); \
        kmiWriteRegister(8, 0); \
        kmiWriteRegister(0x124, kmiDeviceExtension.region[bank].x8); \
        kmiWriteRegister(0x12c, kmiDeviceExtension.region[bank].xc); \
        kmiWriteRegister(0x128, kmiDeviceExtension.region[bank].x14); \
        kmiWriteRegister(0x130, kmiDeviceExtension.region[bank].x18); \
        kmiWriteRegister(0x164, kmiDeviceExtension.region[bank].x10); \
        kmiWriteRegister(0x144, 0x80000000); \
        kmiReadRegister(0x144); \
    }

#endif
