#include "shenmue_dc.h"
#include "s1/file_loader_dc.h"
#include "s1/gzip_decode_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/hlib_dc.h"
#include <string.h>

#if defined(SHENMUE_S1_SHC)

#include "s1/file_reads_retail_dc.inc"
uint32_t GetGzipUnpackedSize(const SHEN_BYTE *source, uint32_t bytes);
#endif

void *LoadGzippedSpriteIntoHeapMem(const char *directory, const char *filename, shen_name token) {
    const uint32_t bytes = ((uint32_t)(shenOpenFile(directory, filename)));
    void *compressed = HLib_AllocMemBlock(bytes, SHEN_NAME_VALUE(token));
    if (compressed) {
        void *scratch = HLib_AllocMemBlock(0x4000, SHEN_NAME_VALUE(TASK_GZIP));
        if (scratch) {
#if defined(SHENMUE_S1_SHC)
            intptr_t work = (intptr_t)scratch + 0x4000;
            int32_t loaded = shenLoadFile(directory, filename, compressed, bytes);
            if (loaded) {
                uint32_t outputBytes = GetGzipUnpackedSize((const SHEN_BYTE *)compressed, bytes);
#else
            if (shenLoadFile(directory, filename, compressed, bytes)) {
                uint32_t outputBytes;
                memcpy(&outputBytes, ((const SHEN_BYTE *)(compressed)) + bytes - 4, sizeof(outputBytes));
#endif
                if (outputBytes) {
                    void *const output = HLib_AllocHeapMemBlock(outputBytes, SHEN_NAME_VALUE(token));
                    if (output) {
#if defined(SHENMUE_S1_SHC)
                        GZIP_DECOMPRESS(compressed, output, (intptr_t)scratch, work, outputBytes, bytes);
#else
                        GZIP_DECOMPRESS(compressed, output, ((intptr_t)(scratch)), ((intptr_t)(scratch)) + 0x4000, outputBytes, bytes);
#endif
                        HLib_FreeTaskDataDefault(((TaskData *)(compressed)));
                        HLib_FreeTaskDataDefault(((TaskData *)(scratch)));
                        return output;
                    }
                }
            }
            HLib_FreeTaskDataDefault(((TaskData *)(scratch)));
        }
        HLib_FreeTaskDataDefault(((TaskData *)(compressed)));
    }
    return nullptr;
}

#endif
