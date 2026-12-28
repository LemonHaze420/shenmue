#include "shenmue.h"

    .section .text.arcade_audio,"ax",@progbits
    .align 2
    .type .Lstream_position,@function
.Lstream_position:
    mov.l r5,@-r15
    sts.l pr,@-r15
    mov.l .Lget_position,r0
    jsr @r0
    nop
    lds.l @r15+,pr
    rts
    mov.l @r15+,r5
    .size .Lstream_position,.-.Lstream_position
.Lget_position:
    .long _nlsndStreamGetPlayPosition__Q27shenmue2s2s

    .global _s2_arcade_initialize_aica
    .type _s2_arcade_initialize_aica,@function
_s2_arcade_initialize_aica:
    sts.l pr,@-r15
    mov r4,r1
    mov.w .Ldriver_value,r2
    mov.w .Ldriver_offset,r3
    add r3,r1
    mov.l r2,@r1
    mov.l .Linitialize,r0
    jsr @r0
    nop
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    mov.l .Lget_mode,r0
    jsr @r0
    nop
    mov r0,r4
    mov.l .Lset_mode,r0
    jsr @r0
    nop
#endif
    lds.l @r15+,pr
    rts
    nop
    .size _s2_arcade_initialize_aica,.-_s2_arcade_initialize_aica
.Ldriver_value:  .word 0x6f4
.Ldriver_offset: .word 0xc4
    .align 2
.Linitialize:    .long _SOND_InitializeAicaDriver__Q27shenmue2s2PCUlUl
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
.Lget_mode:      .long _GetSystemAudioOutputMode__Q27shenmue2s2v
.Lset_mode:      .long _SetSystemAudioOutputMode__Q27shenmue2s2l
#endif
.Lunused_callback:
    rts
    nop
    .balign 256

    .section .rodata.arcade_imports,"a",@progbits
    .align 2
.Larcade_work:
    .long 0,0,0,0

    .macro arcade_imports input,vertex_end,extension,position,release,callback,reset,submit
    .long _kmRender, _kmFlipFrameBuffer, __Q37shenmue2dc3sdk.g_renderSubmissionActive
    .long _kmProcessVertexRenderState, _kmSetVertexRenderState, __nj_vertex_buffer_
    .long _kmStartVertexStrip, _kmSetVertex, _kmSetPaletteMode, _kmSetPaletteData, \input
    .long __Q27shenmue2s2.g_peripheralInputSnapshots, _kmSetPixelClipping, _kmSetEORCallback
    .long _kmRenderTexture, _kmSetGlobalClipping, _kmChangeDisplayFilterMode
    .long _kmSetDisplayMode, _syCblCheckCable, _InitializeSystem__Q37shenmue2dc3sdklUll
    .long __nj_SystemConfigStruct_, _kmSetSystemConfiguration, _kmSetUserClipping
    .long _kmSetAutoSortMode, _kmSetHSyncCallback, _kmSetHSyncLine, _kmGetCurrentScanline
    .long \vertex_end
    .long 0, 0, 0
    .long \extension, _SOND_UploadBank__Q27shenmue2s2PCUll
    .long _SOND_ExecuteRawAicaCommand__Q27shenmue2s2Ul
    .long _nlsndExecuteAicaCommand__Q27shenmue2s2UlUll
    .long _SOND_ConfigureStreamSlots__Q27shenmue2s2sss, _nlsndStreamOpen__Q27shenmue2s2s
    .long _nlsndStreamClose__Q27shenmue2s2s, _nlsndStreamPlay__Q27shenmue2s2s, \position
    .long _nlsndStreamConfigurationInit__Q27shenmue2s2PQ37shenmue2s123AicaStreamConfiguration
    .long _nlsndStreamGetBuffer__Q27shenmue2s2ssPUl
    .long _nlsndStreamConfigurationSetBitsPerSample__Q27shenmue2s2PQ37shenmue2s123AicaStreamConfigurations
    .long _nlsndStreamConfigurationSetChannels__Q27shenmue2s2PQ37shenmue2s123AicaStreamConfigurations
    .long _nlsndStreamConfigurationSetEffects__Q27shenmue2s2PQ37shenmue2s123AicaStreamConfigurationUcs
    .long _nlsndStreamConfigurationSetDirectLevel__Q27shenmue2s2PQ37shenmue2s123AicaStreamConfigurationUc
    .long _nlsndStreamConfigure__Q27shenmue2s2sPCQ37shenmue2s123AicaStreamConfiguration
    .long _nlsndStreamConfigurationSetPitch__Q27shenmue2s2PQ37shenmue2s123AicaStreamConfigurationsUs
    .long _nlsndStreamConfigurationSetPan__Q27shenmue2s2PQ37shenmue2s123AicaStreamConfigurationsUc
    .long _nlsndStreamConfigurationSetVolume__Q27shenmue2s2PQ37shenmue2s123AicaStreamConfigurationsUc
    .long \release, \callback, \reset, \submit
    .long 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    .long _gdFsOpen, _gdFsClose, _gdFsRead, _gdFsSeek, _gdFsReqRd32, _gdFsGetStat
    .long _gdFsGetErrStat, _gdFsGetDrvStat, _gdFsReqDrvStat, _gdFsGetSysHn
    .endm

    .global _s2_out_run_imports
    .global _s2_after_burner_imports
    .global _s2_harrier_imports
    .set .Lread_input,_SnapshotPeripheralInputs__Q27shenmue2s2v
    .set .Lrelease_bank,_SOND_ReleaseBank__Q27shenmue2s2l
    .set .Lenvironment,_nlsndExecuteEnvironmentAicaCommand__Q27shenmue2s2UlUll
    .set .Lsubmit,_SubmitFrame__Q37shenmue2dc3sdkv
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .set .Lposition,_nlsndStreamGetPlayPosition__Q27shenmue2s2s
#else
    .set .Lposition,.Lstream_position
