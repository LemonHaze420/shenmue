#pragma once

typedef void (*BuCompleteCallback)(int index, unsigned command, int result, void *param);
typedef void (*BuProgressCallback)(int index, unsigned command, int progress, int total);

typedef struct {
    int state;
    int progress;
    unsigned command;
    int status;
    int port;
    union {
        int drive;
        const struct {
            unsigned char directoryEntry[32];
            unsigned int fileInfo[2];
            int port;
        } *file;
    } device;
    unsigned a;
    unsigned data;
    unsigned count;
    unsigned mode;
    unsigned flags;
    char name[16];
    char nextName[16];
    unsigned char volume[32];
    unsigned char time[8];
    BuCompleteCallback complete;
    BuProgressCallback update;
    void *callbackParam;
} BuRequest;

extern BuRequest buVmsCmd[8];
extern void vmsfs_c_progress(int index, unsigned command, int progress, int total);
