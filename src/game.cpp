#include "game.h"

#include "bn_vector.h"

#include "bn_music.h"
#include "bn_music_items.h"

#include "bn_sprite_ptr.h"
#include "bn_fixed_point.h"
#include "bn_regular_bg_ptr.h"
#include "bn_sprite_text_generator.h"
#include <charconv>


#include "enemy.h"


#include "bn_regular_bg_items_bg_board.h"
#include "bn_regular_bg_items_bg_dawn.h"

#include "bn_keypad.h"

#include "bn_sprite_items_moon.h"
#include "bn_sprite_items_enemy_skeleton.h"
#include "bn_sprite_items_common_fixed_8x8_font.h"

Game::Game():
    _spr_font(bn::sprite_items::common_fixed_8x8_font),
    _text_generator(_spr_font)
{   
    _text_generator.generate_top_left(15,80,"DEMOSTRACION DE ALGORITMOS",_text_sprites);
    _text_generator.generate_top_left(20,95,"Francisco Salinas",_text_sprites);
    _text_generator.generate_top_left(20,110,"Adriana Bolivar",_text_sprites);
    _text_generator.generate_top_left(10,150,"START: iniciar juego",_text_sprites);
    _gamestate = GAMESTATE::MENU;
    
    bn::music_items::d_b_undo.play();
}

void Game::update_menu() {
    if(bn::keypad::start_pressed()) {
        _map.emplace(&_rnd, &_grid_manager);
        _map->fill_map_start();
        _text_sprites.clear();
        _text_generator.generate_top_left(5,10,"DETECCION DE ZONAS DE UN MAPA",_text_sprites);
        _text_generator.generate_top_left(5,20,"Union Find",_text_sprites);
        _text_generator.generate_top_left(5,130,"A: generar otro mapa",_text_sprites);
        _text_generator.generate_top_left(5,140,"Espera a que este listo",_text_sprites);
        _text_generator.generate_top_left(5,150,"START: entrar  A: otro mapa",_text_sprites);

        _gamestate = GAMESTATE::MAP_CREATION;
    }
}

void Game::begin_binary_search() {
    _search_target_index = 14;
    _search_low = 0;
    _search_high = 14;
    _search_previous_low = 0;
    _search_previous_high = 14;
    _search_finished = false;
    _search_mid = -1;
    _search_skeletons.clear();
    for(int i = 0; i < 15; i++) {
        int x = -112 + (i * 16);
        _search_skeletons.push_back(bn::sprite_items::enemy_skeleton.create_sprite(bn::point(x, -25)));
        _search_skeletons.at(_search_skeletons.size() - 1).set_bg_priority(0);
    }
    draw_binary_search();
    _gamestate = GAMESTATE::BINARY_SEARCH;
}

void Game::draw_chamber_demo_labels() {
    _text_sprites.clear();
    _text_generator.generate_top_left(0,10,"CAMINO OPTIMO A UNA CASILLA, Dijkstra",_text_sprites);
    _text_generator.generate_top_left(0,20,"A:Avanzar B:Nuevo Start:Siguiente",_text_sprites);
}

void Game::draw_binary_search() {
    static const char* values[15] = {"1", "2", "3", "4", "5", "6", "7", "8", "9", "10", "11", "12", "13", "14", "15"};
    _text_sprites.clear();
    _text_generator.generate_top_left(5,10,"BUSQUEDA BINARIA",_text_sprites);
    _text_generator.generate_top_left(5,20,"ORDEN: 1 A 15",_text_sprites);
    for(int i = 0; i < 15; i++) {
        int x = -112 + (i * 16);
        int label_x = x + 116;
        if(i == _search_target_index) {
            _text_generator.generate_top_left(label_x,30,"T",_text_sprites);
        }
        if(i == _search_mid) {
            _text_generator.generate_top_left(label_x + (i == _search_target_index ? 6 : 0),35,"M",_text_sprites);
        }

        int sprite_y = -25;
        if(_search_mid >= 0 && (i < _search_low || i > _search_high)) {
            sprite_y = 8;
        }
        if(_search_finished && _search_found && i == _search_target_index) {
            sprite_y = -34;
        }
        _search_skeletons[i].set_position(bn::fixed_point(x, sprite_y));
    }
    _text_generator.generate_top_left(5,106,"Objetivo:",_text_sprites);
    _text_generator.generate_top_left(77,106,values[_search_target_index],_text_sprites);
    _text_generator.generate_top_left(5,118,"A: paso  flechas: objetivo",_text_sprites);
    _text_generator.generate_top_left(5,152,"START: menu",_text_sprites);
    if(_search_mid >= 0) {
        _text_generator.generate_top_left(5,130,"Rango:",_text_sprites);
        _text_generator.generate_top_left(53,130,values[_search_previous_low],_text_sprites);
        _text_generator.generate_top_left(61,130," -",_text_sprites);
        _text_generator.generate_top_left(80,130,values[_search_previous_high],_text_sprites);
    }
    if(_search_finished) {
        _text_generator.generate_top_left(5,142,_search_found ? "OBJETIVO ENCONTRADO" : "NO ENCONTRADO",_text_sprites);
    } else if(_search_mid >= 0) {
        _text_generator.generate_top_left(5,142,"Medio:",_text_sprites);
        _text_generator.generate_top_left(53,142,values[_search_mid],_text_sprites);
        _text_generator.generate_top_left(70,142,_search_mid < _search_target_index ? "<" : ">",_text_sprites);
        _text_generator.generate_top_left(80,142,values[_search_target_index],_text_sprites);
        _text_generator.generate_top_left(100,142,_search_mid < _search_target_index ? "derecha" : "izquierda",_text_sprites);
    }
}

