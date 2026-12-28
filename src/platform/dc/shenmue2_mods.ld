SECTIONS
{
    .mods_bss ALIGN(32) :
    {
        */mods_menu_dc.*.obj(.bss .bss.* COMMON)
        . = ALIGN(4);
        __dc_mods_bss_end = ABSOLUTE(.);
    }
    .mods_data ALIGN(32) : { */mods_menu_dc.*.obj(.rodata .rodata.* .data .data.*) }
    .mods_text ALIGN(32) :
    {
        */mods_menu_dc.*.obj(.text .text.*)
        */lens_flare_dc.cpp.obj(.text)
        */date_time.cpp.obj(.text)
        *(.text.UpdateGameTime__*) *(.text.RewindMinute__*) *(.text.CheckTimeHudVisibility__*)
        *(.text.plymUpdateDuringSearchRequest__* .text.plymUpdateHeldState__*)
        *(.text.CompleteQuickIcon__* .text.UpdateQuickIconSingleButton__* .text.UpdateQuickIconSplitDirections__*)
        *(.text.DrawQuickIcon__* .text.DoQteDraw__*)
        *(.text.ReleaseEasyOptionTextures__* .text.ReloadEasyOptionTextures__* .text.IsEasyOptionCaptionSelected__*)
        *(.text.DrawEasyOptionMenu__* .text.UpdateEasyOptionSelectionInput__* .text.EasyOptionTaskCallback__*)
        *(.text.ControlTitleOptions__* .text.DrawTitleOptions__*)
    }
}
INSERT BEFORE .text_overflow;
