#include "shenmue_dc.h"
#include "s1/task/pack_base_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/initialization_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/sond_dc.h"
#include "s1/file_loader_dc.h"
#include "s1/texture_loader_dc.h"
#include "s1/motion_registry_dc.h"
#include "s1/collision_dc.h"
#include "s1/scene_memory_dc.h"
#include "s1/model_loader_dc.h"
#include "s1/dynamic_map_dc.h"
#include "s1/chrd_dc.h"
#include "s1/task/scen/scen_dc.h"

#include <sg_xpt.h>
#include <sg_gd.h>
#include <cri_adxf.h>
#include <stdio.h>
#include <string.h>
#include <strings.h>
#include <ctype.h>
#include <stdlib.h>

Task *g_packTask = nullptr;
PackSlot g_packSlots[kPackSlotCount] = {0};
PackOwner g_packOwners[kPackOwnerCount] = {0};
char g_packFilename[16] = {0};
char g_packChunkName[8] = {0};
int32_t g_packSearchIndex = 0;
shen_name g_packSearchTag = SHEN_ZERO;

PackSlot *PACK_FindOwnerForAddress(const void *data) {
    HLib_GetTaskDataForTask(g_packTask);
    {
    int32_t arrayIndex0;
    for (arrayIndex0 = 0; arrayIndex0 < (int32_t)(sizeof(g_packSlots) / sizeof(g_packSlots[0])); ++arrayIndex0) {
        PackSlot *slot = &g_packSlots[arrayIndex0];

        if ((*slot).state && &(*slot) != PACK_GetLoadingSlot()) {
            int32_t index;
            const PakDirectory *const directory = ((const PakDirectory *)(((const SHEN_BYTE *)((*slot).pakData)) + (*slot).pakData->directoryOffset));
            const PakDirectoryEntry *const entries = ((const PakDirectoryEntry *)(((const SHEN_BYTE *)(directory)) + directory->entriesOffset));
            for (index = 0; index < directory->entryCount; ++index) {
                if (data == ((const SHEN_BYTE *)(directory)) + entries[index].dataOffset)
                    return &(*slot);
            }
        }
    
    }
}
    return nullptr;
}

void PACK_ReleaseTextures(PackSlot *slot) {
    const int32_t *texture = slot->textureIds;
    int32_t count = slot->textureIndex;
    while (count--)
        ReleaseSpriteTexture(*texture++);
    if (slot->textureIds) {
        HLib_FreeTaskDataDefault(((TaskData *)(slot->textureIds)));
        slot->textureIds = nullptr;
    }
}

void PACK_FreeMapModel(PackModel *model) {
    DYNM_ReleaseMapSlot(DYNM_FindMapSlot(model));
    HLib_FreeTaskDataDefault(((TaskData *)(model)));
}

void PACK_ReleaseContents(PackSlot *slot) {
    int32_t modelIndex;
    int32_t motionIndex;
    int32_t index;
    int32_t count;
    const PakDirectory *const directory = ((const PakDirectory *)(((const SHEN_BYTE *)(slot->pakData)) + slot->pakData->directoryOffset));
    count = directory->entryCount;
    modelIndex = 0;
    motionIndex = 0;
    for (index = 0; index < count; ++index) {
        switch (((const PakDirectoryEntry *)(((const SHEN_BYTE *)(directory)) + directory->entriesOffset))[index].tag) {
        case PACK_COLI:
            COLS_ClearMapQuerySets();
            break;
        case PACK_MOTN:
            AllocateUNFO_2(slot->motionHandles[motionIndex++]);
            break;
        case PACK_AUTH:
            if (slot->motionProperty >= 0) {
                SCNC_ReleaseTrack(slot->motionProperty);
                slot->motionProperty = -1;
            }
            break;
        case PACK_CHRM:
            HLib_FreeTaskDataDefault(((TaskData *)(slot->models[modelIndex++])));
            break;
        case PACK_MAPM:
            PACK_FreeMapModel(slot->models[modelIndex++]);
            break;
        case PACK_BIN:
        case PACK_DYNM:
        case PACK_CHRT:
            break;
        }
    }
    if (slot->chrtLoaded) {
        CHAR_RetireGroup(SHEN_NAME4('P', 'A', 'K', PACK_GetSlotIndex(slot) + 'a'), 1);
        MapControlInternal();
    }
}

void PACK_FreeBuffers(PackSlot *slot) {
    if (slot->models) {
        HLib_FreeTaskDataDefault(((TaskData *)(slot->models)));
        slot->models = nullptr;
    }
    if (slot->mapIndices) {
        HLib_FreeTaskDataDefault(((TaskData *)(slot->mapIndices)));
        slot->mapIndices = nullptr;
    }
    if (slot->motionHandles) {
        HLib_FreeTaskDataDefault(((TaskData *)(slot->motionHandles)));
        slot->motionHandles = nullptr;
    }
    HLib_FreeTaskDataDefault(((TaskData *)(slot->pakData)));
    slot->pakData = nullptr;
    slot->state = 0;
}

