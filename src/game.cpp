//classes
#include "game.h"

#include "bn_vector.h"
#include "bn_deque.h"
#include "bn_random.h"

#include "bn_music.h"
#include "bn_music_items.h"
#include "bn_sound_items.h"

#include "bn_keypad.h"



#include "bn_sprite_ptr.h"
#include "bn_regular_bg_ptr.h"
#include "bn_regular_bg_items_bg_board.h"
#include "bn_sprite_text_generator.h"
#include "bn_sprite_font.h"
#include "bn_string.h"
#include "bn_string_view.h"

#include "bn_blending.h"
#include "bn_sram.h"
#include "enemy.h"

Game::Game()
{
    _frame = 0;
    _bg_board.emplace(bn::regular_bg_items::bg_board.create_bg(0, 16));
    bn::music_items::popkorn.play();
    _enemy.emplace(5, 5);

    bn::deque<bn::point, 4> path_points;
    path_points.push_back(bn::point(8, 5));
    path_points.push_back(bn::point(10, 3));
    path_points.push_back(bn::point(1, 3));
    path_points.push_back(bn::point(6, 3));
    _enemy->set_path(path_points);
}

void Game::update() {
    _enemy->update();
}