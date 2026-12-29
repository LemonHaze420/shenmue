void *UNFO_AllocateZeroedMemory(uint32_t size) {
    uint32_t *words;
    uint32_t index;
    void *const memory = HLib_AllocMemBlock(size, SHEN_NAME_VALUE(TASK_UNFO));
    words = (uint32_t *)memory;
    for (index = 0; index < (size >> 2); ++index)
        *words++ = 0;
    return memory;
}

void UNFO_FreeMemory(void *memory) {
    HLib_FreeTaskDataDefault((TaskData *)memory);
}
