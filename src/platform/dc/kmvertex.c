#include "kamui.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

typedef struct {
    KMDWORD x00;
    KMDWORD x04[3];
    KMDWORD x10;
    KMDWORD x14;
    KMDWORD x18;
    KMDWORD x1c;
    KMFLOAT x20[8];
    KMDWORD x40;
    KMDWORD x44;
    KMDWORD x48;
    KMDWORD x4c;
    KMFLOAT x50[4];
    KMDWORD x60[4];
} KMGLOBALPARAMETER;

static KMDWORD kmiShadowModeDisabled = 1;
KMDWORD kmiGlobalNum = 0;
KMDWORD kmiGlobalWork[16] = {
    0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff,
    0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff
};
static const KMDWORD kmiGlobalFormatTable[64] = {
    0, 0, 0, 0, 1, 2, 0, 0, 3, 3, 3, 3, 4, 4, 3, 3,
    0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20,
    0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10,
    0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff
};
static KMGLOBALPARAMETER kmiGlobalParameter;
static KMDWORD kmiGlobalFormat;

// @verified - d
KMDWORD kmiConvertUVnum(KMDWORD size) {
    KMDWORD code;
    if (size == 8) code = 0;
    else if (size == 16) code = 1;
    else if (size == 32) code = 2;
    else if (size == 64) code = 3;
    else if (size == 128) code = 4;
    else if (size == 256) code = 5;
    else if (size == 512) code = 6;
    else if (size == 1024) code = 7;
    return code;
}

// @verified - d
void kmiCreateGlobalParameter(void) {
    KMDWORD *p = kmiGlobalWork;
    kmiGlobalFormat = kmiGlobalFormatTable[((kmiGlobalParameter.x00 & 0x20000000) >> 24) | ((kmiGlobalParameter.x00 & 0x1000000) >> 20) |
                               ((kmiGlobalParameter.x00 & 64) >> 3) | ((kmiGlobalParameter.x00 & 32) >> 3) | ((kmiGlobalParameter.x00 & 16) >> 3) |
                                ((kmiGlobalParameter.x00 & 4) >> 2)];
    *p++ = kmiGlobalParameter.x00;
    kmiCurrentListType = (kmiGlobalParameter.x00 & 0x7000000) >> 24;
    if ((kmiCurrentListType & 1) == 0) {
        *p++ = kmiGlobalParameter.x10;
        *p++ = kmiGlobalParameter.x14;
        *p++ = kmiGlobalParameter.x18;
        switch (kmiGlobalFormat) {
        case 0:
            p += 4;
            break;
        case 1:
            *p++ = *(KMDWORD *)&kmiGlobalParameter.x20[0];
            *p++ = *(KMDWORD *)&kmiGlobalParameter.x20[1];
            *p++ = *(KMDWORD *)&kmiGlobalParameter.x20[2];
            *p++ = *(KMDWORD *)&kmiGlobalParameter.x20[3];
            break;
        case 2:
            p += 4;
            *p++ = *(KMDWORD *)&kmiGlobalParameter.x20[0];
            *p++ = *(KMDWORD *)&kmiGlobalParameter.x20[1];
            *p++ = *(KMDWORD *)&kmiGlobalParameter.x20[2];
            *p++ = *(KMDWORD *)&kmiGlobalParameter.x20[3];
            *p++ = *(KMDWORD *)&kmiGlobalParameter.x20[4];
            *p++ = *(KMDWORD *)&kmiGlobalParameter.x20[5];
            *p++ = *(KMDWORD *)&kmiGlobalParameter.x20[6];
            *p++ = *(KMDWORD *)&kmiGlobalParameter.x20[7];
            break;
        case 3:
            *p++ = kmiGlobalParameter.x44;
            *p++ = kmiGlobalParameter.x48;
            p += 2;
            break;
        case 4:
            *p++ = kmiGlobalParameter.x44;
            *p++ = kmiGlobalParameter.x48;
            p += 2;
            *p++ = *(KMDWORD *)&kmiGlobalParameter.x20[0];
            *p++ = *(KMDWORD *)&kmiGlobalParameter.x20[1];
            *p++ = *(KMDWORD *)&kmiGlobalParameter.x20[2];
            *p++ = *(KMDWORD *)&kmiGlobalParameter.x20[3];
            *p++ = *(KMDWORD *)&kmiGlobalParameter.x50[0];
            *p++ = *(KMDWORD *)&kmiGlobalParameter.x50[1];
            *p++ = *(KMDWORD *)&kmiGlobalParameter.x50[2];
            *p++ = *(KMDWORD *)&kmiGlobalParameter.x50[3];
            break;
        case 16:
            *p++ = ((KMINT32)(kmiGlobalParameter.x20[0] * 255.0f) << 24) | ((KMINT32)(kmiGlobalParameter.x20[1] * 255.0f) << 16) |
                   ((KMINT32)(kmiGlobalParameter.x20[2] * 255.0f) << 8) | (KMINT32)(kmiGlobalParameter.x20[3] * 255.0f);
            *p++ = ((KMINT32)(kmiGlobalParameter.x20[4] * 255.0f) << 24) | ((KMINT32)(kmiGlobalParameter.x20[5] * 255.0f) << 16) |
                   ((KMINT32)(kmiGlobalParameter.x20[6] * 255.0f) << 8) | (KMINT32)(kmiGlobalParameter.x20[7] * 255.0f);
            p += 2;
            break;
        }
    } else {
        *p++ = kmiGlobalParameter.x40;
        p += 6;
    }
    kmiCurrentListState.ListType = kmiCurrentListType;
    kmiCurrentListState.GlobalParamSize = (KMDWORD)p - (KMDWORD)kmiGlobalWork;
}