void PACK_FreeSlot(PackSlot *slot) {
    PackTaskData *const pack = ((PackTaskData *)(HLib_GetTaskDataForTask(g_packTask)));
    PACK_ReleaseTextures(slot);
    PACK_ReleaseContents(slot);
    PACK_FreeBuffers(slot);
    if (slot == pack->readyPack)
        pack->readyPack = nullptr;
}

int32_t PACK_IsReady(PackSlot *slot) {
    const PackTaskData *const pack = ((const PackTaskData *)(HLib_GetTaskDataForTask(g_packTask)));
    {
    int32_t arrayIndex1;
    for (arrayIndex1 = 0; arrayIndex1 < (int32_t)(sizeof(g_packSlots) / sizeof(g_packSlots[0])); ++arrayIndex1) {
        PackSlot *entry = &g_packSlots[arrayIndex1];

        if (&(*entry) == slot && slot->state && slot != pack->loadingSlot && slot != pack->pendingPakf && slot != pack->activeReader)
            return 1;
    
    }
}
    return 0;
}

void *PACK_GetCollisionData(PackSlot *slot) {
    if (!PACK_IsReady(slot)) {
    }
    return slot->collisionData;
}

void *PACK_GetDynamicMapData(PackSlot *slot) {
    return slot->dynamicMapData;
}

int32_t *PACK_GetMapIndices(PackSlot *slot) {
    return slot->mapIndices;
}

void PACK_SetReadyPack(PackSlot *slot) {
    PackTaskData *const pack = ((PackTaskData *)(HLib_GetTaskDataForTask(g_packTask)));
    pack->readyPack = slot;
}

void PACK_SetCallbackBudget(int32_t budget) {
    PackTaskData *const pack = ((PackTaskData *)(HLib_GetTaskDataForTask(g_packTask)));
    if (!budget)
        budget = 3000;
    pack->callbackBudget = budget;
}

int32_t PACK_GetCallbackBudget() {
    const PackTaskData *const pack = ((const PackTaskData *)(HLib_GetTaskDataForTask(g_packTask)));
    return pack->callbackBudget;
}

void PACK_SetCacheEnabled(int32_t enabled) {
    PackTaskData *const pack = ((PackTaskData *)(HLib_GetTaskDataForTask(g_packTask)));
    pack->usePackCache = ((uint32_t)(enabled));
}

void PACK_Drain() {
    PackTaskData *const pack = ((PackTaskData *)(HLib_GetTaskDataForTask(g_packTask)));
    while (pack->loadingSlot || pack->pendingPakf || pack->activeReader) {
        ProcessDiscFileReads();
        PACK_Callback(((TaskData *)(pack)));
    }
}

int32_t PACK_HasValidPack() {
    const PackTaskData *const pack = ((const PackTaskData *)(HLib_GetTaskDataForTask(g_packTask)));
    if (pack->loadingSlot || pack->pendingPakf || pack->activeReader)
        return 1;
    return 0;
}

PackSlot *PACK_AllocateSlot(const char *name, PackOwner *owner, int32_t pkfIndex, int32_t pksIndex) {
    int32_t index;
    PackSlot *slot = nullptr;
    {
    int32_t arrayIndex2;
    for (arrayIndex2 = 0; arrayIndex2 < (int32_t)(sizeof(g_packSlots) / sizeof(g_packSlots[0])); ++arrayIndex2) {
        PackSlot *entry = &g_packSlots[arrayIndex2];

        if (!(*entry).state) {
            slot = &(*entry);
            break;
        }
    
    }
}
    PACK_ResetSlot(slot);
    index = PACK_GetSlotIndex(slot);
    slot->state = make_name('H', 'P', 'M', ((char)(index + 'a')));
    strcpy(slot->name, name);
    slot->owner = owner;
    slot->pkfInnerIndex = pkfIndex;
    slot->pksInnerIndex = pksIndex;
    return slot;
}

void PACK_FormatDecimalIndex(uint32_t index, char *output) {
    size_t digitCount = 0;
    do {
        memmove(output + digitCount, output, digitCount);
        output[0] = ((char)(index % 10U + '0'));
        ++digitCount;
    } while ((index /= 10U) != 0);
    output[digitCount] = 0;
}

void PACK_FormatAfsPairName(const char *filename, uint32_t pkfIndex, uint32_t pksIndex, char *output) {
    char index[16];
    output[0] = 0;
    strcpy(output, filename);
    strcat(output, "#");
    PACK_FormatDecimalIndex(pkfIndex, index);
    strcat(output, index);
    strcat(output, "#");
    PACK_FormatDecimalIndex(pksIndex, index);
    strcat(output, index);
}

