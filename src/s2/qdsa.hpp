#pragma once
#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/areas/area_qdss.hpp"
typedef struct QdsaAuthorWork {
    int state;
    shen_name *actors, *props;
    int selector;
} QdsaAuthorWork;
int BeginQdsaAuthor(HLibTask *parent, int selector);
int UpdateQdsaAuthor(void);
int RunQdsaEntrance(QdsaAuthorWork *work);
int RunQdsaPassage(QdsaAuthorWork *work);
void PrepareQdsaCharacters(QdsaAuthorWork *work);
void RestoreQdsaCharacters(QdsaAuthorWork *work);
void PrepareQdsaCharacter(shen_name character);
void RestoreQdsaCharacter(shen_name character);
void PrepareQdsaProp(shen_name character);
void RestoreQdsaProp(shen_name character);
extern shen_name entranceActors[], entranceProps[], passageActors[], passageProps[];
enum { ryo = QDSS_RYO, ren = QDSS_REN, tgy = SHEN_NAME4('T', 'G', 'Y', '_'), invalid = QDSS_INVALID };
#else
#include "s2/hlib.hpp"
#include <cstdint>
namespace shenmue::s2 {
void BeginQdsaAuthor(HLib::Task *parent, std::int32_t selector);
std::int32_t UpdateQdsaAuthor();
} // namespace shenmue::s2
#endif
