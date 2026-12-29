void LoadLoadingSprite(PackSlot *pack) {
    void *const data = LoadFileIntoHeapMem(pack, "LD_nl.SPR", SHEN_NAME_VALUE(PACK_FILE_BIN));
    SetSpriteTextureBank(2);
    g_loadingSprite = LoadTEXN(data);
}

#if !(defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_JP))
void DrawLoadingGraphics(uint32_t colour) {
    OriginalStrip strip;
    if (!g_framePresentationPermission)
        return;

    (&strip)->flags = 0;
    (&strip)->corner0 = 0xffffffff;
    (&strip)->vertexCount = 0;
    (&strip)->normalizedY1 = (&strip)->normalizedX2 = 0.0f;
    (&strip)->normalizedY2 = (&strip)->normalizedX3 = 1.0f;
    (&strip)->normalizedY3 = 0.0f;

    (&strip)->normalizedY1 = 0.0f;
    (&strip)->normalizedX2 = 0.875f;
    (&strip)->normalizedY2 = 1.0f;
    (&strip)->normalizedX3 = 1.0f;
    (&strip)->corner0 = colour | 0x00ffffffU;
    (&strip)->flags |= 0x400;
    PlaceScreenQuad(&strip, 4, 230, 424, 160, 21);
    SetRenderFlags_UnmapAndDraw_0(&strip, g_loadingSprite, 6.0f);

    (&strip)->flags = 0;
    (&strip)->corner0 = 0xffffffff;
    (&strip)->vertexCount = 0;
    (&strip)->normalizedY1 = (&strip)->normalizedX2 = 0.0f;
    (&strip)->normalizedY2 = (&strip)->normalizedX3 = 1.0f;
    (&strip)->normalizedY3 = 0.0f;

    (&strip)->normalizedY1 = 0.0f;
    (&strip)->normalizedX2 = 0.75f;
    (&strip)->normalizedY2 = 0.125f;
    (&strip)->normalizedX3 = 0.875f;
    (&strip)->corner0 = colour | 0x00ffffffU;
    (&strip)->flags |= 0x400;
    PlaceScreenQuad(&strip, 4, 390, 424, 20, 21);
    SetRenderFlags_UnmapAndDraw_0(&strip, g_loadingSprite, 6.0f);
}
#endif