// @verified - d
KMSTATUS kmProcessVertexRenderState(KMVERTEXCONTEXT *context) {
    KMDWORD filterModes[4];
    KMDWORD flags, value;
    KMDWORD isp = context->GBD_ISP;
    KMDWORD tsp = context->GBD_TSP;
    KMDWORD tex = context->GBD_TEX;
    KMDWORD pcw = context->GBD_PCW;
    filterModes[0] = 0;
    filterModes[1] = 2;
    filterModes[2] = 1;
    filterModes[3] = 3;
    flags = context->RenderState;
    if (flags & 1) isp = isp & 0x1fffffff | (context->DepthMode << 29);
    if (flags & 2) isp = isp & 0xe7ffffff | (context->CullingMode << 27);
    if (flags & 32) {
        if (context->bZWriteDisable) isp |= 0x4000000;
        else isp &= 0xfbffffff;
    }
    if (flags & 8) isp = isp & 0xfdffffff | ((context->ShadingMode >> 1) << 25);
    if (flags & 0x200) isp = isp & 0xfeffffff | (context->bUseSpecular << 24);
    if (flags & 8) isp = isp & 0xff7fffff | ((context->ShadingMode & 1) << 23);
    if (flags & 0x800000) isp = isp & 0xffbfffff | (context->UVFormat << 22);
    if (flags & 0x4000000) {
        if (context->bDCalcControl) isp |= 0x100000;
        else isp &= 0xffefffff;
    }
    if (flags & 0x40) {
        switch (context->SRCBlendingMode) {
        case 0:
            tsp = tsp & 0x1fffffff | 0xa0000000;
            tsp = tsp & 0xe3ffffff | 0x10000000;
            break;
        case 1:
            tsp = tsp & 0x1fffffff | 0x80000000;
            tsp = tsp & 0xe3ffffff | 0x14000000;
            break;
        case 2:
            tsp = tsp & 0x1fffffff | 0xc0000000;
            break;
        case 3:
            tsp = tsp & 0x1fffffff | 0x40000000;
            break;
        case 4:
            tsp = tsp & 0x1fffffff | 0xe0000000;
            break;
        case 5:
            tsp = tsp & 0x1fffffff | 0x60000000;
            break;
        case 6:
            tsp = tsp & 0x1fffffff | 0xa0000000;
            break;
        case 8:
            tsp = tsp & 0x1fffffff | 0x80000000;
            break;
        case 10:
            tsp = tsp & 0x1fffffff | 0x20000000;
            break;
        case 11:
            tsp = tsp & 0x1fffffff;
            break;
        }
    }
    if (flags & 0x80) {
        switch (context->DSTBlendingMode) {
        case 0:
            tsp = tsp & 0x1fffffff | 0xa0000000;
            tsp = tsp & 0xe3ffffff | 0x10000000;
            break;
        case 1:
            tsp = tsp & 0x1fffffff | 0x80000000;
            tsp = tsp & 0xe3ffffff | 0x14000000;
            break;
        case 2:
            tsp = tsp & 0xe3ffffff | 0x18000000;
            break;
        case 4:
            tsp = tsp & 0xe3ffffff | 0x1c000000;
            break;
        case 6:
            tsp = tsp & 0xe3ffffff | 0x14000000;
            break;
        case 7:
            tsp = tsp & 0xe3ffffff | 0xc000000;
            break;
        case 8:
            tsp = tsp & 0xe3ffffff | 0x10000000;
            break;
        case 9:
            tsp = tsp & 0xe3ffffff | 0x8000000;
            break;
        case 10:
            tsp = tsp & 0xe3ffffff | 0x4000000;
            break;
        case 11:
            tsp = tsp & 0xe3ffffff;
            break;
        }
    }
    if (flags & 0x1000000) {
        if (context->bSRCSel) tsp |= 0x2000000;
        else tsp &= 0xfdffffff;
    }
    if (flags & 0x2000000) {
        if (context->bDSTSel) tsp |= 0x1000000;
        else tsp &= 0xfeffffff;
    }
    if (flags & 0x100) {
        value = context->FogMode & 3;
        tsp = tsp & 0xff3fffff | (value << 22);
    }
    if (flags & 0x40000) {
        if (context->bColorClamp) tsp |= 0x200000;
        else tsp &= 0xffdfffff;
    }
    if (flags & 0x400) {
        if (context->bUseAlpha) tsp |= 0x100000;
        else tsp &= 0xffefffff;
    }
    if (flags & 0x800) {
        if (context->bIgnoreTextureAlpha) tsp |= 0x80000;
        else tsp &= 0xfff7ffff;
    }
    if (flags & 0x1000) tsp = tsp & 0xfffe7fff | (context->ClampUV << 15);
    if (flags & 0x2000) tsp = tsp & 0xfff9ffff | (context->FlipUV << 17);
    if (flags & 0x4000) {
        value = context->FilterMode;
        value = filterModes[value];
        tsp = tsp & 0xffff9fff | (value << 13);
    }
    if (flags & 0x8000) {
        if (context->bSuperSample) tsp |= 0x1000;
        else tsp &= 0xffffefff;
    }
    if (flags & 0x10000) {
        value = context->MipMapAdjust & 15;
        if (value == 0) value = 4;
        tsp = tsp & 0xfffff0ff | (value << 8);
    }
    if (flags & 0x20000) {
        value = context->TextureShadingMode & 3;
        tsp = tsp & ~0xc0 | (value << 6);
    }
    if (context->ShadingMode >> 1 == 1 && context->pTextureSurfaceDesc) {
        tsp = tsp & ~0x38 | (kmiConvertUVnum(context->pTextureSurfaceDesc->Width) << 3);
        tsp = tsp & ~7 | kmiConvertUVnum(context->pTextureSurfaceDesc->Height);
    }
    if (context->ShadingMode >> 1 == 1 && context->pTextureSurfaceDesc) {
        tex = tex & 0x7fffffff | (context->pTextureSurfaceDesc->fSurfaceFlags << 31);
        tex = tex & 0xbfffffff | ((context->pTextureSurfaceDesc->fSurfaceFlags & 8) << 27);
        tex = tex & 0xc7ffffff | (context->pTextureSurfaceDesc->PixelFormat & 0x38000000);
        if ((tex & 0x38000000) == 0x28000000 || (tex & 0x38000000) == 0x30000000) {
            tex = tex & 0xf81fffff | (((context->PaletteBank << 2) & 0xff) << 19);
        } else {
            tex = tex & 0xfbffffff | ((~(context->pTextureSurfaceDesc->fSurfaceFlags & 4) & 4) << 24);
            tex = tex & 0xfdffffff | ((context->pTextureSurfaceDesc->fSurfaceFlags & 16) << 21);
        }
        tex = tex & 0xffe00000 | ((KMDWORD)context->pTextureSurfaceDesc->pSurface >> 3);
    }
    if (flags & 0x100000) {
        value = context->ParamType;
        if (value == 0) pcw = pcw & 0x1fffffff | 0x80000000;
        if (value == 1) pcw = pcw & 0x1fffffff | 0x80000000;
        if (value == 2) pcw = pcw & 0x1fffffff | 0xa0000000;
    }
    if (flags & 0x200000) pcw = pcw & 0xf8ffffff | (context->ListType << 24);
    pcw |= 0x800000;
    if (flags & 0x8000000) pcw = pcw & 0xfff3ffff | (context->StripLength << 18);
    else pcw = pcw & 0xfff3ffff | (kmiDeviceExtension.x1e0 << 18);
    if (flags & 0x10000000) pcw = pcw & 0xfffcffff | (context->UserClipMode << 16);
    if ((context->ModifierInstruction & 0x60000000) && (context->ListType & 1)) pcw = pcw & ~0xc0 | 0x40;
    else pcw &= ~0xc0;
    if (flags & 0x10) {
        if (context->SelectModifier & 1) {
            pcw = pcw & ~0x80 | (context->SelectModifier << 7);
            pcw = pcw & ~0x40 | (kmiShadowModeDisabled << 6);
        }
    }
    if (flags & 0x400000) pcw = pcw & ~0x30 | (context->ColorType << 4);
    if (flags & 8) pcw = pcw & ~8 | ((context->ShadingMode >> 1) << 3);
    if (flags & 8) pcw = pcw & ~2 | ((context->ShadingMode & 1) << 1);
    if (flags & 0x200) {
        if (context->bUseSpecular) pcw |= 4;
        else pcw &= ~4;
    }
    if (flags & 0x800000) pcw = pcw & ~1 | context->UVFormat;
    pcw &= 0xe78f00ff;
    isp &= 0xffd00000;
    context->GBD_ISP = isp;
    context->GBD_TSP = tsp;
    context->GBD_TEX = tex;
    context->GBD_PCW = pcw;
    return 0;
}

