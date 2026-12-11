#include "shenmue_dc.h"
#include "s1/model_loader_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include <string.h>

void PAKF_BuildCharacterMotionFileName(int32_t type, const char *name, char *path) {
    *path = 0;
    strcat(path, kModelCharacterTypes[type].prefix);
    strcat(path, "_");
    strcat(path, name);
    strcat(path, ".MT3");
}

int32_t PAKF_GetCharacterType(const char *name) {
    int32_t index;
    for (index = 0; kModelCharacterTypes[index].type != 0xff; ++index) {
        if (!strncmp(kModelCharacterTypes[index].prefix, name, 3))
            return kModelCharacterTypes[index].type;
    }
    return 0;
}

int32_t PAKF_OffsetCharacterId(int32_t id) {
    if (id > 0x7000)
        return id - 0x7001;
    return 0x7001;
}

#endif
