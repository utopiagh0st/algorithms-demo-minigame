#include "enemy_demo.h"
#include "bn_sprite_items_enemy_skeleton.h"
#include "bn_fixed_point.h"
#include "bn_point.h"
#include "bn_math.h"

EnemyDemo::EnemyDemo(bn::point grid_position): 
_grid_position(grid_position)
{   
    _moving = false;
    _sprite.emplace(
        bn::sprite_items::enemy_skeleton.create_sprite(
            get_position_from_grid(_grid_position)
        )
    );
}

bn::fixed_point EnemyDemo::get_position_from_grid(bn::point grid_position) {
    return bn::fixed_point(
        (grid_position.x() * 16) - 112, 
        (grid_position.y() * 16) - 40);
}

void EnemyDemo::set_grid_position(bn::point grid_position) {
    _grid_position = grid_position;
    if(_sprite) {
        _sprite->set_position(get_position_from_grid(grid_position));
    }
}

void EnemyDemo::move_to(bn::point grid_position) {
    if(!_moving) {
        _moving = true;
        _grid_target_position = grid_position;
    }
}

void EnemyDemo::update_move_to() {
    bn::fixed_point current_position = get_position_from_grid(_grid_position);
    bn::fixed_point target_position = get_position_from_grid(_grid_target_position);
    
    bn::fixed_point direction = target_position - current_position;
    bn::fixed length = bn::sqrt(
        direction.x() * direction.x() + direction.y() * direction.y()
    );
    
    bn::fixed speed = 1;
    
    bn::fixed_point movement = (direction / length) * speed;
    _sprite->set_position(_sprite->position() + movement);

    if(_sprite->position() == target_position) {
        _moving = false;
        set_grid_position(_grid_target_position);
    }
}

void EnemyDemo::update() {
    if(_moving) {
        update_move_to();
    }
    
}