// @verified - d
KMSTATUS kmSetVertexRenderState(KMVERTEXCONTEXT *context) {
    kmiGlobalParameter.x00 = context->GBD_PCW;
    kmiGlobalParameter.x10 = context->GBD_ISP;
    kmiGlobalParameter.x14 = context->GBD_TSP;
    if ((kmiGlobalParameter.x00 >> 24 & 7) == 0) kmiGlobalParameter.x14 = (kmiGlobalParameter.x14 & 0x3ffffff) | 0x20000000;
    kmiGlobalParameter.x18 = context->GBD_TEX;
    kmiGlobalParameter.x20[0] = context->fFaceColorAlpha;
    kmiGlobalParameter.x20[1] = context->fFaceColorRed;
    kmiGlobalParameter.x20[2] = context->fFaceColorGreen;
    kmiGlobalParameter.x20[3] = context->fFaceColorBlue;
    kmiGlobalParameter.x20[4] = context->fOffsetColorAlpha;
    kmiGlobalParameter.x20[5] = context->fOffsetColorRed;
    kmiGlobalParameter.x20[6] = context->fOffsetColorGreen;
    kmiGlobalParameter.x20[7] = context->fOffsetColorBlue;
    kmiGlobalParameter.x40 = context->ModifierInstruction;
    kmiCreateGlobalParameter();
    return 0;
}

