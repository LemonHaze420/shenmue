#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#include "flash.h"

// @verified - d
int fmCompare(const char *left, const char *right, int length) {
    while (length-- > 0)
        if (*left++ != *right++)
            return 0;
    return 1;
}

// @verified - d
void fmCopyWords(const void *from, void *to, int length) {
    const int *source = from;
    int *target = to;

    length /= 4;
    while (length-- > 0)
        *target++ = *source++;
}

// @verified - d
void fmCopy(const char *from, char *to, int length) {
    while (length-- > 0)
        *to++ = *from++;
}

// @verified - d
void fmClear(void *data, int size) {
    char *bytes = data;

    for (; size > 0; --size)
        *bytes++ = -1;
}

// @verified - d
int fmCountUsed(const char *bitmap, int blocks) {
    int used = 0;
    int size = blocks << 6;

    for (; size > 0; --size) {
        char bits = *bitmap++;
        int bit;
        for (bit = 8; bit > 0; --bit) {
            if (bits & 0x80)
                return used;
            bits <<= 1;
            ++used;
        }
    }
    return used;
}

// @verified - d
int fmMakeBitmap(int used, char *bitmap, int blocks) {
    char bits;
    int bit;
    int size = blocks << 6;

    for (; size > 0; --size) {
        if (used > 7) {
            *bitmap++ = 0;
            used -= 8;
        } else if (used > 0) {
            for (bit = 8; bit > 0; --bit) {
                bits <<= 1;
                if (used > 0)
                    --used;
                else
                    bits |= 1;
            }
            *bitmap++ = bits;
        } else {
            *bitmap++ = -1;
        }
    }
    return 0;
}

// @verified - d
int fmDiscardEmptyBlock(FlashManager *state, FlashBlock *block) {
    char *bytes = block->data;
    int i, crc;

    for (i = 60; i > 0; --i)
        if ((unsigned char)*bytes++ != 0xff)
            return 0;
    crc = fmCalcCRC(62, block);
    if (block->crc != (unsigned short)crc)
        return 0;
    bytes = (char *)block;
    for (i = 64; i > 0; --i)
        *bytes++ = -1;
    return 1;
}

// @verified - d
int fmScan(FlashManager *state) {
    int address = state->address;
    char *work = state->work;
    int offset, result, count, crc;
    FlashBlock *block;

    result = syBtFlRead(address, work, 64);
    if (result == -1)
        return result;
    offset = (state->blocks + 1) << 6;
    result = syBtFlRead(address + offset, work + offset, state->bitmapBlocks << 6);
    if (result == -1)
        return result;
    count = fmCountUsed(work + offset, state->bitmapBlocks);
    state->used = count;
    offset = address + 64;
    if (!state->mode) {
        block = &state->record;
        for (; count > 0; --count) {
            result = syBtFlRead(offset, block, 64);
            if (result == -1)
                return result;
            if (block->index == 0xffff)
                break;
            crc = fmCalcCRC(62, block);
            if (block->crc == (unsigned short)crc && block->index < state->blocks)
                fmCopyWords(block, work + ((block->index + 1) << 6), 64);
            offset += 64;
        }
        return 0;
    }
    return -6;
}

// @verified - d
int fmRebuild(FlashManager *state) {
    int address = state->address;
    int target, used, count, offset;
    FlashBlock *block;

    if (!state->mode) {
        block = state->work;
        target = address;
        if (syBtFlWrite(target, block++, 64) != 64)
            return -2;
        target += 64;
        used = 0;
        for (count = state->blocks; count > 0; --count) {
            if (block->index != 0xffff && !fmDiscardEmptyBlock(state, block)) {
                if (syBtFlWrite(target, block, 64) != 64)
                    return -2;
                target += 64;
                ++used;
            }
            ++block;
        }
        offset = (state->blocks + 1) << 6;
        fmMakeBitmap(used, (char *)block, state->bitmapBlocks);
        if (syBtFlWrite(address + offset, block, state->bitmapBlocks << 6) != state->bitmapBlocks << 6)
            return -2;
        state->used = used;
        return 0;
    }
    return -6;
}

// @verified - d
int fmAppendBlock(FlashManager *state) {
    FlashBlock *block;
    int offset;

    if (!state->mode) {
        block = &state->record;
        block->index = state->block;
        fmCopy(state->buffer, block->data, 60);
        block->crc = fmCalcCRC(62, block);
        offset = (state->block + 1) << 6;
        fmCopyWords(block, (char *)state->work + offset, 64);
        if (state->used >= state->blocks)
            return -10;
        offset = (state->blocks + 1) << 6;
        fmMakeBitmap(state->used + 1, (char *)state->work + offset, state->bitmapBlocks);
        if (syBtFlWrite(state->address + offset, (char *)state->work + offset, state->bitmapBlocks << 6) != state->bitmapBlocks << 6)
            return -2;
        offset = (state->used++ + 1) << 6;
        if (syBtFlWrite(state->address + offset, block, 64) != 64)
            return -2;
        return 0;
    }
    return -6;
}

// @verified - d
int fmReadBlock(FlashManager *state) {
    FlashBlock *block;
    int crc;

    if (!state->mode) {
        block = (FlashBlock *)((char *)state->work + ((state->block + 1) << 6));
        fmCopy(block->data, state->buffer, 60);
        if (block->index != 0xffff) {
            crc = fmCalcCRC(62, block);
            if (block->crc != (unsigned short)crc)
                return -4;
        }
        return 0;
    }
    return -6;
}

// @verified - d
int fmWriteBlock(FlashManager *state) {
    int result;

    switch (state->phase) {
    case 0:
        result = fmAppendBlock(state);
        if (result != -10)
            return result;
        state->phase = 1;
        result = 1;
        return result;
    case 1:
        if (syBtFlDeleteSct(state->address) == -1)
            return -3;
        state->phase = 2;
        return 1;
    case 2:
        return fmRebuild(state);
    }
    return -2;
}

#endif
