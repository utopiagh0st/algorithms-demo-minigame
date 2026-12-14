#include "enemy.h"
#include "bn_sprite_items_enemy_skeleton.h"
#include "bn_fixed_point.h"
#include "bn_point.h"
#include "bn_math.h"

Enemy::Enemy(int grid_position_x, int grid_position_y) : 
_grid_position(grid_position_x, grid_position_y)
{   
    _doing_action = false;
    _moving = false;
    _sprite.emplace(
        bn::sprite_items::enemy_skeleton.create_sprite(
            get_position_from_grid(_grid_position)
        )
    );
}

bn::fixed_point Enemy::get_position_from_grid(bn::point grid_position) {
    return bn::fixed_point(
        (grid_position.x() * 16) - 112, 
        (grid_position.y() * 16) - 40);
}

void Enemy::set_grid_position(bn::point grid_position) {
    _grid_position = grid_position;
    if(_sprite) {
        _sprite->set_position(get_position_from_grid(grid_position));
    }
}

void Enemy::move_to(int grid_position_x, int grid_position_y) {
    move_to(bn::point(grid_position_x, grid_position_y));
}

void Enemy::move_to(bn::point grid_position) {
    if(!_moving) {
        _moving = true;
        _grid_target_position = grid_position;
    }
}

void Enemy::update_move_to() {
    bn::fixed_point current_position = _sprite->position();
    bn::fixed_point target_position = get_position_from_grid(_grid_target_position);
    bn::fixed_point direction = target_position - current_position;
    bn::fixed length = bn::sqrt(
        direction.x() * direction.x() + direction.y() * direction.y()
    );
    bn::fixed speed = 2;
    if(length < speed) {
        _moving = false;
        set_grid_position(_grid_target_position);
        _sprite->set_position(target_position);
    } else {
        bn::fixed_point movement = (direction / length) * speed;
        _sprite->set_position(_sprite->position() + movement);
    }
}

void Enemy::set_path(int points[][2]) {
    for(int i = 0; i < sizeof(points) / sizeof(points[0]); i ++) { //así se calcula el tamaño del array </3
        _path.push_back(bn::point(points[i][0], points[i][1]));
    }
}

void Enemy::set_path(bn::deque<bn::point, 64> path) {
    _path = path;
}

void Enemy::follow_path() {
    if(!_path.empty()) {
        bn::point next_position = _path.front();
        move_to(next_position);
        _path.pop_front();
    }
}

void Enemy::update() {
    if(_moving) {
        update_move_to();
    }
    if(!_moving && !_path.empty()) {
        follow_path();
    }
}