// @verified - d
KMSTATUS kmSetModifierRenderState(KMVERTEXCONTEXT *context) {
    kmiGlobalParameter.x44 = context->GBD_TSP;
    kmiGlobalParameter.x48 = context->GBD_TEX;
    kmiGlobalParameter.x50[0] = context->fFaceColorAlpha;
    kmiGlobalParameter.x50[1] = context->fFaceColorRed;
    kmiGlobalParameter.x50[2] = context->fFaceColorGreen;
    kmiGlobalParameter.x50[3] = context->fFaceColorBlue;
    kmiCreateGlobalParameter();
    return 0;
}

// @verified - d
KMSTATUS kmSetStripLength(KMDWORD length) {
    kmiDeviceExtension.x1e0 = length;
    return 0;
}

// @verified - d
KMSTATUS kmSetCheapShadowMode(KMINT32 intensity) {
    if (intensity < 0) kmiShadowModeDisabled = 1;
    else kmiShadowModeDisabled = 0;
    kmiWriteRegister(116, ((1 - kmiShadowModeDisabled) << 8) | (KMBYTE)intensity);
    return 0;
}

// @verified - d
KMDWORD **kmiPutGlobalParam(void) {
    kmiDstVertexBuffer = &kmiCurrentVertexBuff[kmiCurrentListType];
    kmyMemCopy(kmiCurrentVertexBuff[kmiCurrentListType], kmiGlobalWork, kmiGlobalNum << 2);
    *kmiDstVertexBuffer += kmiGlobalNum;
    return kmiDstVertexBuffer;
}

