#include "kamui.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

KMDWORD kmiFBUnifiedBank = 0;
KMINT32 kmiFBMemorySize = 0x800000;
KMINT32 kmiFBFirstBankBase = 0;
KMINT32 kmiFBBankSize = 0x400000;
KMINT32 kmiFBSecondBankBase = 0x400000;
KMINT32 kmiFBSecondBankSize = 0x400000;
KMFBBANK kmiFBBank[2] = {{{0, 0}, {0, 0}, 0}, {{0, 0}, {0, 0}, 0}};
KMVQBLOCK *kmiVQHead = 0;
KMDWORD kmiFBPairAddress = 0;
KMINT32 kmiFBPairSize = 0;
KMDWORD kmiFBPairReserved[2] = {0, 0};
static KMFBBLOCK kmiFBBlock[2048];
static KMVQBLOCK kmiVQBlock[1024];

#define ALIGN_SIZE(size) \
    if ((size) & 31) { \
        KMINT32 next = (size) + 32; \
        (size) = next - (size) % 32; \
    }

#define FIND_CONTAINING(found, block, bank, start, end) \
    (found) = 0; \
    (block) = kmiFBBank[bank].free.head; \
    while (block) { \
        if ((block)->address <= (start) && (block)->address + (block)->size > (start) && (block)->address <= (end) && \
            (block)->address + (block)->size >= (end)) { \
            (found) = (block); \
            (block) = 0; \
        } else { \
            (block) = (block)->next; \
        } \
    }

#define FIND_BOUNDARY(found, first, block, bank, size, address, state) \
    (first) = 0; \
    (found) = 0; \
    for ((block) = kmiFBBank[bank].free.head; block;) { \
        if ((block)->size >= (size)) { \
            if ((first) == 0) (first) = (block); \
            limit = (block)->address; \
            if (limit & 0x7ff) { \
                (address) = (limit + 0x800) & ~0x7ff; \
                limit += (block)->size; \
                if ((address) < limit && (address) - (block)->address < (size)) { \
                    if (limit - (address) >= (size)) { \
                        (state) = 2; \
                        (found) = (block); \
                        (block) = 0; \
                    } else { \
                        (block) = (block)->next; \
                    } \
                } else { \
                    (state) = 1; \
                    (found) = (block); \
                    (block) = 0; \
                } \
            } else { \
                (address) = (block)->address; \
                (state) = 1; \
                (found) = (block); \
                (block) = 0; \
            } \
        } else { \
            (block) = (block)->next; \
        } \
    } \
    if ((state) == 0 && (first)) { \
        (state) = 1; \
        (found) = (first); \
    }

#define FIND_NEIGHBOUR(found, node, bank, block) \
    (found) = 0; \
    for ((node) = kmiFBBank[bank].free.head; node;) { \
        if ((node)->address == (block)->address + (block)->size || (block)->address == (node)->address + (node)->size) { \
            (found) = (node); \
            (node) = 0; \
        } else { \
            (node) = (node)->next; \
        } \
    }

#define SET_ADDRESS_FLAGS(block, front, back) \
    if (bank == 0) (block)->flags |= (front); \
    else (block)->flags |= (back); \
    if (paired) (block)->flags |= 2; \
    if (held) (block)->flags |= 4

// @verified - d
KMSTATUS kmiFBreset(void) {
    KMFBBLOCK *block, *next;
    KMVQBLOCK *vq, *nextVq;
    KMINT32 i;
    for (block = kmiFBBank[0].free.head; block; block = next) {
        next = block->next;
        kmiFBPutBlock(block);
    }
    for (block = kmiFBBank[0].used.head; block; block = next) {
        next = block->next;
        kmiFBPutBlock(block);
    }
    for (block = kmiFBBank[1].free.head; block; block = next) {
        next = block->next;
        kmiFBPutBlock(block);
    }
    for (block = kmiFBBank[1].used.head; block; block = next) {
        next = block->next;
        kmiFBPutBlock(block);
    }
    for (i = 0; i < 2048; ++i) kmiFBBlock[i].flags = 0;
    kmiFBBank[0].used.head = 0;
    kmiFBBank[0].used.tail = 0;
    kmiFBBank[0].free.head = 0;
    kmiFBBank[0].free.tail = 0;
    kmiFBBank[0].freeSize = 0;
    kmiFBBank[1].used.head = 0;
    kmiFBBank[1].used.tail = 0;
    kmiFBBank[1].free.head = 0;
    kmiFBBank[1].free.tail = 0;
    kmiFBBank[1].freeSize = 0;
    for (vq = kmiVQHead; vq; vq = nextVq) {
        nextVq = vq->next;
        kmiVQPutBlock(vq);
    }
    kmiVQHead = 0;
    return 0;
}

// @verified - d
KMSTATUS kmiFBalloc(KMINT32 size, KMSURFACEDESC *surface) {
    KMSTATUS status;
    ALIGN_SIZE(size);
    if (kmiFBPairSize != size) {
        if ((kmiDeviceExtension.x8 & 4) && kmiFBBank[0].freeSize < kmiFBBank[1].freeSize) status = kmiFBAllocFirstFit(1, size * 2, surface, 8);
        else status = kmiFBAllocFirstFit(0, size * 2, surface, 8);
        if (status == 0) {
            kmiFBPairSize = size;
            kmiFBPairAddress = (KMDWORD)surface->pSurface;
            surface->dwTextureSize = size;
            surface->pSurface = (KMDWORD *)kmiConvertAddress64To32((KMDWORD)surface->pSurface);
        }
        return status;
    }
    surface->dwTextureSize = size;
    surface->pSurface = (KMDWORD *)kmiConvertAddress64To32(kmiFBPairAddress + 4);
    kmiFBPairSize = 0;
    kmiFBPairAddress = 0;
    return 0;
}