PackOwner *PACK_ReadAFS(const char *directory, const char *filename) {
    size_t index = 0;
    for (; index < kPackOwnerCount; ++index) {
        PackOwner *owner = &(g_packOwners[index]);
        if (owner->archivePartitionId && !PACK_CompareNamePrefix(owner->directory, directory) && !PACK_CompareNamePrefix(owner->filename, filename))
            break;
    }
    if (index == kPackOwnerCount) {
        PackOwner *owner;
        index = 0;
        while (index < kPackOwnerCount && g_packOwners[index].archivePartitionId)
            ++index;
        owner = &(g_packOwners[index]);
        owner->archivePartitionId = ((int32_t *)(SOND_LoadPartition(directory, filename, 0x400)));
        strcpy(owner->directory, directory);
        strcpy(owner->filename, filename);
        owner->referenceCount = 1;
    } else {
        PackOwner *owner = &(g_packOwners[index]);
        owner->referenceCount = ((int32_t)(((uint32_t)(owner->referenceCount)) + 1U));
    }
    return &g_packOwners[index];
}

int32_t PACK_FreeOwnerADFSData(void *data) {
    size_t index;
    PackOwner *const owner = ((PackOwner *)(data));
    for (index = 0; index < kPackOwnerCount; ++index) {
        if (&g_packOwners[index] == owner)
            break;
    }
    if (!owner->archivePartitionId)
        return 0;
    owner->referenceCount = ((int32_t)(((uint32_t)(owner->referenceCount)) - 1U));
    if (owner->referenceCount < 1)
        SOND_FreePartition(((AudioPartition *)(owner->archivePartitionId)));
    return owner->referenceCount;
}

PackSlot *PACK_FindAfsEntrySlot(PackOwner *owner, int32_t pkfIndex, int32_t pksIndex) {
    char name[24];
    HLib_GetTaskDataForTask(g_packTask);

    PACK_FormatAfsPairName(owner->filename, ((uint32_t)(pkfIndex)), ((uint32_t)(pksIndex)), name);
    {
    int32_t arrayIndex3;
    for (arrayIndex3 = 0; arrayIndex3 < (int32_t)(sizeof(g_packSlots) / sizeof(g_packSlots[0])); ++arrayIndex3) {
        PackSlot *slot = &g_packSlots[arrayIndex3];

        if ((*slot).state && !PACK_CompareNamePrefix((*slot).name, name))
            return &(*slot);
    
    }
}
    return nullptr;
}

PackSlot *PACK_LoadHumanByIndex(PackOwner *owner, uint32_t pkfIndex, uint32_t pksIndex) {
    char name[24];
    PackTaskData *const pack = ((PackTaskData *)(HLib_GetTaskDataForTask(g_packTask)));
    if (pack->loadingSlot || pack->pendingPakf || pack->activeReader)
        return nullptr;

    {
    int32_t arrayIndex4;
    for (arrayIndex4 = 0; arrayIndex4 < (int32_t)(sizeof(g_packSlots) / sizeof(g_packSlots[0])); ++arrayIndex4) {
        PackSlot *slot = &g_packSlots[arrayIndex4];

        if ((*slot).state && !strcmp(name, (*slot).name))
            return &(*slot);
    
    }
}
    PACK_FormatAfsPairName(owner->filename, pkfIndex, pksIndex, name);
    {
PackSlot *const slot = PACK_AllocateSlot(name, owner, ((int32_t)(pkfIndex)), ((int32_t)(pksIndex)));
    pack->loadingSlot = slot;
    PACK_OpenAfsRead(pack, slot, ((int32_t)(pkfIndex)));
    HLib_ResumeTask(g_packTask);
    return slot;

}
}

PackSlot *PACK_QueueFile(const char *directory, const char *name, uint32_t unused) {
    PackTaskData *const pack = ((PackTaskData *)(HLib_GetTaskDataForTask(g_packTask)));
    int32_t index;
    if (pack->loadingSlot || pack->pendingPakf || pack->activeReader)
        return nullptr;
    for (index = 0; index < (int32_t)(sizeof(g_packSlots) / sizeof(g_packSlots[0])); ++index) {
        if (g_packSlots[index].state && !strcasecmp(name, g_packSlots[index].name))
            return &g_packSlots[index];
    }
    {
PackSlot *const slot = PACK_AllocateSlot(name, nullptr, 0, 0);
    slot->loadingPks = 0;
    pack->loadingSlot = slot;
    strcpy(pack->rootDirectory, directory);
    if (strlen(pack->rootDirectory) > 1 && pack->rootDirectory[strlen(pack->rootDirectory) - 1] == '/')
        pack->rootDirectory[strlen(pack->rootDirectory) - 1] = 0;
    PACK_OpenLooseRead(pack, slot, pack->rootDirectory, PACK_MakeFilename(name, "PKF"));
    HLib_ResumeTask(g_packTask);
    return slot;

}
}

