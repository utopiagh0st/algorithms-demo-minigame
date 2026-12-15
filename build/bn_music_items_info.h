#ifndef BN_MUSIC_ITEMS_INFO_H
#define BN_MUSIC_ITEMS_INFO_H

#include "bn_span.h"
#include "bn_music_item.h"
#include "bn_string_view.h"

namespace bn::music_items_info
{
    constexpr inline pair<music_item, string_view> array[] = {
        make_pair(music_item(0), string_view("anar1")),
        make_pair(music_item(1), string_view("bloody_tears")),
        make_pair(music_item(2), string_view("btears")),
        make_pair(music_item(3), string_view("d_b_undo")),
        make_pair(music_item(4), string_view("dark_experience")),
        make_pair(music_item(5), string_view("lamour_toujours_remix")),
        make_pair(music_item(6), string_view("lavender")),
        make_pair(music_item(7), string_view("popkorn")),
        make_pair(music_item(8), string_view("save_a_prayer")),
    };

    constexpr inline span<const pair<music_item, string_view>> span(array);
}

#endif