// @verified - d
KMSTATUS kmiFBallocEx(KMINT32 size, KMSURFACEDESC *front, KMSURFACEDESC *back) {
    KMSTATUS status;
    KMDWORD address;
    ALIGN_SIZE(size);
    if ((kmiDeviceExtension.x8 & 4) && kmiFBBank[0].freeSize <= kmiFBBank[1].freeSize) status = kmiFBAllocFirstFit(1, size * 2, front, 8);
    else status = kmiFBAllocFirstFit(0, size * 2, front, 8);
    if (status == 0) {
        address = (KMDWORD)front->pSurface;
        front->dwTextureSize = size;
        front->pSurface = (KMDWORD *)kmiConvertAddress64To32(address);
        back->dwTextureSize = size;
        back->pSurface = (KMDWORD *)kmiConvertAddress64To32(address + 4);
    }
    return status;
}

// @verified - d
KMSTATUS kmiTAallocEx(KMINT32 size, KMDWORD *first, KMDWORD *second) {
    KMSTATUS status;
    KMDWORD address;
    ALIGN_SIZE(size);
    status = kmiFBAllocFirstFit(0, size * 2, first, 0x2000);
    if (status == 0) {
        address = *first;
        *first = kmiConvertAddress64To32(address);
        *second = kmiConvertAddress64To32(address + 4);
    }
    return status;
}

// @verified - d
KMSTATUS kmiTXalloc(KMINT32 size, KMSURFACEDESC *surface) {
    KMINT32 front, back;
    KMSTATUS status;
    if (kmiDeviceExtension.x8 & 4) {
        kmiFBgetfreememEx(&front, &back);
        if (front < back) status = kmiFBAllocBestFit(1, size, surface);
        else status = kmiFBAllocBestFit(0, size, surface);
    } else {
        status = kmiFBAllocBestFit(1, size, surface);
    }
    return status;
}

// @verified - d
KMSTATUS kmiCBalloc(KMINT32 size, KMSURFACEDESC *front, KMSURFACEDESC *back) {
    KMSTATUS status;
    KMINT32 address = kmiFBFindPairAddress(size, front);
    if (address == -1) return 3;
    status = kmiFBAllocAddress(0, address, size, front, 1, 1);
    if (status) return status;
    status = kmiFBAllocAddress(1, address + kmiFBBankSize, size, back, 1, 1);
    if (status) kmiFBfree((KMINT32)front->pSurface);
    return status;
}

// @verified - d
KMSTATUS kmiABSalloc(KMINT32 size, KMSURFACEDESC *surface) {
    KMSTATUS status;
    KMINT32 address = (KMINT32)surface->pSurface;
    if (address < kmiFBSecondBankBase) status = kmiFBAllocAddress(0, address, size, surface, 0, 1);
    else status = kmiFBAllocAddress(1, address, size, surface, 0, 1);
    return status;
}

// @verified - d
KMSTATUS kmiMIPalloc(KMINT32 size, KMSURFACEDESC *surface) {
    KMSURFACEDESC half;
    KMFBBLOCK *block;
    KMINT32 address;
    KMSTATUS status;
    ALIGN_SIZE(size);
    block = kmiFBFindHalf(0, size, surface);
    if (block == 0) block = kmiFBFindHalf(1, size, surface);
    if (block) {
        surface->pSurface = (KMDWORD *)block->address;
        block->owner = surface;
        block->flags |= 4;
        return 0;
    }
    address = kmiFBFindPairAddress(size, surface);
    if (address == -1) return 3;
    status = kmiFBAllocAddress(0, address, size, surface, 1, 1);
    if (status) return status;
    return kmiFBAllocAddress(1, address + kmiFBBankSize, size, &half, 1, 0);
}

// @verified - d
KMSTATUS kmiVQalloc(KMSURFACEDESC *surface) {
    KMVQINFO info;
    KMINT32 front, back;
    KMVQBLOCK *found, *block;
    KMDWORD i, slot;
    KMINT32 size;
    KMSTATUS status;
    kmiVQGetInfo(&info, surface);
    found = 0;
    block = kmiVQHead;
    while (block) {
        if ((block->flags & 0xf000) == info.type) {
            for (i = 0; i < info.count; ++i) {
                if (block->slot[i] == 0) {
                    found = block;
                    slot = i;
                    i = info.count;
                    block = 0;
                }
            }
        }
        if (found == 0) block = block->next;
    }
    if (found == 0) {
        found = kmiVQGetBlock();
        if (found == 0) return 3;
        for (i = 0; i < 16; ++i) found->slot[i] = 0;
        slot = 0;
        kmiVQLinkHead(&kmiVQHead, found);
        found->flags |= info.type;
        size = info.size;
        if (kmiDeviceExtension.x8 & 4) {
            kmiFBgetfreememEx(&front, &back);
            if (front < back) status = kmiVQAllocBoundary(1, size, found);
            else status = kmiVQAllocBoundary(0, size, found);
        } else {
            status = kmiVQAllocBoundary(1, size, found);
        }
        if (status) {
            kmiVQPutBlock(found);
            return 3;
        }
    }
    surface->pSurface = found->address + slot * (info.stride >> 2);
    found->slot[slot] = surface;
    found->flags |= 2;
    return 0;
}

// @verified - d
KMSTATUS kmiFBfree(KMINT32 address) {
    KMINT16 bank, otherBank;
    KMFBBLOCK *block, *other;
    KMINT32 otherAddress;
    block = kmiFBFindUsed(address, &bank);
    if (block == 0) return 7;
    if (block->flags & 2) {
        if (bank == 0) otherAddress = address + kmiFBBankSize;
        else otherAddress = address - kmiFBBankSize;
        other = kmiFBFindUsed(otherAddress, &otherBank);
        if (other == 0) {
            kmiFBReleaseUsed(bank, block);
            return 0;
        }
        if (other->flags & 4) {
            block->flags &= ~4;
            return 0;
        }
        kmiFBReleaseUsed(bank, block);
        return kmiFBReleaseUsed(otherBank, other);
    }
    return kmiFBReleaseUsed(bank, block);
}