// @verified - d
KMSTATUS kmChangeContextColorType(KMDWORD type) {
    kmiGlobalParameter.x00 = kmiGlobalParameter.x00 & ~0x30 | (type << 4);
    kmiGlobalWork[0] = kmiGlobalParameter.x00;
    return 0;
}

// @verified - d
KMSTATUS kmChangeContextDepthMode(KMDWORD mode) {
    kmiGlobalParameter.x10 = kmiGlobalParameter.x10 & 0x1fffffff | (mode << 29);
    kmiGlobalWork[1] = kmiGlobalParameter.x10;
    return 0;
}

// @verified - d
KMSTATUS kmChangeContextCullingMode(KMDWORD mode) {
    kmiGlobalParameter.x10 = kmiGlobalParameter.x10 & 0xe7ffffff | (mode << 27);
    kmiGlobalWork[1] = kmiGlobalParameter.x10;
    return 0;
}

// @verified - d
KMSTATUS kmChangeContextZWriteDisable(KMBOOLEAN disable) {
    if (disable) kmiGlobalParameter.x10 |= 0x4000000;
    else kmiGlobalParameter.x10 &= 0xfbffffff;
    kmiGlobalWork[1] = kmiGlobalParameter.x10;
    return 0;
}

// @verified - d
KMSTATUS kmChangeContextSRCBlendMode(KMDWORD mode) {
    switch (mode) {
    case 0:
        kmiGlobalParameter.x14 = (kmiGlobalParameter.x14 & 0x1fffffff | 0xa0000000) & 0xe3ffffff | 0x10000000;
        break;
    case 1:
        kmiGlobalParameter.x14 = (kmiGlobalParameter.x14 & 0x1fffffff | 0x80000000) & 0xe3ffffff | 0x14000000;
        break;
    case 2:
        kmiGlobalParameter.x14 = kmiGlobalParameter.x14 & 0x1fffffff | 0xc0000000;
        break;
    case 3:
        kmiGlobalParameter.x14 = kmiGlobalParameter.x14 & 0x1fffffff | 0x40000000;
        break;
    case 4:
        kmiGlobalParameter.x14 = kmiGlobalParameter.x14 & 0x1fffffff | 0xe0000000;
        break;
    case 5:
        kmiGlobalParameter.x14 = kmiGlobalParameter.x14 & 0x1fffffff | 0x60000000;
        break;
    case 6:
        kmiGlobalParameter.x14 = kmiGlobalParameter.x14 & 0x1fffffff | 0xa0000000;
        break;
    case 8:
        kmiGlobalParameter.x14 = kmiGlobalParameter.x14 & 0x1fffffff | 0x80000000;
        break;
    case 10:
        kmiGlobalParameter.x14 = kmiGlobalParameter.x14 & 0x1fffffff | 0x20000000;
        break;
    case 11:
        kmiGlobalParameter.x14 = kmiGlobalParameter.x14 & 0x1fffffff;
        break;
    }
    kmiGlobalWork[2] = kmiGlobalParameter.x14;
    return 0;
}

// @verified - d
KMSTATUS kmChangeContextDSTBlendMode(KMDWORD mode) {
    switch (mode) {
    case 0:
        kmiGlobalParameter.x14 = (kmiGlobalParameter.x14 & 0x1fffffff | 0xa0000000) & 0xe3ffffff | 0x10000000;
        break;
    case 1:
        kmiGlobalParameter.x14 = (kmiGlobalParameter.x14 & 0x1fffffff | 0x80000000) & 0xe3ffffff | 0x14000000;
        break;
    case 2:
        kmiGlobalParameter.x14 = kmiGlobalParameter.x14 & 0xe3ffffff | 0x18000000;
        break;
    case 4:
        kmiGlobalParameter.x14 = kmiGlobalParameter.x14 & 0xe3ffffff | 0x1c000000;
        break;
    case 6:
        kmiGlobalParameter.x14 = kmiGlobalParameter.x14 & 0xe3ffffff | 0x14000000;
        break;
    case 7:
        kmiGlobalParameter.x14 = kmiGlobalParameter.x14 & 0xe3ffffff | 0xc000000;
        break;
    case 8:
        kmiGlobalParameter.x14 = kmiGlobalParameter.x14 & 0xe3ffffff | 0x10000000;
        break;
    case 9:
        kmiGlobalParameter.x14 = kmiGlobalParameter.x14 & 0xe3ffffff | 0x8000000;
        break;
    case 10:
        kmiGlobalParameter.x14 = kmiGlobalParameter.x14 & 0xe3ffffff | 0x4000000;
        break;
    case 11:
        kmiGlobalParameter.x14 = kmiGlobalParameter.x14 & 0xe3ffffff;
        break;
    }
    kmiGlobalWork[2] = kmiGlobalParameter.x14;
    return 0;
}

