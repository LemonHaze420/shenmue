#include "shenmue_dc.h"
#include "s1/hlib_dc.h"

#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#if SHENMUE_IS_DEMO
#include <umachine.h>
#endif

#if !defined(SHENMUE_S1_SHC) || SHENMUE_IS_DEMO || defined(SHENMUE_TARGET_S1_DC_PASSPORT)
TaskData *g_pFirstTaskData = nullptr;
SHEN_BYTE *g_pCurrentTaskData = nullptr;
TaskData *g_pFirstTaskData_0 = nullptr;
TaskData *g_pLastTaskData = nullptr;
TaskData *g_pLastTaskData_0 = nullptr;
#else
SHEN_BYTE *g_pCurrentTaskData = nullptr;
#endif
SHEN_BYTE *g_renderTaskBase = nullptr;
TaskData *g_mallocFirst = nullptr;
TaskData *g_mallocLast = nullptr;


#if !defined(SHENMUE_S1_SHC) || SHENMUE_IS_DEMO || defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void HLib_Init() {
    TaskData *const base = ((TaskData *)(kHeapBegin));
    TaskData *const first = base + 1;
    TaskData *const last = ((TaskData *)(kHeapEnd)) - 1;
    g_pFirstTaskData = first;
    g_pLastTaskData = last;
    base->status = HLIB_USED_TOKEN;
    base->content_size = 0;
    base->alignment = 0xffffff80U;
    base->prev_ptr = nullptr;
    base->next_ptr = first;
    base->taskToken = ((shen_name)(SHEN_NAME4('H', 'L', 'i', 'b')));
    first->status = HLIB_FREE_TOKEN;
    first->content_size = kHeapEnd - kHeapBegin - 2 * sizeof(TaskData);
    first->alignment = 0;
    first->prev_ptr = base;
    first->next_ptr = last;
    first->taskToken = HLIB_FREE_TOKEN;
    last->status = HLIB_USED_TOKEN;
    last->content_size = 0;
    last->alignment = 0xffffff80U;
    last->prev_ptr = first;
    last->next_ptr = nullptr;
    last->taskToken = ((shen_name)(SHEN_NAME4('H', 'L', 'i', 'b')));
}

#endif

void HLib_AllocationFailed() {
}

#if !defined(SHENMUE_S1_SHC) || SHENMUE_IS_DEMO || defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void HLib_KeepMemBlockOnReset(void *data) {
    if (!data)
        return;
    data = ((TaskData *)(data)) - 1;
    ((TaskData *)(data))->alignment |= (uint32_t)(KeepOnReset);
}

void HLib_FreeUseSpaces() {
#if SHENMUE_IS_S1
    TaskData *block;
#endif
#if SHENMUE_IS_S1
    TaskData *const last = g_pLastTaskData;
    block = g_pFirstTaskData;
    do {
        while (block->status == HLIB_USED_TOKEN && (block->alignment & KeepOnReset) == 0) {
            HLib_FreeTaskData(block + 1, -1);
            block = g_pFirstTaskData;
        }
        block = block->next_ptr;
    } while (block != last);
#else
    TaskData *const first = ((TaskData *)(kHeapBegin)) + 1;
    TaskData *const last = ((TaskData *)(kHeapEnd)) - 1;
    for (;;) {
        TaskData *block = first;
        while (block->status != HLIB_USED_TOKEN || (block->alignment & KeepOnReset) != 0) {
            block = block->next_ptr;
            if (block == last) {
                HLib_CompactHeap();
                return;
            }
        }
        HLib_FreeTaskData(block + 1, -1);
    }
#endif
}

#if SHENMUE_IS_S1
void HLib_NoOp_0() {
}
#endif