// @verified - d
KMSTATUS kmiFBfreeEx(KMDWORD first, KMDWORD second) {
    KMSTATUS status = kmiFBfree(kmiConvertAddress32To64(first));
    if (status) status = kmiFBfree(kmiConvertAddress32To64(second));
    return status;
}

// @verified - d
KMSTATUS kmiVQFBfree(KMSURFACEDESC *surface) {
    KMVQINFO info;
    KMVQBLOCK *found, *block;
    KMDWORD i, slot;
    KMSTATUS status;
    KMINT32 used;
    kmiVQGetInfo(&info, surface);
    found = 0;
    block = kmiVQHead;
    while (block) {
        if ((block->flags & 0xf000) == info.type) {
            for (i = 0; i < info.count; ++i) {
                if (block->slot[i] && block->address + i * (info.stride >> 2) == surface->pSurface) {
                    found = block;
                    slot = i;
                    i = info.count;
                    block = 0;
                }
            }
        }
        if (found == 0) block = block->next;
    }
    if (found) {
        found->slot[slot] = 0;
        used = 0;
        for (i = 0; i < info.count; ++i) {
            if (found->slot[i]) used = 1;
        }
        if (used == 0) {
            status = kmiFBfree((KMINT32)found->address);
            if (status) return status;
            kmiVQUnlink(&kmiVQHead, found);
            kmiVQPutBlock(found);
        }
        return 0;
    }
    return 7;
}

// @verified - d
KMSTATUS kmiFBgetfreemem(KMINT32 *frontFree, KMINT32 *backFree, KMINT32 *vqFree, KMINT32 *largest) {
    KMINT32 backUnheld = 0, frontUnheld = 0, back = 0, front = 0, backMax = 0, frontMax = 0, vq = 0;
    KMFBBLOCK *block;
    KMVQBLOCK *vqBlock;
    KMWORD type;
    KMINT32 i, size, count;
    for (block = kmiFBBank[0].free.head; block; block = block->next) {
        if (block->size > frontMax) frontMax = block->size;
        front += block->size;
    }
    for (block = kmiFBBank[0].used.head; block; block = block->next) {
        if ((block->flags & 4) == 0) {
            if (block->size > frontMax) frontMax = block->size;
            frontUnheld += block->size;
        }
    }
    for (block = kmiFBBank[1].free.head; block; block = block->next) {
        if (block->size > backMax) backMax = block->size;
        back += block->size;
    }
    for (block = kmiFBBank[1].used.head; block; block = block->next) {
        if ((block->flags & 4) == 0) {
            if (block->size > backMax) backMax = block->size;
            backUnheld += block->size;
        }
    }
    for (vqBlock = kmiVQHead; vqBlock; vqBlock = vqBlock->next) {
        type = vqBlock->flags & 0xf000;
        switch (type) {
        case 0x1000:
            size = 144;
            count = 16;
            break;
        case 0x2000:
            size = 160;
            count = 16;
            break;
        case 0x3000:
            size = 192;
            count = 16;
            break;
        case 0x4000:
            size = 224;
            count = 16;
            break;
        case 0x5000:
            size = 512;
            count = 8;
            break;
        case 0x6000:
            size = 864;
            count = 4;
            break;
        case 0x7000:
            size = 2048;
            count = 2;
            break;
        case 0x8000:
            size = 3424;
            count = 1;
            break;
        default:
            size = 0;
            count = 0;
            break;
        }
        for (i = 0; i < count; ++i) {
            if (vqBlock->slot[i] == 0) vq += size;
        }
    }
    *frontFree = front + frontUnheld;
    *backFree = back + backUnheld;
    *vqFree = vq;
    *largest = frontMax < backMax ? backMax : frontMax;
    return 0;
}

// @verified - d
KMSTATUS kmiFBgetfreememEx(KMINT32 *front, KMINT32 *back) {
    KMINT32 backMax = 0, frontMax = 0;
    KMFBBLOCK *block = (KMFBBLOCK *)&kmiFBBank[0];
    while ((block = block->next) != 0) {
        if (block->size > frontMax) frontMax = block->size;
    }
    for (block = kmiFBBank[0].used.head; block; block = block->next) {
        if ((block->flags & 4) == 0 && block->size > frontMax) frontMax = block->size;
    }
    for (block = kmiFBBank[1].free.head; block; block = block->next) {
        if (block->size > backMax) backMax = block->size;
    }
    for (block = kmiFBBank[1].used.head; block; block = block->next) {
        if ((block->flags & 4) == 0 && block->size > backMax) backMax = block->size;
    }
    *front = frontMax;
    *back = backMax;
    return 0;
}

// @verified - d
KMSTATUS kmiFBSortQueue(void) {
    kmiFBSortList(&kmiFBBank[0].used.head, &kmiFBBank[0].used.tail);
    kmiFBSortList(&kmiFBBank[1].used.head, &kmiFBBank[1].used.tail);
    kmiFBSortList(&kmiFBBank[0].free.head, &kmiFBBank[0].free.tail);
    kmiFBSortList(&kmiFBBank[1].free.head, &kmiFBBank[1].free.tail);
    return 0;
}

