#include "shenmue_dc.h"
#include "s1/dlst_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/hlib_dc.h"

void *DLST_Create(int32_t type, void *value) {
    DlstNode *const node = ((DlstNode *)(HLib_AllocHeapMemBlock(sizeof(DlstNode), SHEN_NAME4('D', 'L', 'S', 'T'))));
    node->previous = nullptr;
    node->next = nullptr;
    node->type = type;
    node->value = value;
    return node;
}

void DLST_Destroy(void *node) {
    DLST_Unlink(node);
    HLib_FreeTaskDataDefault(((TaskData *)(node)));
}

int32_t DLST_GetType(const void *node) {
    return ((const DlstNode *)(node))->type;
}

void *DLST_GetValue(const void *node) {
    return ((const DlstNode *)(node))->value;
}

void *DLST_FindValue(void *node, const void *value) {
    for (;;) {
        if (!node)
            break;
        if (((DlstNode *)(node))->value == value)
            break;
        node = ((DlstNode *)(node))->next;
    }
    return node;
}

void *DLST_FindValueBackward(void *node, const void *value) {
    for (;;) {
        if (!node)
            break;
        if (((DlstNode *)(node))->value == value)
            break;
        node = ((DlstNode *)(node))->previous;
    }
    return node;
}

void *DLST_FindType(void *node, int32_t type) {
    for (;;) {
        if (!node)
            break;
        if (((DlstNode *)(node))->type == type)
            break;
        node = ((DlstNode *)(node))->next;
    }
    return node;
}

void *DLST_FindTypeBackward(void *node, int32_t type) {
    for (;;) {
        if (!node)
            break;
        if (((DlstNode *)(node))->type == type)
            break;
        node = ((DlstNode *)(node))->previous;
    }
    return node;
}

#pragma inline(DLST_Link)
void DLST_Insert(void *previous, void *node, void *next) {
    DLST_Link(previous, node);
    DLST_Link(node, next);
}

void DLST_Unlink(void *node) {
    DlstNode *const self = node;
    DlstNode *const previous = self->previous;
    DlstNode *const next = self->next;
    DLST_Split(previous, node);
    DLST_Split(node, next);
    if (previous)
        previous->next = next;
    if (next)
        next->previous = previous;
}

void DLST_Link(void *previous, void *next) {
    if (previous)
        ((DlstNode *)(previous))->next = next;
    if (next)
        ((DlstNode *)(next))->previous = previous;
}

void DLST_Split(void *previous, void *next) {
    if (previous)
        ((DlstNode *)(previous))->next = nullptr;
    if (next)
        ((DlstNode *)(next))->previous = nullptr;
}

void *DLST_GetHead(void *node) {
    if (node) {
        for (;;) {
            if (!((DlstNode *)(node))->previous)
                return node;
            node = ((DlstNode *)(node))->previous;
        }
    }
    return nullptr;
}

void *DLST_GetTail(void *node) {
    if (node) {
        for (;;) {
            if (!((DlstNode *)(node))->next)
                return node;
            node = ((DlstNode *)(node))->next;
        }
    }
    return nullptr;
}

void *DLST_GetPrevious(const void *node) {
    return ((const DlstNode *)(node))->previous;
}

void *DLST_GetNext(const void *node) {
    return ((const DlstNode *)(node))->next;
}

#endif