void *HLib_AllocHeapMemBlock(uint32_t requestedSize, int32_t name) {
    TaskData *block;
    const uint32_t size = (requestedSize + 0x3fU) & ~0x1fU;
    for (block = g_pFirstTaskData; block; block = block->next_ptr) {
        uint32_t allocatedSize;
        TaskData *const next = block->next_ptr;
        if (block->status != HLIB_FREE_TOKEN || block->content_size < size)
            continue;
        allocatedSize = block->content_size;
        if (allocatedSize != size && size + sizeof(TaskData) < allocatedSize) {
            TaskData *const remainder = ((TaskData *)(((SHEN_BYTE *)(block)) + size));
            remainder->prev_ptr = block;
            remainder->next_ptr = next;
            remainder->status = HLIB_FREE_TOKEN;
            remainder->taskToken = HLIB_FREE_TOKEN;
            remainder->content_size = allocatedSize - size;
            block->next_ptr = remainder;
            next->prev_ptr = remainder;
            allocatedSize = size;
        }
        block->taskToken = ((shen_name)(((uint32_t)(name))));
        block->status = HLIB_USED_TOKEN;
        block->content_size = allocatedSize;
        block->alignment = 0;
        return block + 1;
    }
    HLib_AllocationFailed();
    return nullptr;
}

void *HLib_AllocMemBlock(uint32_t requestedSize, int32_t name) {
    TaskData *block;
    const uint32_t size = (requestedSize + 0x3fU) & ~0x1fU;
    for (block = g_pLastTaskData; block; block = block->prev_ptr) {
        uint32_t allocatedSize;
        if (block->status != HLIB_FREE_TOKEN || block->content_size < size)
            continue;
        allocatedSize = block->content_size;
        if (allocatedSize != size && size + sizeof(TaskData) < allocatedSize) {
            TaskData *const used = ((TaskData *)(((SHEN_BYTE *)(block)) + allocatedSize - size));
            used->prev_ptr = block;
            used->next_ptr = block->next_ptr;
            block->next_ptr = used;
            used->next_ptr->prev_ptr = used;
            block->content_size = allocatedSize - size;
            block = used;
            allocatedSize = size;
        }
        block->taskToken = ((shen_name)(((uint32_t)(name))));
        block->status = HLIB_USED_TOKEN;
        block->content_size = allocatedSize;
        block->alignment = AllocatedFromEnd;
        return block + 1;
    }
    HLib_AllocationFailed();
    return nullptr;
}

int32_t HLib_ShrinkMemBlock(void *data, uint32_t requestedSize) {
    uint32_t size;
    uint32_t oldSize;
    TaskData *const block = ((TaskData *)(data)) - 1;
    size = (requestedSize + 0x3fU) & ~0x1fU;
    oldSize = block->content_size;
    if (block->status != HLIB_USED_TOKEN || oldSize < size)
        return 0;
    if (size + sizeof(TaskData) < oldSize) {
        uint32_t remainingSize;
        TaskData *next = block->next_ptr;
        TaskData *const remainder = ((TaskData *)(((SHEN_BYTE *)(block)) + size));
        remainingSize = oldSize - size;
        remainder->taskToken = HLIB_FREE_TOKEN;
        remainder->status = HLIB_FREE_TOKEN;
        remainder->prev_ptr = block;
        block->next_ptr = remainder;
        block->content_size = size;
        remainder->next_ptr = next;
        if (next->status != HLIB_USED_TOKEN) {
            remainingSize += next->content_size;
            next = next->next_ptr;
            remainder->next_ptr = next;
        }
        next->prev_ptr = remainder;
        remainder->content_size = remainingSize;
    }
    return 1;
}
#endif

uint32_t HLib_GetAllocationToken(const void *data) {
    if (!data)
        return 0;
    data = ((const TaskData *)(data)) - 1;
    if (((const TaskData *)(data))->status == HLIB_FREE_TOKEN)
        return 0;
    return SHEN_NAME_VALUE(((const TaskData *)(data))->taskToken);
}

TaskData *HLib_GetNextAllocation(TaskData *data) {
    if (!data)
        return nullptr;
    data = (data - 1)->next_ptr;
    if (data == g_pLastTaskData || !data)
        return nullptr;
    data++;
    return data;
}

uint32_t HLib_GetAllocationSize(const void *data) {
    if (!data)
        return 0;
    data = ((const TaskData *)(data)) - 1;
    return ((const TaskData *)(data))->content_size - sizeof(TaskData);
}

#if SHENMUE_IS_S1

