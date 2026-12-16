#ifndef GAME_H
#define GAME_H

#include "bn_regular_bg_ptr.h"

#include "bn_optional.h"
#include "bn_random.h"

#include "enemy.h"
#include "bn_random.h"

#include "grid_manager.h"
#include "map.h"
#include "bn_sprite_text_generator.h"

enum class GAMESTATE {
    MENU,
    MAP_CREATION,
    CHAMBER
};

class Game {
public:
    Game();
    void update();
private:
    GAMESTATE _gamestate;
    bn::random _rnd;

    bn::sprite_font _spr_font;
    bn::sprite_text_generator _text_generator;
    bn::vector<bn::sprite_ptr, 32> _text_sprites;

    bn::optional<bn::regular_bg_ptr> _bg_dawn;
    bn::optional<bn::regular_bg_ptr> _bg_board;
    bn::optional<bn::sprite_ptr> _spr_moon;
    bn::optional<Enemy> _enemy;
    
    GridManager _grid_manager;
    
    bn::optional<Map> _map;

    int _frame;

    void update_map_creation();
    void update_menu();
};

#endif