// @verified - d
KMSTATUS kmChangeContextFogMode(KMDWORD mode) {
    kmiGlobalParameter.x14 = kmiGlobalParameter.x14 & 0xff3fffff | (mode << 22);
    kmiGlobalWork[2] = kmiGlobalParameter.x14;
    return 0;
}

// @verified - d
KMSTATUS kmChangeContextFlipUV(KMDWORD mode) {
    kmiGlobalParameter.x14 = kmiGlobalParameter.x14 & 0xfff9ffff | (mode << 17);
    kmiGlobalWork[2] = kmiGlobalParameter.x14;
    return 0;
}

// @verified - d
KMSTATUS kmChangeContextClampUV(KMDWORD mode) {
    kmiGlobalParameter.x14 = kmiGlobalParameter.x14 & 0xfffe7fff | (mode << 15);
    kmiGlobalWork[2] = kmiGlobalParameter.x14;
    return 0;
}

// @verified - d
KMSTATUS kmChangeContextFilterMode(KMDWORD mode) {
    KMDWORD modes[4];
    modes[0] = 0;
    modes[1] = 2;
    modes[2] = 1;
    modes[3] = 3;
    mode = modes[mode];
    kmiGlobalParameter.x14 = kmiGlobalParameter.x14 & 0xffff9fff | (mode << 13);
    kmiGlobalWork[2] = kmiGlobalParameter.x14;
    return 0;
}

// @verified - d
KMSTATUS kmChangeContextSuperSample(KMBOOLEAN enable) {
    if (enable) kmiGlobalParameter.x14 |= 0x1000;
    else kmiGlobalParameter.x14 &= 0xffffefff;
    kmiGlobalWork[2] = kmiGlobalParameter.x14;
    return 0;
}

// @verified - d
KMSTATUS kmChangeContextTextureShadingMode(KMDWORD mode) {
    kmiGlobalParameter.x14 = kmiGlobalParameter.x14 & ~0xc0 | (mode << 6);
    kmiGlobalWork[2] = kmiGlobalParameter.x14;
    return 0;
}

// @verified - d
KMSTATUS kmChangeContextColorClamp(KMBOOLEAN enable) {
    if (enable) kmiGlobalParameter.x14 |= 0x200000;
    else kmiGlobalParameter.x14 &= 0xffdfffff;
    kmiGlobalWork[2] = kmiGlobalParameter.x14;
    return 0;
}

// @verified - d
KMSTATUS kmChangeContextPaletteBank(KMDWORD bank) {
    if ((kmiGlobalParameter.x18 & 0x38000000) == 0x28000000 || (kmiGlobalParameter.x18 & 0x38000000) == 0x30000000) {
        kmiGlobalParameter.x18 = kmiGlobalParameter.x18 & 0xf81fffff | (((bank << 2) & 0xff) << 19);
        kmiGlobalWork[3] = kmiGlobalParameter.x18;
    }
    return 0;
}

// @verified - d
KMSTATUS kmChangeContextStripLength(KMDWORD length) {
    kmiGlobalParameter.x00 = kmiGlobalParameter.x00 & 0xfff3ffff | (length << 18) | 0x800000;
    kmiGlobalWork[0] = kmiGlobalParameter.x00;
    return 0;
}

// @verified - d
KMSTATUS kmChangeContextUserClipMode(KMDWORD mode) {
    kmiGlobalParameter.x00 = kmiGlobalParameter.x00 & 0xfffcffff | (mode << 16) | 0x800000;
    kmiGlobalWork[0] = kmiGlobalParameter.x00;
    return 0;
}

#endif
