#include "game.h"

#include "bn_vector.h"

#include "bn_music.h"
#include "bn_music_items.h"

#include "bn_sprite_ptr.h"
#include "bn_regular_bg_ptr.h"
#include "bn_sprite_text_generator.h"

#include "enemy.h"


#include "bn_regular_bg_items_bg_board.h"
#include "bn_regular_bg_items_bg_dawn.h"

#include "bn_keypad.h"

#include "bn_sprite_items_moon.h"
#include "bn_sprite_items_common_fixed_8x8_font.h"

Game::Game():
    _spr_font(bn::sprite_items::common_fixed_8x8_font),
    _text_generator(_spr_font)
{   
    _text_generator.generate_top_left(15,80,"DEMOSTRACION DE ALGORITMOS",_text_sprites);
    _text_generator.generate_top_left(20,95,"Francisco Salinas",_text_sprites);
    _text_generator.generate_top_left(20,110,"Adriana Bolivar",_text_sprites);
    _gamestate = GAMESTATE::MENU;
    
    bn::music_items::d_b_undo.play();
}

void Game::update_menu() {
    if(bn::keypad::start_pressed()) {
        _map.emplace(&_rnd);
        _map->fill_map_start();
        _text_sprites.clear();
        _text_generator.generate_top_left(5,10,"DETECCION DE ZONAS DE UN MAPA",_text_sprites);
        _text_generator.generate_top_left(5,20,"Union Find",_text_sprites);
        _gamestate = GAMESTATE::MAP_CREATION;
    }
    /*
    else if(bn::keypad::select_pressed()) {
        _bg_dawn.emplace(bn::regular_bg_items::bg_dawn.create_bg(0,-72));
        _bg_dawn->set_priority(3);
        _spr_moon.emplace(bn::sprite_items::moon.create_sprite(0,-56));
        _spr_moon->set_bg_priority(3);
        _bg_board.emplace(bn::regular_bg_items::bg_board.create_bg(0, 16));
        _bg_board->set_priority(2);

        int grid[GRID_HEIGHT][GRID_WIDTH] = {
        {0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0},
        {1, 1, 0, 1, 0, 1, 1, 0, 1, 0, 1, 1, 1, 1, 0},
        {0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 1, 0},
        {0, 1, 1, 1, 1, 1, 0, 1, 1, 1, 1, 1, 0, 1, 0},
        {0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0},
        {1, 1, 1, 1, 1, 1, 0, 1, 0, 1, 0, 1, 1, 1, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0},
        {0, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 1, 1, 1, 0}
        }; 
        _grid_manager.set_obstacle_grid(grid);
        _grid_manager.draw_obstacles();
        _enemy.emplace(14, 0, &_grid_manager);
        
        bn::vector<bn::point,64> path = _enemy->find_path_to(bn::point(0,7));
        _enemy->set_path(path);
        _gamestate = GAMESTATE::CHAMBER;
    }
    */
}

void Game::update_map_creation() {
    _map->update();
    if(bn::keypad::right_pressed() && !_map->is_filling_map()) {
        if(_map->get_selected_zone() == _map->get_num_zones()-1) {
            _map->draw_zone(0);
        } else {
            _map->draw_zone(_map->get_selected_zone()+1);
        }
    } else if(bn::keypad::left_pressed() && !_map->is_filling_map()) {
        if(_map->get_selected_zone() == 0) {
            _map->draw_zone(_map->get_num_zones()-1);
        } else {
            _map->draw_zone(_map->get_selected_zone()-1);
        }
    } 
}

void Game::update() {
    _rnd.update();
    switch (_gamestate) {
    case GAMESTATE::MENU:
        update_menu();
        break;
    case GAMESTATE::MAP_CREATION:
        update_map_creation();
        break;
    default:
        _bg_dawn->set_x(_bg_dawn->x() + 0.5);
        _enemy->update();
        break;
    }
}