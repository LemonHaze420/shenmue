#ifndef SHENMUE_S2_AREAS_QC01_SRC_QC01_H
#define SHENMUE_S2_AREAS_QC01_SRC_QC01_H

#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/areas/common/et_street_watch.h"

typedef struct Qc01SearchItem {
    shen_name prop, search;
    short item;
    unsigned short price;
} Qc01SearchItem;

typedef struct Qc01SearchShop {
    shen_name area, speaker;
    Qc01SearchItem items[6];
} Qc01SearchShop;

extern Qc01SearchShop qc01SearchShops[];

void AreaCleanup(int night);
void LoadQc01SceneSound(int night);
void Qc01MainCallback(void *data);
void UpdateQc01Help(int force);
int EnableQc01SearchItems(shen_name area, shen_name item);
Qc01SearchShop *FindQc01SearchShop(shen_name area);
void UpdateQc01SearchItems(Qc01SearchShop *shop, shen_name item);
#endif

#endif