// @verified - d
KMINT32 kmiFBGetBoundaryAddress(KMFBBLOCK *block, KMDWORD size, KMSURFACEDESC *surface) {
    KMDWORD aligned = (block->address + 0x800) & ~0x7ff;
    KMDWORD end = block->address + block->size;
    KMDWORD start, margin;
    KMINT32 result;
    if (size <= 0x2b0) {
        if (aligned >= end) result = block->address;
        else if (aligned - block->address >= size) result = block->address;
        else if (end - aligned >= size) result = aligned;
        else result = -1;
    } else {
        if (aligned - block->address >= 0x2b0) {
            margin = 0x2b0;
            if (aligned - (block->address + margin) + size <= end) {
                aligned -= margin;
                result = aligned;
            } else {
                result = -1;
            }
        } else {
            aligned += 0x800;
            start = block->address;
            margin = 0x2b0;
            if (aligned - (start + margin) + size <= end) {
                aligned -= margin;
                result = aligned;
            } else {
                result = -1;
            }
        }
    }
    return result;
}

// @verified - d
KMINT32 kmiFBFindPairAddress(KMINT32 size, KMSURFACEDESC *surface) {
    KMINT32 candidate = 0;
    KMINT32 state = 0;
    KMINT32 address, last;
    KMFBBLOCK *block;
    ALIGN_SIZE(size);
    for (block = kmiFBBank[0].free.head; block; block = block->next) {
        if (block->size >= size) {
            last = block->size - size + block->address;
            if ((surface->fSurfaceFlags & 1) && !(surface->fSurfaceFlags & 40)) {
                KMINT32 boundary = kmiFBGetBoundaryAddress(block, size, surface);
                if (boundary >= 0) {
                    for (address = boundary; address <= last; address += 0x800) {
                        if (kmiFBCheckFreeRange(1, address + kmiFBBankSize, size) == 0) return address;
                    }
                }
                state = 2;
                if (candidate == 0) {
                    for (address = block->address; address <= last; address += 32) {
                        if (kmiFBCheckFreeRange(1, address + kmiFBBankSize, size) == 0) {
                            candidate = address;
                            address = last;
                        }
                    }
                }
            } else {
                state = 1;
                for (address = block->address; address <= last; address += 32) {
                    if (kmiFBCheckFreeRange(1, address + kmiFBBankSize, size) == 0) return address;
                }
            }
        }
    }
    if (state == 2 && candidate) return candidate;
    return -1;
}

// @verified - d
KMSTATUS kmiFBCheckFreeRange(KMINT16 bank, KMINT32 address, KMINT32 size) {
    KMFBBLOCK *found, *node;
    KMINT32 end = address + size;
    ALIGN_SIZE(size);
    FIND_CONTAINING(found, node, bank, address, end);
    if (found == 0) return 3;
    return 0;
}

// @verified - d
KMSTATUS kmiFBAllocAddress(KMINT16 bank, KMINT32 address, KMINT32 size, KMSURFACEDESC *surface, KMINT32 paired, KMINT32 held) {
    KMFBBLOCK *found, *node, *block, *rest;
    KMINT32 end = address + size;
    KMINT32 oldSize, remaining;
    ALIGN_SIZE(size);
    FIND_CONTAINING(found, node, bank, address, end);
    if (found == 0) return 3;
    if (found->size == size) {
        kmiFBUnlink(&kmiFBBank[bank].free.head, &kmiFBBank[bank].free.tail, found);
        kmiFBLinkHead(&kmiFBBank[bank].used.head, &kmiFBBank[bank].used.tail, found);
        surface->pSurface = (KMDWORD *)found->address;
        found->owner = surface;
        found->flags = 1;
        SET_ADDRESS_FLAGS(found, 0x80, 0x100);
        kmiFBBank[bank].freeSize -= found->size;
        return 0;
    }
    if (found->address == address) {
        block = kmiFBGetBlock();
        if (block == 0) return 3;
        block->address = found->address;
        block->size = size;
        remaining = found->size - size;
        found->size = remaining;
        found->address += size;
        kmiFBLinkHead(&kmiFBBank[bank].used.head, &kmiFBBank[bank].used.tail, block);
        surface->pSurface = (KMDWORD *)block->address;
        block->owner = surface;
        SET_ADDRESS_FLAGS(block, 0x80, 0x100);
        kmiFBBank[bank].freeSize -= block->size;
        return 0;
    }
    if (found->address + found->size == end) {
        block = kmiFBGetBlock();
        if (block == 0) return 3;
        remaining = found->size - size;
        found->size = remaining;
        block->address = address;
        block->size = size;
        kmiFBLinkHead(&kmiFBBank[bank].used.head, &kmiFBBank[bank].used.tail, block);
        surface->pSurface = (KMDWORD *)block->address;
        block->owner = surface;
        SET_ADDRESS_FLAGS(block, 0x80, 0x100);
        kmiFBBank[bank].freeSize -= block->size;
        return 0;
    }
    block = kmiFBGetBlock();
    if (block == 0) return 3;
    rest = kmiFBGetBlock();
    if (rest == 0) {
        kmiFBPutBlock(block);
        return 3;
    }
    oldSize = found->size;
    remaining = address - found->address;
    found->size = remaining;
    block->address = address;
    block->size = size;
    kmiFBLinkHead(&kmiFBBank[bank].used.head, &kmiFBBank[bank].used.tail, block);
    rest->address = address + size;
    rest->size = oldSize - (remaining + size);
    kmiFBLinkAfter(&kmiFBBank[bank].free.tail, rest, kmiFBBank[bank].free.tail);
    surface->pSurface = (KMDWORD *)block->address;
    block->owner = surface;
    SET_ADDRESS_FLAGS(block, 0x80, 0x100);
    kmiFBBank[bank].freeSize -= block->size;
    return 0;
}