void *PACK_FindChunk(PackSlot *slot, const char *name, shen_name tag) {
    int32_t index;
    PakDirectoryEntry *entry;
    PakDirectory *const directory = ((PakDirectory *)(((SHEN_BYTE *)(slot->pakData)) + slot->pakData->directoryOffset));
    index = PACK_FindNamedEntry(directory, name);
    if (index == -1)
        return nullptr;
    entry = &(((const PakDirectoryEntry *)(((const SHEN_BYTE *)(directory)) + directory->entriesOffset))[index]);
    if (entry->tag != tag && tag != PACK_ALL)
        return nullptr;
    return ((SHEN_BYTE *)(directory)) + entry->dataOffset;
}

PackSlot *PACK_GetActiveReader() {
    const PackTaskData *const pack = ((const PackTaskData *)(HLib_GetTaskDataForTask(g_packTask)));
    return pack->activeReader;
}

PackSlot *PACK_GetLoadingSlot() {
    return ((const PackTaskData *)(HLib_GetTaskDataForTask(g_packTask)))->loadingSlot;
}

int32_t PACK_IsCacheEnabled() {
    return ((const PackTaskData *)(HLib_GetTaskDataForTask(g_packTask)))->usePackCache;
}

PackSlot *PACK_GetReadyPack() {
    return ((const PackTaskData *)(HLib_GetTaskDataForTask(g_packTask)))->readyPack;
}

int32_t PACK_IsCharacterParseActive() {
    const PackTaskData *const pack = ((const PackTaskData *)(HLib_GetTaskDataForTask(g_packTask)));
    return pack->chidParseGuard;
}

shen_name PACK_GetAllocationToken(PackSlot *slot) {
    if (!slot->chrtLoaded)
        return 0;
    return make_name('P', 'A', 'K', ((char)(PACK_GetSlotIndex(slot) + 'a')));
}

PackSlot *PACK_FindSlotByName(const char *name) {
    HLib_GetTaskDataForTask(g_packTask);
    {
    int32_t arrayIndex6;
    for (arrayIndex6 = 0; arrayIndex6 < (int32_t)(sizeof(g_packSlots) / sizeof(g_packSlots[0])); ++arrayIndex6) {
        PackSlot *slot = &g_packSlots[arrayIndex6];

        if ((*slot).state && !PACK_CompareNamePrefix((*slot).name, name))
            return &(*slot);
    
    }
}
    return nullptr;
}

void *PACK_GetScenarioTrackData(PackSlot *slot, int32_t index) {
    slot->motionProperty = index;
    return slot->dynamicMapData;
}

int32_t PACK_FindNamedEntry(PakDirectory *directory, const char *name) {
    int32_t c;
    int32_t index;
    int32_t ended;
    int32_t low;
    int32_t high;
    int32_t delta[2];
    uint32_t key[2];
    const uint32_t *words;
    char normalized[16];
    if (directory->entryCount > 0) {
        memset(normalized, 0, sizeof(normalized));
        strcpy(normalized, name);
        ended = 0;
        for (index = 0; index < 15; ++index) {
            c = normalized[index];
            if (!c || c == '.')
                ended = 1;
            if (!ended) {
                c = normalized[index];
                normalized[index] = toupper(c);
            } else {
                normalized[index] = 0;
            }
        }
        words = ((const uint32_t *)(normalized));
        key[0] = words[0];
        key[0] = ((key[0] << 8) & 0xff0000U) | ((key[0] >> 8) & 0xff00U) | ((key[0] >> 24) & 0xffU) | (key[0] << 24);
        key[1] = words[1];
        key[1] = ((key[1] << 8) & 0xff0000U) | ((key[1] >> 8) & 0xff00U) | ((key[1] >> 24) & 0xffU) | (key[1] << 24);
        high = directory->entryCount - 1;
        words = ((const uint32_t *)(((const PakDirectoryEntry *)(((const SHEN_BYTE *)(directory)) + directory->entriesOffset))[high].name));
        if ((((words[0] << 8) & 0xff0000U) | ((words[0] >> 8) & 0xff00U) | ((words[0] >> 24) & 0xffU) | (words[0] << 24)) == key[0] &&
            (((words[1] << 8) & 0xff0000U) | ((words[1] >> 8) & 0xff00U) | ((words[1] >> 24) & 0xffU) | (words[1] << 24)) == key[1])
            return high;
        low = 0;
        while (low < high) {
            const int32_t middle = (low + high) / 2;
            words = ((const uint32_t *)(((const PakDirectoryEntry *)(((const SHEN_BYTE *)(directory)) + directory->entriesOffset))[middle].name));
            delta[0] = (int32_t)((((words[0] << 8) & 0xff0000U) | ((words[0] >> 8) & 0xff00U) | ((words[0] >> 24) & 0xffU) | (words[0] << 24)) - key[0]);
            words = ((const uint32_t *)(((const PakDirectoryEntry *)(((const SHEN_BYTE *)(directory)) + directory->entriesOffset))[middle].name));
            delta[1] = (int32_t)((((words[1] << 8) & 0xff0000U) | ((words[1] >> 8) & 0xff00U) | ((words[1] >> 24) & 0xffU) | (words[1] << 24)) - key[1]);
#if SHENMUE_DC_HOST
            delta[0] = ((delta[0] > 0) - (delta[0] < 0)) * 2;
            delta[1] = (delta[1] > 0) - (delta[1] < 0);
#else
            delta[0] = delta[0] / abs(delta[0]) * 2;
            delta[1] = delta[1] / abs(delta[1]);
#endif
            switch (delta[0] + delta[1]) {
            case -3:
            case -2:
            case -1:
                low = middle + 1;
                break;
            case 0:
                return middle;
            case 1:
            case 2:
            case 3:
                high = middle;
                break;
            }
        }
        words = ((const uint32_t *)(((const PakDirectoryEntry *)(((const SHEN_BYTE *)(directory)) + directory->entriesOffset))[low].name));
        if ((((words[0] << 8) & 0xff0000U) | ((words[0] >> 8) & 0xff00U) | ((words[0] >> 24) & 0xffU) | (words[0] << 24)) == key[0] &&
            (((words[1] << 8) & 0xff0000U) | ((words[1] >> 8) & 0xff00U) | ((words[1] >> 24) & 0xffU) | (words[1] << 24)) == key[1])
            return low;
    }
    return -1;
}

