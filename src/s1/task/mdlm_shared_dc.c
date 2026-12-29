#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || (SHENMUE_IS_S1 && !defined(SHENMUE_S1_SHC)))
#include "s1/task/mdlm_dc.h"
#include "s1/model_loader_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/scene_memory_dc.h"
#include "s1/file_loader_dc.h"
#if SHENMUE_IS_S1
#include "s1/character_models_retail_dc.h"
#endif
#include <stdio.h>
#include <string.h>

#include "s1/task/mdlm_load_dc.inc"
#endif
