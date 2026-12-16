#include "grid_manager.h"
#include "bn_sprite_items_obstacle_blacktile.h"
#include "bn_sprite_items_obstacle_spikes.h"
#include "bn_vector.h"


GridManager::GridManager() {
    for(int y = 0; y < GRID_HEIGHT; y++) {
        for(int x = 0; x < GRID_WIDTH; x++) {
            obstacle_grid[y][x] = 0;
        }
    }
}

void GridManager::set_obstacle_grid(const int grid[GRID_HEIGHT][GRID_WIDTH]) {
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
    _obstacle_sprites.clear();
    for(int x = 0; x < GRID_WIDTH; x++) {
        for(int y = 0; y < GRID_HEIGHT; y++) {
            if(obstacle_grid[y][x] > 0) {
                bn::sprite_item spr_item = bn::sprite_items::obstacle_blacktile;

                switch (obstacle_grid[y][x]) {
                case 1:
                    spr_item = bn::sprite_items::obstacle_blacktile;
                    break;
                case 2:
                    spr_item = bn::sprite_items::obstacle_spikes;
                    break;
                default:
                    break;
                }

                bn::point position;
                position.set_x((x * 16) - 112);
                position.set_y((y * 16) - 40);
                _obstacle_sprites.push_back(spr_item.create_sprite(position));
                _obstacle_sprites.at(_obstacle_sprites.size()-1).set_bg_priority(2);
            }
        }
    }
}

void GridManager::clear_obstacles() {
    _obstacle_sprites.clear();
    for(int y = 0; y < GRID_HEIGHT; y++) {
        for(int x = 0; x < GRID_WIDTH; x++) {
            obstacle_grid[y][x] = 0;
        }
    }
}

