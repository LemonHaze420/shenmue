#pragma once
#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/areas/common/et_thr.h"
#include "s2/event_debug_dc.h"
#include "s2/event_queued_dc.h"
#define BOSY_RYO SHEN_NAME4('R', 'Y', 'O', '_')
#define BOSY_SYE SHEN_NAME4('S', 'Y', 'E', '_')
#define BOSY_PROP SHEN_NAME4('a', '0', '4', '3')
#define BOSY_BASE SHEN_NAME4('B', 'A', 'S', 'E')
typedef struct BoutWork {
    Thr *sequence;
    HLibTask *self;
    int active, phase, field10, field14;
    void *motions[16];
    EventReadCharactersWork *characters;
    int argument;
} BoutWork;
typedef struct AuthorWork {
    HLibTask *self;
    int reserved04;
    shen_name command;
    short phase, reserved0e;
} AuthorWork;
void BosyEntry(void *data) __attribute__((section(".text.entry")));
void AreaBOSYMain(void *data);
void BosyInitialize(BoutWork *work);
void BosyAbort(void *data);
void Exit(BoutWork *work);
void Bout_Callback(void *data);
void Sequence_Callback(void *data);
void Fight_Callback(void *data);
void QueueAuthor(shen_name command);
void Author_Callback(void *data);
void BosyStartAuthor(AuthorWork *work);
void BosyAuthor0Frame(void *data);
void BosyAuthor1Frame(void *data);
void BosyAuthor2Frame(void *data);
void BosyDisablePlayer(void);
void BosyRetireAuthor(AuthorWork *work);
void BosyPrepareAuthors(void);
void RestoreAuthorCharacters(void);
void BosyPrepareCharacter(shen_name character);
void BosyRestoreCharacter(shen_name character);
void BosyPrepareProp(shen_name prop);
void BosyRestoreProp(shen_name prop);
int BosyCycleDialogue(const short *dialogues, unsigned short *index, int count);
int NextBattleDialogue(void *data);
void WbsrCreateSmoke(void);
extern const shen_name bosyReadCharacters[];
extern Vector3 wbsrSmokePositions[];
extern unsigned int wbsrSmokeEffects[];

typedef struct BosyBlurWork {
    shen_name character;
    short maximum, frame;
    int direction, reserved0c;
} BosyBlurWork;
void BosyQueueBlur(shen_name character, short maximum, int direction);
void BosyBlurCallback(void *data);

typedef char BosyWorkSize[(sizeof(BoutWork) == 96) ? 1 : -1];
typedef char BosyAuthorSize[(sizeof(AuthorWork) == 16) ? 1 : -1];
#else
#include "s2/area_event.hpp"
namespace shenmue::s2::areas {
void AreaBOSYInit();
void AreaBOSYMain(std::uintptr_t parameter);
extern const ScriptAreaDefinition areaBOSYScriptDefinition;
} // namespace shenmue::s2::areas
#endif
