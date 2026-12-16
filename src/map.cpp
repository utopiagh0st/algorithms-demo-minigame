#include "map.h"
#include "bn_sprite_items_icon_small_room.h"
#include "bn_point.h"
#include "bn_array.h"
#include "bn_random.h"
#include "bn_sound.h"
#include "bn_sound_items.h"

using namespace bn;

Map::Map(bn::random* rnd):
    _rnd(rnd)
{   
    _frame = 0;
    _filling_map = false;
}

void Map::fill_map_start() {
    _chamber_candidates.clear();
    for(int y = 0; y < MAP_HEIGHT; y++) {
        for(int x = 0; x < MAP_WIDTH; x++) {
            _map_grid[y][x] = -1; //sin habitaciones
        }
    }
    for(int x = 0; x < MAP_WIDTH; x++) {
        for(int y = 0; y < MAP_HEIGHT; y++) {
            _chamber_candidates.push_back(bn::point(x,y));
        }
    }
    
    _generated_chambers = 0;
    _num_chambers = _rnd->get_unbiased_int(MAX_ROOMS*2/7,MAX_ROOMS*3/5);

    _filling_map = true;
}

void Map::fill_map() {
    int selected_candidate = _rnd->get_unbiased_int(_chamber_candidates.size());
    bn::point chamber_index = _chamber_candidates[selected_candidate];
    _map_grid[chamber_index.y()][chamber_index.x()] = _rnd->get_unbiased_int(CHAMBER_LOOKUP_SIZE);

    //dibujo y sonido
    _spr_chambers.push_back(bn::sprite_items::icon_small_room.create_sprite((chamber_index * 8) - bn::point(MAP_WIDTH*4,(MAP_HEIGHT*4)-20)));
    bn::sound_items::change_selection.play(0.5,_rnd->get_unbiased_fixed(0.3,0.6),0);

    _chamber_candidates.erase(_chamber_candidates.begin() + selected_candidate);
    _generated_chambers++;
    if(_generated_chambers == _num_chambers) {
        _filling_map = false;
    }
}

void Map::update() {
    _frame++;
    if(_filling_map && _frame % 4 == 0) {
        fill_map();
    }
}

const bn::array<ChamberData, CHAMBER_LOOKUP_SIZE> CHAMBER_LOOKUP_TABLE = {{
    { //id 0
        {
            {0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0},
            {1, 1, 0, 1, 0, 1, 1, 0, 1, 0, 1, 1, 1, 1, 0},
            {0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 1, 0},
            {0, 1, 1, 1, 1, 1, 0, 1, 1, 1, 1, 1, 0, 1, 0},
            {0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0},
            {1, 1, 1, 1, 1, 1, 0, 1, 0, 1, 0, 1, 1, 1, 0},
            {0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0},
            {0, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 1, 1, 1, 0}
        },
        {
            point(0,0)
        },
        1
    },
    { //id 1
        {
            {0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0},
            {1, 1, 0, 1, 0, 1, 1, 0, 1, 0, 1, 1, 1, 1, 0},
            {0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 1, 0},
            {0, 1, 1, 1, 1, 1, 0, 1, 1, 1, 1, 1, 0, 1, 0},
            {0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0},
            {1, 1, 1, 1, 1, 1, 0, 1, 0, 1, 0, 1, 1, 1, 0},
            {0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0},
            {0, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 1, 1, 1, 0}
        },
        {
            point(0,0)
        },
        1
    }
}};