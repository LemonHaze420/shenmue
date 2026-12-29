#include "shenmue_dc.h"

#if !defined(SHENMUE_S1_SHC) || !SHENMUE_IS_S1
#include "s1/file_loader_dc.h"
#include "s1/hlib_dc.h"

#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>
#include <string.h>

#include <zlib.h>

void decompress(void *source, void *destination, int32_t unused2, int32_t unused3, uint32_t decompressedSize, int32_t unused5, uint32_t compressedSize) {
    z_stream stream = SHEN_ZERO;
    stream.next_in = ((Bytef *)(source));
    stream.avail_in = compressedSize;
    stream.next_out = ((Bytef *)(destination));
    stream.avail_out = decompressedSize;

    if (inflateInit2(&stream, MAX_WBITS + 16) != Z_OK) {
        return;
    }
    inflate(&stream, Z_FINISH);
    inflateEnd(&stream);
}

void *LoadGzippedSpriteIntoHeapMem_int32_t_uint32_t(const char *filename, int32_t allocationToken, uint32_t *decompressedSize) {
    uint32_t compressedSize;
    void *scratch;
    void *compressed;
    constexpr int32_t kScratchToken = SHEN_NAME4('G', 'Z', 'I', 'P');
    if (decompressedSize)
        *decompressedSize = 0;

    compressedSize = ((uint32_t)(shenOpenFile("sprite", filename)));
    compressed = HLib_AllocMemBlock(compressedSize, allocationToken);
    if (!compressed)
        return nullptr;

    scratch = HLib_AllocMemBlock(0x4000, kScratchToken);
    if (!scratch) {
        HLib_FreeTaskDataDefault(((TaskData *)(compressed)));
        return nullptr;
    }

    if (shenLoadFile("sprite", filename, compressed, ((int32_t)(compressedSize)))) {
        int32_t outputSize = 0;
        memcpy(&outputSize, ((const SHEN_BYTE *)(compressed)) + compressedSize - sizeof(outputSize), sizeof(outputSize));
        if (outputSize != 0) {
            void *output;
            output = HLib_AllocHeapMemBlock(outputSize, allocationToken);
            if (output) {
                decompress(compressed, output, 0, 0, ((uint32_t)(outputSize)), 0, compressedSize);
                if (decompressedSize)
                    *decompressedSize = ((uint32_t)(outputSize));
                HLib_FreeTaskDataDefault(((TaskData *)(compressed)));
                HLib_FreeTaskDataDefault(((TaskData *)(scratch)));
                return output;
            }
        }
    }

    HLib_FreeTaskDataDefault(((TaskData *)(scratch)));
    HLib_FreeTaskDataDefault(((TaskData *)(compressed)));
    return nullptr;
}
#endif
