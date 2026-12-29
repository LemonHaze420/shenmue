static void InitializeCashSprite(ScreenSpaceParams *sprite, float x, float y, float depth, int16_t texture, int16_t width, int16_t height) {
    sprite->pvrSurfaceIndex = texture;
    sprite->flags14 = 0;
    sprite->halfScreenX = x;
    sprite->halfScreenY = y;
    sprite->scaledWidth = width;
    sprite->scaledHeight = height;
    sprite->positionScaleX = 1.0f;
    sprite->positionScaleY = 1.0f;
    sprite->angle = 0;
    sprite->depthOrScale = depth;
    sprite->alignmentType = 5;
}

#if SHENMUE_IS_S1

void UI_ICMoInitializeSelectorSprites() {
    int32_t count;
    ScreenSpaceParams *sprite;
    g_cashSelectorPosition.x = -176.0f;
    g_cashSelectorPosition.y = 91.0f;
    g_cashSelectorPosition.speed = 1.0f;
    g_cashSelectorPosition.retained0c = 0.0f;
    g_cashSelectorPosition.retained16 = 2;
    g_cashSelectorPulseScale = 1.0f;
    g_cashCancelLabel.positionScaleX = 1.0f;
    g_cashCancelLabel.positionScaleY = 1.0f;
    g_cashCancelLabel.scaledWidth = 128;
    g_cashCancelLabel.scaledHeight = 32;
    g_cashCancelLabel.depthOrScale = 2.0f;
    g_cashCancelLabel.alignmentType = 5;
    g_cashCancelLabel.angle = 0;
    g_cashCancelLabel.flags14 = 0;
    g_cashCancelLabel.halfScreenX = g_cashSelectorPosition.x;
    g_cashCancelLabel.halfScreenY = g_cashSelectorPosition.y;
    g_cashCancelLabel.pvrSurfaceIndex = -1;
    sprite = g_cashSelectorRows;
    count = 2;
    do {
        sprite->halfScreenY = g_cashSelectorPosition.y;
        sprite->halfScreenX = g_cashSelectorPosition.x;
        sprite->scaledWidth = 96;
        sprite->scaledHeight = 50;
        sprite->positionScaleX = 1.0f;
        sprite->positionScaleY = 1.0f;
        sprite->angle = 0;
        sprite->depthOrScale = 2.0f;
        sprite->alignmentType = 5;
        sprite->pvrSurfaceIndex = 275;
        ++sprite;
    } while (--count);
}
#endif

