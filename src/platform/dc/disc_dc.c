#include "platform/dc/disc_dc.h"
#if SHENMUE_IS_S1
#include "s1/file_loader_dc.h"
#endif


#include <sg_gd.h>
#include <umachine.h>
#include <string.h>
#define SHENMUE_DISC_MEMCPY memcpy
#define SHENMUE_DISC_NULL 0

void CheckDiscTray();

void syBtExit();
SHEN_ARRAY(FileState, 4, g_files);

#if SHENMUE_IS_S1 && !SHENMUE_IS_DEMO
void syRtcFinish();

static int32_t IsAnyDiscFileReading() {
    int32_t index;
    for (index = 0; index < 4; ++index)
        if (g_files[index].flags & DiscFileReading)
            return 1;
    return 0;
}

#pragma inline(IsDiscWorkHandleBusy)
int32_t IsDiscWorkHandleBusy() {
    if (gdFsGetWorkHn())
        return 1;
    return 0;
}

void WaitForDiscCommand() {
    GDFS handle;
    while (gdFsReqDrvStat()) {
        if (gdFsGetDrvStat() == 6) {
            syRtcFinish();
            gdFsFinish();
            (*((void (**)(int32_t))(0x8c0000e0)))(1);
        }
    }
    handle = gdFsGetSysHn();
    do {
        if (gdFsGetDrvStat() == 6) {
            syRtcFinish();
            gdFsFinish();
            (*((void (**)(int32_t))(0x8c0000e0)))(1);
        }
    } while (gdFsGetStat(handle) == GDD_STAT_BUSY);
}

void WaitForDiscFileReads() {
    while (IsAnyDiscFileReading())
        ProcessDiscFileReads();
    while (IsDiscWorkHandleBusy()) {
        if (gdFsGetDrvStat() == 6) {
            syRtcFinish();
            gdFsFinish();
            (*((void (**)(int32_t))(0x8c0000e0)))(1);
        }
        WaitForDiscCommand();
    }
}
#else
void WaitForDiscCommand() {
    GDFS handle;
    while (gdFsReqDrvStat()) {
        if (gdFsGetDrvStat() == 6)
            syBtExit();
    }
    handle = gdFsGetSysHn();
    do {
        if (gdFsGetDrvStat() == 6)
            syBtExit();
    } while (gdFsGetStat(handle) == GDD_STAT_BUSY);
}
#endif

#if SHENMUE_IS_S1 && !SHENMUE_IS_DEMO
void RequestDiscRead(FileState *file, SHEN_BYTE *destination, uint32_t bytes) {
    int32_t sectors;
    int32_t result;
    file->destination = destination;
    file->pendingBytes = bytes;
    g_discDirectoryError = 0;
    if (!(file->flags & DiscFileUnalignedStart) && bytes >= 0x1000000) {
        sectors = 0x2000;
        do {
            result = gdFsReqRd32((GDFS)(file->handle), sectors, destination);
            if (result == -10 || result == -14) {
                g_discDirectoryError = 1;
                return;
            }
            if (!result)
                WaitForDiscCommand();
        } while (!result);
        file->flags &= ~DiscFileBuffered;
    } else if (!(file->flags & DiscFileUnalignedStart) && bytes >= 0x800) {
        sectors = bytes >> 11;
        do {
            result = gdFsReqRd32((GDFS)(file->handle), sectors, destination);
            if (result == -10 || result == -14) {
                g_discDirectoryError = 1;
                return;
            }
            if (!result)
                WaitForDiscCommand();
        } while (!result);
        file->flags &= ~DiscFileBuffered;
    } else {
        do {
            result = gdFsReqRd32((GDFS)(file->handle), 1, file->sectorBuffer);
            if (result == -10 || result == -14) {
                g_discDirectoryError = 1;
                return;
            }
            if (!result)
                WaitForDiscCommand();
        } while (!result);
        file->flags |= DiscFileBuffered;
    }
}
#else
void RequestDiscRead(FileState *file, SHEN_BYTE *destination, uint32_t bytes) {
    GDFS handle;
    file->destination = destination;
    file->pendingBytes = bytes;
    handle = (GDFS)(file->handle);
    if (!(file->flags & DiscFileUnalignedStart) && bytes > 0x1ffff) {
        g_discFileResult = gdFsReqRd32(handle, 0x40, destination);
    } else if ((file->flags & DiscFileUnalignedStart) || bytes < 0x800) {
        g_discFileResult = gdFsReqRd32(handle, 1, file->sectorBuffer);
        if (g_discFileResult < 0)
            trapa(0x30);
        file->flags |= DiscFileBuffered;
        return;
    } else {
        g_discFileResult = gdFsReqRd32(handle, bytes >> 11, destination);
    }
    if (g_discFileResult < 0)
        trapa(0x30);
    file->flags &= ~DiscFileBuffered;
}
#endif

#if SHENMUE_IS_S1
int32_t ReselectDiscDirectory(const char *directory) {
    return SelectDiscDirectory(directory, 1);
}
#endif

FileState *Archive_GetNextUnusedFileState() {
    int32_t index;
    for (index = 0; index < 4; ++index)
        if (!g_files[index].flags)
            return &g_files[index];
    return SHENMUE_DISC_NULL;
}

