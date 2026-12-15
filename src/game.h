#ifndef GAME_H
#define GAME_H

#include "bn_regular_bg_ptr.h"

#include "bn_optional.h"
#include "bn_random.h"

#include "enemy.h"
#include "bn_random.h"

#include "grid_manager.h"

class Game {
public:
    Game();
    void update();
private:
    bn::random _rnd;
    bn::optional<bn::regular_bg_ptr> _bg_dawn;
    bn::optional<bn::regular_bg_ptr> _bg_board;
    bn::optional<bn::sprite_ptr> _spr_moon;
    bn::optional<Enemy> _enemy;
    
    GridManager _grid_manager;

    int _frame;
};

#endif