// @verified - d
KMSTATUS kmiFBAllocFirstFit(KMINT16 bank, KMINT32 size, void *owner, KMINT16 kind) {
    KMFBBLOCK *found, *node, *block;
    KMSURFACEDESC *surface;
    KMDWORD *address;
    ALIGN_SIZE(size);
    found = 0;
    node = kmiFBBank[bank].free.head;
    while (node) {
        if (node->size >= size) {
            found = node;
            node = 0;
        } else {
            node = node->next;
        }
    }
    if (found == 0) return 3;
    if (found->size == size) {
        kmiFBUnlink(&kmiFBBank[bank].free.head, &kmiFBBank[bank].free.tail, found);
        kmiFBLinkHead(&kmiFBBank[bank].used.head, &kmiFBBank[bank].used.tail, found);
        found->flags = 1;
        switch (kind) {
        case 8:
            surface = owner;
            surface->pSurface = (KMDWORD *)found->address;
            found->owner = surface;
            found->flags |= 8;
            break;
        case 0x2000:
            address = owner;
            *address = found->address;
            found->owner = address;
            found->flags |= 0x2000;
            break;
        default:
            return 3;
        }
        found->flags |= 4;
        kmiFBBank[bank].freeSize -= found->size;
        return 0;
    }
    block = kmiFBGetBlock();
    if (block == 0) return 3;
    block->address = found->address;
    block->size = size;
    found->size -= size;
    found->address += size;
    kmiFBLinkHead(&kmiFBBank[bank].used.head, &kmiFBBank[bank].used.tail, block);
    switch (kind) {
    case 8:
        surface = owner;
        surface->pSurface = (KMDWORD *)block->address;
        block->owner = surface;
        block->flags |= 8;
        break;
    case 0x2000:
        address = owner;
        *address = block->address;
        block->owner = address;
        block->flags |= 0x2000;
        break;
    default:
        return 3;
    }
    block->flags |= 4;
    kmiFBBank[bank].freeSize -= block->size;
    return 0;
}

// @verified - d
KMSTATUS kmiFBAllocBestFit(KMINT16 bank, KMINT32 size, KMSURFACEDESC *surface) {
    KMFBBLOCK *found, *node, *block;
    KMINT32 best;
    ALIGN_SIZE(size);
    found = 0;
    node = kmiFBBank[bank].free.head;
    if (node) {
        best = kmiFBBankSize;
        do {
            if (node->size >= size && best > node->size) {
                found = node;
                best = node->size;
            }
            node = node->next;
        } while (node);
    }
    if (found == 0) return 3;
    if (found->size == size) {
        kmiFBUnlink(&kmiFBBank[bank].free.head, &kmiFBBank[bank].free.tail, found);
        kmiFBLinkHead(&kmiFBBank[bank].used.head, &kmiFBBank[bank].used.tail, found);
        surface->pSurface = (KMDWORD *)found->address;
        found->owner = surface;
        found->flags = 1;
        if (bank == 0) found->flags |= 32;
        else found->flags |= 64;
        found->flags |= 4;
        kmiFBBank[bank].freeSize -= found->size;
        return 0;
    }
    block = kmiFBGetBlock();
    if (block == 0) return 3;
    block->address = found->address;
    block->size = size;
    found->size -= size;
    found->address += size;
    kmiFBLinkHead(&kmiFBBank[bank].used.head, &kmiFBBank[bank].used.tail, block);
    surface->pSurface = (KMDWORD *)block->address;
    block->owner = surface;
    if (bank == 0) block->flags |= 32;
    else block->flags |= 64;
    block->flags |= 4;
    kmiFBBank[bank].freeSize -= block->size;
    return 0;
}

// @verified - d
KMSTATUS kmiFBAllocBoundary(KMINT16 bank, KMINT32 size, KMSURFACEDESC *surface) {
    KMFBBLOCK *found, *first, *node, *block;
    KMINT32 address, limit;
    KMINT32 state = 0;
    ALIGN_SIZE(size);
    FIND_BOUNDARY(found, first, node, bank, size, address, state);
    if (found == 0) return 3;
    if (state == 2) return kmiFBAllocAddress(bank, address, size, surface, 0, 1);
    if (found->size == size) {
        kmiFBUnlink(&kmiFBBank[bank].free.head, &kmiFBBank[bank].free.tail, found);
        kmiFBLinkHead(&kmiFBBank[bank].used.head, &kmiFBBank[bank].used.tail, found);
        surface->pSurface = (KMDWORD *)found->address;
        found->owner = surface;
        found->flags = 1;
        if (bank == 0) found->flags |= 32;
        else found->flags |= 64;
        found->flags |= 4;
        kmiFBBank[bank].freeSize -= found->size;
        return 0;
    }
    block = kmiFBGetBlock();
    if (block == 0) return 3;
    block->address = found->address;
    block->size = size;
    found->size -= size;
    found->address += size;
    kmiFBLinkHead(&kmiFBBank[bank].used.head, &kmiFBBank[bank].used.tail, block);
    surface->pSurface = (KMDWORD *)block->address;
    block->owner = surface;
    if (bank == 0) block->flags |= 32;
    else block->flags |= 64;
    block->flags |= 4;
    kmiFBBank[bank].freeSize -= block->size;
    return 0;
}

// @verified - d
KMSTATUS kmiVQAllocBoundary(KMINT16 bank, KMINT32 size, KMVQBLOCK *vq) {
    KMFBBLOCK *found, *first, *node, *block;
    KMINT32 address, limit;
    KMINT32 state = 0;
    ALIGN_SIZE(size);
    FIND_BOUNDARY(found, first, node, bank, size, address, state);
    if (found == 0) return 3;
    if (state == 2) return kmiVQAllocAddress(bank, address, size, vq, 0, 1);
    if (found->size == size) {
        kmiFBUnlink(&kmiFBBank[bank].free.head, &kmiFBBank[bank].free.tail, found);
        kmiFBLinkHead(&kmiFBBank[bank].used.head, &kmiFBBank[bank].used.tail, found);
        vq->address = (KMDWORD *)found->address;
        found->owner = vq;
        found->flags = 1;
        if (bank == 0) found->flags |= 0x200;
        else found->flags |= 0x400;
        found->flags |= 4;
        kmiFBBank[bank].freeSize -= found->size;
        return 0;
    }
    block = kmiFBGetBlock();
    if (block == 0) return 3;
    block->address = found->address;
    block->size = size;
    found->size -= size;
    found->address += size;
    kmiFBLinkHead(&kmiFBBank[bank].used.head, &kmiFBBank[bank].used.tail, block);
    vq->address = (KMDWORD *)block->address;
    block->owner = vq;
    if (bank == 0) block->flags |= 0x200;
    else block->flags |= 0x400;
    block->flags |= 4;
    kmiFBBank[bank].freeSize -= block->size;
    return 0;
}

