#include "grid_manager.h"
#include "bn_sprite_items_obstacle_blacktile.h"

GridManager::GridManager() {
    for(int y = 0; y < GRID_HEIGHT; y++) {
        for(int x = 0; x < GRID_WIDTH; x++) {
            obstacle_grid[y][x] = 0;
        }
    }
}

void GridManager::set_obstacle_grid(int grid[GRID_HEIGHT][GRID_WIDTH]) {
    for(int y = 0; y < GRID_HEIGHT; y++) {
        for(int x = 0; x < GRID_WIDTH; x++) {
            obstacle_grid[y][x] = grid[y][x];
        }
    }
}

int GridManager::get_obstacle_grid_value(int x, int y) {
    if(x < 0 || x >= GRID_WIDTH || y < 0 || y >= GRID_HEIGHT) {
        return -1;
    }
    return obstacle_grid[y][x]; 
}

void GridManager::draw_obstacles() {
    for(int x = 0; x < GRID_WIDTH; x++) {
        for(int y = 0; y < GRID_HEIGHT; y++) {
            if(obstacle_grid[y][x] > 0) {
                bn::point position;
                position.set_x((x * 16) - 112);
                position.set_y((y * 16) - 40);
                _obstacle_sprites.push_back(bn::sprite_items::obstacle_blacktile.create_sprite(position));
                _obstacle_sprites.at(_obstacle_sprites.size()-1).set_bg_priority(2);
            }
        }
    }
}