PackModel *PACK_FindModel(PackSlot *slot, const char *name) {
    int32_t entry;
    int32_t index;
    PakDirectory *const directory = ((PakDirectory *)(((SHEN_BYTE *)(slot->pakData)) + slot->pakData->directoryOffset));
    entry = PACK_FindNamedEntry(directory, name);
    {
const PakDirectoryEntry *const found = ((const PakDirectoryEntry *)(((const SHEN_BYTE *)(directory)) + (entry * sizeof(PakDirectoryEntry) + directory->entriesOffset)));
    PakChunkHeader *const chunk = ((PakChunkHeader *)(((SHEN_BYTE *)(directory)) + found->dataOffset));
    index = 0;
    while (slot->models && index < slot->modelIndex) {
        if (slot->models[index]->pakf == chunk)
            return slot->models[index];
        ++index;
    }
    return nullptr;

}
}

void PACK_ResetSlot(PackSlot *slot) {
    slot->state = 0;
    slot->pakData = nullptr;
    slot->loadingPks = 0;
    slot->name[0] = 0;
    slot->chunkIndex = 0;
    slot->textureIds = nullptr;
    slot->textureCursor = nullptr;
    slot->textureIndex = 0;
    slot->collisionData = nullptr;
    slot->motionIndex = 0;
    slot->motionHandles = nullptr;
    slot->dynamicMapData = nullptr;
    slot->authorData = nullptr;
    slot->motionProperty = -1;
    slot->models = nullptr;
    slot->modelIndex = 0;
    slot->mapIndices = nullptr;
    slot->chrtLoaded = 0;
    slot->afsRead = 0;
    slot->file = nullptr;
}

void PACK_ResetOwner(PackOwner *owner) {
    owner->archivePartitionId = nullptr;
    owner->directory[0] = 0;
    owner->filename[0] = 0;
    owner->referenceCount = 0;
}

int32_t PACK_GetSlotIndex(PackSlot *slot) {
    int32_t index;
    for (index = 0; index < ((int32_t)(kPackSlotCount)); ++index) {
        if (g_packSlots + index == slot)
            return index;
    }
    return -1;
}

const char *PACK_MakeFilename(const char *name, const char *extension) {
    strcpy(g_packFilename, name);
    strcat(g_packFilename, ".");
    strcat(g_packFilename, extension);
    return g_packFilename;
}

int32_t PACK_FindDirectoryEntry(PakDirectory *directory, shen_name tag) {
    if ((tag)) {
        g_packSearchIndex = 0;
        g_packSearchTag = tag;
    }
    {
const PakDirectoryEntry *const entries = ((const PakDirectoryEntry *)(((const SHEN_BYTE *)(directory)) + directory->entriesOffset));
    while (g_packSearchIndex < directory->entryCount) {
        const int32_t index = g_packSearchIndex++;
        if (entries[index].tag == g_packSearchTag || g_packSearchTag == PACK_ALL)
            return index;
    }
    return -1;

}
}

