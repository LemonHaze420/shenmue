#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_SCNT_DIALOGUE_HPP)
#define SHENMUE_S1_TASK_SCNT_DIALOGUE_HPP
#include "shenmue_dc.h"
#include "s1/task/scnt_dc.h"
#include "s1/task/wind_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
void ProcessDialogueRelated(WindEntry *window, int32_t reason, void *context);
#endif

bool IsShiftJisLeadByte(uint8_t value);
bool IsShiftJisTrailByte(uint8_t value);
void ResetDialogueWindow(WindEntry *window);
bool AdvanceDialogueToken(ScntDialogueTokenReader *reader);
uint16_t DecodeDialogueGlyph(const ScntDialogueTokenReader *reader);
void ConsumeDialogueTokens(ScntDialogueWork *dialogue, WindEntry *window);
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
bool IsEucJpLeadByte(uint8_t value);
bool IsEucJpTrailByte(uint8_t value);
void InitializeDialogueTokenReader(int32_t encoding, const char *text, ScntDialogueTokenReader *reader);
int32_t FindOpeningDialogueQuote(int32_t encoding, ScntDialogueTokenReader *reader);
#endif

#endif
