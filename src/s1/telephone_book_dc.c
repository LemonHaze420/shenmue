#include "shenmue_dc.h"
#include "s1/telephone_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include <string.h>
#if SHENMUE_IS_S1
#include "s1/task/telm_dc.h"
#include "s1/task/char_dc.h"
#include "s1/ui_state_retail_dc.h"
#endif

int32_t TELM_AddPhoneBookEntry(TelephoneWork *work, const char *number) {
    int32_t index = 0;
    while ((int32_t)strlen(work->phoneBookEntries[(int16_t)index]) > 0) {
        index++;
        if (index >= 32)
            break;
    }
    (strcpy)(work->phoneBookEntries[(int16_t)index], number);
    return index + 1;
}

void TELM_ClearPhoneBook(TelephoneWork *work) {
    int32_t index;
    for (index = 0; index < 32; ++index)
        memset(work->phoneBookEntries[index], 0, 10);
}

int32_t TELM_FindDialMatch(TelephoneWork *work) {
    int32_t index = 0;
    int32_t matched = 0;
    while (index < 32 && !matched) {
        int32_t count = (int32_t)strlen(work->phoneBookEntries[(int16_t)index]);
        if (count == (int32_t)strlen(work->dialedDigits)) {
            const char *digit;
            const char *entry;
            matched = 1;
            digit = &work->dialedDigits[count - 1];
            entry = &work->phoneBookEntries[(int16_t)index][count - 1];
            for (; count > 0; --count, --digit, --entry) {
                if (*entry != *digit && *entry != '?') {
                    matched = 0;
                    break;
                }
            }
        }
        ++index;
    }
#if SHENMUE_IS_S1
    if (matched) {
        UI_SICNClearAll();
        return index;
    }
    return -1;
#else
    return matched ? index : -1;
#endif
}

#if SHENMUE_IS_S1
struct TelephoneState {
    int32_t active;
};
static int32_t g_telmIsActive = 0;

int32_t telmGetIsActive(Character *character, int32_t parameter) {
    const TelephoneState *const phone = ((const TelephoneState *)(GetHeapMemoryForMODL(character, SHEN_NAME4('T', 'E', 'L', 'M'))));
    if (phone) {
        g_telmIsActive = phone->active;
        if (phone->active)
            return 0;
    }
    return 1;
}

int32_t telmIsAnyActive() {
    g_telmIsActive = 0;
    ForEachCewpEntityApplyCallback(0, telmGetIsActive, 0);
    return g_telmIsActive;
}

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void TELM_NoOp_3() {
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void TELM_NoOp_4() {
}
#endif
#endif

#endif
