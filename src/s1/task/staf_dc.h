#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_STAF_HPP)
#define SHENMUE_S1_TASK_STAF_HPP
#include "shenmue_dc.h"
#include "s1/hlib_dc.h"
#include "s1/screen_space_dc.h"
#include <stdbool.h>
#include <stdint.h>
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#define TASK_STAF ((shen_name)(SHEN_NAME4('S', 'T', 'A', 'F')))
struct StaffTaskData {
    SHEN_BYTE *firstSprite;
    SHEN_BYTE *cursor;
#if SHENMUE_IS_S1
    SHEN_BYTE *spriteBegin;
#else
    SHEN_BYTE *secondSprite;
#endif
    SHEN_BYTE *end;
    int32_t delay;
    uint32_t endingQueued;
#if SHENMUE_IS_S1
    Task *film;
    int32_t exitRequested;
    SHEN_BYTE *allocation;
    int32_t titleTexture;
#endif
};

#if SHENMUE_IS_S1




void StaffQueueSprite(TaskData *data);
void StaffEndingSpriteCallback(TaskData *data);
void StaffBeginEndFade(TaskData *data);
void StaffBeginTitleCard(TaskData *data);
#endif

struct StaffSpriteTaskData {
    int32_t texture;
    int32_t x;
    int32_t y;
    int32_t width;
    int32_t height;
    OriginalStrip strip;
    float alpha;
    int32_t life;
};


#endif

Task *STAF_GetTask() noexcept;
bool STAF_HasOwnedResources() noexcept;

void Module_STAF(TaskData *taskData);

#endif
