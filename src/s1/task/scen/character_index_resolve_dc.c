#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/scen/scen_dc.h"
#include <stdlib.h>
#include <string.h>

uint32_t ResolveScenCharacterIndex(uint32_t value, int32_t reverse) {
    uint32_t index;
#if SHENMUE_IS_S1
    struct ScenCharacterNameTable {
        uint32_t names[301];
    } table;
    table = *((const struct ScenCharacterNameTable *)(&kValidScenCharacterNames[0]));
    if (reverse) {
        if (value >= 301)
            return 0;
        return table.names[value];
    }
    for (index = 0; index < 301; ++index) {
        if (table.names[index] == value)
            return index;
    }
    return 0;
#else
    uint32_t names[301];
    memcpy(names, (&kValidScenCharacterNames[0]), sizeof(names));
    if (!reverse)
        return names[value];
    for (index = 0; index < 301; ++index) {
        if (names[index] == value)
            return index;
    }
    return 0;
#endif
}

#endif