void HLib_RequireAllocationToken(void *data) {
    if (data)
        (((TaskData *)(data)) - 1)->alignment |= 0x10U;
}
#endif

#if SHENMUE_IS_S1

TaskData *HLib_FindAllocationByToken(uint32_t token) {
    TaskData *data;
    TaskData *const first = g_pFirstTaskData + 1;
    for (data = first; data; data = HLib_GetNextAllocation(data)) {
        const uint32_t current = HLib_GetAllocationToken(data);
        if (current == token)
            return data;
    }
    return nullptr;
}

int32_t HLib_ReserveMemBlock(uintptr_t address, uint32_t bytes, shen_name token) {
    TaskData *end;
    TaskData *block;
    TaskData *allocation;
    const uintptr_t original = address;
    address &= ~((uintptr_t)(31));
    bytes += (uint32_t)(original - address);
    bytes = (bytes + 0x3fU) & ~31U;
    allocation = ((TaskData *)(address)) - 1;
    end = ((TaskData *)(((SHEN_BYTE *)(allocation)) + bytes));
    if (g_pFirstTaskData >= allocation || allocation >= g_pLastTaskData)
        return 0;
    for (block = g_pFirstTaskData; block->next_ptr; block = block->next_ptr) {
        TaskData *const next = block->next_ptr;
        if (block->status != HLIB_FREE_TOKEN || block > allocation || end > next)
            continue;
        allocation->taskToken = token;
        allocation->content_size = bytes;
        allocation->status = HLIB_USED_TOKEN;
        allocation->alignment = 0;
        if (block != allocation) {
            block->next_ptr = allocation;
            block->content_size = ((SHEN_BYTE *)(allocation)) - ((SHEN_BYTE *)(block));
            allocation->prev_ptr = block;
            block = allocation;
        }
        if (end < next) {
            end->taskToken = HLIB_FREE_TOKEN;
            end->content_size = ((SHEN_BYTE *)(next)) - ((SHEN_BYTE *)(end));
            end->status = HLIB_FREE_TOKEN;
            end->alignment = 0;
            end->prev_ptr = block;
            block->next_ptr = end;
            block = end;
        }
        next->prev_ptr = block;
        block->next_ptr = next;
        return 1;
    }
    return 0;
}
#endif