void Game::update_binary_search() {
    bool changed = false;
    if(bn::keypad::left_pressed() && _search_target_index > 0) {
        --_search_target_index;
        _search_low = 0;
        _search_high = 14;
        _search_previous_low = 0;
        _search_previous_high = 14;
        _search_mid = -1;
        _search_finished = false;
        changed = true;
    } else if(bn::keypad::right_pressed() && _search_target_index < 14) {
        ++_search_target_index;
        _search_low = 0;
        _search_high = 14;
        _search_previous_low = 0;
        _search_previous_high = 14;
        _search_mid = -1;
        _search_finished = false;
        changed = true;
    } else if(bn::keypad::a_pressed() && !_search_finished) {
        if(_search_low <= _search_high) {
            _search_previous_low = _search_low;
            _search_previous_high = _search_high;
            _search_mid = (_search_low + _search_high) / 2;
            if(_search_mid == _search_target_index) {
                _search_found = true;
                _search_finished = true;
            } else if(_search_mid < _search_target_index) {
                _search_low = _search_mid + 1;
            } else {
                _search_high = _search_mid - 1;
            }
        } else {
            _search_found = false;
            _search_finished = true;
        }
        changed = true;
    }
    if(bn::keypad::start_pressed()) {
        _search_skeletons.clear();
        _text_sprites.clear();
        _text_generator.generate_top_left(15,80,"DEMOSTRACION DE ALGORITMOS",_text_sprites);
        _text_generator.generate_top_left(20,95,"Francisco Salinas",_text_sprites);
        _text_generator.generate_top_left(20,110,"Adriana Bolivar",_text_sprites);
        _text_generator.generate_top_left(10,150,"START: iniciar juego",_text_sprites);
        _gamestate = GAMESTATE::MENU;
        return;
    }
    if(changed) {
        draw_binary_search();
    }
}

void Game::update_map_creation() {
    if(bn::keypad::a_pressed()) {
        _map->fill_map_start();
        return;
    }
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
    } else if(bn::keypad::start_pressed() && !_map->is_filling_map()) {
        _text_sprites.clear();
        _map->hide_map();
        _bg_dawn.emplace(bn::regular_bg_items::bg_dawn.create_bg(0,-72));
        _bg_dawn->set_priority(3);
        _spr_moon.emplace(bn::sprite_items::moon.create_sprite(0,-56));
        _spr_moon->set_bg_priority(3);
        _bg_board.emplace(bn::regular_bg_items::bg_board.create_bg(0, 16));
        _bg_board->set_priority(2);

        draw_chamber_demo_labels();
        _map->start_current_zone();
        _gamestate = GAMESTATE::CHAMBERS;
    }
}

void Game::update_chambers() {
    if(bn::keypad::start_pressed()) {
        _map->hide_current_room();
        _map.reset();
        _bg_dawn.reset();
        _bg_board.reset();
        _spr_moon.reset();
        begin_binary_search();
        return;
    }
    _bg_dawn->set_x(_bg_dawn->x() + 0.5);
    _map->update();
}

void Game::update() {
    _rnd.update();
    
    switch (_gamestate) {
    case GAMESTATE::MENU:
        update_menu();
        break;
    case GAMESTATE::BINARY_SEARCH:
        update_binary_search();
        break;
    case GAMESTATE::MAP_CREATION:
        update_map_creation();
        break;
    case GAMESTATE::CHAMBERS:
        update_chambers();
        break;
    default:
        
        _enemy->update();
        break;
    }
}
