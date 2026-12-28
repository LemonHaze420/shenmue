#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#include <string.h>

#include "vmscmd.h"

int buLastError[8];
BuRequest buVmsCmd[8];
unsigned char buStack0[1024];
unsigned char buStack1[1024];
unsigned char buStack2[1024];
unsigned char buStack3[1024];
unsigned char buStack4[1024];
unsigned char buStack5[1024];
unsigned char buStack6[1024];
unsigned char buStack7[1024];

extern int vmsfb_init(void);
extern void vmsfb_create(void (*fiber)(void), void *stack, unsigned size);
extern void vmsfb_exec(void);
extern void vmsfb_sleep(void);
extern int vmsfs_unmount(int port);
extern int vmsfs_mount(int port);
extern int vmsfs_connect(int port);
extern int vmsfs_format(int port, const void *volume, unsigned data, const void *time, unsigned mode);
extern int vmsfs_fclose(const void *file, unsigned a);
extern int vmsfs_fread(const void *file, unsigned a, unsigned data);
extern int vmsfs_fwrite(const void *file, unsigned a, unsigned data);
extern int vmsfs_fdelete(int port, const char *name);
extern int vmsfs_frename(int port, const char *name, const char *nextName);
extern int vmsfs_xdefrag(int port, unsigned a);
extern int vmsfs_fsetattr(int port, const char *name, unsigned short data, unsigned char count);
extern int vmsfs_load_file(int port, const char *name, unsigned data, unsigned count);
extern int vmsfs_save_file(int port, const char *name, unsigned data, unsigned count, const void *time, unsigned flags);
extern int vmsfs_save_exec_file(int port, const char *name, unsigned data, unsigned count, const void *time, unsigned flags);
extern int vmsfs_read_disk_image(int port, unsigned a);
extern int vmsfs_write_disk_image(int port, unsigned a);
extern int vmsfs_fdelete_ex(int port, unsigned a, unsigned data);
extern int vmsfs_load_file_ex(int port, const char *name, unsigned data, unsigned count, unsigned mode);
extern int vmsfs_rewrite_exec_file(int port, const char *name, unsigned data, unsigned count, unsigned mode);
extern int vmsfs_rewrite_file(int port, const char *name, unsigned data, unsigned count, unsigned mode);
extern int vmsfs_command21(int port, unsigned a);
extern int vmsfs_command22(int port, unsigned a);
extern int vmsfs_command23(int port, unsigned a, unsigned data, unsigned count);

static void vmsfs_c_dispatch(int index);
static void vmsfs_c_fiber0(void);
static void vmsfs_c_fiber1(void);
static void vmsfs_c_fiber2(void);
static void vmsfs_c_fiber3(void);
static void vmsfs_c_fiber4(void);
static void vmsfs_c_fiber5(void);
static void vmsfs_c_fiber6(void);
static void vmsfs_c_fiber7(void);

// @verified - d
int vmsfs_c_init(unsigned drives) {
    buLastError[0] = 0;
    buLastError[1] = 0;
    buLastError[2] = 0;
    buLastError[3] = 0;
    buLastError[4] = 0;
    buLastError[5] = 0;
    buLastError[6] = 0;
    buLastError[7] = 0;
    memset(buVmsCmd, 0, sizeof(buVmsCmd));
    memset(buStack0, '0', sizeof(buStack0));
    memset(buStack1, '1', sizeof(buStack1));
    memset(buStack2, '2', sizeof(buStack2));
    memset(buStack3, '3', sizeof(buStack3));
    memset(buStack4, '4', sizeof(buStack4));
    memset(buStack5, '5', sizeof(buStack5));
    memset(buStack6, '6', sizeof(buStack6));
    memset(buStack7, '7', sizeof(buStack7));
    if (!vmsfb_init())
        return -1;
    if (drives & 1)
        vmsfb_create(vmsfs_c_fiber0, buStack0, sizeof(buStack0));
    if (drives & 2)
        vmsfb_create(vmsfs_c_fiber1, buStack1, sizeof(buStack1));
    if (drives & 4)
        vmsfb_create(vmsfs_c_fiber2, buStack2, sizeof(buStack2));
    if (drives & 8)
        vmsfb_create(vmsfs_c_fiber3, buStack3, sizeof(buStack3));
    if (drives & 16)
        vmsfb_create(vmsfs_c_fiber4, buStack4, sizeof(buStack4));
    if (drives & 32)
        vmsfb_create(vmsfs_c_fiber5, buStack5, sizeof(buStack5));
    if (drives & 64)
        vmsfb_create(vmsfs_c_fiber6, buStack6, sizeof(buStack6));
    if (drives & 128)
        vmsfb_create(vmsfs_c_fiber7, buStack7, sizeof(buStack7));
    return 0;
}

