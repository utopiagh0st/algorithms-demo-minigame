#ifndef GRID_MANAGER_H
#define GRID_MANAGER_H

#include "bn_vector.h"
#include "bn_sprite_ptr.h"
#include "enemy.h"

class Enemy;

constexpr int GRID_WIDTH = 15;
constexpr int GRID_HEIGHT = 8;
constexpr int MAX_OBSTACLES = 64;

enum class OBSTACLES {
    NONE = 0,
    
};

class GridManager {
public:
    GridManager();
    int get_obstacle_grid_value(int x, int y);
    void set_obstacle_grid(const int grid[GRID_HEIGHT][GRID_WIDTH]);
    void make_obstacle_grid(bn::point obstacles[MAX_OBSTACLES], int size);
    void draw_obstacles();
    void clear_obstacles();
private:
    int obstacle_grid[GRID_HEIGHT][GRID_WIDTH];
    bn::vector<bn::sprite_ptr, MAX_OBSTACLES> _obstacle_sprites;
};

#endif
