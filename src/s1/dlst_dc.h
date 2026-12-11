#if !defined(__cplusplus) && !defined(SHENMUE_S1_DLST_DC_HPP)
#define SHENMUE_S1_DLST_DC_HPP

#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include <stdint.h>

struct DlstNode {
    DlstNode *previous;
    DlstNode *next;
    int32_t type;
    void *value;
};

void *DLST_Create(int32_t type, void *value);
void DLST_Destroy(void *node);
int32_t DLST_GetType(const void *node);
void *DLST_GetValue(const void *node);
void *DLST_FindValue(void *node, const void *value);
void *DLST_FindValueBackward(void *node, const void *value);
void *DLST_FindType(void *node, int32_t type);
void *DLST_FindTypeBackward(void *node, int32_t type);
void DLST_Insert(void *previous, void *node, void *next);
void DLST_Unlink(void *node);
void DLST_Link(void *previous, void *next);
void DLST_Split(void *previous, void *next);
void *DLST_GetHead(void *node);
void *DLST_GetTail(void *node);
void *DLST_GetPrevious(const void *node);
void *DLST_GetNext(const void *node);
#endif

#endif
