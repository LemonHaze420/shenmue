#pragma once

typedef struct {
    int lastBlock;
    int partition;
    int rootBlock;
    int fatBlock;
    int fatBlocks;
    int directoryBlock;
    int directoryBlocks;
    int hiddenBlock;
    int hiddenBlocks;
    int icon;
    int sort;
    int blockMask;
    int userBlocks;
    int gameBlock;
    int gameBlocks;
    int readPhases;
    int writePhases;
    int readSize;
    int writeSize;
} VMMediaInfo;

typedef struct {
    unsigned short port;
    unsigned char connected;
    unsigned char status;
    unsigned type;
    unsigned char mounted;
    unsigned char ready;
    unsigned char rootLoaded;
    unsigned char fatLoaded;
    unsigned char directoryLoaded;
    unsigned char padding;
    short rootBlocks;
    short fatBlocks;
    short directoryBlocks;
    short headerSize;
    int findIndex;
    VMMediaInfo *media;
    unsigned char *root;
    unsigned char *fat;
    unsigned char *directory;
    unsigned char *work;
    int operation;
    int progress;
    unsigned reserved[4];
    unsigned char directoryDirty[256];
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    unsigned extension[3];
#endif
} VMVolume;

typedef struct {
    unsigned char inUse;
    unsigned char flags;
    unsigned short attributes;
    unsigned mode;
    int executable;
    int index;
    char name[16];
    unsigned char time[8];
    int port;
    int directoryIndex;
    int blocksWritten;
    int blocksLeft;
    int firstBlock;
    int lastBlock;
    int nextBlock;
    unsigned reserved;
} VMFile;

typedef struct {
    unsigned reserved;
    int type;
    unsigned short headerOffset;
    unsigned char flags;
    unsigned char padding;
    int firstBlock;
    char name[16];
    unsigned char time[8];
    int blocks;
} VMDirectoryEntry;

typedef struct {
    unsigned bytes;
    unsigned short blocks;
    unsigned char executable;
    unsigned char flags;
    unsigned short headerOffset;
    unsigned char time[8];
} VMFileInfo;

typedef struct {
    int bigEndian;
    int driveType;
    int singleWork;
    unsigned short (*getWord)(const void *data, int offset);
    void (*setWord)(void *data, int offset, unsigned short value);
} VMDriver;

extern VMVolume vmsfsVolumes[];
