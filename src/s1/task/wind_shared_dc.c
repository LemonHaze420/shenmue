#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/wind_dc.h"
#include "s1/task/scnt_dialogue_dc.h"
#include "s1/screen_space_dc.h"

#if SHENMUE_IS_DEMO
void WIND_ReleaseSurface(WindEntry *window) {
    if (*window->surfaceHandleSlot) {
        WIND_ClearEntry(window);
        SurfaceRelease(((ShenmueSurfaceBuffer *)(*window->surfaceHandleSlot)));
        *window->surfaceHandleSlot = nullptr;
    }
}

void WIND_ClearEntry(WindEntry *window) {
    int32_t row;
    window->rowScrollOrigin = 0;
    for (row = 0; row < window->cellHeightPixels; ++row)
        window->rowDirtyFlags[row] = 0;
    ResetDialogueWindow(window);
}

#endif

void WIND_SetWait(WindEntry *window, int32_t wait) {
    window->waitFlag = wait;
}

void WIND_Show(WindEntry *window) {
    window->flags |= 0x24U;
}

void WIND_RequestAdvance(WindEntry *window) {
    window->flags |= 0x30U;
}

#if SHENMUE_IS_S1

void WIND_ClearAdvanceRequest(WindEntry *window) {
    window->flags &= ~0x20U;
}

#endif

void WIND_SetPosition(WindEntry *window, int16_t left, int16_t top) {
    window->field40 = left;
    window->field42 = top;
}

#if SHENMUE_IS_DEMO
void WIND_AllocateSurface(WindEntry *window) {
    if (!*window->surfaceHandleSlot) {
        ShenmueSurfaceBuffer *const surface = SurfaceAllocation(1024, 64, 0, 2);
        *window->surfaceHandleSlot = ((uint8_t *)(surface));
            SurfaceAllocateBackBuffer(surface);
    }
}

#endif

#endif