// @verified - d
int vmsfs_c_exit(void) {
    memset(buVmsCmd, 0, sizeof(buVmsCmd));
    return 0;
}

// @verified - d
void vmsfs_c_synch(void) {
    vmsfb_exec();
}

// @verified - d
static void vmsfs_c_fiber0(void) {
    vmsfs_c_dispatch(0);
}

// @verified - d
static void vmsfs_c_fiber1(void) {
    vmsfs_c_dispatch(1);
}

// @verified - d
static void vmsfs_c_fiber2(void) {
    vmsfs_c_dispatch(2);
}

// @verified - d
static void vmsfs_c_fiber3(void) {
    vmsfs_c_dispatch(3);
}

// @verified - d
static void vmsfs_c_fiber4(void) {
    vmsfs_c_dispatch(4);
}

// @verified - d
static void vmsfs_c_fiber5(void) {
    vmsfs_c_dispatch(5);
}

// @verified - d
static void vmsfs_c_fiber6(void) {
    vmsfs_c_dispatch(6);
}

// @verified - d
static void vmsfs_c_fiber7(void) {
    vmsfs_c_dispatch(7);
}

// @verified - d
static void vmsfs_c_dispatch(int index) {
    for (;;) {
        BuRequest *request = &buVmsCmd[index];
        int result;
        unsigned command;
        void *param;
        switch (request->command) {
        case 18:
            request->port = request->device.drive;
            result = vmsfs_connect(request->port);
            break;
        case 1:
            request->port = request->device.drive;
            result = vmsfs_mount(request->port);
            break;
        case 3:
            request->port = request->device.drive;
            result = vmsfs_format(request->port, request->volume, request->data, request->time, request->mode);
            break;
        case 4:
            request->port = request->device.file->port;
            result = vmsfs_fclose(request->device.file, request->a);
            break;
        case 5:
            request->port = request->device.file->port;
            result = vmsfs_fread(request->device.file, request->a, request->data);
            break;
        case 6:
            request->port = request->device.file->port;
            result = vmsfs_fwrite(request->device.file, request->a, request->data);
            break;
        case 7:
            request->port = request->device.drive;
            result = vmsfs_fdelete(request->port, request->name);
            break;
        case 8:
            request->port = request->device.drive;
            result = vmsfs_frename(request->port, request->name, request->nextName);
            break;
        case 10:
            request->port = request->device.drive;
            result = vmsfs_fsetattr(request->port, request->name, (unsigned short)request->data, (unsigned char)request->count);
            break;
        case 9:
            request->port = request->device.drive;
            result = vmsfs_xdefrag(request->port, request->a);
            break;
        case 15:
            request->port = request->device.drive;
            result = vmsfs_read_disk_image(request->port, request->a);
            break;
        case 16:
            request->port = request->device.drive;
            result = vmsfs_write_disk_image(request->port, request->a);
            break;
        case 11:
            request->port = request->device.drive;
            result = vmsfs_load_file(request->port, request->name, request->data, request->count);
            break;
        case 12:
            request->port = request->device.drive;
            result = vmsfs_save_file(request->port, request->name, request->data, request->count, request->time, request->flags);
            break;
        case 13:
            request->port = request->device.drive;
            result = vmsfs_save_exec_file(request->port, request->name, request->data, request->count, request->time, request->flags);
            break;
        case 14:
            request->port = request->device.drive;
            result = vmsfs_load_file_ex(request->port, request->name, request->data, request->count, request->mode);
            break;
        case 17:
            request->port = request->device.drive;
            result = vmsfs_fdelete_ex(request->port, request->a, request->data);
            break;
        case 20:
            request->port = request->device.drive;
            result = vmsfs_rewrite_exec_file(request->port, request->name, request->data, request->count, request->mode);
            break;
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        case 24:
            request->port = request->device.drive;
            result = vmsfs_rewrite_file(request->port, request->name, request->data, request->count, request->mode);
            break;
        case 21:
            request->port = request->device.drive;
            result = vmsfs_command21(request->port, request->a);
            break;
        case 22:
            request->port = request->device.drive;
            result = vmsfs_command22(request->port, request->a);
            break;
        case 23:
            request->port = request->device.drive;
            result = vmsfs_command23(request->port, request->a, request->data, request->count);
            break;
#endif
        case 0:
        default:
            vmsfb_sleep();
            continue;
        }
        if (result == -255)
            vmsfs_unmount(request->port);
        buLastError[index] = result;
        command = request->command;
        param = request->callbackParam;
        request->state = 0;
        request->progress = 0;
        request->command = 0;
        request->status = 0;
        request->port = 0;
        request->device.drive = 0;
        request->a = 0;
        request->data = 0;
        request->count = 0;
        request->mode = 0;
        request->flags = 0;
        if (request->complete)
            request->complete(index, command, result, param);
    }
}

