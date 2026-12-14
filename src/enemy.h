#ifndef ENEMY_H
#define ENEMY_H

#include "bn_sprite_ptr.h"
#include "bn_optional.h"
#include "bn_point.h"
#include "bn_vector.h"
#include "bn_deque.h"

class Enemy {
public:
    Enemy(int grid_position_x, int grid_position_y);
    void set_grid_position(bn::point grid_position);
    void move_to(bn::point grid_position);
    void move_to(int grid_position_x, int grid_position_y);
    bool is_moving() { return _moving; }
    bn::fixed_point get_position_from_grid(bn::point grid_position);

    void set_path(int points[][2]);
    void set_path(bn::deque<bn::point, 64> path);
    void follow_path();

    void update();
private:
    bool _doing_action;
    bool _moving;

    bn::point _grid_target_position;
    void update_move_to();

    bn::deque<bn::point, 64> _path;

    bn::point _grid_position;
    bn::optional<bn::sprite_ptr> _sprite;
};

#endif