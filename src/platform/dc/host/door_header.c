#if defined(_WIN32)
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <wincrypt.h>
#else
#define _GNU_SOURCE 1
#include <openssl/sha.h>
#include <pthread.h>
#endif
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "door_header.h"

typedef struct DoorOffset {
    uint32_t map;
    uint32_t offset;
} DoorOffset;

typedef struct DoorTableDescriptor {
    const char *name;
    uint32_t bytes;
    unsigned char hash[32];
    uint32_t first;
    uint32_t count;
} DoorTableDescriptor;

#include "door_tables.inc"

typedef struct DoorTableBinding {
    const void *table;
    const DoorTableDescriptor *descriptor;
    struct DoorTableBinding *next;
} DoorTableBinding;

static DoorTableBinding *bindings;
#if defined(_WIN32)
static SRWLOCK binding_lock = SRWLOCK_INIT;

static int hash_table(const void *table, uint32_t bytes, unsigned char result[32]) {
    HCRYPTPROV provider = 0;
    HCRYPTHASH hash = 0;
    DWORD length = 32;
    int good;

    if (!CryptAcquireContextW(&provider, NULL, NULL, PROV_RSA_AES, CRYPT_VERIFYCONTEXT))
        return 0;
    good = CryptCreateHash(provider, CALG_SHA_256, 0, 0, &hash) &&
        CryptHashData(hash, (const BYTE *)table, bytes, 0) &&
        CryptGetHashParam(hash, HP_HASHVAL, result, &length, 0) && length == 32;
    if (hash)
        CryptDestroyHash(hash);
    CryptReleaseContext(provider, 0);
    return good;
}
#else
static pthread_rwlock_t binding_lock = PTHREAD_RWLOCK_INITIALIZER;
#define AcquireSRWLockExclusive pthread_rwlock_wrlock
#define ReleaseSRWLockExclusive pthread_rwlock_unlock
#define AcquireSRWLockShared pthread_rwlock_rdlock
#define ReleaseSRWLockShared pthread_rwlock_unlock

static int hash_table(const void *table, uint32_t bytes, unsigned char result[32]) {
    return SHA256((const unsigned char *)table, bytes, result) != NULL;
}
#endif

int s2_host_bind_door_table(const void *table, uint32_t original_bytes) {
    DoorTableBinding *binding;
    const DoorTableDescriptor *descriptor = NULL;
    unsigned char hash[32];
    size_t index;
    int known_size = 0;

    AcquireSRWLockExclusive(&binding_lock);
    for (binding = bindings; binding; binding = binding->next) {
        if (binding->table == table) {
            binding->descriptor = NULL;
            break;
        }
    }
    for (index = 0; index < sizeof(descriptors) / sizeof(descriptors[0]); ++index)
        if (descriptors[index].bytes == original_bytes)
            known_size = 1;
    if (!table || !known_size) {
        ReleaseSRWLockExclusive(&binding_lock);
        fprintf(stderr, "UNSUPPORTED DOOR TABLE SIZE %p bytes%u\n", table, original_bytes);
        return 0;
    }
    if (!hash_table(table, original_bytes, hash)) {
        ReleaseSRWLockExclusive(&binding_lock);
        fprintf(stderr, "DOOR TABLE SHA256 FAILED %p bytes%u\n", table, original_bytes);
        return 0;
    }
    for (index = 0; index < sizeof(descriptors) / sizeof(descriptors[0]); ++index) {
        if (descriptors[index].bytes == original_bytes &&
            memcmp(descriptors[index].hash, hash, sizeof(hash)) == 0) {
            descriptor = &descriptors[index];
            break;
        }
    }
    if (!descriptor) {
        ReleaseSRWLockExclusive(&binding_lock);
        fprintf(stderr, "UNSUPPORTED DOOR TABLE REVISION %p bytes%u\n", table, original_bytes);
        return 0;
    }
    if (!binding) {
        binding = (DoorTableBinding *)malloc(sizeof(*binding));
        if (!binding) {
            ReleaseSRWLockExclusive(&binding_lock);
            fprintf(stderr, "DOOR TABLE BINDING ALLOCATION FAILED\n");
            return 0;
        }
        binding->table = table;
        binding->next = bindings;
        bindings = binding;
    }
    binding->descriptor = descriptor;
    ReleaseSRWLockExclusive(&binding_lock);
    return 1;
}

uint32_t s2_host_lookup_door_table(const void *table, uint32_t map) {
    const DoorTableBinding *binding;
    const DoorTableDescriptor *descriptor = NULL;
    uint32_t index;

    AcquireSRWLockShared(&binding_lock);
    for (binding = bindings; binding; binding = binding->next) {
        if (binding->table == table) {
            descriptor = binding->descriptor;
            break;
        }
    }
    if (!descriptor) {
        ReleaseSRWLockShared(&binding_lock);
        fprintf(stderr, "DOOR TABLE LOOKUP WITHOUT VALID BINDING %p map%08x\n", table, map);
        abort();
    }
    for (index = descriptor->first; index < descriptor->first + descriptor->count; ++index) {
        if (offsets[index].map == map) {
            const uint32_t offset = offsets[index].offset;
            ReleaseSRWLockShared(&binding_lock);
            return offset;
        }
    }
    ReleaseSRWLockShared(&binding_lock);
    return 0;
}
