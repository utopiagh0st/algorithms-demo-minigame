#include "enemy.h"
#include "bn_sprite_items_enemy_skeleton.h"
#include "bn_fixed_point.h"
#include "bn_point.h"
#include "bn_math.h"
#include <cstring>
#include <climits>

using namespace std;

Enemy::Enemy(int grid_position_x, int grid_position_y, GridManager* grid_manager):
_grid_manager(grid_manager), 
_grid_position(grid_position_x, grid_position_y)
{   
    _doing_action = false;
    _moving = false;
    _sprite.emplace(
        bn::sprite_items::enemy_skeleton.create_sprite( 
            get_position_from_grid(_grid_position)
        )
    );
    _sprite->set_bg_priority(2);
}

void Enemy::set_path(int points[][2]) {
    for(int i = 0; i < sizeof(points) / sizeof(points[0]); i ++) { //así se calcula el tamaño del array </3
        _path.push_back(bn::point(points[i][0], points[i][1]));
    }
}

void Enemy::set_path(bn::vector<bn::point, 64> path) {
    _path = path;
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

void Enemy::follow_path() {
    if(!_path.empty()) {
        bn::point next_position = _path.front();
        move_to(next_position);
        _path.erase(_path.begin());
    }
}

bn::vector<bn::point, 64> Enemy::find_path_to(bn::point end_position) {  //DIJKSTRA
    int dist[GRID_HEIGHT][GRID_WIDTH];
    bool visited[GRID_HEIGHT][GRID_WIDTH] = {};
    bn::point parent[GRID_HEIGHT][GRID_WIDTH];

    bn::vector<bn::point, 64> path;
    bn::point current = _grid_position;

    
    //inicializacion con infinito para dist y un punto inválido para parent
    for(int y = 0; y < GRID_HEIGHT; y++) {
        for(int x = 0; x < GRID_WIDTH; x++) {
            dist[y][x] = INT_MAX;
            parent[y][x] = bn::point(-1,-1);
        }
    }
    dist[current.y()][current.x()] = 0; //posicion inicial vale 0 pq no cuesta nada llegar ahí
    
    while(!visited[end_position.y()][end_position.x()]) {
        //primero se actualizan los vecinitos
        //checa la casilla de arriba
        if(current.y() > 0 && //no se sale de los límites?
        !visited[current.y()-1][current.x()] && //no fue visitada?
        _grid_manager->get_obstacle_grid_value(current.x(), current.y()-1) == 0) //no hay un obstáculo? 
        {
            int new_dist = dist[current.y()][current.x()] + 1;
            if (new_dist < dist[current.y()-1][current.x()]) {
                dist[current.y()-1][current.x()] = new_dist;
                parent[current.y()-1][current.x()] = current;
            } //distancia del vecino vs la nueva
        }
        
        //checa la casilla de abajo
        if(current.y() < GRID_HEIGHT - 1 &&
        !visited[current.y()+1][current.x()] &&
        _grid_manager->get_obstacle_grid_value(current.x(), current.y()+1) == 0)
        {
            int new_dist = dist[current.y()][current.x()] + 1;
            if (new_dist < dist[current.y()+1][current.x()]) {
                dist[current.y()+1][current.x()] = new_dist;
                parent[current.y()+1][current.x()] = current;
            }
        }
        
        //checa la casilla izquierda
        if(current.x() > 0 &&
        !visited[current.y()][current.x()-1] &&
        _grid_manager->get_obstacle_grid_value(current.x()-1, current.y()) == 0)
        {
            int new_dist = dist[current.y()][current.x()] + 1;
            if (new_dist < dist[current.y()][current.x()-1]) {
                dist[current.y()][current.x()-1] = new_dist;
                parent[current.y()][current.x()-1] = current;
            }
        }
        
        //checa la casilla derecha
        if(current.x() < GRID_WIDTH - 1&&
        !visited[current.y()][current.x()+1] &&
        _grid_manager->get_obstacle_grid_value(current.x()+1, current.y()) == 0)
        {
            int new_dist = dist[current.y()][current.x()] + 1;
            if (new_dist < dist[current.y()][current.x()+1]) {
                dist[current.y()][current.x()+1] = new_dist;
                parent[current.y()][current.x()+1] = current;
            }
        }
        
        //marcar la casilla actual como visitada
        visited[current.y()][current.x()] = true;

        //despues se busca la siguiente casilla con menos distancia
        int min_dist = INT_MAX;
        bn::point next_current = bn::point(-1,-1); //punto inválido para checar si cambia o no
        for(int y = 0; y < GRID_HEIGHT; y++) {
            for(int x = 0; x < GRID_WIDTH; x++) {
                if(!visited[y][x] && dist[y][x] < min_dist) {
                    min_dist = dist[y][x];
                    next_current = bn::point(x, y);
                }
            }
        }

        if(next_current == bn::point(-1,-1)) { //si sigue siendo el punto inválido entoncws ya no queda más por explorar
            break;
        }
        current = next_current;
    }

    //si no se encontró un camino devuelve un camino vacío
    if(dist[end_position.y()][end_position.x()] == INT_MAX) {
        return path;
    }

    //sino se reconstruye el camino usando parent, desde el final hasta el inicio
    current = end_position;
    path.insert(path.begin(), current);
    while(current != _grid_position) {
        path.insert(path.begin(), parent[current.y()][current.x()]);
        current = parent[current.y()][current.x()];
    }

    return path;
}

void Enemy::update() {
    if(_moving) {
        update_move_to();
    }
    if(!_moving && !_path.empty()) {
        follow_path();
    }
}


