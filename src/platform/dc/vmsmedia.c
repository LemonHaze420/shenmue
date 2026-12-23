#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2 && !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)

#include "vmsfile.h"

extern int vmsfs_checkmedia(int port);
extern int vmsfs_mount(int port);
extern int vmsfs_set_media(int port, unsigned mode);
extern int vmsfs_restore(int port, unsigned mode);
extern int vmsfs_preserve(int port, unsigned mode, unsigned data, unsigned flags);

int vmsfs_command23(int port, unsigned mode, unsigned data, unsigned count) {
    if (!vmsfsVolumes[port].connected)
        return -255;
    if (!vmsfs_checkmedia(port))
        return -255;
    if (!vmsfsVolumes[port].mounted)
        return -255;
    return vmsfs_preserve(port, mode, data, 0);
}

int vmsfs_command21(int port, unsigned mode) {
    int result;
    if (!vmsfsVolumes[port].connected)
        return -255;
    if (!vmsfs_checkmedia(port))
        return -255;
    if (!vmsfsVolumes[port].mounted)
        return -255;
    result = vmsfs_set_media(port, mode);
    if (result)
        return result;
    return vmsfs_mount(port);
}

int vmsfs_command22(int port, unsigned mode) {
    if (!vmsfsVolumes[port].connected)
        return -255;
    if (!vmsfs_checkmedia(port))
        return -255;
    if (!vmsfsVolumes[port].mounted)
        return -255;
    return vmsfs_restore(port, mode);
}

#endif
