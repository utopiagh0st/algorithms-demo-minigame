//classes
#include "game.h"
#include <algorithm>
#include <string>

//utilities and structures
#include "bn_vector.h"
#include "bn_random.h"
//music and sounds
#include "bn_music.h"
#include "bn_music_items.h"
#include "bn_sound_items.h"
//input
#include "bn_keypad.h"
//sprites themselves

//bgs
#include "bn_sprite_ptr.h"
#include "bn_regular_bg_ptr.h"
#include "bn_regular_bg_items_bg_board.h"
#include "bn_sprite_text_generator.h"
#include "bn_sprite_font.h"
#include "bn_string.h"
#include "bn_string_view.h"

#include "bn_blending.h"
#include "bn_sram.h"
#include "enemy_demo.h"
Game::Game()
{
    _frame = 0;
    _bg_board.emplace(bn::regular_bg_items::bg_board.create_bg(0, 16));
    bn::music_items::popkorn.play();
    _enemy.emplace(bn::point(5, 5));
    _enemy->move_to(bn::point(
        10, 2));
}

void Game::update() {
    _enemy->update();
}