#ifndef GAME_H
#define GAME_H

#include "bn_regular_bg_ptr.h"
#include "bn_regular_bg_item.h"

#include "bn_optional.h"
#include "bn_vector.h"
#include "bn_random.h"

#include "bn_sprite_ptr.h"
#include "bn_sprite_text_generator.h"
#include "bn_sprite_font.h"
#include "enemy.h"
#include "bn_random.h"

class Game {
public:
    Game();
    void update();
private:
    bn::random _rnd;
    bn::optional<bn::regular_bg_ptr> _bg_board;
    bn::optional<Enemy> _enemy;
    int _frame;
};

#endif
