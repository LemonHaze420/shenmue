#include "shenmue_dc.h"

#ifdef _STRICT_UNION_
#define KMS_U0 u0.
#define KMS_U1 u1.
#define KMS_USIZE uSize.
#else
#define KMS_U0
#define KMS_U1
#define KMS_USIZE
#endif
#include "s1/texture_retail_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "platform/dc/texture_dc.h"
#include "platform/dc/particles_dc.h"

void FreeAllTextureResources() {
    ReleaseNonPersistentTextureCells();
    ReleaseParticleChannelTextures();
    kmGarbageCollectTexture();
    ReleaseCachedTextureSurfaces();
    {
        int32_t referencesIndex;
        for (referencesIndex = 0; referencesIndex < kTextureCellCount; ++referencesIndex)
            g_textureReferences[referencesIndex] = 0;
    }
}

#endif
