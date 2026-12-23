#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
const char *fmMngBuild = "\nfmMng Ver 1.04 Build:Oct 21 2000 19:30:20\n";
#else
const char *fmMngBuild = "\nfmMng Ver 1.04 Build:Feb 20 2001 11:44:28\n";
#endif

typedef struct {
    short partition;
    short mode;
    int address;
    int size;
    void *work;
    int used;
    int blocks;
    int bitmapBlocks;
    int command;
    int status;
    int phase;
    int block;
    int error;
    unsigned char *buffer;
    char header[64];
} FlashManager;

static FlashManager manager;
extern FlashManager *fm;
extern const char fmSignature[];

extern int syBtFlGetInfo(int partition, int *info);
extern int syBtFlRead(int address, void *data, int size);
extern int syBtFlWrite(int address, const void *data, int size);
extern int syBtFlDeleteSct(int address);
extern int fmCompare(const char *left, const char *right, int length);
extern void fmCopy(const char *from, char *to, int length);
extern void fmClear(void *data, int size);
extern int fmScan(FlashManager *state);
extern int fmRebuild(FlashManager *state);
extern int fmReadBlock(FlashManager *state);
extern int fmWriteBlock(FlashManager *state);

long fmMngInit(long partition, void *work) {
    int info[2];
    char *header;
    int result;
    if (partition < 1 || partition > 4)
        return -7;

    fm = &manager;
    syBtFlGetInfo(partition, info);
    fm->partition = partition;
    fm->address = info[0];
    fm->size = info[1];
    fm->bitmapBlocks = (fm->size + 32767) >> 15;
    fm->blocks = (fm->size >> 6) - 1;
    fm->blocks -= fm->bitmapBlocks;
    fm->work = work;
    fm->command = 0;
    fm->status = 0;
    fm->error = 0;
    result = syBtFlRead(fm->address, fm->header, 64);
    if (result == -1)
        return result;
    header = fm->header;
    if (!fmCompare(header, fmSignature, 12))
        return -8;
    if (fm->partition != header[16])
        return -8;
    if ((unsigned)(fm->mode = header[17]) > 1)
        return -8;
    fmClear(fm->work, fm->size);
    result = fmScan(fm);
    if (result)
        return result;
    return 0;
}

long fmMngFormat(long mode) {
    char *header;
    int result;
    if (!fm)
        return -11;
    if ((unsigned)mode > 1)
        return -6;
    if (syBtFlDeleteSct(fm->address))
        return -3;
    header = fm->header;
    fmCopy(fmSignature, header, 16);
    fm->mode = mode;
    header[17] = mode;
    header[16] = fm->partition;
    if (syBtFlWrite(fm->address, header, 18) != 18)
        return -2;
    fmClear(fm->work, fm->size);
    result = fmScan(fm);
    if (result)
        return result;
    return 0;
}

long fmMngRead(long block, unsigned char *buffer) {
    if (!fm)
        return -11;
    if (fm->command)
        return -9;
    if (block < 0 || block >= fm->blocks)
        return -5;
    fm->command = 1;
    fm->status = 2;
    fm->block = block;
    fm->buffer = buffer;
    return 0;
}

long fmMngWrite(long block, unsigned char *buffer) {
    if (!fm)
        return -11;
    if (fm->command)
        return -9;
    if (block < 0 || block >= fm->blocks)
        return -5;
    fm->command = 2;
    fm->status = 2;
    fm->block = block;
    fm->buffer = buffer;
    fm->phase = 0;
    return 0;
}

long fmMngExecServer(void) {
    int result;
    if (!fm)
        return 0;
    switch (fm->command) {
    case 0:
        break;
    case 1:
        result = fmReadBlock(fm);
        fm->command = 0;
        if (result)
            fm->status = 3;
        else
            fm->status = 1;
        fm->error = result;
        break;
    case 2:
        result = fmWriteBlock(fm);
        if (result == 1)
            break;
        fm->command = 0;
        if (result)
            fm->status = 3;
        else
            fm->status = 1;
        fm->error = result;
        break;
    default:
        fm->command = 0;
        fm->status = 0;
        break;
    }
    return fm->status;
}

long fmMngGetErr(void) {
    if (!fm)
        return -11;
    return fm->error;
}

void fmMngFinish(void) {
    fm = 0;
}

long fmMngRefresh(void) {
    if (!fm)
        return -11;
    if (syBtFlDeleteSct(fm->address) != -1)
        return fmRebuild(fm);
    return -3;
}

long fmMngGetFree(void) {
    if (!fm)
        return -11;
    return fm->blocks - fm->used;
}

#endif
