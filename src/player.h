#ifndef PLAYER_H
#define PLAYER_H

#include "bn_sprite_ptr.h"
#include "bn_optional.h"
#include "bn_point.h"
#include "bn_vector.h"

class GridManager;

enum class PLAYERSTATE{
    CHOOSING_PATH,
    FOLLOWING_PATH
};

constexpr int MAX_PATH_SIZE = 64;

class Player {
public:
    Player(bn::point grid_position, GridManager* grid_manager);
    int _energy;
    
    bn::fixed_point get_position_from_grid(bn::point grid_position);
    bool is_moving() { return _moving; }
    void set_grid_position(bn::point grid_position);
    void reset_for_new_room();
    void move_to(bn::point grid_position);
    void move_to(int grid_position_x, int grid_position_y);

    int get_movement_cost(int x, int y);

    void set_path(int points[][2]);
    void set_path(bn::vector<bn::point, MAX_PATH_SIZE> path);
    void follow_path();

    bn::vector<bn::point, MAX_PATH_SIZE> find_path_to(bn::point grid_position);

    void update();
private:
    bool _doing_action;
    bool _moving;
    bool _following_path;

    PLAYERSTATE _state;

    bn::point _grid_target_position;
    bn::vector<bn::sprite_ptr, MAX_PATH_SIZE> _spr_path;
    void draw_path();
    void update_move_to();

    bn::vector<bn::point, MAX_PATH_SIZE> _path;
    GridManager* _grid_manager;

    bn::point _grid_position;
    bn::optional<bn::sprite_ptr> _sprite;

    void update_choosing_path();
    void update_following_path();
};

#endif
