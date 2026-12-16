
@{{BLOCK(visual_path_bn_gfx)

@=======================================================================
@
@	visual_path_bn_gfx, 8x8@4, 
@	+ palette 16 entries, not compressed
@	+ 1 tiles not compressed
@	Total size: 32 + 32 = 64
@
@	Time-stamp: 2026-12-16, 02:56:01
@	Exported by Cearn's GBA Image Transmogrifier, v0.9.2
@	( http://www.coranac.com/projects/#grit )
@
@=======================================================================

	.section .rodata
	.align	2
	.global visual_path_bn_gfxTiles		@ 32 unsigned chars
	.hidden visual_path_bn_gfxTiles
visual_path_bn_gfxTiles:
	.word 0x00000000,0x02211220,0x02100120,0x01000010,0x01000010,0x02100120,0x02211220,0x00000000

	.section .rodata
	.align	2
	.global visual_path_bn_gfxPal		@ 32 unsigned chars
	.hidden visual_path_bn_gfxPal
visual_path_bn_gfxPal:
	.hword 0x7C1F,0x0000,0x2FE0,0x0000,0x0000,0x0000,0x0000,0x0000
	.hword 0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000

@}}BLOCK(visual_path_bn_gfx)