void PACK_OpenLooseRead(PackTaskData * unused, PackSlot *slot, const char *directory, const char *filename) {
    uint32_t size;
    slot->afsRead = 0;
    {
FileState *const file = Archive_GetNextUnusedFileState();
    slot->file = file;
    PrepareDirectoryPathForFile(file, directory, filename);
    size = file->size;
    if (!slot->pakData) {
        const shen_name token = make_shen_name('P', 'A', 'K', ((char)(PACK_GetSlotIndex(slot) + 'a')));
        slot->pakData = ((PakFileHeader *)(HLib_AllocHeapMemBlock(size, (token))));
    }
    OpenFile(file, slot->pakData, size);

}
}

void PACK_OpenAfsRead(PackTaskData * unused, PackSlot *slot, int32_t fileId) {
    uint32_t sectors;
    slot->afsRead = 1;
    g_voiceFile = ADXF_OpenAfs(*slot->owner->archivePartitionId, fileId);
    slot->file = g_voiceFile;
    sectors = ((uint32_t)(ADXF_GetFsizeSct(((ADXF)(slot->file)))));
    if (!slot->pakData) {
        const shen_name token = make_shen_name('P', 'A', 'K', ((char)(PACK_GetSlotIndex(slot) + 'a')));
        slot->pakData = ((PakFileHeader *)(HLib_AllocHeapMemBlock(sectors << 11, (token))));
    }
    ADXF_ReadNw32(((ADXF)(slot->file)), sectors & 0x1fffffU, slot->pakData);
}

void PACK_CloseRead(PackTaskData * unused, PackSlot *slot, int32_t releaseBuffer) {
    if (slot->afsRead) {
        ADXF_Stop(((ADXF)(slot->file)));
        ADXF_Close(((ADXF)(slot->file)));
        g_voiceFile = nullptr;
    } else {
        CloseFile(((FileState *)(slot->file)));
    }
    slot->file = nullptr;
    if (releaseBuffer) {
        HLib_FreeTaskDataDefault(((TaskData *)(slot->pakData)));
        slot->pakData = nullptr;
    }
}

int32_t PACK_CancelLoadingRead() {
    PackTaskData *const pack = ((PackTaskData *)(HLib_GetTaskDataForTask(g_packTask)));
    if (pack->loadingSlot && (!pack->activeReader || pack->activeReader->pakData->tag != PACK_PAKS)) {
        PackSlot *const slot = pack->loadingSlot;
        PACK_CloseRead(pack, slot, 0);
        PACK_FreeBuffers(slot);
        pack->loadingSlot = nullptr;
        return 1;
    }
    return 0;
}

int32_t PACK_ReadTextures(PackTaskData *pack, PackSlot *slot) {
    int32_t index;
    PakChunkHeader *cursor;
    int32_t startTicks;
    float start;
    const int32_t count = slot->pakData->count;
    if (!count)
        return 1;

    if (!slot->textureIds) {
        slot->textureIds = ((int32_t *)(HLib_AllocHeapMemBlock(((uint32_t)(count)) * 4U, PACK_PAKT)));
        index = 0;
        cursor = ((PakChunkHeader *)(((SHEN_BYTE *)(slot->pakData)) + ((uintptr_t)(slot->textureCursor)) + sizeof(PakFileHeader)));
    } else {
        index = slot->textureIndex;
        cursor = slot->textureCursor;
    }
    startTicks = *((volatile const int32_t *)(kTimerCounterRegister));
    start = ((float)(startTicks));
    if (startTicks < 0)
        start += 4.2949673e+09f;
    while (index < count) {
        int32_t elapsed;
        const int32_t ticks = *((volatile const int32_t *)(kTimerCounterRegister));
        float now = ((float)(ticks));
        if (ticks < 0)
            now += 4.2949673e+09f;
        elapsed = ((int32_t)((start - now) / kPackTimerTicksPerMicrosecond));
        if (elapsed > pack->callbackBudget && pack->callbackBudget != -1)
            break;
        slot->textureIds[index++] = LoadTEXN(cursor);
        cursor = ((PakChunkHeader *)(((SHEN_BYTE *)(cursor)) + cursor->size));
    }
    slot->textureIndex = index;
    slot->textureCursor = cursor;
    return index >= count;
}

PackModel *PACK_ReadCharacterModel(PakChunkHeader *chunk, const char *name) {
    PackModel *const model = PAKF_Mallocs(chunk, nullptr, 0);
    PAKF_SetModelName_char(model, name);
    return model;
}

PackModel *PACK_ReadMapModel(PackSlot *slot, PakChunkHeader *chunk) {
    int32_t map;
    int32_t index;
    PackModel *const model = PAKF_Mallocs(chunk, nullptr, 0);
    map = DYNM_AllocateMapSlot();
    DYNM_SetMapModel(map, model);
    for (index = 0; index < 32; ++index) {
        if (slot->mapIndices[index] == -1) {
            slot->mapIndices[index] = map;
            break;
        }
    }
    return model;
}

