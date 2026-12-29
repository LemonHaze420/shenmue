#ifndef SHENMUE_S2_EVENTS_EVENT_PAK_H
#define SHENMUE_S2_EVENTS_EVENT_PAK_H

enum EventPakCategory {
    PAK_PACKAGE = 0,
    PAK_PARTITION = 1,
    PAK_TASK = 2,
    PAK_LOAD_AFS_WITH_MODE = 5
};

enum EventPakPackageOp {
    PAK_LOAD = 0,
    PAK_IS_LOAD_PENDING = 2,
    PAK_IS_LOADED = 5,
    PAK_FREE = 6,
    PAK_FINISH_LOADING = 7,
    PAK_LOAD_AFS = 8,
    PAK_FREE_AFS = 12,
    PAK_DESTROY_AFS = 13
};

enum EventPakPartitionOp {
    PAK_MOUNT = 0,
    PAK_UNMOUNT = 1
};

enum EventPakTaskOp {
    PAK_SET_FLAGS = 1,
    PAK_LOAD_NAMED = 2,
    PAK_SET_CURRENT_NAMED = 4,
    PAK_SET_CURRENT_AFS = 5
};

#endif
