
@{{BLOCK(visual_path_left_right_bn_gfx)

@=======================================================================
@
@	visual_path_left_right_bn_gfx, 16x16@4, 
@	+ palette 16 entries, not compressed
@	+ 4 tiles Metatiled by 2x2 not compressed
@	Total size: 32 + 128 = 160
@
@	Time-stamp: 2026-12-13, 15:41:10
@	Exported by Cearn's GBA Image Transmogrifier, v0.9.2
@	( http://www.coranac.com/projects/#grit )
@
@=======================================================================

	.section .rodata
	.align	2
	.global visual_path_left_right_bn_gfxTiles		@ 128 unsigned chars
	.hidden visual_path_left_right_bn_gfxTiles
visual_path_left_right_bn_gfxTiles:
	.word 0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x22222222,0x11111111
	.word 0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x22222222,0x11111111
	.word 0x11111111,0x22222222,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000
	.word 0x11111111,0x22222222,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000

	.section .rodata
	.align	2
	.global visual_path_left_right_bn_gfxPal		@ 32 unsigned chars
	.hidden visual_path_left_right_bn_gfxPal
visual_path_left_right_bn_gfxPal:
	.hword 0x7C1F,0x0000,0x2FE0,0x0000,0x0000,0x0000,0x0000,0x0000
	.hword 0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000

@}}BLOCK(visual_path_left_right_bn_gfx)
