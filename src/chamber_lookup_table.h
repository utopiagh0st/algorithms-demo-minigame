#ifndef CHAMBER_LOOKUP_TABLE_H
#define CHAMBER_LOOKUP_TABLE_H

#include "bn_array.h"
#include "bn_point.h"
#include "grid_manager.h"
#include "enemy.h"


struct ChamberData {    //datos de habitaciones guardadas en memoria para su generación
    int obstacles_grid[GRID_HEIGHT][GRID_WIDTH];
    bn::point enemy_positions[MAX_ENEMIES];
    int enemies_size;
};

constexpr int CHAMBER_LOOKUP_SIZE = 8;
const extern bn::array<ChamberData, CHAMBER_LOOKUP_SIZE> CHAMBER_LOOKUP_TABLE;

#endif