// @verified - d
KMFBBLOCK *kmiFBFindHalf(KMINT16 bank, KMINT32 size, KMSURFACEDESC *surface) {
    KMINT16 otherBank;
    KMFBBLOCK *found, *block, *other;
    KMINT32 otherAddress;
    KMINT32 best = kmiFBMemorySize;
    found = 0;
    for (block = kmiFBBank[bank].used.head; block; block = block->next) {
        if ((block->flags & 2) && !(block->flags & 4) && ((block->flags & 0x80) || (block->flags & 0x100)) && block->size >= size &&
            block->size < best) {
            if (bank == 0) otherAddress = block->address + kmiFBBankSize;
            else otherAddress = block->address - kmiFBBankSize;
            other = kmiFBFindUsed(otherAddress, &otherBank);
            if (other && ((KMSURFACEDESC *)other->owner)->fSurfaceFlags == surface->fSurfaceFlags) {
                found = block;
                best = found->size;
            }
        }
    }
    return found;
}

// @verified - d
KMFBBLOCK *kmiFBFindUsed(KMINT32 address, KMINT16 *bank) {
    KMFBBLOCK *found, *block;
    if (address < kmiFBSecondBankBase) *bank = 0;
    else *bank = 1;
    found = 0;
    block = kmiFBBank[*bank].used.head;
    while (block) {
        if (block->address == address) {
            found = block;
            block = 0;
        } else {
            block = block->next;
        }
    }
    return found;
}

// @verified - d
KMSTATUS kmiFBReleaseUsed(KMINT16 bank, KMFBBLOCK *block) {
    KMFBBLOCK *found, *node;
    block->flags &= ~4;
    kmiFBUnlink(&kmiFBBank[bank].used.head, &kmiFBBank[bank].used.tail, block);
    kmiFBBank[bank].freeSize += block->size;
    FIND_NEIGHBOUR(found, node, bank, block);
    if (found) {
        do {
            if (found->address == block->address + block->size) found->address = block->address;
            found->size += block->size;
            kmiFBPutBlock(block);
            kmiFBUnlink(&kmiFBBank[bank].free.head, &kmiFBBank[bank].free.tail, found);
            block = found;
            FIND_NEIGHBOUR(found, node, bank, block);
        } while (found);
        kmiFBLinkHead(&kmiFBBank[bank].free.head, &kmiFBBank[bank].free.tail, block);
    } else {
        kmiFBLinkHead(&kmiFBBank[bank].free.head, &kmiFBBank[bank].free.tail, block);
    }
    return 0;
}

// @verified - d
KMFBBLOCK *kmiFBGetBlock(void) {
    KMINT32 i;
    for (i = 0; i < 2048; ++i) {
        if ((kmiFBBlock[i].flags & 1) == 0) {
            kmiFBBlock[i].flags = 1;
            return &kmiFBBlock[i];
        }
    }
    return 0;
}

// @verified - d
void kmiFBPutBlock(KMFBBLOCK *block) {
    KMINT32 i;
    for (i = 0; i < 2048; ++i) {
        if (&kmiFBBlock[i] == block) kmiFBBlock[i].flags &= ~1;
    }
}

// @verified - d
void kmiFBLinkHead(KMFBBLOCK **head, KMFBBLOCK **tail, KMFBBLOCK *block) {
    if (*head == 0) {
        block->previous = 0;
        block->next = 0;
        *head = block;
        *tail = block;
    } else {
        KMFBBLOCK *first = *head;
        block->previous = first->previous;
        block->next = *head;
        first->previous = block;
        *head = block;
    }
}

// @verified - d
void kmiFBLinkAfter(KMFBBLOCK **tail, KMFBBLOCK *block, KMFBBLOCK *after) {
    if (after->next == 0) {
        *tail = block;
        block->previous = after;
        block->next = 0;
    } else {
        after->next->previous = block;
        block->previous = after;
        block->next = after->next;
    }
    after->next = block;
}

// @verified - d
void kmiFBUnlink(KMFBBLOCK **head, KMFBBLOCK **tail, KMFBBLOCK *block) {
    KMFBBLOCK *previous = block->previous, *next = block->next;
    if (previous == 0) *head = next;
    else previous->next = block->next;
    if (block->next == 0) *tail = block->previous;
    else next->previous = block->previous;
}

// @verified - d
void kmiFBMoveMemory(KMINT32 destination, KMINT32 source, KMDWORD size) {
    KMBYTE buffer[2048];
    KMBYTE *line;
    KMINT32 i;
    if (size > 2048) do {
        kmiCopyFromFrameBuffer(buffer, source, 2048);
        for (line = buffer, i = 0; i < 64; ++i) {
            kmyPurgeCache(line);
            line += 32;
        }
        kmiCopyToFrameBuffer(destination, buffer, 2048);
        source += 2048;
        destination += 2048;
        size -= 2048;
    } while (size > 2048);
    kmiCopyFromFrameBuffer(buffer, source, size);
    for (line = buffer, i = 0; i < 64; ++i) {
        kmyPurgeCache(line);
        line += 32;
    }
    kmiCopyToFrameBuffer(destination, buffer, size);
}

