#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/areas/QC01/src/qc01.h"

Qc01SearchShop qc01SearchShops[] = {
    {SHEN_NAME4('W', 'T', 'R', '0'), SHEN_NAME4('B', 'B', 'T', '_'),
        {
            {SHEN_NAME4('M', '4', '0', '1'), 0, 3024, 300},
            {SHEN_NAME4('M', '4', '0', '2'), 0, 3011, 200},
            {SHEN_NAME4('M', '4', '0', '3'), 0, 3016, 200},
            {SHEN_NAME4('M', '4', '0', '4'), 0, 3020, 100},
            {SHEN_NAME4('M', '4', '0', '5'), 0, 3019, 100},
            {0, 0, 0, 0},
        }},
    {SHEN_NAME4('Q', 'C', 'A', 'C'), SHEN_NAME4('J', 'I', '9', '_'),
        {
            {SHEN_NAME4('M', '4', '0', '1'), 0, 3018, 150},
            {SHEN_NAME4('M', '4', '0', '2'), 0, 3017, 150},
            {SHEN_NAME4('M', '4', '0', '3'), 0, 3014, 150},
            {SHEN_NAME4('M', '4', '0', '4'), 0, 3015, 100},
            {0, 0, 0, 0},
            {0, 0, 0, 0},
        }},
    {SHEN_NAME4('Q', 'C', 'A', 'D'), SHEN_NAME4('Z', 'Y', 'C', '_'),
        {
            {SHEN_NAME4('M', '4', '0', '5'), 0, 3023, 500},
            {SHEN_NAME4('M', '4', '0', '6'), 0, 3012, 250},
            {SHEN_NAME4('M', '4', '0', '7'), 0, 3013, 200},
            {0, 0, 0, 0},
            {0, 0, 0, 0},
            {0, 0, 0, 0},
        }},
    {0},
};

int EnableQc01SearchItems(shen_name area, shen_name item) {
    int found = 0;
    Qc01SearchShop *shop = FindQc01SearchShop(area);
    if (shop) {
        UpdateQc01SearchItems(shop, item);
        SHENMUE_EVENT_CLOBBER("r8");
        SHENMUE_EVENT_USE(item);
        found = 1;
    }
    return found;
}

Qc01SearchShop *FindQc01SearchShop(shen_name area) {
    Qc01SearchShop *result = 0;
    int index = 0;
    while (qc01SearchShops[index].area) {
        if (qc01SearchShops[index].area == area) {
            result = &qc01SearchShops[index];
            break;
        }
        index++;
    }
    return result;
}

void UpdateQc01SearchItems(Qc01SearchShop *shop, shen_name item) {
    int index;
    if (shop) {
        for (index = 0; index < 6; index++) {
            if (shop->items[index].prop && (!item || item == shop->items[index].prop)) {
                if (FTBL.GetItemState(shop->items[index].item)) {
                    FTBL.SetDisplayFlagForProp(shop->items[index].prop, 0);
                    if (shop->items[index].search)
                        FTBL.srchSetTargetEnabled(shop->items[index].search, 0);
                } else {
                    FTBL.SetDisplayFlagForProp(shop->items[index].prop, 1);
                    if (shop->items[index].search)
                        FTBL.srchSetTargetEnabled(shop->items[index].search, 1);
                }
            }
        }
    }
}

#endif