void PACK_ParseCharacterCache(void *data, shen_name allocationToken) {
    PackTaskData *const pack = ((PackTaskData *)(HLib_GetTaskDataForTask(g_packTask)));
    pack->chidParseGuard = 1;
    CHRT_Parse(data, g_entryPoint, allocationToken);
    pack->chidParseGuard = 0;
}

int32_t PACK_ReadContents(PackTaskData *pack, PackSlot *slot) {
    int32_t count;
    int32_t index;
    int32_t modelIndex;
    int32_t motionIndex;
    float start;
    PakDirectory *const directory = ((PakDirectory *)(((SHEN_BYTE *)(slot->pakData)) + slot->pakData->directoryOffset));
    count = directory->entryCount;
    index = slot->chunkIndex;
    if (!count)
        return 1;

    if (slot->pakData->tag != PACK_PAKF) {
        if (!slot->models) {
            int32_t map;
            int32_t motions;
            int32_t entry;
            slot->models = ((PackModel **)(HLib_AllocHeapMemBlock(((uint32_t)(slot->pakData->count)) * 4U, PACK_PAKM)));
            slot->mapIndices = ((int32_t *)(HLib_AllocHeapMemBlock(33 * sizeof(int32_t), PACK_PAKM)));
            for (map = 0; map < 33; ++map)
                slot->mapIndices[map] = -1;
            motions = 0;
            modelIndex = 0;
            entry = PACK_FindDirectoryEntry(directory, PACK_MOTN);
            while (entry >= 0) {
                ++motions;
                entry = PACK_FindDirectoryEntry(directory, 0);
            }
            slot->motionHandles = ((int32_t *)(HLib_AllocHeapMemBlock(((uint32_t)(motions)) * 4U, PACK_PAKM)));
            slot->motionIndex = 0;
            motionIndex = 0;
        } else {
            modelIndex = slot->modelIndex;
            motionIndex = slot->motionIndex;
        }
    }
    start = ((float)(*((volatile const int32_t *)(kTimerCounterRegister))));
    if (start < 0.0f)
        start += 4.2949673e+09f;
    for (; index < count; ++index) {
        int32_t elapsed;
        PakDirectoryEntry *entry;
        const int32_t ticks = *((volatile const int32_t *)(kTimerCounterRegister));
        float now = ((float)(ticks));
        if (ticks < 0)
            now += 4.2949673e+09f;
        elapsed = ((int32_t)((start - now) / kPackTimerTicksPerMicrosecond));
        if (elapsed > pack->callbackBudget && pack->callbackBudget != -1)
            break;
        entry = &(((const PakDirectoryEntry *)(((const SHEN_BYTE *)(directory)) + directory->entriesOffset))[index]);
        switch (entry->tag) {
        case PACK_MOTN:
            slot->motionHandles[motionIndex++] = MOTN_ReadMOTNHeader(((PakChunkHeader *)(((SHEN_BYTE *)(directory)) + entry->dataOffset)));
            break;
        case PACK_COLI:
            if (!slot->collisionData) {
                PakChunkHeader *const data = ((PakChunkHeader *)(((SHEN_BYTE *)(directory)) + entry->dataOffset));
                COLS_ClearMapQuerySets();
                COLS_Process(data);
                slot->collisionData = data;
            }
            break;
        case PACK_DYNM:
            if (!slot->dynamicMapData)
                slot->dynamicMapData = ((PakChunkHeader *)(((SHEN_BYTE *)(directory)) + entry->dataOffset));
            break;
        case PACK_AUTH:
            if (!slot->authorData)
                slot->authorData = ((PakChunkHeader *)(((SHEN_BYTE *)(directory)) + entry->dataOffset));
            break;
        case PACK_CHRM:
            strncpy(g_packChunkName, entry->name, sizeof(entry->name));
            slot->models[modelIndex++] = PACK_ReadCharacterModel(((PakChunkHeader *)(((SHEN_BYTE *)(directory)) + entry->dataOffset)), g_packChunkName);
            break;
        case PACK_MAPM:
            slot->models[modelIndex++] = PACK_ReadMapModel(slot, ((PakChunkHeader *)(((SHEN_BYTE *)(directory)) + entry->dataOffset)));
            break;
        case PACK_CHRT:
            if (!slot->chrtLoaded) {
                pack->chrtData = ((PakChunkHeader *)(((SHEN_BYTE *)(directory)) + entry->dataOffset));
                pack->chrtSize = entry->size;
                slot->chrtLoaded = 1;
            }
            break;
        case PACK_BIN:
            break;
        }
    }
    slot->modelIndex = modelIndex;
    slot->motionIndex = motionIndex;
    if (index >= count) {
        if (slot->pakData->tag == PACK_PAKF)
            slot->chunkIndex = 0;
        return 1;
    }
    slot->chunkIndex = index;
    return 0;
}

