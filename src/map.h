#ifndef MAP_H
#define MAP_H

#include "bn_random.h"
#include "grid_manager.h"
#include "enemy.h"
#include "player.h"
#include "bn_vector.h"
#include "bn_point.h"
#include "bn_sprite_text_generator.h"
#include "chamber_lookup_table.h"

constexpr int MAP_HEIGHT = 8;
constexpr int MAP_WIDTH = 12;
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

class Map {
public:
    Map(bn::random* rnd, GridManager* grid_manager);
    void fill_map_start();
    void draw_zone(int zone);
    void hide_map() {_spr_chambers.clear();};

    int is_filling_map() {return _filling_map;};
    int get_num_zones() {return _num_zones;};
    int get_selected_zone() {return _selected_zone;};

    void start_current_zone();
    void load_random_room();
    void hide_current_room();

    void update();
private:
    bn::sprite_text_generator* _text_generator;
    bn::vector<bn::sprite_ptr, 32>* _text_sprites;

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

    //recorriendo el mapa en el juego
    bn::point _current_chamber_index;
    int _current_lookup_id = -1;
    int _zone_room_count[MAX_ROOMS/2];
    int _zone_cleared_count[MAX_ROOMS/2];
    bool _cleared_chambers_record[MAP_HEIGHT][MAP_WIDTH];
    void spawn_enemies(const bn::point positions[MAX_ENEMIES], int num_enemies);
    void load_chamber(int lookup_id);

    bn::optional<Player> _player;
    bn::vector<Enemy, MAX_ENEMIES> _enemies;

    
    GridManager* _grid_manager;
    int _frame;
    bn::random* _rnd;
};


#endif
