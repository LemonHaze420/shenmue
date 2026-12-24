#include "shenmue_dc.h"
#include "s1/file_loader_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/hlib_dc.h"
#include <string.h>

void decompress(void *source, void *destination, int32_t window, int32_t scratch, uint32_t bytes, int32_t reserved, uint32_t compressedBytes);

void *LoadGzippedSpriteIntoHeapMem(const char *directory, const char *filename, shen_name token) {
    const uint32_t bytes = ((uint32_t)(shenOpenFile(directory, filename)));
    void *const compressed = HLib_AllocMemBlock(bytes, SHEN_NAME_VALUE(token));
    if (compressed) {
        void *const scratch = HLib_AllocMemBlock(0x4000, SHEN_NAME_VALUE(TASK_GZIP));
        if (scratch) {
            if (shenLoadFile(directory, filename, compressed, bytes)) {
                uint32_t outputBytes;
                memcpy(&outputBytes, ((const SHEN_BYTE *)(compressed)) + bytes - 4, sizeof(outputBytes));
                if (outputBytes) {
                    void *const output = HLib_AllocHeapMemBlock(outputBytes, SHEN_NAME_VALUE(token));
                    if (output) {
                        decompress(compressed, output, ((intptr_t)(scratch)), ((intptr_t)(scratch)) + 0x4000, outputBytes, 0, bytes);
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