void PACK_Callback(TaskData *parameter) {
    PackTaskData *const pack = ((PackTaskData *)(parameter));
    if (!pack->loadingSlot && !pack->pendingPakf && !pack->activeReader) {
        HLib_DelayTask(g_packTask, 0);
        return;
    }
    if (pack->loadingSlot) {
        bool complete;
        PackSlot *const slot = pack->loadingSlot;
        complete = false;
        if (slot->afsRead) {
            const int32_t status = ADXF_GetStat(((ADXF)(slot->file)));
            switch (status) {
            case ADXF_STAT_READING:
                break;
            case ADXF_STAT_READEND:
                complete = true;
                break;
            case ADXF_STAT_STOP:
            case ADXF_STAT_ERROR:
            default:
                if (status == ADXF_STAT_STOP) {
                } else if (status == ADXF_STAT_ERROR) {
                }
                {
                    PackSlot *const failed = pack->loadingSlot;
                    PACK_CloseRead(pack, failed, 0);
                    PACK_OpenAfsRead(pack, failed, failed->loadingPks ? failed->pksInnerIndex : failed->pkfInnerIndex);
                }
                break;
            }
        } else if (IsDiscReadComplete(((FileState *)(slot->file)))) {
            complete = true;
        }
        if (complete) {
            PackSlot *const loaded = pack->loadingSlot;
            pack->loadingSlot = nullptr;
            switch (loaded->pakData->tag) {
            case PACK_PAKF:
                pack->pendingPakf = loaded;
                break;
            case PACK_PAKS:
                pack->activeReader = loaded;
                break;
            }
        }
    }
    if (pack->pendingPakf) {
        PackSlot *const slot = pack->pendingPakf;
        if (PACK_ReadTextures(pack, slot)) {
            pack->pendingPakf = nullptr;
            pack->activeReader = slot;
        }
    }
    if (!pack->activeReader)
        return;
    {
PackSlot *const slot = pack->activeReader;
    if (!PACK_ReadContents(pack, slot))
        return;
    switch (slot->pakData->tag) {
    case PACK_PAKF: {
        void *scratch;
        pack->loadingSlot = slot;

        if (pack->chrtData) {
            scratch = AllocateSceneTransient(pack->chrtSize);
            memcpy(scratch, pack->chrtData, pack->chrtSize);
        }
        PACK_CloseRead(pack, slot, 1);
        slot->loadingPks = 1;
        if (pack->chrtData) {
            pack->chrtData = HLib_AllocHeapMemBlock(pack->chrtSize, PACK_PAKC);
            memcpy(pack->chrtData, scratch, pack->chrtSize);
            ReleaseSceneTransient(scratch);
        }
        if (slot->afsRead)
            PACK_OpenAfsRead(pack, slot, slot->pksInnerIndex);
        else
            PACK_OpenLooseRead(pack, slot, pack->rootDirectory, PACK_MakeFilename(slot->name, "PKS"));
        break;
    }
    case PACK_PAKS:
        PACK_CloseRead(pack, slot, 0);
        if (pack->chrtData) {
            const shen_name token = SHEN_NAME4('P', 'A', 'K', PACK_GetSlotIndex(slot) + 'a');
            PACK_ParseCharacterCache(pack->chrtData, token);
            HLib_FreeTaskDataDefault(((TaskData *)(pack->chrtData)));
            pack->chrtData = nullptr;
        }
        pack->readyPack = slot;
        break;
    }
    pack->activeReader = nullptr;

}
}

void PACK_Init(int16_t queue) {
    PackTaskData *pack;
    int32_t index;
    g_packTask = HLib_EnqueueTaskWithParameter(PACK_Callback, queue, 2, sizeof(PackTaskData));
    pack = ((PackTaskData *)(HLib_GetTaskDataForTask(g_packTask)));
    pack->tag = TASK_PACK;
    pack->chidParseGuard = 0;
    pack->usePackCache = 0;
    pack->rootDirectory[0] = 0;
    pack->chrtData = nullptr;
    pack->chrtSize = 0;
    pack->readyPack = nullptr;
    pack->loadingSlot = nullptr;
    pack->pendingPakf = nullptr;
    pack->activeReader = nullptr;
    pack->callbackBudget = 3000;
    for (index = 0; index < kPackSlotCount; ++index)
        PACK_ResetSlot(&g_packSlots[index]);
    for (index = 0; index < kPackOwnerCount; ++index)
        PACK_ResetOwner(&g_packOwners[index]);
    HLib_DelayTask(g_packTask, 0);
}

#endif