void CloseFile(FileState *file) {
    if (file) {
        if (file->flags & DiscFileInUse) {
            if (!(file->flags & DiscFileMemory))
                gdFsClose((GDFS)(file->handle));
            else if (file->flags & DiscFileCompressed)
                g_simmCompressedFileActive = 0;
        }
        file->flags = 0;
    }
}

#if SHENMUE_IS_S1 && !SHENMUE_IS_DEMO
void ProcessDiscFileReads() {
    int32_t index;
    FileState *file;
    int32_t status;
    uint32_t pending;
    SHEN_BYTE *destination;
    int32_t offset;
    const uint32_t maximumRead = 0x1000000;
    for (index = 0, file = g_files; index < 4; ++index, ++file) {
        if (!(file->flags & DiscFileInUse) || (file->flags & DiscFileMemory) || !(file->flags & DiscFileReading))
            continue;
        status = gdFsGetStat((GDFS)(file->handle));
        if (status == 0x40 || gdFsGetDrvStat() == 6) {
            syRtcFinish();
            gdFsFinish();
            (*((void (**)(int32_t))(0x8c0000e0)))(1);
        }
        if (status != 1 && status != 0)
            return;
        pending = file->pendingBytes;
        destination = file->destination;
        offset = ((int32_t)(file->size - file->remaining - pending)) % 0x800;
        if (file->flags & DiscFileBuffered) {
            if (!(file->flags & DiscFileUnalignedStart) && (file->flags & DiscFileUnalignedEnd)) {
                SHENMUE_DISC_MEMCPY(destination, file->sectorBuffer, pending);
                pending = 0;
            } else {
                SHENMUE_DISC_MEMCPY(destination, file->sectorBuffer + offset, 0x800 - offset);
                destination -= offset - 0x800;
                pending -= 0x800 - offset;
                file->flags &= ~DiscFileBuffered;
                file->flags &= ~DiscFileUnalignedStart;
            }
        } else if (pending >= maximumRead) {
            pending -= maximumRead;
            destination += maximumRead;
        } else {
            destination += (pending >> 11) * 0x800;
            pending -= (pending >> 11) << 11;
        }
        if (!pending) {
            file->flags &= ~DiscFileReading;
            file->flags &= ~DiscFileUnalignedStart;
            file->flags &= ~DiscFileUnalignedEnd;
            if (!file->remaining)
                file->flags &= ~DiscFileBuffered;
        } else {
            RequestDiscRead(file, destination, pending);
            if (g_discDirectoryError)
                file->flags &= ~DiscFileReading;
        }
    }
}
#else
void ProcessDiscFileReads() {
    int32_t index;
    FileState *file;

    gdFsExecServer();
    
    for (index = 0, file = g_files; index < 4; ++index, ++file) {
        int32_t status;
        uint32_t pending;
        SHEN_BYTE *destination;
        int32_t offset;
        if (!(file->flags & DiscFileInUse) || (file->flags & DiscFileMemory) || !(file->flags & DiscFileReading))
            continue;
        status = gdFsGetStat((GDFS)(file->handle));
        CheckDiscTray();
        if (status == GDD_STAT_READ || status == GDD_STAT_ERR)
            return;
        pending = file->pendingBytes;
        destination = file->destination;
        offset = ((int32_t)(file->size - file->remaining - pending)) % 0x800;
        if (file->flags & DiscFileBuffered) {
            if (!(file->flags & DiscFileUnalignedStart) && (file->flags & DiscFileUnalignedEnd)) {
                SHENMUE_DISC_MEMCPY(destination, file->sectorBuffer, pending);
                pending = 0;
            } else {
                SHENMUE_DISC_MEMCPY(destination, file->sectorBuffer + offset, 0x800 - offset);
                destination += 0x800 - offset;
                pending -= 0x800 - offset;
                file->flags &= ~DiscFileBuffered;
                file->flags &= ~DiscFileUnalignedStart;
            }
        } else {
            const uint32_t maximumRead = SHENMUE_IS_DEMO ? 0x20000 : 0x1000000;
            if (pending >= maximumRead) {
                pending -= maximumRead;
                destination += maximumRead;
            } else {
                destination += (pending >> 11) * 0x800;
                pending -= (pending >> 11) << 11;
            }
        }
        if (!pending) {
            file->flags &= ~DiscFileReading;
            file->flags &= ~DiscFileUnalignedStart;
            file->flags &= ~DiscFileUnalignedEnd;
            if (!file->remaining)
                file->flags &= ~DiscFileBuffered;
        } else {
            RequestDiscRead(file, destination, pending);
        }
    }
}

#endif

#if !(SHENMUE_IS_S1 && !SHENMUE_IS_DEMO)
void WaitForDiscFileReads() {
    for (;;) {
        bool pending = false;
        int32_t index;
        for (index = 0; index < 4; ++index)
            pending |= (g_files[index].flags & DiscFileReading) != 0;
        if (!pending)
            break;
        ProcessDiscFileReads();
    }
    while (gdFsGetStat(gdFsGetWorkHn()) == GDD_STAT_BUSY)
        gdFsExecServer();
}
#endif

#undef SHENMUE_DISC_MEMCPY
#undef SHENMUE_DISC_NULL