void UI_ICMoInitializeSprites() {
#if SHENMUE_IS_S1
    ScreenSpaceParams *sprite;
    int32_t count;
    g_cashBalancePosition.x = -516.0f;
    g_cashBalancePosition.y = 340.0f;
    g_cashBalancePosition.speed = 1.0f;
    g_cashBalancePosition.retained0c = 0.0f;
    g_cashBalancePosition.retained16 = 2;
    g_cashBalancePosition.depth = 3.0f;
    g_cashBalanceSuffix.flags14 = 0;
    g_cashBalanceSuffix.halfScreenX = g_cashBalancePosition.x;
    g_cashBalanceSuffix.halfScreenY = g_cashBalancePosition.y + 10.0f;
    g_cashBalanceSuffix.scaledWidth = 16;
    g_cashBalanceSuffix.scaledHeight = 16;
    g_cashBalanceSuffix.positionScaleX = 1.0f;
    g_cashBalanceSuffix.positionScaleY = 1.0f;
    g_cashBalanceSuffix.angle = 0;
    g_cashBalanceSuffix.depthOrScale = g_cashBalancePosition.depth;
    g_cashBalanceSuffix.alignmentType = 5;
    g_cashCurrencySprite.pvrSurfaceIndex = 275;
    g_cashCurrencySprite.flags14 = 0;
    g_cashCurrencySprite.halfScreenX = g_cashBalancePosition.x;
    g_cashCurrencySprite.halfScreenY = g_cashBalancePosition.y;
    g_cashCurrencySprite.scaledWidth = 80;
    g_cashCurrencySprite.scaledHeight = 40;
    g_cashCurrencySprite.positionScaleX = 1.0f;
    g_cashCurrencySprite.positionScaleY = 1.0f;
    g_cashCurrencySprite.angle = 0;
    g_cashCurrencySprite.depthOrScale = g_cashBalancePosition.depth - 1.0f;
    g_cashCurrencySprite.alignmentType = 5;
    sprite = g_cashBalanceDigits;
    count = 8;
    do {
        sprite->pvrSurfaceIndex = 277;
        sprite->flags14 = 0;
        sprite->halfScreenX = g_cashBalancePosition.x;
        sprite->halfScreenY = g_cashBalancePosition.y + 10.0f;
        sprite->scaledWidth = 16;
        sprite->scaledHeight = 16;
        sprite->positionScaleX = 1.0f;
        sprite->positionScaleY = 1.0f;
        sprite->angle = 0;
        sprite->depthOrScale = g_cashBalancePosition.depth;
        sprite->alignmentType = 5;
        ++sprite;
    } while (--count);
    sprite = g_cashSelectorArrows;
    count = 2;
    do {
        if (count == 1)
            sprite->pvrSurfaceIndex = 289;
        else
            sprite->pvrSurfaceIndex = 290;
        sprite->flags14 = 0;
        sprite->halfScreenX = g_cashBalancePosition.x;
        sprite->halfScreenY = g_cashBalancePosition.y;
        sprite->scaledWidth = 16;
        sprite->scaledHeight = 16;
        sprite->positionScaleX = 1.0f;
        sprite->positionScaleY = 1.5f;
        sprite->angle = 0;
        sprite->depthOrScale = g_cashBalancePosition.depth;
        sprite->alignmentType = 5;
        ++sprite;
    } while (--count);
    UI_ICMoInitializeSelectorSprites();
#else
    int32_t index;
    g_cashBalancePosition.x = -516.0f;
    g_cashBalancePosition.y = 340.0f;
    g_cashBalancePosition.speed = 1.0f;
    g_cashBalancePosition.retained0c = 0.0f;
    g_cashBalancePosition.retained16 = 4;
    g_cashBalancePosition.depth = 3.0f;
    InitializeCashSprite(&(g_cashBalanceSuffix), g_cashBalancePosition.x + 32.0f, g_cashBalancePosition.y + 10.0f, g_cashBalancePosition.depth,
        g_cashBalanceSuffix.pvrSurfaceIndex, 16, 16);
    InitializeCashSprite(&(g_cashCurrencySprite), g_cashBalancePosition.x, g_cashBalancePosition.y, g_cashBalancePosition.depth - 1.0f,
        kCashCurrencySprites[g_cashOverlayWork.currency], 80, 40);
    { int32_t index = 0;
for (; index < 5; ++index)
        InitializeCashSprite(&g_cashBalanceDigits[index], g_cashBalancePosition.x + kCashBalanceDigitOffsets[index], g_cashBalancePosition.y + 10.0f,
            g_cashBalancePosition.depth, 46, 16, 16);
}
    {
IconMenuPosition *position = &(g_cashOverlayWork.selectorPosition);
    position->x = -176.0f;
    position->y = 91.0f;
    position->speed = 1.0f;
    position->retained0c = 0.0f;
    position->retained16 = 4;
    { int32_t index = 0;
for (; index < 4; ++index)
        InitializeCashSprite(&g_cashSelectorRows[index], position->x + kCashSelectorRowX[index], position->y + kCashSelectorRowY[index],
            kCashSelectorDepths[index] + 1.0f, 43, 96, 50);
}
    { int32_t index = 0;
for (; index < 5; ++index)
        InitializeCashSprite(&g_cashSelectorDigits[index], (position->x + kCashSelectorRowX[0]) + kCashSelectorDigitOffsets[0],
            position->y + kCashSelectorRowY[0], 5.0f, 46, 16, 16);
}
    g_cashSelectorPulseScale = 1.0f;
}
#endif
}
