#include "map.h"
#include "bn_sprite_items_icon_small_room.h"
#include "bn_sprite_items_icon_small_current_room.h"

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
    _selected_zone = 0;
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
        detect_zones();
        draw_zone(0);
        _filling_map = false;
    }
}

void Map::draw_zone(int zone) {
    _spr_chambers.clear();
    
    for(int x = 0; x < MAP_WIDTH; x++) {
        for(int y = 0; y < MAP_HEIGHT; y++) {
            if(_zone_grid[y][x] != -1) {
                bn::sprite_item room_icon = bn::sprite_items::icon_small_room;
                if(_zone_grid[y][x] == zone) {
                    room_icon = bn::sprite_items::icon_small_current_room;
                }
                _spr_chambers.push_back(room_icon.create_sprite((bn::point(x,y) * 8) - bn::point(MAP_WIDTH*4,(MAP_HEIGHT*4)-20)));
            }  
        }
    }
    _selected_zone = zone;
    bn::sound_items::select.play(0.6,_rnd->get_unbiased_fixed(0.3,0.6),0);
}

void Map::detect_zones() {
    _union_find.initialize(MAX_ROOMS);
    for(int y = 0; y < MAP_HEIGHT; y++) {
        for(int x = 0; x < MAP_WIDTH; x++) {
            _zone_grid[y][x] = -1;
        }
    }

    //chekeo d todas las casillas
    for(int y = 0; y < MAP_HEIGHT; y++) {
        for(int x = 0; x < MAP_WIDTH; x++) {
            //checamos si la casilla tiene habitación
            if(_map_grid[y][x] == -1) {
                continue;
            }

            int current_id = y * MAP_WIDTH + x; //le damos un id para poder utilizar el arreglo con las posiciones de la matriz

            //checamos derecha y abajo para unirlos de manera bidireccional
            if(x + 1 < MAP_WIDTH && _map_grid[y][x + 1] != -1) { //derecha
                int right_id = y * MAP_WIDTH + (x + 1);
                _union_find.unite(current_id, right_id);
            }

            if(y + 1 < MAP_HEIGHT && _map_grid[y + 1][x] != -1) { //abajo
                int down_id = (y + 1) * MAP_WIDTH + x;
                _union_find.unite(current_id, down_id);
            }
        }

    }

    int root_to_zone[MAX_ROOMS];

    for(int i = 0; i < MAX_ROOMS; i++) {
        root_to_zone[i] = -1;
    }

    _num_zones = 0;

    for(int y = 0; y < MAP_HEIGHT; y++) {
        for(int x = 0; x < MAP_WIDTH; x++) {
            if(_map_grid[y][x] == -1) {
                continue;
            }

            int current_id = y * MAP_WIDTH + x;
            int root = _union_find.find(current_id);

            if(root_to_zone[root] == -1) {
                root_to_zone[root] = _num_zones;
                _num_zones++;
            }

            _zone_grid[y][x] = root_to_zone[root];
        }
    }
}

void Map::update() {
    _frame++;
    if(_filling_map && _frame % 3 == 0) {
        fill_map();
    }
}

//datos en memoria:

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