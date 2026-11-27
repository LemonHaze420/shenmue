	.section .text.boot_shim_njSetPaletteData,"ax"
	.global _njSetPaletteData
	.align 2
_njSetPaletteData:
	mov r5,r0
	mov r6,r5
	mov.l 1f,r1
	jmp @r1
	mov r0,r6
	.align 2
1:	.long 0x8c1ddd9c
