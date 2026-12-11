OUTPUT_FORMAT("elf32-shl")
OUTPUT_ARCH(sh)
ENTRY(__dc_orig_boot)
PROVIDE(__dc_image_limit = __dc_segment + 0x328000);
__dc_stack_top = __dc_segment + 0x328000;

SECTIONS
{
    . = __dc_segment + 0x10000;
    .disc_boot : { __dc_orig_boot = .; KEEP(*(.ref.boot)) }
    . = __dc_segment + 0x20000;
    .boot :
    {
        KEEP(*(.text.dc_start))
        . = 0xb0;
        KEEP(*(.data._Q27shenmue2s2.eventExecutionRegions))
        . = 0x100;
        KEEP(*(.rodata.dc_take))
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
    . = __dc_segment + 0x20200;
    .event_functions : { KEEP(*(.data.dc_event_functions)) }
    __dc_stack_bottom = .;
}
INCLUDE placed.ld
SECTIONS
{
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
    __dc_bss_begin = ABSOLUTE(ADDR(.bss));
    __dc_bss_contents_end = ABSOLUTE(ADDR(.bss) + SIZEOF(.bss));
    __dc_bss_end = __dc_bss_clear_end;
    __dc_bss_size = __dc_bss_end - __dc_bss_begin;
    __dc_crt_heap_begin = ALIGN(__dc_overflow_end, 32) < __dc_image_limit - 0x10000 ? ALIGN(__dc_overflow_end, 32) : __dc_heap_lo;
    __dc_crt_heap_end = ALIGN(__dc_overflow_end, 32) < __dc_image_limit - 0x10000 ? __dc_image_limit - 0x10000 : __dc_heap_hi;
    ASSERT(__dc_overflow_end <= __dc_image_limit, "S2 placed image overlaps the event overlay region")
    ASSERT(__dc_loader_word_begin == ADDR(.boot) + 0x114 && __dc_loader_word_end == ADDR(.boot) + 0x118, "S2 loader sentinel changed layout")
    ASSERT(__dc_loaded_act_begin == ADDR(.boot) + 0x118 && __dc_loaded_act_end == ADDR(.boot) + 0x11c, "S2 loaded act changed layout")
    ASSERT(__dc_loader_word_end <= __dc_loaded_act_begin && __dc_loaded_act_end <= __dc_file_directory_begin, "S2 header words overlap")
    ASSERT(__dc_story_step_begin == ADDR(.boot) + 0x178 && __dc_story_step_end == ADDR(.boot) + 0x17c, "S2 story step changed layout")
    ASSERT(SIZEOF(.event_functions) == __dc_event_function_count * 4, "S2 event function table changed layout")
    ASSERT(__dc_stack_bottom < __dc_stack_top, "S2 boot header overlaps its native stack")
    ASSERT(__dc_bss_end <= __dc_image_limit, "S2 image overlaps the native heap or validation output")
    ASSERT(__dc_crt_heap_begin < __dc_crt_heap_end, "S2 resident storage overlaps the runtime heap")
    /DISCARD/ : { *(.comment) *(.note*) }
}
