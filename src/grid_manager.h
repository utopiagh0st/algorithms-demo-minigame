#ifndef GRID_MANAGER_H
#define GRID_MANAGER_H

#include "bn_vector.h"
#include "bn_sprite_ptr.h"

constexpr int GRID_WIDTH = 15;
constexpr int GRID_HEIGHT = 8;

enum class OBSTACLES {
    NONE
};

class GridManager {
public:
    GridManager();

    int get_obstacle_grid_value(int x, int y);
    void set_obstacle_grid(int grid[GRID_HEIGHT][GRID_WIDTH]);
    void draw_obstacles();
private:
    int obstacle_grid[GRID_HEIGHT][GRID_WIDTH];
    bn::vector<bn::sprite_ptr, 64> _obstacle_sprites;
};

#endif