// @verified - d
void kmiFBSortList(KMFBBLOCK **head, KMFBBLOCK **tail) {
    KMFBBLOCK *block, *highest;
    KMINT32 count = 0;
    KMINT32 i, j, remaining;
    if (*head == 0) return;
    highest = block = *head;
    while (block) {
        if (block->address > highest->address) highest = block;
        block = block->next;
        ++count;
    }
    if (count <= 1) return;
    if (*tail != highest) {
        kmiFBUnlink(head, tail, highest);
        kmiFBLinkAfter(tail, highest, *tail);
    }
    count -= 2;
    remaining = count;
    for (i = 0; i < count; ++i) {
        highest = block = *head;
        for (j = 0; j < remaining; ++j) {
            block = block->next;
            if (block->address > highest->address) highest = block;
        }
        if (block != highest) {
            kmiFBUnlink(head, tail, highest);
            kmiFBLinkAfter(tail, highest, block);
        }
        --remaining;
    }
}

// @verified - d
KMSTATUS kmiFBCompact(KMFBBLOCK **freeHead, KMFBBLOCK **freeTail, KMFBBLOCK **usedHead, KMFBBLOCK **usedTail) {
    KMFBBLOCK *freeBlock, *usedBlock, *gap, *previous, *next;
    KMSURFACEDESC *surface;
    KMDWORD delta;
    KMINT32 kind, i;
    freeBlock = *freeHead;
    usedBlock = *usedHead;
    if (freeBlock == 0 || usedBlock == 0) return 0;
    do {
        kind = 0;
        if ((usedBlock->flags & 0x20) || (usedBlock->flags & 0x40) || ((usedBlock->flags & 0x80) && !(usedBlock->flags & 2)) ||
            ((usedBlock->flags & 0x100) && !(usedBlock->flags & 2)))
            kind = 1;
        if ((usedBlock->flags & 0x200) || (usedBlock->flags & 0x400) || ((usedBlock->flags & 0x800) && !(usedBlock->flags & 2)) ||
            ((usedBlock->flags & 0x1000) && !(usedBlock->flags & 2)))
            kind = 2;
        if (kind) {
            if (freeBlock->address + freeBlock->size == usedBlock->address) {
                if (freeBlock->address & 31) {
                    gap = kmiFBGetBlock();
                    if (gap == 0) return 3;
                    gap->address = freeBlock->address;
                    freeBlock->address = (freeBlock->address + 31) & ~31;
                    gap->size = freeBlock->address - gap->address;
                    freeBlock->size -= gap->size;
                    previous = freeBlock->previous;
                    if (previous == 0) kmiFBLinkHead(freeHead, freeTail, gap);
                    else kmiFBLinkAfter(freeTail, gap, previous);
                }
                kmiFBMoveMemory(freeBlock->address, usedBlock->address, usedBlock->size);
                delta = usedBlock->address - freeBlock->address;
                usedBlock->address = freeBlock->address;
                freeBlock->address += usedBlock->size;
                if (kind == 1) {
                    ((KMSURFACEDESC *)usedBlock->owner)->pSurface = (KMDWORD *)usedBlock->address;
                } else {
                    ((KMVQBLOCK *)usedBlock->owner)->address = (KMDWORD *)usedBlock->address;
                    for (i = 0; i < 16; ++i) {
                        surface = ((KMVQBLOCK *)usedBlock->owner)->slot[i];
                        if (surface) surface->pSurface -= delta >> 2;
                    }
                }
                next = freeBlock->next;
                if (next && freeBlock->address + freeBlock->size == next->address) {
                    freeBlock->size += next->size;
                    kmiFBUnlink(freeHead, freeTail, next);
                    kmiFBPutBlock(next);
                }
            }
            while (usedBlock && freeBlock->address > usedBlock->address) usedBlock = usedBlock->next;
            if (usedBlock == 0) return 0;
        } else {
            while (freeBlock && freeBlock->address < usedBlock->address) freeBlock = freeBlock->next;
            if (freeBlock == 0) return 0;
            while (usedBlock && freeBlock->address > usedBlock->address) usedBlock = usedBlock->next;
            if (usedBlock == 0) return 0;
        }
    } while (freeBlock);
    return 0;
}

// @verified - d
KMSTATUS kmiVQAllocAddress(KMINT16 bank, KMINT32 address, KMINT32 size, KMVQBLOCK *vq, KMINT32 paired, KMINT32 held) {
    KMFBBLOCK *found, *node, *block, *rest;
    KMINT32 end = address + size;
    KMINT32 oldSize, remaining;
    ALIGN_SIZE(size);
    FIND_CONTAINING(found, node, bank, address, end);
    if (found == 0) return 3;
    if (found->size == size) {
        kmiFBUnlink(&kmiFBBank[bank].free.head, &kmiFBBank[bank].free.tail, found);
        kmiFBLinkHead(&kmiFBBank[bank].used.head, &kmiFBBank[bank].used.tail, found);
        vq->address = (KMDWORD *)found->address;
        found->owner = vq;
        found->flags = 1;
        SET_ADDRESS_FLAGS(found, 0x800, 0x1000);
        kmiFBBank[bank].freeSize -= found->size;
        return 0;
    }
    if (found->address == address) {
        block = kmiFBGetBlock();
        if (block == 0) return 3;
        block->address = found->address;
        block->size = size;
        remaining = found->size - size;
        found->size = remaining;
        found->address += size;
        kmiFBLinkHead(&kmiFBBank[bank].used.head, &kmiFBBank[bank].used.tail, block);
        vq->address = (KMDWORD *)block->address;
        block->owner = vq;
        SET_ADDRESS_FLAGS(block, 0x800, 0x1000);
        kmiFBBank[bank].freeSize -= block->size;
        return 0;
    }
    if (found->address + found->size == end) {
        block = kmiFBGetBlock();
        if (block == 0) return 3;
        remaining = found->size - size;
        found->size = remaining;
        block->address = address;
        block->size = size;
        kmiFBLinkHead(&kmiFBBank[bank].used.head, &kmiFBBank[bank].used.tail, block);
        vq->address = (KMDWORD *)block->address;
        block->owner = vq;
        SET_ADDRESS_FLAGS(block, 0x800, 0x1000);
        kmiFBBank[bank].freeSize -= block->size;
        return 0;
    }
    block = kmiFBGetBlock();
    if (block == 0) return 3;
    rest = kmiFBGetBlock();
    if (rest == 0) {
        kmiFBPutBlock(block);
        return 3;
    }
    oldSize = found->size;
    remaining = address - found->address;
    found->size = remaining;
    block->address = address;
    block->size = size;
    kmiFBLinkHead(&kmiFBBank[bank].used.head, &kmiFBBank[bank].used.tail, block);
    rest->address = address + size;
    rest->size = oldSize - (remaining + size);
    kmiFBLinkAfter(&kmiFBBank[bank].free.tail, rest, kmiFBBank[bank].free.tail);
    vq->address = (KMDWORD *)block->address;
    block->owner = vq;
    SET_ADDRESS_FLAGS(block, 0x800, 0x1000);
    kmiFBBank[bank].freeSize -= block->size;
    return 0;
}

