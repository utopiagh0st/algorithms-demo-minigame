#include "game.h"

#include "bn_vector.h"

#include "bn_music.h"
#include "bn_music_items.h"

#include "bn_sprite_ptr.h"
#include "bn_regular_bg_ptr.h"
#include "bn_sprite_text_generator.h"

#include "enemy.h"

#include "bn_sprite_items_moon.h"

#include "bn_regular_bg_items_bg_board.h"
#include "bn_regular_bg_items_bg_dawn.h"

Game::Game()
{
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
    _enemy.emplace(15, 0, &_grid_manager);
    

    bn::vector<bn::point,64> path = _enemy->find_path_to(bn::point(0,7));
    _enemy->set_path(path);
    
    bn::music_items::save_a_prayer.play();
}

void Game::update() {
    _bg_dawn->set_x(_bg_dawn->x()+0.5);
    _enemy->update();
}