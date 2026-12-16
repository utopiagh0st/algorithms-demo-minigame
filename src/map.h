#ifndef MAP_H
#define MAP_H

#include "bn_random.h"
#include "grid_manager.h"
#include "enemy.h"
#include "bn_vector.h"
#include "bn_point.h"

constexpr int MAP_HEIGHT = 8;
constexpr int MAP_WIDTH = 16;
constexpr int MAX_ROOMS = MAP_WIDTH * MAP_HEIGHT;

class UnionFind {
private:
    int parent[MAX_ROOMS];
    int sz[MAX_ROOMS];
public:
    void initialize(int count) {
        for(int i = 0; i < count; i++) {
            parent[i] = i;
            sz[i] = 1;
        }
    }

    int find(int x) {
        if(parent[x] == x) {
            return x;
        }

        return parent[x] = find(parent[x]);
    }

    bool unite(int a, int b) {
        int root_a = find(a);
        int root_b = find(b);

        if(root_a == root_b) {
            return false;
        }

        if(sz[root_a] < sz[root_b]) {
            int temp = root_a;
            root_a = root_b;
            root_b = temp;
        }

        parent[root_b] = root_a;
        sz[root_a] += sz[root_b];

        return true;
    }
};

struct ChamberData {    //datos de habitaciones guardadas en memoria para su generación
    int obstacles_grid[GRID_HEIGHT][GRID_WIDTH];
    bn::point enemy_positions[MAX_ENEMIES];
    int enemies_size;
};

class Map {
public:
    Map(bn::random* rnd);
    void fill_map_start();
    void draw_zone(int zone);

    int is_filling_map() {return _filling_map;};
    int get_num_zones() {return _num_zones;};
    int get_selected_zone() {return _selected_zone;};

    void update();
private:
    bool _filling_map;
    int _num_chambers, _generated_chambers;
    int _map_grid[MAP_HEIGHT][MAP_WIDTH];

    //llenado de mapa
    void fill_map();
    bn::vector<bn::point, MAX_ROOMS> _chamber_candidates;
    bn::vector<bn::sprite_ptr, MAX_ROOMS> _spr_chambers;

    //separacion por zonas con union find
    int _zone_grid[MAP_HEIGHT][MAP_WIDTH];
    int _num_zones = 0;
    UnionFind _union_find;
    void detect_zones();

    //visualización de mapa
    int _selected_zone;
    
    
    int _frame;
    bn::random* _rnd;
};

constexpr int CHAMBER_LOOKUP_SIZE = 16;
extern const bn::array<ChamberData, CHAMBER_LOOKUP_SIZE> CHAMBER_LOOKUP_TABLE;

#endif