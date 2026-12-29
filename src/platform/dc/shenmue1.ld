OUTPUT_FORMAT("elf32-shl")
OUTPUT_ARCH(sh)
ENTRY(_dc_disc_start)

PROVIDE(_nlsndG2DmaHandleOpen = _nlsndDmaOpen);
PROVIDE(_nlsndG2DmaHandleClose = _nlsndDmaClose);
PROVIDE(_nlsndStreamGenerateHdInfo = _nlsndStreamConfigurationInit);
PROVIDE(_nlsndStreamGetBufInfo = _nlsndStreamGetBuffer);
PROVIDE(_nlsndStreamSetHdInfo = _nlsndStreamConfigure);
PROVIDE(_nlsndStreamStart = _nlsndStreamPlay);
PROVIDE(_nlsndStreamSetHdChs = _nlsndStreamConfigurationSetChannels);
PROVIDE(_nlsndStreamGetPlayPos = _nlsndStreamGetPlayPosition);
PROVIDE(_nlsndStreamSetHdOctFns = _nlsndStreamConfigurationSetPitch);
PROVIDE(_nlsndStreamGetFreq = _nlsndStreamGetSampleRate);
PROVIDE(_nlsndStreamSetHdBitSize = _nlsndStreamConfigurationSetBitsPerSample);
PROVIDE(_nlsndStreamGetBitSize = _nlsndStreamGetBitsPerSample);
PROVIDE(_nlsndStreamSetHdVol = _nlsndStreamConfigurationSetVolume);
PROVIDE(_nlsndStreamChgVol = _nlsndStreamSetVolume);
PROVIDE(_nlsndStreamGetParam = _nlsndStreamConfigurationGet);
PROVIDE(_nlsndStreamSetHdPan = _nlsndStreamConfigurationSetPan);
PROVIDE(_nlsndStreamChgPan = _nlsndStreamSetPan);
PROVIDE(_nlsndStreamSetHdFx = _nlsndStreamConfigurationSetEffects);
PROVIDE(_nlsndStreamChgFx = _nlsndStreamSetEffectsControl);
PROVIDE(_nlsndStreamTranspose = _nlsndStreamSetParameter08);
PROVIDE(_nlsndStreamDetune = _nlsndStreamSetParameter09);
PROVIDE(_nlsndStreamChgFilter = _nlsndStreamSetDirectControl);
PROVIDE(_nlsndStreamSetHdGain = _nlsndStreamConfigurationSetDirectLevel);
PROVIDE(_nlsndStreamGetHdInfo = _nlsndStreamConfigurationGetHeader);
PROVIDE(_nlsndG2DmaRequest = _nlsndDmaTransfer);
PROVIDE(_nlsndG2DmaGetStatus = _nlsndDmaGetStatus);

SECTIONS
{
    .disc_boot 0x0c010000 : { *(.text.dc_disc_start) }
    ASSERT(SIZEOF(.disc_boot) == 0x10000, "Invalid boot monitor size")

    .boot 0x0c020000 :
    {
        *(.text.dc_start)
        . = 0xc8;
        *(.rodata.dc_take)
        *(.data.dc_loader_flag)
    }
    __dc_stack_top = 0x0c038100;
    .sdk 0x0c038100 :
    {
        INCLUDE sdk.ld
        sdk.*(PSG PSG32)
        sdk.*(BSG BSG32)
        sdk.*(CSG CSG32)
        sdk.*(DSG DSG32)
        sdk.*(RSG RSG32)
    }
    __s1_hlib = 0x0c08c8c0;
    .text :
    {
        INCLUDE game.ld
        *shinobi.a:gdfs_*(PSG PSG32)
        *shinobi.a:gdfs*(PSG PSG32)
        *shinobi.a:kdapi_.obj(PSG PSG32)
        *shinobi.a:pdmain_.obj(PSG PSG32)
        *shinobi.a:sg_syCbl.obj(PSG PSG32)
        *shinobi.a:sg_syBrd.obj(PSG PSG32)
        *shinobi.a:vmsapi_.obj(PSG PSG32)
        *shinobi.a:vmsutil_.obj(PSG PSG32)
        *shinobi.a:sg_syRtc.obj(PSG PSG32)
        *shinobi.a:sg_sycf_.obj(PSG PSG32)
        *shinobi.a:lcd_.obj(PSG PSG32)
        *shinobi.a:lcdvms_.obj(PSG PSG32)
        INCLUDE runtime.ld
        *(P)
        *(P16)
        *(P8)
        *(PSG PSG32)
    }
    .bss (NOLOAD) :
    {
        __dc_bss_begin = .;
        *(B)
        *(B32)
        *(COMMON)
        . = ALIGN(4);
        __dc_bss_end = .;
    }
    .aligned :
    {
        *(DALIGN32)
        *(DALIGN32V)
    }
    INCLUDE work.ld
    .rodata :
    {
        INCLUDE tables.ld
        *(C)
        *(C32)
        *(CSG CSG32)
        *(RSG RSG32)
        *(R R32)
    }
    .data :
    {
        *(D)
        *(D32)
        *(DSG DSG32)
    }
    .runtime_bss (NOLOAD) :
    {
        __dc_runtime_bss_begin = .;
        *(BSG)
        *(BSG32)
        *(BCRT)
        *(BALIGN32END)
        __dc_runtime_bss_end = .;
        __dc_runtime_bss_size = ABSOLUTE(__dc_runtime_bss_end - __dc_runtime_bss_begin);
    }
    __dc_bss_size = __dc_bss_end - __dc_bss_begin;
    __dc_heap_size = 0x0ced0000 - 64 - _g_shcImageEnd;
    ASSERT(__dc_bss_end <= __dc_runtime_bss_begin, "Runtime overlaps game BSS")
    ASSERT(__dc_runtime_bss_end == _g_shcImageEnd + 32, "Heap overlaps runtime")
    ASSERT((_g_shcImageEnd & 31) == 0, "Unaligned game heap")
    ASSERT(_g_shcImageEnd + 64 < 0x0ced0000, "No game heap")
}
