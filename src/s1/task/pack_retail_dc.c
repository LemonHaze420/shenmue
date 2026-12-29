#include "shenmue_dc.h"
#include "s1/task/pack_retail_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "platform/dc/sdk_dc.h"
#include "s1/adfs_dc.h"
#include "s1/file_loader_dc.h"
#include "s1/gzip_decode_dc.h"
#include "s1/scene_memory_dc.h"
#include "s1/initialization_dc.h"
#include "s1/motion_registry_dc.h"
#include "s1/texture_loader_dc.h"
#include "s1/model_loader_dc.h"
#include "s1/dynamic_map_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/mdlm_dc.h"
#include "s1/task/scrl_dc.h"
#include <cri_adxf.h>
#include <ctype.h>
#include <stdio.h>
#include <string.h>

#if defined(SHENMUE_S1_SHC)
void FileLoader_CheckDriveStatus(void);
#endif
void COLS_Free();
void COLS_Process(void *data);
void SetSpriteTextureBank(int32_t bank);
void ResetSpriteTextureBank();
#if defined(SHENMUE_S1_SHC)
uint32_t GetGzipUnpackedSize(const SHEN_BYTE *source, uint32_t bytes);
int32_t CheckGzipHeader(const SHEN_BYTE *source);
#endif

PackTaskData *g_packTaskData;
Task *g_packTask;
PackOwner g_packOwners[4];
PackSlot g_packSlots[32];
char g_packReadName[24];
int32_t g_packReadSourceSize;
uint32_t g_packReadHeaderWord;
PakFileHeader *g_packReadData;
uint32_t g_packReadAllocationSize;
int32_t g_packReadBytes;
char *g_globalEntityName = g_packReadName;

static char g_packExtensionFilename[kPackFilenameBytes];
static int32_t g_packSearchIndex = 0;
static uint32_t g_packSearchTag = 0;
static char g_packDirectoryName[12] = SHEN_ZERO;

int32_t PACK_CompareNamePrefix(const char *left, const char *right) {
    return PACK_CompareNameCaseless(left, right, strlen(left));
}

int32_t PACK_CompareNameCaseless(const char *left, const char *right, int32_t count) {
    const int32_t length = strlen(right);
    if (length < count)
        count = length;
    for (; count > 0; --count) {
        const int32_t a = tolower(*left);
        const int32_t b = tolower(*right);
        ++left;
        ++right;
        if (a != b)
            return 1;
    }
    return 0;
}

const char *PACK_MakeFilename(const char *name, const char *extension) {
    char suffix[4];
    suffix[0] = '.';
    suffix[1] = 0;
    strcpy(g_packExtensionFilename, name);
    strcat(g_packExtensionFilename, suffix);
    strcat(g_packExtensionFilename, extension);
    return g_packExtensionFilename;
}

int32_t PACK_FindNamedEntry(PakDirectory *directory, const char *filename) {
    int32_t c;
    int32_t index;
    int32_t ended;
    int32_t low;
    int32_t high;
    uint32_t name0;
    uint32_t name1;
    const uint32_t *words;
    const PakDirectoryEntry *entries;
    char normalized[16];
    if (directory->entryCount > 0 && strlen(filename) <= 15) {
        memset(normalized, 0, sizeof(normalized));
        strcpy(normalized, filename);
        ended = 0;
        for (index = 0; index < 15; ++index) {
            c = normalized[index];
            if (!c || c == '.')
                ended = 1;
            if (!ended) {
                normalized[index] = toupper(normalized[index]);
            } else {
                normalized[index] = 0;
            }
        }
        words = ((const uint32_t *)(normalized));
        name0 = words[0];
        name0 = ((name0 << 8) & 0xff0000U) | ((name0 >> 8) & 0xff00U) | ((name0 >> 24) & 0xffU) | (name0 << 24);
        name1 = words[1];
        name1 = ((name1 << 8) & 0xff0000U) | ((name1 >> 8) & 0xff00U) | ((name1 >> 24) & 0xffU) | (name1 << 24);
        low = 0;
        high = directory->entryCount - 1;
        entries = ((const PakDirectoryEntry *)(((const SHEN_BYTE *)(directory)) + directory->entriesOffset));
        while (low < high) {
            int32_t first;
            int32_t second;
            register uint32_t candidate;
            const int32_t middle = (low + high) / 2;
            const uint32_t *const entry = ((const uint32_t *)(entries[middle].name));
            candidate = entry[0];
            first = (int32_t)((((candidate << 8) & 0xff0000U) | ((candidate >> 8) & 0xff00U) | ((candidate >> 24) & 0xffU) | (candidate << 24)) - name0);
            candidate = entry[1];
            second = (int32_t)((((candidate << 8) & 0xff0000U) | ((candidate >> 8) & 0xff00U) | ((candidate >> 24) & 0xffU) | (candidate << 24)) - name1);
            if (first) {
                if (first < 0)
                    low = middle + 1;
                else
                    high = middle;
            } else if (second) {
                if (second < 0)
                    low = middle + 1;
                else
                    high = middle;
            } else
                return middle;
        }
        entries = &entries[low];
        words = (const uint32_t *)entries->name;
        if ((((words[0] << 8) & 0xff0000U) | ((words[0] >> 8) & 0xff00U) | ((words[0] >> 24) & 0xffU) | (words[0] << 24)) == name0 &&
            (((words[1] << 8) & 0xff0000U) | ((words[1] >> 8) & 0xff00U) | ((words[1] >> 24) & 0xffU) | (words[1] << 24)) == name1)
            return low;
    }
    return -1;
}

int32_t PACK_FindDirectoryEntry(PakDirectory *directory, uint32_t tag) {
    if (tag) {
        g_packSearchIndex = 0;
        g_packSearchTag = tag;
    }
    while (g_packSearchIndex < directory->entryCount) {
        if (((const PakDirectoryEntry *)(((const SHEN_BYTE *)(directory)) + directory->entriesOffset))[g_packSearchIndex].tag == g_packSearchTag ||
            g_packSearchTag == SHEN_NAME_VALUE(PACK_FILE_ALL))
            return g_packSearchIndex++;
        ++g_packSearchIndex;
    }
    return -1;
}

