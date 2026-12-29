void MarkTaskChildrenForDestruction(Task *task) {
    if (task) {
        task->mainTaskCallbackFnPtr = ((TaskCallback)(&HLib_DestroyCurrentTask));
        if (task->child)
            MarkTaskForDestruction(task->child);
        if (task->nextSibling)
            MarkTaskForDestruction(task->nextSibling);
    }
}

#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1 && !defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void HLib_MarkCurrentTaskForDestruction() {
    MarkTaskForDestruction(CurrentTask);
}
#endif

void MarkTaskForDestruction(Task *task) {
    if (task) {
        task->mainTaskCallbackFnPtr = ((TaskCallback)(&HLib_DestroyCurrentTask));
        if (task->child)
            MarkTaskChildrenForDestruction(task->child);
    }
}
