#include "map.h"
#include "bn_sprite_items_icon_small_room.h"
#include "bn_sprite_items_icon_small_current_room.h"

#include "bn_point.h"
#include "bn_array.h"
#include "bn_random.h"
#include "bn_sound.h"
#include "bn_sound_items.h"
#include "bn_keypad.h"
#include "enemy.h"

using namespace bn;

Map::Map(bn::random* rnd, GridManager* grid_manager):
    _grid_manager(grid_manager),
    _rnd(rnd)
{   
    _frame = 0;
    _filling_map = false;
    _selected_zone = 0;
}

void Map::fill_map_start() {
    _chamber_candidates.clear();
    _spr_chambers.clear();
    _selected_zone = 0;
    _num_zones = 0;
    for(int y = 0; y < MAP_HEIGHT; y++) {
        for(int x = 0; x < MAP_WIDTH; x++) {
            _map_grid[y][x] = -1; //sin habitaciones
            _cleared_chambers_record[y][x] = false; //ninguna esta completa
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

    for(int i = 0; i < MAX_ROOMS/2; i++) {
        _zone_room_count[i] = 0;
        _zone_cleared_count[i] = 0;
    }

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
            _zone_room_count[_zone_grid[y][x]]++; //contando las habitaciones por zona
        }
    }
}

void Map::start_current_zone() {
    bn::vector<bn::point, MAX_ROOMS> candidates;

    for(int y = 0; y < MAP_HEIGHT; y++) {
        for(int x = 0; x < MAP_WIDTH; x++) {
            if(_zone_grid[y][x] == _selected_zone) {
                candidates.push_back(bn::point(x, y));
            }
        }
    }

    int selected = _rnd->get_unbiased_int(candidates.size());

    _current_chamber_index = candidates[selected];
    int lookup_id = _map_grid[_current_chamber_index.y()][_current_chamber_index.x()];
    load_chamber(lookup_id);
}

void Map::load_chamber(int lookup_id) {
    _current_lookup_id = lookup_id;
    _enemies.clear();
    _grid_manager->set_obstacle_grid(CHAMBER_LOOKUP_TABLE[lookup_id].obstacles_grid);
    _grid_manager->draw_obstacles();
    spawn_enemies(CHAMBER_LOOKUP_TABLE[lookup_id].enemy_positions, CHAMBER_LOOKUP_TABLE[lookup_id].enemies_size);
    if(!_player) {
        _player.emplace(bn::point(7,7),_grid_manager);
    } else {
        _player->reset_for_new_room();
    }
}

void Map::load_random_room() {
    if(CHAMBER_LOOKUP_SIZE <= 1) {
        return;
    }

    int lookup_id = _rnd->get_unbiased_int(CHAMBER_LOOKUP_SIZE);
    while(lookup_id == _current_lookup_id) {
        lookup_id = _rnd->get_unbiased_int(CHAMBER_LOOKUP_SIZE);
    }
    load_chamber(lookup_id);
}

void Map::hide_current_room() {
    _enemies.clear();
    _player.reset();
    _grid_manager->clear_obstacles();
}

void Map::spawn_enemies(const bn::point positions[MAX_ENEMIES], int num_enemies) {
    for(int i = 0; i < num_enemies; i++) {
        _enemies.push_back(Enemy(positions[i],_grid_manager));
    }
}

void Map::update() {
    _frame++;
    if(_filling_map && _frame % 3 == 0) {
        fill_map();
    }
    if(_player) {
        if(bn::keypad::b_pressed()) {
            load_random_room();
            return;
        }
        _player->update();
    }
}
