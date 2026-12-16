#ifndef BN_SPRITE_ITEMS_VISUAL_PATH_H
#define BN_SPRITE_ITEMS_VISUAL_PATH_H

#include "bn_sprite_item.h"

//{{BLOCK(visual_path_bn_gfx)

//======================================================================
//
//	visual_path_bn_gfx, 8x8@4, 
//	+ palette 16 entries, not compressed
//	+ 1 tiles not compressed
//	Total size: 32 + 32 = 64
//
//	Time-stamp: 2026-12-16, 02:56:01
//	Exported by Cearn's GBA Image Transmogrifier, v0.9.2
//	( http://www.coranac.com/projects/#grit )
//
//======================================================================

#ifndef GRIT_VISUAL_PATH_BN_GFX_H
#define GRIT_VISUAL_PATH_BN_GFX_H

#define visual_path_bn_gfxTilesLen 32
extern const bn::tile visual_path_bn_gfxTiles[1];

#define visual_path_bn_gfxPalLen 32
extern const bn::color visual_path_bn_gfxPal[16];

#endif // GRIT_VISUAL_PATH_BN_GFX_H

//}}BLOCK(visual_path_bn_gfx)

namespace bn::sprite_items
{
    constexpr inline sprite_item visual_path(sprite_shape_size(sprite_shape::SQUARE, sprite_size::SMALL), 
            sprite_tiles_item(span<const tile>(visual_path_bn_gfxTiles, 1), bpp_mode::BPP_4, compression_type::NONE, 1), 
            sprite_palette_item(span<const color>(visual_path_bn_gfxPal, 16), bpp_mode::BPP_4, compression_type::NONE));
}

#endif

