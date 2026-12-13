#ifndef ENEMY_DEMO_H
#define ENEMY_DEMO_H

#include "bn_sprite_ptr.h"
#include "bn_optional.h"
#include "bn_point.h"
class EnemyDemo {
public:
    EnemyDemo(bn::point grid_position);
    void set_grid_position(bn::point grid_position);
    void move_to(bn::point grid_position);
    bool is_moving() { return _moving; }
    bn::fixed_point get_position_from_grid(bn::point grid_position);
    void update();
private:
    bool _moving;
    bn::point _grid_target_position;
    void update_move_to();

    bn::point _grid_position;
    bn::optional<bn::sprite_ptr> _sprite;
};

#endif