#if !defined(SHENMUE_S1_SHC) || SHENMUE_IS_DEMO || defined(SHENMUE_TARGET_S1_DC_PASSPORT)
#if SHENMUE_IS_DEMO
uint32_t HLib_FreeTaskDataDefault(TaskData *taskData) {
#else
uint32_t HLib_FreeTaskDataDefault(TaskData *taskData) {
    return HLib_FreeTaskData(taskData, 0);
}

uint32_t HLib_FreeTaskData(TaskData *taskData, int32_t token) {
#endif
    TaskData *previous;
    TaskData *next;
    TaskData *block;
    uint32_t size;
    uint32_t result;
    if (!taskData)
        return 0;
    block = taskData - 1;
    previous = block->prev_ptr;
    if (block->status != HLIB_USED_TOKEN)
        return 0;
#if !SHENMUE_IS_DEMO
    if ((block->alignment & 0x10U) != 0 && (((uint32_t)(token)) & SHEN_NAME_VALUE(block->taskToken)) != SHEN_NAME_VALUE(block->taskToken))
        return 0;
#endif
    next = block->next_ptr;
    block->status = HLIB_FREE_TOKEN;
    block->taskToken = HLIB_FREE_TOKEN;
    size = block->content_size;
    if (previous->status == HLIB_FREE_TOKEN) {
        size += previous->content_size;
        previous->next_ptr = next;
        block = previous;
    }
    result = SHEN_NAME_VALUE(next->status);
    next->prev_ptr = block;
    if (next->status == HLIB_FREE_TOKEN) {
        result = ((uintptr_t)(next->next_ptr));
        size += next->content_size;
        block->next_ptr = next->next_ptr;
        next->next_ptr->prev_ptr = block;
    }
    block->content_size = size;
#if SHENMUE_IS_DEMO
    return result;
#else
    return 1;
#endif
}
#endif

#if SHENMUE_IS_DEMO

void HLib_CompactHeap() {
    TaskData *block;
    TaskData *const first = ((TaskData *)(kHeapBegin)) + 1;
    TaskData *const last = ((TaskData *)(kHeapEnd)) - 1;
    block = first;
    do {
        block->alignment &= ~Relocated;
        block = block->next_ptr;
    } while (block != last);
    {
enum { mask = RelocationDisabled | Relocatable | Relocated | AllocatedFromEnd };
    for (;;) {
    void * relocated;

        block = first;
        while (block->status != HLIB_USED_TOKEN || (block->alignment & mask) != Relocatable) {
            block = block->next_ptr;
            if (block == last)
                break;
        }
        if (block == last)
            break;

        relocated = HLib_RelocateMemBlock(block);
        if (block->relocateCallback)
            block->relocateCallback(block, relocated);
    }
    for (;;) {
    void * relocated;

        block = last;
        while (block->status != HLIB_USED_TOKEN || (block->alignment & mask) != (Relocatable | AllocatedFromEnd)) {
            block = block->prev_ptr;
            if (block == first)
                return;
        }
        relocated = HLib_RelocateMemBlock(block);
        if (block->relocateCallback)
            block->relocateCallback(block, relocated);
    }

}
}

void *HLib_RelocateMemBlock(void *data) {
    uint32_t size;
    bool fromEnd;
    TaskData *candidate;
    TaskData * source;
    TaskData * first;
    TaskData * last;

    if (!data)
        return nullptr;
    source = ((TaskData *)(data)) - 1;
    if (source->status != HLIB_USED_TOKEN)
        return nullptr;
    first = ((TaskData *)(kHeapBegin)) + 1;
    last = ((TaskData *)(kHeapEnd)) - 1;
    size = source->content_size;
    source->alignment |= Relocated;
    fromEnd = (source->alignment & AllocatedFromEnd) != 0;
    candidate = fromEnd ? last : first;
    for (;;) {
        if (candidate->status != HLIB_USED_TOKEN) {
            TaskData *const next = fromEnd ? candidate->prev_ptr : candidate->next_ptr;
            if (candidate->content_size >= size) {
                uint32_t count;
                const int32_t token = ((int32_t)(source->taskToken));
                void *const relocated = fromEnd ? HLib_AllocMemBlock(size - sizeof(TaskData), token) : HLib_AllocHeapMemBlock(size - sizeof(TaskData), token);
                TaskData *const destination = ((TaskData *)(relocated)) - 1;
    SHEN_BYTE *read;
    SHEN_BYTE *write;

                destination->alignment = source->alignment;
                destination->relocateCallback = source->relocateCallback;
                read = ((SHEN_BYTE *)(data));
                write = ((SHEN_BYTE *)(relocated)) + sizeof(TaskData);
                count = (size - sizeof(TaskData)) >> 5;
                do {
                    uint8_t block[32];
                    uint32_t byte;
                    for (byte = 0; byte < 32; ++byte)
                        block[byte] = read[byte];
                    write -= 32;
                    for (byte = 0; byte < 32; ++byte)
                        write[byte] = block[byte];
                    read += 32;
                    write += 64;
                } while (--count);
                HLib_FreeTaskData(((TaskData *)(data)), 0);
                return relocated;
            }
            if (next == source) {
                uint32_t count;
    TaskData * oldNext;
    TaskData * remainder;
    SHEN_BYTE *read;
    SHEN_BYTE *write;


                candidate->taskToken = source->taskToken;
                candidate->alignment = source->alignment;
                candidate->content_size = size;
                candidate->relocateCallback = source->relocateCallback;
                oldNext = source->next_ptr;
                candidate->status = HLIB_USED_TOKEN;
                remainder = ((TaskData *)(((SHEN_BYTE *)(candidate)) + size));
                remainder->alignment = 0;
                remainder->prev_ptr = candidate;
                candidate->next_ptr = remainder;
                remainder->status = HLIB_FREE_TOKEN;
                read = ((SHEN_BYTE *)(data));
                write = ((SHEN_BYTE *)(candidate)) + 2 * sizeof(TaskData);
                count = (size - sizeof(TaskData)) >> 5;

                set_fpscr(get_fpscr() ^ 0x100000U);
                do {
                    uint8_t block[32];
                    uint32_t byte;
                    for (byte = 0; byte < 32; ++byte)
                        block[byte] = read[byte];
                    write -= 32;
                    for (byte = 0; byte < 32; ++byte)
                        write[byte] = block[byte];
                    read += 32;
                    write += 64;
                } while (--count);
                if (oldNext->status == HLIB_USED_TOKEN) {
                    oldNext->prev_ptr = remainder;
                    remainder->next_ptr = oldNext;
                } else {
                    TaskData *const after = oldNext->next_ptr;
                    remainder->next_ptr = after;
                    remainder->content_size = ((uintptr_t)(oldNext)) - ((uintptr_t)(remainder));
                    after->prev_ptr = remainder;
                }
                return remainder;
            }
        }
        candidate = fromEnd ? candidate->prev_ptr : candidate->next_ptr;
        if (candidate == source)
            return nullptr;
    }
}

#endif

#if SHENMUE_IS_S1
void *HLib_GetHeapStats(uint32_t *total, uint32_t *largest, uint32_t *fragmented) {
    TaskData *selected = nullptr;
#else
void HLib_GetHeapStats(uint32_t *total, uint32_t *largest, uint32_t *fragmented) {
#endif
    TaskData *data;
    uint32_t freeSize = 0;
    uint32_t largestSize = 0;
    for (data = g_pFirstTaskData + 1; data; data = HLib_GetNextAllocation(data)) {
        if (HLib_GetAllocationToken(data) == 0) {
            const uint32_t payloadSize = HLib_GetAllocationSize(data);
            freeSize += payloadSize;
            if (largestSize < payloadSize) {
                largestSize = payloadSize;
#if SHENMUE_IS_S1
                selected = data;
#endif
            }
        }
    }
    *total = freeSize;
    *largest = largestSize;
    *fragmented = freeSize - largestSize;
#if SHENMUE_IS_S1
    return selected;
#endif
}

#if SHENMUE_IS_S1

void HLib_SetArenaStart(TaskData *data) {
    TaskData *block = data;
    if (!data)
        return;
    --block;
    if (block->status == HLIB_USED_TOKEN) {
        block->prev_ptr = nullptr;
        g_pFirstTaskData_0 = g_pFirstTaskData;
        g_pFirstTaskData = block->next_ptr;
    }
}

void HLib_SetArenaEnd(TaskData *data) {
    TaskData *block = data;
    if (!data)
        return;
    --block;
    if (block->status == HLIB_USED_TOKEN) {
        block->next_ptr = nullptr;
        g_pLastTaskData_0 = g_pLastTaskData;
        g_pLastTaskData = block;
    }
}

void *UpdateTaskData_0() {
    uint32_t total;
    uint32_t largest;
    uint32_t fragmented;
    TaskData *const payload = ((TaskData *)(HLib_GetHeapStats(&total, &largest, &fragmented)));
    TaskData *const block = payload - 1;
    TaskData *const next = block->next_ptr;
    TaskData *const previous = block->prev_ptr;
    previous->prev_ptr = nullptr;
    previous->content_size = 0;
    next->next_ptr = nullptr;
    next->content_size = 0;
    g_pFirstTaskData_0 = g_pFirstTaskData;
    g_pLastTaskData_0 = g_pLastTaskData;
    g_pFirstTaskData = block;
    g_pLastTaskData = next;
    return payload;
}

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void HLib_NoOp_3() {
}
#endif

void HLib_ResetArena() {
    TaskData *block;
    TaskData *const previous = g_pFirstTaskData->prev_ptr;
    TaskData *const last = g_pLastTaskData;
    if ((previous->alignment & 0x80U) && (last->alignment & 0x80U)) {
        HLib_Init();
        return;
    }
    block = previous->next_ptr;
    block->taskToken = HLIB_FREE_TOKEN;
    block->content_size = ((SHEN_BYTE *)(last)) - ((SHEN_BYTE *)(block));
    block->next_ptr = last;
    block->status = HLIB_FREE_TOKEN;
    block->alignment = 0;
    last->prev_ptr = block;
}
#endif


