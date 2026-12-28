#pragma once

typedef struct {
    unsigned short index;
    char data[60];
    unsigned short crc;
} FlashBlock;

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
    char *buffer;
    FlashBlock record;
} FlashManager;

extern const char fmSignature[];
extern const unsigned short fmCrcTable[256];

extern int syBtFlGetInfo(int partition, int *info);
extern int syBtFlRead(int address, void *data, int size);
extern int syBtFlWrite(int address, const void *data, int size);
extern int syBtFlDeleteSct(int address);
extern int fmCompare(const char *left, const char *right, int length);
extern void fmCopy(const char *from, char *to, int length);
extern void fmCopyWords(const void *from, void *to, int length);
extern void fmClear(void *data, int size);
extern int fmScan(FlashManager *state);
extern int fmRebuild(FlashManager *state);
extern int fmReadBlock(FlashManager *state);
extern int fmWriteBlock(FlashManager *state);
extern int fmCalcCRC(int size, const void *data);