#endif

_s2_out_run_imports:
    arcade_imports .Lread_input,_kmSetEndOfVertexCallback,_kmiDeviceExtension,.Lposition,.Lrelease_bank,.Lenvironment,_kmResetRenderer,.Lsubmit
_s2_after_burner_imports:
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    arcade_imports .Lread_input,0,_kmiDeviceExtension,.Lposition,0,_kmSetEndOfVertexCallback,_kmResetRenderer,.Lsubmit
#else
    arcade_imports .Lread_input,_kmSetEndOfVertexCallback,0,.Lposition,.Lrelease_bank,_s2_arcade_initialize_aica,0,.Lenvironment
    .long 0,0,0,0,0,0
    .long _kmSetWaitVsyncCount, _kmCreateTextureSurface, _kmLoadTexture
    .long _kmSetBorderColor, _kmSetPaletteBankData
    .long _pdInitPeripheral, _pdExitPeripheral, _pdExecPeripheralServer, _pdGetPeripheral
#if defined(SHENMUE_TARGET_S2_DC_EU)
    .long _s2_arcade_cable
#else
    .long _syCblCheck
#endif
    .long _kmInitDevice, _pdGetPeripheralError
    .long _pdSetIntFunction, _pdGetPeripheralDirect
#endif
    .long .Lunused_callback, _gdFsGetDrvStat, _kmGarbageCollectTexture
    .long _kmProcessVertexRenderState, _kmSetVertex, _kmSetVertexRenderState, _kmStartVertexStrip
    .long .Larcade_work, _CosFixed__Q37shenmue2dc3sdkl
    .long _SetVertexBufferSizes__Q37shenmue2dc3sdkllll
    .long _DrawOpaquePolygon__Q27shenmue2s2lPC15NJS_POLYGON_VTX
    .long _DrawTranslucentTextureH__Q27shenmue2s2lPC16NJS_TEXTUREH_VTXUl
    .long _DrawTranslucentPolygon__Q27shenmue2s2lPC15NJS_POLYGON_VTX
    .long _ReleaseTextureCacheSurface__Q27shenmue2s2l, _ReleaseTextureCacheSurfaces__Q27shenmue2s2v
    .long .Lunused_callback, .Lunused_callback
    .long _InitializeDebugScreenPrint__Q27shenmue2s2v, _InitializeTextureCellStorage__Q27shenmue2s2v
    .long _InitializeLightState__Q37shenmue2dc3sdkv
    .long _SetDebugScreenTextPosition__Q27shenmue2s2ll, .Lunused_callback
    .long _shenmue_s2_event_DebugLogToScreen, _EnablePrint__Q37shenmue2dc3sdkv
    .long _njSetBackColor, _SetBorderColour__Q37shenmue2dc3sdkUl
    .long _SetPrintCharacterSize__Q37shenmue2dc3sdkll
    .long _LoadAndFindTEXN__Q27shenmue2s2PCQ37shenmue2s212TextureChunk
    .long _SetPolygonContextMode__Q37shenmue2dc3sdkUl
    .long _SetFrameInterruptCallback__Q27shenmue2s2PFv_v, _SinFixed__Q37shenmue2dc3sdkl
    .long _s2_arcade_initialize_aica
    .long _nlsndStreamSetPan__Q27shenmue2s2sss, _nlsndStreamSetVolume__Q27shenmue2s2sss
    .long _nlsndStreamClose__Q27shenmue2s2s
    .long _nlsndStreamConfigurationInit__Q27shenmue2s2PQ37shenmue2s123AicaStreamConfiguration
    .long _nlsndStreamGetBuffer__Q27shenmue2s2ssPUl, .Lstream_position
    .long _SOND_ConfigureStreamSlots__Q27shenmue2s2sss, _nlsndStreamOpen__Q27shenmue2s2s
    .long _nlsndStreamConfigurationSetBitsPerSample__Q27shenmue2s2PQ37shenmue2s123AicaStreamConfigurations
    .long _nlsndStreamConfigurationSetChannels__Q27shenmue2s2PQ37shenmue2s123AicaStreamConfigurations
    .long _nlsndStreamConfigure__Q27shenmue2s2sPCQ37shenmue2s123AicaStreamConfiguration
    .long _nlsndStreamConfigurationSetPitch__Q27shenmue2s2PQ37shenmue2s123AicaStreamConfigurationsUs
    .long _nlsndStreamConfigurationSetPan__Q27shenmue2s2PQ37shenmue2s123AicaStreamConfigurationsUc
    .long _nlsndStreamConfigurationSetVolume__Q27shenmue2s2PQ37shenmue2s123AicaStreamConfigurationsUc
    .long _nlsndStreamPlay__Q27shenmue2s2s, _nlsndStreamStop__Q27shenmue2s2s
    .long .Lread_input, _SetTextureMemorySize__Q37shenmue2dc3sdkUl
    .long _SetVertexWorkBase__Q37shenmue2dc3sdkPv, _InitializeRenderingMode__Q37shenmue2dc3sdkv
    .long .Lsubmit, _pdInitPeripheral, _pdLcdInit
    .long .Larcade_work, _shenmue_dc_configure_cpu_cache, _PurgeDataCache__Q37shenmue2dc3sdkPvUl
    .long s2_dc_interrupt_priority, s2_dc_set_interrupt
    .long _syCblCheckCable, _pdGetPeripheral, _ShutdownFrameInterruptNullsub__Q27shenmue2s2v
    .long __Q27shenmue2s2.g_textureCacheSurfaces, __nj_vertex_buffer_, __nj_current_ctx_
    .long __Q27shenmue2s2.g_peripheralInputSnapshots

#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    .section .text.harrier_frame,"ax",@progbits
    .align 2
.Lharrier_frame:
    sts.l pr,@-r15
    mov.l .Linput,r0
    mov.l .Lharrier_credits,r1
    jsr @r0
    mov.l r0,@r1
    mov.l .Lframe,r0
    jmp @r0
    lds.l @r15+,pr
.Linput:            .long .Lread_input
.Lharrier_credits:  .long 0x0c4103d0
.Lframe:            .long .Lsubmit
    .section .rodata.harrier_imports,"a",@progbits
    .align 2
_s2_harrier_imports:
    arcade_imports .Lharrier_frame,0,0,.Lposition,0,_kmSetEndOfVertexCallback,_kmResetRenderer,.Lsubmit
#else
_s2_harrier_imports:
    arcade_imports .Lread_input,0,0,.Lposition,0,_kmSetEndOfVertexCallback,_kmResetRenderer,.Lsubmit
#endif
