#ifndef BN_SPRITE_ITEMS_OBSTACLE_SPIKES_H
#define BN_SPRITE_ITEMS_OBSTACLE_SPIKES_H

#include "bn_sprite_item.h"

//{{BLOCK(obstacle_spikes_bn_gfx)

//======================================================================
//
//	obstacle_spikes_bn_gfx, 32x32@4, 
//	+ palette 16 entries, not compressed
//	+ 16 tiles Metatiled by 4x4 not compressed
//	Total size: 32 + 512 = 544
//
//	Time-stamp: 2026-12-13, 15:41:10
//	Exported by Cearn's GBA Image Transmogrifier, v0.9.2
//	( http://www.coranac.com/projects/#grit )
//
//======================================================================

#ifndef GRIT_OBSTACLE_SPIKES_BN_GFX_H
#define GRIT_OBSTACLE_SPIKES_BN_GFX_H

#define obstacle_spikes_bn_gfxTilesLen 512
extern const bn::tile obstacle_spikes_bn_gfxTiles[16];

#define obstacle_spikes_bn_gfxPalLen 32
extern const bn::color obstacle_spikes_bn_gfxPal[16];

#endif // GRIT_OBSTACLE_SPIKES_BN_GFX_H

//}}BLOCK(obstacle_spikes_bn_gfx)

namespace bn::sprite_items
{
    constexpr inline sprite_item obstacle_spikes(sprite_shape_size(sprite_shape::SQUARE, sprite_size::BIG), 
            sprite_tiles_item(span<const tile>(obstacle_spikes_bn_gfxTiles, 16), bpp_mode::BPP_4, compression_type::NONE, 1), 
            sprite_palette_item(span<const color>(obstacle_spikes_bn_gfxPal, 16), bpp_mode::BPP_4, compression_type::NONE));
}

#endif

