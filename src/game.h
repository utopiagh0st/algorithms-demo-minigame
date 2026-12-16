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
    BINARY_SEARCH,
    MAP_CREATION,
    CHAMBERS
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
    bn::vector<bn::sprite_ptr, 128> _text_sprites;
    bn::vector<bn::sprite_ptr, 2> _text_num_sprites;
    bn::vector<bn::sprite_ptr, 15> _search_skeletons;

    bn::optional<bn::regular_bg_ptr> _bg_dawn;
    bn::optional<bn::regular_bg_ptr> _bg_board;
    bn::optional<bn::sprite_ptr> _spr_moon;
    bn::optional<Enemy> _enemy;
    
    GridManager _grid_manager;
    
    bn::optional<Map> _map;

    int _frame;
    int _search_target_index = 14;
    int _search_low = 0;
    int _search_high = 14;
    int _search_previous_low = 0;
    int _search_previous_high = 14;
    bool _search_finished = false;
    bool _search_found = false;
    int _search_mid = -1;

    void update_map_creation();
    void update_menu();
    void update_binary_search();
    void draw_binary_search();
    void begin_binary_search();
    void draw_chamber_demo_labels();
    void update_chambers();
};

#endif