void PACK_OpenLooseRead(PackTaskData *pack, PackSlot *slot, const char *directory, const char *filename) {
    uint32_t size;
    PakFileHeader *prefix;
    pack->adfsRetryCount = 0;
    slot->asyncCachedRead = 0;
    slot->asyncFile = Archive_GetNextUnusedFileState();
    if (!PrepareDirectoryPathForFile(((FileState *)(slot->asyncFile)), directory, filename)) {
        pack->loadingSlot = nullptr;
        return;
    }
    size = GetDiscFileSize(((FileState *)(slot->asyncFile)));
    slot->pakSize = size;
    if (!slot->paksPhase || (pack->flags & PackDataLoadPksDirect)) {
        uint32_t expected;
        const uint32_t alignedSize = (size + 31U) & ~31U;
        const uint32_t prefixSize = size > 0x800U ? 0x800U : alignedSize;
        prefix = (PakFileHeader *)HLib_AllocHeapMemBlock(alignedSize, SHEN_NAME_VALUE(SHEN_NAME4('P', 'A', 'K', (char)(PACK_GetSlotIndex(slot) + 'a'))));
        if (!prefix) {
#if defined(SHENMUE_S1_SHC)
            goto prefixFailed;
#else
            pack->loadingSlot = nullptr;
            PACK_CloseRead(pack, slot, 0);
            return;
#endif
        }
        OpenFile(((FileState *)(slot->asyncFile)), prefix, ((int32_t)(prefixSize)));
        FileStatAndProcessIfExists(((FileState *)(slot->asyncFile)));
        expected = pack->flags & PackDataLoadPksDirect ? SHEN_NAME4('P', 'A', 'K', 'S') : SHEN_NAME4('P', 'A', 'K', 'F');
        if (prefix->magic != expected) {
#if defined(SHENMUE_S1_SHC)
            if (!CheckGzipHeader((const SHEN_BYTE *)prefix)) {
#else
            const uint8_t *const bytes = (const uint8_t *)prefix;
            if (bytes[0] == 0x1f && bytes[1] == 0x8b && bytes[2] == 8 && !(bytes[3] & 0x10)) {
#endif
                slot->gzip = 1;
                if (size > prefixSize)
                    HLib_ShrinkMemBlock(prefix, prefixSize);
                slot->pakData = ((PakFileHeader *)(HLib_AllocMemBlock(alignedSize, SHEN_NAME_VALUE(SHEN_NAME4('P', 'A', 'K', ((char)(PACK_GetSlotIndex(slot) + 'a')))))));
                if (!slot->pakData) {
                    HLib_FreeTaskDataDefault(((TaskData *)(prefix)));
#if defined(SHENMUE_S1_SHC)
                prefixFailed:
#endif
                    pack->loadingSlot = nullptr;
                    PACK_CloseRead(pack, slot, 0);
                    return;
                }
                memcpy(slot->pakData, prefix, prefixSize);
                HLib_FreeTaskDataDefault(((TaskData *)(prefix)));
            }
        } else {
            slot->pakData = prefix;
        }
        if (size > prefixSize)
            OpenFile(((FileState *)(slot->asyncFile)), ((SHEN_BYTE *)(slot->pakData)) + prefixSize, ((int32_t)(size - prefixSize)));
    } else {
#if defined(SHENMUE_S1_SHC)
        if (!slot->gzip) {
            slot->pakData = (PakFileHeader *)HLib_AllocHeapMemBlock(size, SHEN_NAME_VALUE(SHEN_NAME4('P', 'A', 'K', (char)(PACK_GetSlotIndex(slot) + 'a'))));
            if (!slot->pakData) {
                pack->loadingSlot = nullptr;
                PACK_CloseRead(pack, slot, 0);
                return;
            }
        } else {
            slot->pakData = (PakFileHeader *)HLib_AllocMemBlock(size, SHEN_NAME_VALUE(SHEN_NAME4('P', 'A', 'K', (char)(PACK_GetSlotIndex(slot) + 'a'))));
            if (!slot->pakData) {
                pack->loadingSlot = nullptr;
                PACK_CloseRead(pack, slot, 0);
                return;
            }
        }
#else
        slot->pakData = ((PakFileHeader *)(slot->gzip ? HLib_AllocMemBlock(size, SHEN_NAME_VALUE(SHEN_NAME4('P', 'A', 'K', ((char)(PACK_GetSlotIndex(slot) + 'a'))))) :
                                                                        HLib_AllocHeapMemBlock(size, SHEN_NAME_VALUE(SHEN_NAME4('P', 'A', 'K', ((char)(PACK_GetSlotIndex(slot) + 'a')))))));
        if (!slot->pakData) {
            pack->loadingSlot = nullptr;
            PACK_CloseRead(pack, slot, 0);
            return;
        }
#endif
        OpenFile(((FileState *)(slot->asyncFile)), slot->pakData, ((int32_t)(size)));
    }
    strcpy(g_packReadName, slot->name);
    g_packReadSourceSize = ((int32_t)(slot->pakSize));
    g_packReadData = slot->pakData;
    g_packReadHeaderWord = 0xffffffffU;
    g_packReadAllocationSize = HLib_GetAllocationSize(slot->pakData);
    g_packReadBytes = -1;
}

void PACK_CloseRead(PackTaskData *unused, PackSlot *slot, int32_t releaseBuffer) {
    if (slot->asyncCachedRead) {
        if (slot->asyncFile) {
            ADXF_Close(((ADXF)(slot->asyncFile)));
            slot->asyncFile = nullptr;
        }
    } else if (slot->asyncFile) {
        CloseFile(((FileState *)(slot->asyncFile)));
        slot->asyncFile = nullptr;
    }
    if (releaseBuffer) {
        HLib_FreeTaskDataDefault(((TaskData *)(slot->pakData)));
        slot->pakData = nullptr;
    }
}

void PACK_OpenAfsRead(PackTaskData *pack, PackSlot *slot, int32_t fileId) {
    uint32_t size;
    slot->asyncCachedRead = 1;
    slot->asyncFile = ADXF_OpenAfs(slot->ownerOrHumans->adfsWrapper->status, fileId);
    size = ((uint32_t)(ADXF_GetFsizeSct(((ADXF)(slot->asyncFile))))) << 11;
    if (!slot->pakData) {
        slot->pakData = (PakFileHeader *)HLib_AllocHeapMemBlock(size, SHEN_NAME4('P', 'A', 'K', ((char)(PACK_GetSlotIndex(slot) + 'a'))));
        if (!slot->pakData) {
            pack->loadingSlot = nullptr;
            PACK_CloseRead(pack, slot, 0);
            return;
        }
    }
    ADXF_ReadNw32(((ADXF)(slot->asyncFile)), size >> 11, slot->pakData);
    slot->pakSize = size;
    strcpy(g_packReadName, slot->name);
    g_packReadSourceSize = ((int32_t)(slot->pakSize));
    g_packReadData = slot->pakData;
    g_packReadHeaderWord = 0xffffffffU;
    g_packReadAllocationSize = HLib_GetAllocationSize(slot->pakData);
    g_packReadBytes = -1;
}

int32_t PACK_ReadTextures(PackTaskData *pack, PackSlot *slot) {
    int32_t index;
    PakChunkHeader *cursor;
    float start;
    const int32_t count = ((int32_t)(slot->pakData->count));
    if (!count)
        return 1;

    if (!slot->textureIds) {
        index = 0;
        slot->textureIds = ((int32_t *)(HLib_AllocMemBlock(((uint32_t)(count + 1)) * 4U, SHEN_NAME_VALUE(PACK_TEXTURES))));
        if (!slot->textureIds)
            return 1;
        cursor = ((PakChunkHeader *)(((SHEN_BYTE *)(slot->pakData)) + ((uintptr_t)(slot->textureIterator)) + sizeof(PakFileHeader)));
        if (cursor->tag == SHEN_NAME4('D', 'U', 'M', 'Y'))
            cursor = ((PakChunkHeader *)(((SHEN_BYTE *)(cursor)) + cursor->size));
    } else {
        index = slot->textureIndex;
        cursor = slot->textureIterator;
    }
#if defined(SHENMUE_S1_SHC)
    start = (float)*(volatile const uint32_t *)kTimerCounterRegister;
#else
    {
        const float ticks = ((float)(*((volatile const int32_t *)(kTimerCounterRegister))));
        start = ticks < 0.0f ? ticks + 4.2949673e+09f : ticks;
    }
#endif
    if (slot->specialAllocation)
        SetSpriteTextureBank(2);
    while (index < count &&
           (((int32_t)((start - ((float)(*((volatile const uint32_t *)(kTimerCounterRegister))))) / 12.5f)) <= pack->callbackBudget ||
            pack->callbackBudget == -1)) {
        slot->textureIds[index] = LoadTEXN(cursor);
        ++index;
        cursor = ((PakChunkHeader *)(((SHEN_BYTE *)(cursor)) + cursor->size));
    }
    if (slot->specialAllocation)
        ResetSpriteTextureBank();
    slot->textureIndex = ((int16_t)(index));
    slot->textureIterator = cursor;
    if (index >= count) {
        slot->textureIds[count] = -1;
        return 1;
    }
    return 0;
}

int32_t PACK_ReadContents(PackTaskData *pack, PackSlot *slot) {
    PakDirectory *directory;
    int32_t count;
    int32_t index;
    int32_t modelIndex;
    int32_t motionIndex;
    float start;
    directory = ((PakDirectory *)(((SHEN_BYTE *)(slot->pakData)) + slot->pakData->directoryOffset));
    count = directory->entryCount;
    index = slot->chunkIndex;
    if (!count)
        return 1;

    if (slot->pakData->magic != SHEN_NAME4('P', 'A', 'K', 'F')) {
        if (!slot->pakfResults) {
            const uint32_t token = SHEN_NAME_VALUE(PACK_MODELS);
            const uint32_t bytes = slot->pakData->count * 4U;
            int32_t mapCount;
            int32_t entry;
            int32_t motionCount;
            modelIndex = 0;
            slot->pakfResults = ((PackModel **)(slot->specialAllocation ? HLib_AllocMemBlock(bytes, token) : HLib_AllocHeapMemBlock(bytes, token)));
            if (!slot->pakfResults)
                return 1;
            mapCount = 0;
            for (entry = PACK_FindDirectoryEntry(directory, SHEN_NAME4('M', 'A', 'P', 'M')); entry >= 0; entry = PACK_FindDirectoryEntry(directory, 0))
                ++mapCount;
            for (entry = PACK_FindDirectoryEntry(directory, SHEN_NAME4('M', 'A', 'P', 'D')); entry >= 0; entry = PACK_FindDirectoryEntry(directory, 0))
                ++mapCount;
            if (mapCount) {
                int32_t map;
                const int32_t slots = mapCount + 1;
                slot->mapIndices = ((int32_t *)(HLib_AllocHeapMemBlock(((uint32_t)(slots)) * 4U, token)));
                if (!slot->mapIndices)
                    return 1;
                for (map = 0; map < slots; ++map)
                    slot->mapIndices[map] = -1;
            } else {
                slot->mapIndices = nullptr;
            }
            motionCount = 0;
            for (entry = PACK_FindDirectoryEntry(directory, SHEN_NAME4('M', 'O', 'T', 'N')); entry >= 0; entry = PACK_FindDirectoryEntry(directory, 0))
                ++motionCount;
            if (motionCount) {
                slot->motionHeaders = ((int32_t *)(HLib_AllocHeapMemBlock(((uint32_t)(motionCount)) * 4U, token)));
                if (!slot->motionHeaders)
                    return 1;
            } else {
                slot->motionHeaders = nullptr;
            }
            slot->motionIndex = 0;
            motionIndex = 0;
        } else {
            modelIndex = slot->pakfResultIndex;
            motionIndex = slot->motionIndex;
        }
    }
#if defined(SHENMUE_S1_SHC)
    start = (float)*(volatile const uint32_t *)kTimerCounterRegister;
#else
    {
        const float ticks = ((float)(*((volatile const int32_t *)(kTimerCounterRegister))));
        start = ticks < 0.0f ? ticks + 4.2949673e+09f : ticks;
    }
#endif
    for (; index < count; ++index) {
        if (((int32_t)((start - ((float)(*((volatile const uint32_t *)(kTimerCounterRegister))))) / kPackTimerTicksPerMicrosecond)) > pack->callbackBudget &&
            pack->callbackBudget != -1)
            break;
        switch (((PakDirectoryEntry *)(((SHEN_BYTE *)(directory)) + directory->entriesOffset))[index].tag) {
        case SHEN_NAME_VALUE(PACK_FILE_BIN):
        case SHEN_NAME4('A', 'U', 'T', 'H'):
            break;
        case SHEN_NAME4('M', 'O', 'T', 'N'): {
            const int32_t motion =
                MOTN_ReadMOTNHeader(((SHEN_BYTE *)(directory)) + ((PakDirectoryEntry *)(((SHEN_BYTE *)(directory)) + directory->entriesOffset))[index].dataOffset);
            slot->motionHeaders[motionIndex++] = motion;
            break;
        }
        case SHEN_NAME4('C', 'O', 'L', 'I'):
            if (!slot->collisionData) {
                void *const data = ((SHEN_BYTE *)(directory)) + ((PakDirectoryEntry *)(((SHEN_BYTE *)(directory)) + directory->entriesOffset))[index].dataOffset;
                COLS_Free();
                COLS_Process(data);
                slot->collisionData = data;
            }
            break;
        case SHEN_NAME4('D', 'Y', 'N', 'M'):
            if (!slot->dynamicMapData)
                slot->dynamicMapData = ((SHEN_BYTE *)(directory)) + ((PakDirectoryEntry *)(((SHEN_BYTE *)(directory)) + directory->entriesOffset))[index].dataOffset;
            break;
        case SHEN_NAME4('C', 'H', 'R', 'M'):
            strncpy(g_packDirectoryName, ((PakDirectoryEntry *)(((SHEN_BYTE *)(directory)) + directory->entriesOffset))[index].name, 8);
            slot->pakfResults[modelIndex++] = PACK_ReadCharacterModel(
                ((PakChunkHeader *)(((SHEN_BYTE *)(directory)) + ((PakDirectoryEntry *)(((SHEN_BYTE *)(directory)) + directory->entriesOffset))[index].dataOffset)),
                g_packDirectoryName, slot);
            break;
        case SHEN_NAME4('M', 'A', 'P', 'M'):
            slot->pakfResults[modelIndex++] = PACK_ReadMapModel(
                slot, ((PakChunkHeader *)(((SHEN_BYTE *)(directory)) + ((PakDirectoryEntry *)(((SHEN_BYTE *)(directory)) + directory->entriesOffset))[index].dataOffset)), 1);
            break;
        case SHEN_NAME4('M', 'A', 'P', 'D'):
            slot->pakfResults[modelIndex++] = PACK_ReadMapModel(
                slot, ((PakChunkHeader *)(((SHEN_BYTE *)(directory)) + ((PakDirectoryEntry *)(((SHEN_BYTE *)(directory)) + directory->entriesOffset))[index].dataOffset)), 0);
            break;
        case SHEN_NAME4('C', 'H', 'R', 'T'):
            if (!slot->hasChrt) {
                pack->chrtData = ((SHEN_BYTE *)(directory)) + ((PakDirectoryEntry *)(((SHEN_BYTE *)(directory)) + directory->entriesOffset))[index].dataOffset;
                pack->chrtSize = ((PakDirectoryEntry *)(((SHEN_BYTE *)(directory)) + directory->entriesOffset))[index].auxiliary;
                slot->hasChrt = 1;
            }
            break;
        case SHEN_NAME4('S', 'C', 'R', 'L'):
            strncpy(g_packDirectoryName, ((PakDirectoryEntry *)(((SHEN_BYTE *)(directory)) + directory->entriesOffset))[index].name, 8);
            LoadSCRL(((SHEN_BYTE *)(directory)) + ((PakDirectoryEntry *)(((SHEN_BYTE *)(directory)) + directory->entriesOffset))[index].dataOffset,
                     g_packDirectoryName);
            break;
        case SHEN_NAME4('S', 'C', 'R', '0'):
            strncpy(g_packDirectoryName, ((PakDirectoryEntry *)(((SHEN_BYTE *)(directory)) + directory->entriesOffset))[index].name, 8);
            LoadSCR(((SHEN_BYTE *)(directory)) + ((PakDirectoryEntry *)(((SHEN_BYTE *)(directory)) + directory->entriesOffset))[index].dataOffset,
                    g_packDirectoryName, 0);
            break;
        case SHEN_NAME4('S', 'C', 'R', '1'):
            strncpy(g_packDirectoryName, ((PakDirectoryEntry *)(((SHEN_BYTE *)(directory)) + directory->entriesOffset))[index].name, 8);
            LoadSCR(((SHEN_BYTE *)(directory)) + ((PakDirectoryEntry *)(((SHEN_BYTE *)(directory)) + directory->entriesOffset))[index].dataOffset,
                    g_packDirectoryName, 1);
            break;
        }
    }
    if (slot->pakData->magic == SHEN_NAME4('P', 'A', 'K', 'S')) {
        slot->pakfResultIndex = ((int16_t)(modelIndex));
        slot->motionIndex = ((int16_t)(motionIndex));
    }
    if (index >= count) {
        if (slot->pakData->magic == SHEN_NAME4('P', 'A', 'K', 'F'))
            slot->chunkIndex = 0;
        return 1;
    }
    slot->chunkIndex = ((int16_t)(index));
    return 0;
}

void PACK_ReleaseTextures(PackSlot *slot) {
    int32_t count;
    const int32_t *texture = slot->textureIds;
    for (count = slot->textureIndex; count != 0; --count)
        ReleaseSpriteTexture(*texture++);
    if (slot->textureIds) {
        HLib_FreeTaskDataDefault(((TaskData *)(slot->textureIds)));
        slot->textureIds = nullptr;
    }
}

void PACK_ReleaseContents(PackSlot *slot) {
    int32_t index;
    int32_t count;
    int32_t modelIndex;
    int32_t motionIndex;
    const PakDirectory *const directory = ((const PakDirectory *)(((const SHEN_BYTE *)(slot->pakData)) + slot->pakData->directoryOffset));
    count = directory->entryCount;
    modelIndex = 0;
    motionIndex = 0;
    for (index = 0; index < count; ++index) {
        switch (((const PakDirectoryEntry *)(((const SHEN_BYTE *)(directory)) + directory->entriesOffset))[index].tag) {
        case SHEN_NAME_VALUE(PACK_FILE_BIN):
        case SHEN_NAME4('S', 'C', 'R', '0'):
        case SHEN_NAME4('S', 'C', 'R', '1'):
        case SHEN_NAME4('A', 'U', 'T', 'H'):
        case SHEN_NAME4('S', 'C', 'R', 'L'):
        case SHEN_NAME4('D', 'Y', 'N', 'M'):
        case SHEN_NAME4('C', 'H', 'R', 'T'):
            break;
        case SHEN_NAME4('C', 'O', 'L', 'I'):
            COLS_Free();
            break;
        case SHEN_NAME4('M', 'O', 'T', 'N'):
            AllocateUNFO_2(slot->motionHeaders[motionIndex++]);
            break;
        case SHEN_NAME4('C', 'H', 'R', 'M'):
            HLib_FreeTaskDataDefault(((TaskData *)(slot->pakfResults[modelIndex++])));
            break;
        case SHEN_NAME4('M', 'A', 'P', 'D'):
        case SHEN_NAME4('M', 'A', 'P', 'M'):
            PACK_FreeMapModel(slot->pakfResults[modelIndex++]);
            break;
        }
    }
    if (slot->hasChrt)
        PACK_ReleaseSlotCharacters(slot);
}

void PACK_FreeBuffers(PackSlot *slot) {
    if (slot->pakfResults) {
        HLib_FreeTaskDataDefault(((TaskData *)(slot->pakfResults)));
        slot->pakfResults = nullptr;
    }
    if (slot->mapIndices) {
        HLib_FreeTaskDataDefault(((TaskData *)(slot->mapIndices)));
        slot->mapIndices = nullptr;
    }
    if (slot->motionHeaders) {
        HLib_FreeTaskDataDefault(((TaskData *)(slot->motionHeaders)));
        slot->motionHeaders = nullptr;
    }
    HLib_FreeTaskDataDefault(((TaskData *)(slot->pakData)));
    slot->pakData = nullptr;
    slot->tag = 0;
}

PackModel *PACK_ReadCharacterModel(PakChunkHeader *chunk, const char *name, PackSlot *slot) {
    PackModel *const model = PAKF_Mallocs(chunk, slot->textureIds, 0);
    if (slot->specialAllocation)
        HLib_KeepMemBlockOnReset(model);
    PAKF_SetModelName(model, name);
    return model;
}

PackModel *PACK_ReadMapModel(PackSlot *slot, PakChunkHeader *chunk, int32_t staticScene) {
    int32_t map;
    int32_t index;
    PackModel *const model = PAKF_Mallocs(chunk, slot->textureIds, 0);
    if (slot->specialAllocation)
        HLib_KeepMemBlockOnReset(model);
    map = DYNM_AllocateMapSlot();
    DYNM_SetMapModel(map, model);
    if (!staticScene)
        DYNM_SetRenderEnabled(0, map);
    for (index = 0; index < 32; ++index) {
        if (slot->mapIndices[index] == -1) {
            slot->mapIndices[index] = map;
            break;
        }
    }
    return model;
}

void PACK_ParseCharacterCache(void *data, shen_name token) {
    uint32_t previousCacheMode;
    PackTaskData *pack;
    if (g_packTaskData)
        pack = g_packTaskData;
    else
        pack = ((PackTaskData *)(HLib_GetTaskDataForTask(g_packTask)));
#if defined(SHENMUE_S1_SHC)
    previousCacheMode = PACK_IsCacheEnabled();
    PACK_SetCacheEnabled(1);
#else
    previousCacheMode = pack->usePackCache;
    pack->usePackCache = 1;
#endif
    pack->chidParseGuard = 1;
    CHRT_Parse(data, g_entryPoint, token);
    pack->chidParseGuard = 0;
#if defined(SHENMUE_S1_SHC)
    PACK_SetCacheEnabled(previousCacheMode);
#else
    pack->usePackCache = previousCacheMode;
#endif
}

void PACK_FreeMapModel(PackModel *model) {
    DYNM_ReleaseMapSlot(DYNM_FindMapSlot(model));
    HLib_FreeTaskDataDefault(((TaskData *)(model)));
}

void PACK_ReleaseSlotCharacters(PackSlot *slot) {
    uint32_t name;
    PackTaskData *pack;
    PackSlot *previousReader;
    if (g_packTaskData)
        pack = g_packTaskData;
    else
        pack = ((PackTaskData *)(HLib_GetTaskDataForTask(g_packTask)));
    name = SHEN_NAME4('P', 'A', 'K', ((char)(PACK_GetSlotIndex(slot) + 'a')));
    previousReader = pack->activeReader;
    pack->activeReader = slot;
    pack->chidParseGuard = 1;
    CHAR_RetireGroup(name, 1);
    MapControlInternal();
    MDLM_UnloadPackImages(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->modelLoaderTask, slot);
    pack->chidParseGuard = 0;
    pack->activeReader = previousReader;
}

void PACK_ResetOwner(PackOwner *owner) {
    if (((uintptr_t)owner) >= ((uintptr_t)&g_packOwners[0]) && ((uintptr_t)owner) <= ((uintptr_t)&g_packOwners[3])) {
        owner->adfsWrapper = nullptr;
        owner->directory[0] = 0;
        owner->filename[0] = 0;
        owner->referenceCount = 0;
    }
}

#if defined(SHENMUE_S1_SHC)
PackSlot *PACK_AllocateSlot(const char *name, PackOwner *owner, int32_t pkfIndex, int32_t pksIndex) {
    PackSlot *slot = nullptr;
    int32_t i;
    for (i = 0; i < 32; ++i) {
        if (!g_packSlots[i].tag) {
            slot = &g_packSlots[i];
            break;
        }
    }
#else
PackSlot *PACK_AllocateSlot(const char *name, PackOwner *owner, int16_t pkfIndex, int16_t pksIndex) {
    PackSlot *slot = nullptr;
    {
        PackSlot *candidate;
        for (candidate = &g_packSlots[0]; candidate != &g_packSlots[0] + sizeof(g_packSlots) / sizeof(g_packSlots[0]); ++candidate) {
            if (!(*candidate).tag) {
                slot = &(*candidate);
                break;
            }
        }
    }
#endif
    if (!slot)
        return nullptr;
    memset(slot, 0, sizeof(*slot));
    slot->tag = SHEN_NAME4('H', 'P', 'M', PACK_GetSlotIndex(slot) + 'a');
    strcpy(slot->name, name);
    slot->ownerOrHumans = owner;
    slot->pkfInnerIndex = pkfIndex;
    slot->pksInnerIndex = pksIndex;
    return slot;
}

int32_t PACK_GetSlotIndex(PackSlot *slot) {
    int32_t index;
    for (index = 0; index < 32; ++index) {
        if (&g_packSlots[index] == slot)
            return index;
    }
    return -1;
}

void PACK_Callback(TaskData *parameter) {
    PackSlot *slot;
#if defined(SHENMUE_S1_SHC)
    PackTaskData *pack = (PackTaskData *)parameter;
    if (!pack) {
        PackTaskData *fallback = g_packTaskData;
        if (!fallback)
            return;
        pack = fallback;
    }
#else
    PackTaskData *pack = parameter ? (PackTaskData *)parameter : g_packTaskData;
    if (!pack)
        return;
#endif
    if (!pack->loadingSlot && !pack->pendingPakf && !pack->activeReader) {
        HLib_DelayTask(g_packTask, 0);
        return;
    }
    if (pack->loadingSlot) {
        int32_t complete;
        slot = pack->loadingSlot;
        complete = 0;
        if (slot->asyncCachedRead) {
            const int32_t stat = ADXF_GetStat(((ADXF)(slot->asyncFile)));
            switch (stat) {
            case ADXF_STAT_READING:
                break;
            case ADXF_STAT_READEND:
                g_packReadBytes = ADXF_GetNumReadSct(((ADXF)(slot->asyncFile))) << 11;
                complete = 1;
                break;
            case ADXF_STAT_STOP:
            case ADXF_STAT_ERROR:
            default: {
                PackSlot *const loading = pack->loadingSlot;
                PackOwner *const owner = loading->ownerOrHumans;
                if (loading->asyncFile) {
                    PACK_CloseRead(pack, loading, 1);
                    loading->asyncFile = nullptr;
                }
                if (owner) {
                    if (owner->adfsWrapper) {
                        FreeADFS(owner->adfsWrapper);
                        owner->adfsWrapper = nullptr;
                    }
                    if (!strlen(owner->directory) || !strlen(owner->filename) || strlen(owner->filename) >= 16 || pack->adfsRetryCount++ >= 120) {
                        pack->loadingSlot = nullptr;
                        PACK_FreeOwnerADFSData(owner);
                        PACK_FreeBuffers(loading);
                    } else {
                        owner->adfsWrapper = ReadADFS_Wrapper(owner->directory, owner->filename, 1000);
                        if (!owner->adfsWrapper)
                            pack->loadingSlot = nullptr;
                        else
                            PACK_OpenAfsRead(pack, loading, loading->paksPhase ? loading->pksInnerIndex : loading->pkfInnerIndex);
                    }
                } else {
                    pack->loadingSlot = nullptr;
                    PACK_FreeBuffers(loading);
                }
#if defined(SHENMUE_S1_SHC)
                if (!pack->loadingSlot)
                    FileLoader_CheckDriveStatus();
#else
                if (!pack->loadingSlot && gdFsGetDrvStat() == 6)
                    syBtExit();
#endif
                break;
            }
            }
        } else if (IsDiscReadComplete(((FileState *)(slot->asyncFile)))) {
            g_packReadBytes = ((int32_t)(GetDiscFileReadBytes(((FileState *)(slot->asyncFile)))));
            complete = 1;
        }
        if (complete) {
            slot = pack->loadingSlot;
            pack->loadingSlot = nullptr;
            if (slot->gzip) {
                PakFileHeader *output;
                void *window;
                void *work;
                uint32_t size;
                shen_name token;
                PakFileHeader *const compressed = slot->pakData;

#if defined(SHENMUE_S1_SHC)
                size = GetGzipUnpackedSize((const SHEN_BYTE *)compressed, slot->pakSize);
#else
                memcpy(&size, ((const SHEN_BYTE *)(compressed)) + slot->pakSize - 4, sizeof(size));
#endif
                token = SHEN_NAME4('P', 'A', 'K', ((char)(PACK_GetSlotIndex(slot) + 'a')));
                output = ((PakFileHeader *)(HLib_AllocHeapMemBlock(size, SHEN_NAME_VALUE(token))));
                window = HLib_AllocMemBlock(0x3000, 0);
                work = HLib_AllocMemBlock(0x1000, 0);
                if (!output || !window || !work) {
                    PACK_LoadFile(slot);
                    return;
                }
                GZIP_DECOMPRESS(compressed, output, ((intptr_t)(window)), ((intptr_t)(work)) + 0x1000, size, slot->pakSize);
                HLib_FreeTaskDataDefault(((TaskData *)(work)));
                HLib_FreeTaskDataDefault(((TaskData *)(window)));
                HLib_FreeTaskDataDefault(((TaskData *)(compressed)));
                slot->pakData = output;
            }
            g_packReadData = slot->pakData;
            g_packReadAllocationSize = HLib_GetAllocationSize(slot->pakData);
            g_packReadHeaderWord = slot->pakData->field_08;
            switch (slot->pakData->magic) {
            case SHEN_NAME4('P', 'A', 'K', 'F'):
                pack->pendingPakf = slot;
                break;
            case SHEN_NAME4('P', 'A', 'K', 'S'):
                pack->activeReader = slot;
                break;
            }
        }
    }
    if (pack->pendingPakf) {
        slot = pack->pendingPakf;
        if (PACK_ReadTextures(pack, slot)) {
            pack->pendingPakf = nullptr;
            pack->activeReader = slot;
        }
    }
    if (!pack->activeReader)
        return;
    slot = pack->activeReader;
    if (!PACK_ReadContents(pack, slot))
        return;
    switch (slot->pakData->magic) {
    case SHEN_NAME4('P', 'A', 'K', 'F'): {
        void *scratch;
        uint32_t bytes;
        slot->paksPhase = 1;
        if (pack->chrtData) {
            bytes = (pack->chrtSize + 31U) & ~31U;
            scratch = HLib_AllocMemBlock(bytes, SHEN_NAME4('P', 'A', 'K', 'S'));
            if (!scratch) {
                pack->activeReader = nullptr;
                pack->loadingSlot = nullptr;
                return;
            }
            memcpy(scratch, pack->chrtData, bytes);
        }
        PACK_CloseRead(pack, slot, 1);
        if (pack->chrtData) {
            pack->chrtData = HLib_AllocHeapMemBlock(bytes, SHEN_NAME_VALUE(PACK_CHARACTER_CACHE));
            if (!pack->chrtData) {
                pack->activeReader = nullptr;
                pack->loadingSlot = nullptr;
                return;
            }
            memcpy(pack->chrtData, scratch, bytes);
            HLib_FreeTaskDataDefault(((TaskData *)(scratch)));
        }
        if (slot->textureIds && !slot->specialAllocation) {
            const uint32_t size = (HLib_GetAllocationSize(slot->textureIds) + 31U) & ~31U;
            void *const textures = HLib_AllocHeapMemBlock(size, SHEN_NAME_VALUE(PACK_TEXTURES));
            memcpy(textures, slot->textureIds, size);
            HLib_FreeTaskDataDefault(((TaskData *)(slot->textureIds)));
            slot->textureIds = ((int32_t *)(textures));
        }
        if (!(pack->flags & PackDataSkipPksFollowup)) {
            if (slot->asyncCachedRead)
                PACK_OpenAfsRead(pack, slot, slot->pksInnerIndex);
            else
                PACK_OpenLooseRead(pack, slot, pack->rootDirectory, PACK_MakeFilename(slot->name, "PKS"));
            pack->loadingSlot = slot;
        }
        break;
    }
    case SHEN_NAME4('P', 'A', 'K', 'S'):
        PACK_CloseRead(pack, slot, 0);
        if (pack->chrtData) {
            const shen_name token = SHEN_NAME4('P', 'A', 'K', ((char)(PACK_GetSlotIndex(slot) + 'a')));
            PACK_ParseCharacterCache(pack->chrtData, token);
            HLib_FreeTaskDataDefault(((TaskData *)(pack->chrtData)));
            pack->chrtData = nullptr;
        }
        if (slot->specialAllocation) {
            if (slot->pakData)
                HLib_KeepMemBlockOnReset(slot->pakData);
            if (slot->textureIds)
                HLib_KeepMemBlockOnReset(slot->textureIds);
        }
        pack->readyPack = slot;
        break;
    }
    pack->activeReader = nullptr;
}

PackSlot *PACK_LoadLoosePackage(const char *directory, const char *name) {
    PackSlot *slot;
    size_t length;
    const char *filename;
    PackTaskData *pack;
    if (g_packTaskData)
        pack = g_packTaskData;
    else
        pack = ((PackTaskData *)(HLib_GetTaskDataForTask(g_packTask)));
    if (pack->loadingSlot || pack->pendingPakf || pack->activeReader)
        return nullptr;
    {
        PackSlot *slot;
        for (slot = &g_packSlots[0]; slot != &g_packSlots[0] + sizeof(g_packSlots) / sizeof(g_packSlots[0]); ++slot) {
            if ((*slot).tag && !SIMM_CompareNames(name, (*slot).name))
                return &(*slot);
        }
    }
    slot = PACK_AllocateSlot(name, nullptr, 0, 0);
    if (!slot)
        return nullptr;
    pack->loadingSlot = slot;
    strcpy(pack->rootDirectory, directory);
    length = strlen(pack->rootDirectory);
    if (length > 1 && pack->rootDirectory[length - 1] == '/')
        pack->rootDirectory[length - 1] = 0;

    if (!(pack->flags & PackDataLoadPksDirect)) {
        filename = PACK_MakeFilename(name, "PKF");
    } else {
        slot->paksPhase = 1;
        filename = PACK_MakeFilename(name, "PKS");
    }
    PACK_OpenLooseRead(pack, slot, pack->rootDirectory, filename);
    HLib_ResumeTask(g_packTask);
    return slot;
}

void PACK_Init(queue, transientStorage)
int16_t queue;
int32_t transientStorage;
{
    int32_t index;
    PackTaskData *pack;
    if (transientStorage) {
        g_packTask = HLib_EnqueueTaskWithParameter(PACK_Callback, queue, 2, 0);
        pack = ((PackTaskData *)(AllocateSceneTransient(sizeof(PackTaskData))));
        g_packTaskData = pack;
    } else {
        g_packTask = HLib_EnqueueTaskWithParameter(PACK_Callback, queue, 2, sizeof(PackTaskData));
        pack = ((PackTaskData *)(HLib_GetTaskDataForTask(g_packTask)));
        g_packTaskData = nullptr;
    }
    pack->tag = SHEN_NAME_VALUE(TASK_PACK);
    pack->chidParseGuard = 0;
    pack->usePackCache = 0;
    pack->rootDirectory[0] = 0;
    pack->chrtData = nullptr;
    pack->chrtSize = 0;
    pack->readyPack = nullptr;
    pack->loadingSlot = nullptr;
    pack->pendingPakf = nullptr;
    pack->activeReader = nullptr;
    pack->flags = 0;
    pack->callbackBudget = 3000;
    pack->adfsRetryCount = 0;
    for (index = 0; index < 32; ++index)
        memset(&g_packSlots[index], 0, sizeof(g_packSlots[index]));
    for (index = 0; index < 4; ++index)
        PACK_ResetOwner(&g_packOwners[index]);
    HLib_DelayTask(g_packTask, 0);
    memset(g_packReadName, 0, sizeof(g_packReadName));
    g_packReadSourceSize = -1;
    g_packReadHeaderWord = 0xffffffffU;
    g_packReadData = nullptr;
    g_packReadAllocationSize = 0xffffffffU;
    g_packReadBytes = -1;
}

void PACK_Shutdown() {
    int32_t slotIndex;
    int32_t ownerIndex;
    if (!g_packTask)
        return;
    PACK_Drain();
    for (slotIndex = 0; slotIndex < 32; ++slotIndex) {
        if (g_packSlots[slotIndex].tag && !(g_packSlots[slotIndex].specialAllocation))
            PACK_LoadFile(&g_packSlots[slotIndex]);
    }
    for (ownerIndex = 0; ownerIndex < 4; ++ownerIndex) {
        PackOwner *const owner = &g_packOwners[ownerIndex];
        if (owner->adfsWrapper)
            while (PACK_FreeOwnerADFSData(owner))
                ;
    }
    HLib_DestroyTask(g_packTask);
    g_packTask = nullptr;
    if (g_packTaskData)
        ReleaseSceneTransient(g_packTaskData);
}

PackSlot *PACK_QueueLoosePackage(const char *directory, const char *name) {
    PackTaskData *pack;
    if (g_packTaskData)
        pack = g_packTaskData;
    else
        pack = ((PackTaskData *)(HLib_GetTaskDataForTask(g_packTask)));
    pack->flags = 0;
    return PACK_LoadLoosePackage(directory, name);
}

PackSlot *PACK_QueueFile(const char *directory, const char *name, uint32_t flags) {
    PackSlot *slot;
    PackTaskData *pack;
    if (g_packTaskData)
        pack = g_packTaskData;
    else
        pack = ((PackTaskData *)(HLib_GetTaskDataForTask(g_packTask)));
    pack->flags = 0;
    if (flags & PackDataSkipPksFollowup)
        pack->flags = PackDataSkipPksFollowup;
    else if (flags & PackDataLoadPksDirect)
        pack->flags = PackDataLoadPksDirect;
    slot = PACK_LoadLoosePackage(directory, name);
    if (flags & 1U)
        slot->specialAllocation = 1;
    return slot;
}

void PACK_LoadFile(PackSlot *slot) {
    PackTaskData *pack;
    if (!PACK_IsValidSlot(slot))
        return;
    if (g_packTaskData)
        pack = g_packTaskData;
    else
        pack = ((PackTaskData *)(HLib_GetTaskDataForTask(g_packTask)));
    PACK_ReleaseTextures(slot);
    PACK_ReleaseContents(slot);
    PACK_FreeBuffers(slot);
    if (slot == pack->readyPack)
        pack->readyPack = nullptr;
}

void PACK_Drain() {
    PackTaskData *pack;
    if (g_packTaskData)
        pack = g_packTaskData;
    else
        pack = ((PackTaskData *)(HLib_GetTaskDataForTask(g_packTask)));
    while (pack->loadingSlot || pack->pendingPakf || pack->activeReader) {
        ExecuteAudioMiddleware();
        ProcessDiscFileReads();
        PACK_Callback(((TaskData *)(pack)));
    }
}

int32_t PACK_CancelLoadingRead() {
    PackSlot *slot;
    PackTaskData *pack;
    if (g_packTaskData)
        pack = g_packTaskData;
    else
        pack = ((PackTaskData *)(HLib_GetTaskDataForTask(g_packTask)));
    if (!pack->loadingSlot || (pack->activeReader && pack->activeReader->pakData->magic == SHEN_NAME4('P', 'A', 'K', 'S')))
        return 0;
    slot = pack->loadingSlot;
    PACK_CloseRead(pack, slot, 0);
    PACK_FreeBuffers(slot);
    pack->loadingSlot = nullptr;
    return 1;
}

PackSlot *PACK_LoadHumanByIndex(PackOwner *owner, uint32_t pkfEntryIndex, uint32_t pksEntryIndex) {
    int32_t slotIndex;
    PackSlot *slot;
    PackTaskData *pack;
    char name[24];
    if ((uintptr_t)owner < (uintptr_t)&g_packOwners[0] || (uintptr_t)owner > (uintptr_t)&g_packOwners[3] || !owner->adfsWrapper)
        return nullptr;
    if (g_packTaskData)
        pack = g_packTaskData;
    else
        pack = ((PackTaskData *)(HLib_GetTaskDataForTask(g_packTask)));
    if (pack->loadingSlot || pack->pendingPakf || pack->activeReader)
        return nullptr;

    for (slotIndex = 0; slotIndex < 32; ++slotIndex) {
        if (g_packSlots[slotIndex].tag && !SIMM_CompareNames(name, g_packSlots[slotIndex].name))
            return &g_packSlots[slotIndex];
    }
    sprintf(name, "%s#%03d#%03d", owner->filename, ((int)(pkfEntryIndex)), ((int)(pksEntryIndex)));
    slot = PACK_AllocateSlot(name, owner, ((int16_t)(pkfEntryIndex)), ((int16_t)(pksEntryIndex)));
    if (!slot)
        return nullptr;
    pack->loadingSlot = slot;
    PACK_OpenAfsRead(pack, slot, ((int32_t)(pkfEntryIndex)));
    HLib_ResumeTask(g_packTask);
    return slot;
}

PackOwner *PACK_ReadAFS(const char *directory, const char *filename) {
    int32_t index;
    PackOwner *owner;
    for (index = 0; index < 4; ++index) {
        if (g_packOwners[index].adfsWrapper && !PACK_CompareNamePrefix(g_packOwners[index].directory, directory) &&
            !PACK_CompareNamePrefix(g_packOwners[index].filename, filename))
            break;
    }
    if (index < 4) {
        ++g_packOwners[index].referenceCount;
        return &g_packOwners[index];
    }
    for (index = 0; index < 4; ++index) {
        if (!g_packOwners[index].adfsWrapper)
            break;
    }
    if (index >= 4)
        return nullptr;
    owner = &g_packOwners[index];
    if (!(owner->adfsWrapper = ReadADFS_Wrapper(((char *)(directory)), filename, 1000)))
        return nullptr;
    strcpy(g_packOwners[index].directory, directory);
    strcpy(g_packOwners[index].filename, filename);
    g_packOwners[index].referenceCount = 1;
    return &g_packOwners[index];
}

int32_t PACK_FreeOwnerADFSData(void *data) {
    int32_t index;
    PackOwner *const owner = ((PackOwner *)(data));
    if (owner < &g_packOwners[0] || owner > &g_packOwners[3])
        return 0;
    for (index = 0; index < 4; ++index) {
        if (&g_packOwners[index] == owner)
            break;
    }
    if (!owner->adfsWrapper)
        return 0;
    if (--owner->referenceCount <= 0)
        FreeADFS(owner->adfsWrapper);
    PACK_ResetOwner(owner);
    return owner->referenceCount;
}

bool PACK_IsValidSlot(PackSlot *slot) {
    PackTaskData *pack;
    if (slot < &g_packSlots[0] || slot > &g_packSlots[31])
        return false;
    if (slot->tag != SHEN_NAME4('H', 'P', 'M', PACK_GetSlotIndex(slot) + 'a'))
        return false;
    if (!slot)
        return false;
    if (g_packTaskData)
        pack = g_packTaskData;
    else
        pack = ((PackTaskData *)(HLib_GetTaskDataForTask(g_packTask)));
    {
        int16_t index;
        for (index = 0; index < 32; ++index) {
            if (&g_packSlots[index] == slot && slot->tag && slot != pack->loadingSlot && slot != pack->pendingPakf && slot != pack->activeReader)
                return true;
        }
    }
    return false;
}

PackSlot *PACK_FindSlotByName(const char *name) {
    size_t slotIndex;
    PackSlot *slot;
    if (!g_packTaskData)
        HLib_GetTaskDataForTask(g_packTask);
    for (slotIndex = 0; slotIndex < sizeof(g_packSlots) / sizeof((g_packSlots)[0]); ++slotIndex) {
        slot = &(g_packSlots)[slotIndex];
        if (slot->tag && !PACK_CompareNamePrefix(slot->name, name))
            return slot;
    }
    return nullptr;
}

PackSlot *PACK_FindAfsEntrySlot(PackOwner *owner, int32_t pkfEntryIndex, int32_t pksEntryIndex) {
    int32_t index;
    char name[24];
    if (owner < &g_packOwners[0] || owner > &g_packOwners[3])
        return nullptr;
    if (!g_packTaskData)
        HLib_GetTaskDataForTask(g_packTask);
    sprintf(name, "%s#%03d#%03d", owner->filename, ((int)(pkfEntryIndex)), ((int)(pksEntryIndex)));
    for (index = 0; index < 32; ++index) {
        if (g_packSlots[(int16_t)index].tag && !PACK_CompareNamePrefix(g_packSlots[(int16_t)index].name, name))
            return &g_packSlots[(int16_t)index];
    }
    return nullptr;
}

const char *PACK_GetSlotName(PackSlot *slot) {
    if (slot >= &g_packSlots[0] && slot <= &g_packSlots[31] && slot->tag == SHEN_NAME4('H', 'P', 'M', PACK_GetSlotIndex(slot) + 'a') && slot->pakData) {
        if (!g_packTaskData)
            HLib_GetTaskDataForTask(g_packTask);
        if (PACK_IsValidSlot(slot)) {
            int32_t index;
            for (index = 0; index < 32; ++index) {
                if (&g_packSlots[(int16_t)index] == slot)
                    return g_packSlots[(int16_t)index].name;
            }
        }
    }
    return nullptr;
}

void *LoadFileIntoHeapMem(PackSlot *slot, const char *filename, uint32_t tag) {
    PakDirectory *directory;
    uint32_t expectedTag;
    int32_t index;
    const PakDirectoryEntry *entry;
    const uintptr_t address = ((uintptr_t)(slot));
    if (address < ((uintptr_t)(&g_packSlots[0])) || address > ((uintptr_t)(&g_packSlots[31])))
        return nullptr;
    expectedTag = SHEN_NAME4('H', 'P', 'M', PACK_GetSlotIndex(slot) + 'a');
    if (slot->tag != expectedTag || !slot->pakData)
        return nullptr;
    directory = ((PakDirectory *)(((SHEN_BYTE *)(slot->pakData)) + slot->pakData->directoryOffset));
    index = PACK_FindNamedEntry(directory, filename);
    if (index == -1)
        return nullptr;
    entry = &(((const PakDirectoryEntry *)(((const SHEN_BYTE *)(directory)) + directory->entriesOffset))[index]);
    if (entry->tag != tag && tag != SHEN_NAME_VALUE(PACK_FILE_ALL))
        return nullptr;
    return ((SHEN_BYTE *)(directory)) + entry->dataOffset;
}

uint32_t PACK_FindFileSize(PackSlot *slot, const char *filename, uint32_t tag) {
    PakDirectory *directory;
    uint32_t expectedTag;
    int32_t index;
    const PakDirectoryEntry *entry;
    const uintptr_t address = ((uintptr_t)(slot));
    if (address < ((uintptr_t)(&g_packSlots[0])) || address > ((uintptr_t)(&g_packSlots[31])))
        return 0;
    expectedTag = SHEN_NAME4('H', 'P', 'M', PACK_GetSlotIndex(slot) + 'a');
    if (slot->tag != expectedTag || !slot->pakData)
        return 0;
    directory = ((PakDirectory *)(((SHEN_BYTE *)(slot->pakData)) + slot->pakData->directoryOffset));
    index = PACK_FindNamedEntry(directory, filename);
    if (index < 0)
        return 0;
    entry = &(((const PakDirectoryEntry *)(((const SHEN_BYTE *)(directory)) + directory->entriesOffset))[index]);
    return entry->tag == tag || tag == SHEN_NAME_VALUE(PACK_FILE_ALL) ? entry->auxiliary : 0;
}

bool PACK_CopyDirectoryName(PackSlot *slot, uint32_t tag, char *output) {
    int32_t index;
    if (!(slot >= &g_packSlots[0] && slot <= &g_packSlots[31] && slot->tag == SHEN_NAME4('H', 'P', 'M', PACK_GetSlotIndex(slot) + 'a')) || !slot->pakData)
        return false;
    {
    PakDirectory *const directory = ((PakDirectory *)(((SHEN_BYTE *)(slot->pakData)) + slot->pakData->directoryOffset));
    index = PACK_FindDirectoryEntry(directory, tag);
    if (index == -1)
        return false;
    {
    const PakDirectoryEntry *const entries = ((const PakDirectoryEntry *)(((const SHEN_BYTE *)(directory)) + directory->entriesOffset));
    strncpy(g_packDirectoryName, entries[index].name, 8);
    strcpy(output, g_packDirectoryName);
    return true;
}
}
}

void *PACK_GetCollisionData(PackSlot *slot) {
    if (!PACK_IsValidSlot(slot)) {
        return (void *)0x0;
    }
    return slot->collisionData;
}

PackModel *PACK_FindCharacterModel(PackSlot *slot, const char *filename) {
    int32_t index;
    const PakDirectoryEntry *entry;
    int32_t model;
    if (!(slot >= &g_packSlots[0] && slot <= &g_packSlots[31] && slot->tag == SHEN_NAME4('H', 'P', 'M', PACK_GetSlotIndex(slot) + 'a')) || !slot->pakData)
        return nullptr;
    if (!PACK_IsValidSlot(slot) && PACK_GetActiveReader() != slot)
        return nullptr;
    {
    PakDirectory *const directory = ((PakDirectory *)(((SHEN_BYTE *)(slot->pakData)) + slot->pakData->directoryOffset));
    index = PACK_FindNamedEntry(directory, filename);
    if (index == -1)
        return nullptr;
    entry = &(((const PakDirectoryEntry *)(((const SHEN_BYTE *)(directory)) + directory->entriesOffset))[index]);
    if (entry->tag != SHEN_NAME4('C', 'H', 'R', 'M') && entry->tag != SHEN_NAME4('M', 'A', 'P', 'M') && entry->tag != SHEN_NAME4('M', 'A', 'P', 'D'))
        return nullptr;
    {
    const PakChunkHeader *const chunk = ((const PakChunkHeader *)(((const SHEN_BYTE *)(directory)) + entry->dataOffset));
    for (model = 0; slot->pakfResults && model < slot->pakfResultIndex; ++model) {
        if (slot->pakfResults[model]->pakf == chunk)
            return slot->pakfResults[model];
    }
    return nullptr;
}
}
}

PackSlot *PACK_FindOwnerForAddress(const void *data) {
    size_t slotIndex;
    PackSlot *slot;
    if (!g_packTaskData)
        HLib_GetTaskDataForTask(g_packTask);
    for (slotIndex = 0; slotIndex < sizeof(g_packSlots) / sizeof((g_packSlots)[0]); ++slotIndex) {
        slot = &(g_packSlots)[slotIndex];
        if (slot->tag && slot != PACK_GetLoadingSlot()) {
            int32_t index;
            const PakDirectory *const directory = ((const PakDirectory *)(((const SHEN_BYTE *)(slot->pakData)) + slot->pakData->directoryOffset));
            const PakDirectoryEntry *const entries = ((const PakDirectoryEntry *)(((const SHEN_BYTE *)(directory)) + directory->entriesOffset));
            for (index = 0; index < directory->entryCount; ++index) {
                if (data == ((const SHEN_BYTE *)(directory)) + entries[index].dataOffset)
                    return slot;
            }
        }
    }
    return nullptr;
}

PackSlot *PACK_FindModelOwner(PackModel *model) {
    int32_t index;
    for (index = 0; index < 32; ++index) {
        int32_t result;
        PackSlot *const slot = &g_packSlots[index];
        if (slot->tag && slot != PACK_GetLoadingSlot() && slot->pakfResults) {
            for (result = 0; result < slot->pakfResultIndex; ++result) {
                if (slot->pakfResults[result] == model)
                    return slot;
            }
        }
    }
    return nullptr;
}

shen_name PACK_GetAllocationToken(PackSlot *slot) {
    if (slot >= &g_packSlots[0] && slot <= &g_packSlots[31] && slot->tag == SHEN_NAME4('H', 'P', 'M', PACK_GetSlotIndex(slot) + 'a') && slot->pakData && slot->hasChrt)
        return SHEN_NAME4('P', 'A', 'K', PACK_GetSlotIndex(slot) + 'a');
    return 0;
}

void *PACK_GetDynamicMapData(PackSlot *slot) {
    if (!(slot >= &g_packSlots[0] && slot <= &g_packSlots[31] && slot->tag == SHEN_NAME4('H', 'P', 'M', PACK_GetSlotIndex(slot) + 'a')) || !slot->pakData)
        return nullptr;
    return slot->dynamicMapData;
}

void *PACK_GetScenarioTrackData(PackSlot *slot, int32_t index) {
    char name[16];
    char *buffer;
    bool found;
    int32_t current;
    if (!(slot >= &g_packSlots[0] && slot <= &g_packSlots[31] && slot->tag == SHEN_NAME4('H', 'P', 'M', PACK_GetSlotIndex(slot) + 'a') && slot->pakData))
        return nullptr;
    buffer = name;
    found = PACK_CopyDirectoryName(slot, SHEN_NAME4('A', 'U', 'T', 'H'), buffer);
    for (current = 0; found && current < index; ++current)
        found = PACK_CopyDirectoryName(slot, 0, buffer);
    if (!found)
        return nullptr;
    return LoadFileIntoHeapMem(slot, buffer, SHEN_NAME4('A', 'U', 'T', 'H'));
}

PackSlot *PACK_GetReadyPack() {
    PackTaskData *pack;
    if (g_packTaskData)
        pack = g_packTaskData;
    else
        pack = ((PackTaskData *)(HLib_GetTaskDataForTask(g_packTask)));
    return pack->readyPack;
}

void PACK_SetReadyPack(PackSlot *slot) {
    PackTaskData *pack;
    if (slot >= &g_packSlots[0] && slot <= &g_packSlots[31] && slot->tag == SHEN_NAME4('H', 'P', 'M', PACK_GetSlotIndex(slot) + 'a') && slot->pakData) {
        if (g_packTaskData)
            pack = g_packTaskData;
        else
            pack = ((PackTaskData *)(HLib_GetTaskDataForTask(g_packTask)));
        pack->readyPack = slot;
    }
}

PackSlot *PACK_GetLoadingSlot() {
    PackTaskData *pack;
    if (g_packTaskData)
        pack = g_packTaskData;
    else
        pack = ((PackTaskData *)(HLib_GetTaskDataForTask(g_packTask)));
    return pack->loadingSlot;
}

PackSlot *PACK_GetActiveReader() {
    PackTaskData *work;
    if (g_packTaskData)
        work = g_packTaskData;
    else
        work = ((PackTaskData *)(HLib_GetTaskDataForTask(g_packTask)));
    return work->activeReader;
}

int32_t PACK_HasValidPack() {
    PackTaskData *pack;
    if (g_packTaskData)
        pack = g_packTaskData;
    else
        pack = ((PackTaskData *)(HLib_GetTaskDataForTask(g_packTask)));
    return pack->loadingSlot || pack->pendingPakf || pack->activeReader || SCRL_IsBackgroundReadPending() ? 1 : 0;
}

int32_t *PACK_GetMapIndices(PackSlot *slot) {
    if (!PACK_IsValidSlot(slot)) {
        return (int *)0x0;
    }
    return slot->mapIndices;
}

void PACK_SetCallbackBudget(int32_t budget) {
    TaskData *pHVar1;
    pHVar1 = (TaskData *)g_packTaskData;
    if (g_packTaskData == (uint8_t *)0x0) {
        pHVar1 = HLib_GetTaskDataForTask((Task *)g_packTask);
    }
    if (budget == 0) {
        budget = 3000;
    }
    pHVar1[2].prev_ptr = (TaskData *)budget;
}

int32_t PACK_GetCallbackBudget() {
    PackTaskData *pack;
    if (g_packTaskData)
        pack = g_packTaskData;
    else
        pack = ((PackTaskData *)(HLib_GetTaskDataForTask(g_packTask)));
    return pack->callbackBudget;
}

uint32_t PACK_IsCharacterParseActive() {
    PackTaskData *work = g_packTaskData;
    if (!work)
        work = ((PackTaskData *)(HLib_GetTaskDataForTask(g_packTask)));
    return work->chidParseGuard;
}

PakFileHeader *PACK_GetPakData(PackSlot *slot) {
    if (!(slot >= &g_packSlots[0] && slot <= &g_packSlots[31] && slot->tag == SHEN_NAME4('H', 'P', 'M', PACK_GetSlotIndex(slot) + 'a')))
        return nullptr;
    return slot->pakData;
}

int32_t *PACK_GetTextureIds(PackSlot *slot) {
    if (!(slot >= &g_packSlots[0] && slot <= &g_packSlots[31] && slot->tag == SHEN_NAME4('H', 'P', 'M', PACK_GetSlotIndex(slot) + 'a')))
        return nullptr;
    return slot->textureIds;
}

int32_t PACK_IsCacheEnabled() {
    PackTaskData *pack;
    if (g_packTaskData)
        pack = g_packTaskData;
    else
        pack = ((PackTaskData *)(HLib_GetTaskDataForTask(g_packTask)));
    return ((int32_t)(pack->usePackCache));
}

void PACK_SetCacheEnabled(int32_t enabled) {
    PackTaskData *pack;
    if (g_packTaskData)
        pack = g_packTaskData;
    else
        pack = ((PackTaskData *)(HLib_GetTaskDataForTask(g_packTask)));
    pack->usePackCache = ((uint32_t)(enabled));
}

void PACK_Nop() {
}

#endif
