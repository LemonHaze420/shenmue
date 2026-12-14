#pragma once

#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2
#ifdef __cplusplus
extern "C" {
#endif
extern const char *modelImageDefinitionTokens[6];
extern const char modelCharacterDirectoryFormat[23];
extern const char modelSceneDirectoryFormat[20];
extern const char modelHandDirectoryFormat[22];
extern const char *modelImageAnimationTokens[5];
extern const char modelImageModeNone[5];
extern const char modelImageModeRepeat[7];
extern const char *modelRigNames[21];
#ifdef __cplusplus
}
#endif
#endif
