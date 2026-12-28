OUTPUT_FORMAT("elf32-shl")
OUTPUT_ARCH(sh)
ENTRY(_dc_disc_start)
PROVIDE(__dc_image_limit = __dc_segment + 0x328000);
__dc_stack_top = ADDR(.text);

SECTIONS
{
    . = __dc_segment + 0x10000;
    .disc_boot : { KEEP(*(.text.dc_disc_start)) }
    _discWork = ADDR(.disc_boot) + 0x89c0;
    . = __dc_segment + 0x20000;
    .boot :
    {
        KEEP(*(.text.dc_start))
        . = 0xb0;
        KEEP(*(.data._Q27shenmue2s2.eventExecutionRegions))
        KEEP(*(.text.dc_event_call))
        . = 0x100;
        KEEP(*(.rodata.dc_take))
        KEEP(*/startup_dc.cpp.obj(.data.*.g_currentTaskName))
        . = 0x114;
        __dc_loader_word_begin = .;
        KEEP(*(.data.dc_loader_flag))
        __dc_loader_word_end = .;
        . = 0x118;
        __dc_loaded_act_begin = .;
        KEEP(*(.data.dc_loaded_act))
        __dc_loaded_act_end = .;
        . = 0x11c;
        KEEP(*(.data.dc_movie_boot_status))
        . = 0x120;
        __dc_file_directory_begin = .;
        KEEP(*(.data.dc_file_directory))
        . = 0x140;
        KEEP(*(.data.dc_file_name))
        . = 0x150;
        KEEP(*(.data.dc_default_vblank))
        KEEP(*(.data.dc_frame_vblank))
        KEEP(*(.data.dc_frame_counter))
        KEEP(*(.data.dc_vblank_counter))
        KEEP(*(.data.dc_loading_flags))
        KEEP(*(.data.dc_scene_act))
        KEEP(*(.data.dc_scene_area))
        KEEP(*(.data.dc_scene_entry))
        . = 0x170;
        KEEP(*(.data.dc_frame_unknown170))
        KEEP(*(.data.dc_frame_microseconds))
        . = 0x178;
        __dc_story_step_begin = .;
        KEEP(*(.data.dc_story_step))
        __dc_story_step_end = .;
        . = 0x180;
        KEEP(*(.data.dc_event_task_flags1))
        . = 0x190;
        KEEP(*(.data.dc_event_task_flags2))
        . = 0x1a0;
        KEEP(*(.data.dc_event_task_flags3))
    }
    __dc_event_arguments = ADDR(.boot) + 0x1b0;
    __dc_event_result = __dc_event_arguments + 0x40;
    __dc_event_receiver = __dc_event_result + 4;
    . = __dc_segment + 0x20200;
    __dc_event_functions = .;
    .event_functions : { KEEP(*(.data.dc_event_functions)) }
    __dc_stack_bottom = .;
}
INCLUDE layout.ld
SECTIONS
{
    .text_overflow ALIGN(32) : { . = ALIGN(32);
        *(.text .text.* .gnu.linkonce.t.* PSG PSG32)
    }
    .data_overflow ALIGN(32) : {
        *(.rodata .rodata.* .gnu.linkonce.r.* .data .data.* .gnu.linkonce.d.* CSG DSG CSG32 DSG32)
    }
    .preinit_array : { KEEP(*(.preinit_array)) }
    .init_array : { KEEP(*(.init_array)) }
    .fini_array : { KEEP(*(.fini_array)) }
    .ctors : { KEEP(*(.ctors)) }
    .bss_overflow ALIGN(32) : {
        *(.bss .bss.* .gnu.linkonce.b.* COMMON BSG BSG32)
        . = ALIGN(32);
    }
    __dc_overflow_end = .;

    __dc_text_begin = ABSOLUTE(ADDR(.text));
    __dc_text_contents_end = ABSOLUTE(ADDR(.text) + SIZEOF(.text));
    __dc_initialized_begin = ABSOLUTE(ADDR(.rodata));
    __dc_initialized_contents_end = ABSOLUTE(ADDR(.data) + SIZEOF(.data));
    __preinit_array_start = __dc_arr_preinit_lo;
    __preinit_array_end = __dc_arr_preinit_hi;
    __init_array_start = __dc_arr_init_lo;
    __init_array_end = __dc_arr_init_hi;
    __fini_array_start = __dc_arr_fini_lo;
    __fini_array_end = __dc_arr_fini_hi;
    __dc_ctors_begin = __dc_arr_ctors_lo;
    __dc_ctors_end = __dc_arr_ctors_hi;
    _shenmue_s2_debug_screen_font = _nl_debug_1x1_font;
    __dc_bss_begin = ABSOLUTE(ADDR(.bss));
    __dc_bss_contents_end = ABSOLUTE(ADDR(.bss) + SIZEOF(.bss));
    __dc_bss_end = DEFINED(__dc_mods_bss_end) ? __dc_mods_bss_end : __dc_bss_clear_end;
    ASSERT(SIZEOF(.text_overflow) + SIZEOF(.data_overflow) + SIZEOF(.bss_overflow) == 0, "Unassigned S2 resident sections")
    ASSERT(__dc_overflow_end <= __dc_image_limit, "S2 placed image overlaps the event overlay region")
    ASSERT(__dc_loader_word_begin == ADDR(.boot) + 0x114 && __dc_loader_word_end == ADDR(.boot) + 0x118, "S2 loader sentinel changed layout")
    ASSERT(__dc_loaded_act_begin == ADDR(.boot) + 0x118 && __dc_loaded_act_end == ADDR(.boot) + 0x11c, "S2 loaded act changed layout")
    ASSERT(__dc_loader_word_end <= __dc_loaded_act_begin && __dc_loaded_act_end <= __dc_file_directory_begin, "S2 header words overlap")
    ASSERT(__dc_story_step_begin == ADDR(.boot) + 0x178 && __dc_story_step_end == ADDR(.boot) + 0x17c, "S2 story step changed layout")
    ASSERT(SIZEOF(.event_functions) == __dc_event_function_count * 4, "S2 event function table changed layout")
    ASSERT((__dc_bss_end - __dc_bss_begin) % 4 == 0, "Unaligned S2 BSS")
    ASSERT(__dc_stack_bottom < __dc_stack_top, "S2 boot header overlaps its native stack")
    ASSERT(__dc_bss_end <= __dc_image_limit, "S2 image overlaps the native heap or validation output")
    /DISCARD/ : { *(.comment) *(.note*) }
}
