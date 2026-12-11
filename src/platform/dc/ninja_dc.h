#if !defined(__cplusplus) && !defined(SHENMUE_PLATFORM_DC_NINJA_HPP)
#define SHENMUE_PLATFORM_DC_NINJA_HPP

#include "shenmue_dc.h"
#include "common/legacy_types_dc.h"
#include <sg_xpt.h>
#include <ninjadef.h>
#include <ninjastr.h>
#include <kmbase.h>
#include <km2defs.h>

typedef char NinjaTextureVertexSizeCheck[sizeof(NJS_TEXTUREH_VTX) == 0x1c ? 1 : -1];
typedef char NinjaVertexContextSizeCheck[sizeof(KMVERTEXCONTEXT) == 0xc0 ? 1 : -1];

void njInitTexture(NJS_TEXMEMLIST *memory, Uint32 count);
Sint32 njLoadTexture(NJS_TEXLIST *textures);
void njSetTextureInfo(NJS_TEXINFO *info, Uint16 *pixels, Sint32 type, Sint32 width, Sint32 height);
void njSetTextureName(NJS_TEXNAME *name, void *data, Uint32 globalIndex, Uint32 attributes);
Sint32 njSetTexture(NJS_TEXLIST *textures);
void njReleaseTextureAll();
void njReleaseCacheTextureAll();
void njDrawTextureH(NJS_TEXTUREH_VTX *vertices, int count, int texture, int flags);
void njDrawPolygon(NJS_POLYGON_VTX *vertices, int count, int transparent);
void njSetFogColor(Uint32 colour);
void njFogEnable();
void njFogDisable();
void njSetFogDensity(Uint32 density);
void njSetFogTable(float *table);
Sint32 njReleaseTexture(NJS_TEXLIST *textures);
Sint32 njReleaseTextureNumG(Uint32 texture);
Sint32 njReLoadTextureNumG(Uint32 texture, void *pixels, Uint32 attributes, Uint32 lod);
void njSetPaletteMode(Uint32 mode);
void njSetPaletteData(Sint32 offset, Sint32 count, void *data);
int kmProcessVertexRenderState(KMVERTEXCONTEXT *context);
int kmSetVertexRenderState(KMVERTEXCONTEXT *context);
int kmUseAnotherModifier(Uint32 enabled);
int kmSetCheapShadowMode(Sint32 strength);
int kmCreateTextureSurface(KMSURFACEDESC *surface, Sint32 width, Sint32 height, KMTEXTURETYPE type);
int kmLoadTexture(KMSURFACEDESC *surface, Uint32 *pixels, Uint32 option0, Uint32 option1);
int kmFreeTexture(KMSURFACEDESC *surface);
int kmGetFreeTextureMem(KMUINT32 *total, KMUINT32 *largest);
#define g_ninjaCurrentContext _nj_current_ctx_
extern KMVERTEXCONTEXT *g_ninjaCurrentContext;


#endif
