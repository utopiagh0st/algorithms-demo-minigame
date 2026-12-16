#ifndef ENEMY_H
#define ENEMY_H

#include "bn_sprite_ptr.h"
#include "bn_optional.h"
#include "bn_point.h"
#include "bn_vector.h"
#include "grid_manager.h"

constexpr int MAX_ENEMIES = 12;

class Enemy {
public:
    Enemy(int grid_position_x, int grid_position_y, GridManager* grid_manager);

    bn::fixed_point get_position_from_grid(bn::point grid_position);
    bool is_moving() { return _moving; }
    void set_grid_position(bn::point grid_position);
    void move_to(bn::point grid_position);
    void move_to(int grid_position_x, int grid_position_y);

    void set_path(int points[][2]);
    void set_path(bn::vector<bn::point, 64> path);
    void follow_path();

    bn::vector<bn::point, 64> find_path_to(bn::point grid_position);

    void update();
private:
    bool _doing_action;
    bool _moving;
    bool _following_path;

    bn::point _grid_target_position;
    void update_move_to();

    bn::vector<bn::point, 64> _path;
    GridManager* _grid_manager;

    bn::point _grid_position;
    bn::optional<bn::sprite_ptr> _sprite;
};

#endif