// @verified - d
void vmsfs_c_execcallback(int index, unsigned command, int result) {
    BuRequest *request = &buVmsCmd[index];
    if (request->complete)
        request->complete(index, command, result, request->callbackParam);
}

// @verified - d
void vmsfs_c_progress(int index, unsigned command, int progress, int total) {
    BuRequest *request = &buVmsCmd[index];
    if (request->update)
        request->update(index, command, progress, total);
}

// @verified - d
void vmsfs_c_setcompletecallback(BuCompleteCallback callback) {
    int i;
    for (i = 0; i < 8; ++i)
        buVmsCmd[i].complete = callback;
}

// @verified - d
void vmsfs_c_setprogresscallback(BuProgressCallback callback) {
    int i;
    for (i = 0; i < 8; ++i)
        buVmsCmd[i].update = callback;
}

// @verified - d
void vmsfs_c_setcallbackparam(void *param) {
    int i;
    for (i = 0; i < 8; ++i)
        buVmsCmd[i].callbackParam = param;
}

// @verified - d
int vmsfs_c_getstate(int index) {
    BuRequest *request = &buVmsCmd[index];
    return request->progress;
}

// @verified - d
void vmsfs_c_setfunc(int index, unsigned command) {
    BuRequest *request = &buVmsCmd[index];
    request->command = command;
}

// @verified - d
void vmsfs_c_setparam(int index, int drive, unsigned a, unsigned data, unsigned count, unsigned mode, unsigned flags) {
    BuRequest *request = &buVmsCmd[index];
    request->device.drive = drive;
    request->a = a;
    request->data = data;
    request->count = count;
    request->mode = mode;
    request->flags = flags;
    request->progress = 1;
}

// @verified - d
void vmsfs_c_setvolume(int index, const unsigned char *volume) {
    BuRequest *request = &buVmsCmd[index];
    int i;
    for (i = 0; i < 32; ++i)
        request->volume[i] = volume[i];
}

// @verified - d
void vmsfs_c_setfname(int index, const char *name, const char *nextName) {
    BuRequest *request = &buVmsCmd[index];
    int i;
    for (i = 0; i < 13; ++i)
        request->name[i] = 0;
    for (i = 0; i < 13; ++i)
        request->nextName[i] = 0;
    for (i = 0; i < 12 && name[i]; ++i)
        request->name[i] = name[i];
    for (i = 0; i < 12 && nextName[i]; ++i)
        request->nextName[i] = nextName[i];
}

// @verified - d
void vmsfs_c_settime(int index, const void *time) {
    memcpy(buVmsCmd[index].time, time, sizeof(buVmsCmd[index].time));
}

#endif