// @verified - d
KMSTATUS kmiVQAllocHalf(KMINT32 size, KMVQBLOCK *vq) {
    KMVQBLOCK half;
    KMFBBLOCK *block;
    KMINT32 address;
    KMSTATUS status;
    ALIGN_SIZE(size);
    block = kmiVQFindHalf(0, size, vq);
    if (block == 0) block = kmiVQFindHalf(1, size, vq);
    if (block) {
        vq->address = (KMDWORD *)block->address;
        block->owner = vq;
        block->flags |= 4;
        return 0;
    }
    address = kmiFBfindFreeOffset(size);
    if (address == -1) return 3;
    status = kmiVQAllocAddress(0, address, size, vq, 1, 1);
    if (status) return status;
    return kmiVQAllocAddress(1, address + kmiFBBankSize, size, &half, 1, 0);
}

// @verified - d
KMBOOLEAN kmiVQGetInfo(KMVQINFO *info, KMSURFACEDESC *surface) {
    switch (surface->Width) {
    case 8:
        if (surface->fSurfaceFlags & 1) {
            info->type = 0x2000;
            info->stride = 128;
            info->textureSize = 32;
            info->size = 0xfa0;
        } else {
            info->type = 0x1000;
            info->stride = 128;
            info->textureSize = 32;
            info->size = 0xf90;
        }
        break;
    case 16:
        if (surface->fSurfaceFlags & 1) {
            info->type = 0x4000;
            info->stride = 128;
            info->textureSize = 96;
            info->size = 0xfe0;
        } else {
            info->type = 0x3000;
            info->stride = 128;
            info->textureSize = 64;
            info->size = 0xfc0;
        }
        break;
    case 32:
        if (surface->fSurfaceFlags & 1) {
            info->type = 0x6000;
            info->stride = 0x200;
            info->textureSize = 0x160;
            info->size = 0xf60;
        } else {
            info->type = 0x5000;
            info->stride = 0x100;
            info->textureSize = 0x100;
            info->size = 0x1000;
        }
        break;
    case 64:
        if (surface->fSurfaceFlags & 1) {
            info->type = 0x8000;
            info->stride = 0x800;
            info->textureSize = 0x560;
            info->size = 0xd60;
        } else {
            info->type = 0x7000;
            info->stride = 0x400;
            info->textureSize = 0x400;
            info->size = 0x1000;
        }
        break;
    default:
        return 0;
    }
    info->count = 0x800 / info->stride;
    return 1;
}

// @verified - d
KMVQBLOCK *kmiVQGetBlock(void) {
    KMINT32 i;
    for (i = 0; i < 1024; ++i) {
        if ((kmiVQBlock[i].flags & 1) == 0) {
            kmiVQBlock[i].flags = 1;
            return &kmiVQBlock[i];
        }
    }
    return 0;
}

// @verified - d
void kmiVQPutBlock(KMVQBLOCK *block) {
    KMINT32 i;
    for (i = 0; i < 1024; ++i) {
        if (&kmiVQBlock[i] == block) kmiVQBlock[i].flags &= ~1;
    }
}

// @verified - d
void kmiVQLinkHead(KMVQBLOCK **head, KMVQBLOCK *block) {
    if (*head == 0) block->next = 0;
    else block->next = *head;
    *head = block;
}

// @verified - d
void kmiVQUnlink(KMVQBLOCK **head, KMVQBLOCK *block) {
    KMVQBLOCK *previous = 0, *node = *head;
    while (node) {
        if (node->next == block) {
            previous = node;
            node = 0;
        } else {
            node = node->next;
        }
    }
    if (*head == block) *head = block->next;
    else previous->next = block->next;
}

// @verified - d
KMFBBLOCK *kmiVQFindHalf(KMINT16 bank, KMINT32 size, KMVQBLOCK *vq) {
    KMINT16 otherBank;
    KMFBBLOCK *found, *block, *other;
    KMINT32 otherAddress;
    KMINT32 best = kmiFBMemorySize;
    found = 0;
    for (block = kmiFBBank[bank].used.head; block; block = block->next) {
        if ((block->flags & 2) && !(block->flags & 4) && ((block->flags & 0x800) || (block->flags & 0x1000)) && block->size >= size &&
            block->size < best) {
            if (bank == 0) otherAddress = block->address + kmiFBBankSize;
            else otherAddress = block->address - kmiFBBankSize;
            other = kmiFBFindUsed(otherAddress, &otherBank);
            if (other && (((KMVQBLOCK *)other->owner)->flags & 0xf000) == (vq->flags & 0xf000)) {
                found = block;
                best = found->size;
            }
        }
    }
    return found;
}

#endif
