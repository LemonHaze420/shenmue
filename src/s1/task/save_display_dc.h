#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_SAVE_DISPLAY_HPP)
#define SHENMUE_S1_TASK_SAVE_DISPLAY_HPP
#include "shenmue_dc.h"

#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

typedef SHEN_ARRAY(int8_t, 20, SaveDisplayRow);
enum { kRowLcdm = 5 };
enum { kRowAction = 6 };
enum { kRowAccept = 8 };
enum { kRowCancel = 9 };
enum { kRowNext = 15 };
enum { kRowEntrySound = 17 };
enum { kRowSkipCycles = 18 };

extern const SHEN_ARRAY(SaveDisplayRow, 25, kSaveGridRows);
extern const SHEN_ARRAY(SaveDisplayRow, 29, kScriptedRows);
extern const SHEN_ARRAY(SaveDisplayRow, 32, kDefaultRows);
extern const SHEN_ARRAY(SaveDisplayRow, 30, kSaveProgressRows);
extern const SHEN_ARRAY(SaveDisplayRow, 21, kTitleLoadRows);
extern const SHEN_ARRAY(SaveDisplayRow, 12, kVariant8Rows);
extern const SHEN_ARRAY(SaveDisplayRow, 12, kVariant9Rows);

#endif
