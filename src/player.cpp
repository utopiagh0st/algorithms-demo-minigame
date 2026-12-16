#include "player.h"
#include "bn_sprite_items_player_fran_walk.h"
#include "bn_sprite_items_visual_path_end.h"
#include "bn_sprite_items_visual_path.h"
#include "bn_fixed_point.h"
#include "bn_point.h"
#include "bn_math.h"
#include <cstring>
#include <climits>
#include "grid_manager.h"
#include "bn_keypad.h"

using namespace std;

Player::Player(bn::point grid_position, GridManager* grid_manager):
_grid_manager(grid_manager), 
_grid_position(grid_position)
{   
    _energy = 32;
    _state = PLAYERSTATE::CHOOSING_PATH;
    _grid_target_position = _grid_position;
    _doing_action = false;
    _moving = false;
    _sprite.emplace(
        bn::sprite_items::player_fran_walk.create_sprite( 
            get_position_from_grid(_grid_position), 9
        )
    );
    _sprite->set_bg_priority(2);
    _path.push_back(_grid_target_position);
    draw_path();
}

void Player::set_path(int points[][2]) {
    for(int i = 0; i < sizeof(points) / sizeof(points[0]); i ++) { //así se calcula el tamaño del array </3
        _path.push_back(bn::point(points[i][0], points[i][1]));
    }
}

void Player::set_path(bn::vector<bn::point, MAX_PATH_SIZE> path) {
    _path = path;
}

bn::fixed_point Player::get_position_from_grid(bn::point grid_position) {
    return bn::fixed_point(
        (grid_position.x() * 16) - 112, 
        (grid_position.y() * 16) - 40);
}

void Player::set_grid_position(bn::point grid_position) {
    _grid_position = grid_position;
    if(_sprite) {
        _sprite->set_position(get_position_from_grid(grid_position));
    }
}

void Player::reset_for_new_room() {
    _moving = false;
    _following_path = false;
    _doing_action = false;
    _state = PLAYERSTATE::CHOOSING_PATH;
    _grid_position = bn::point(7, 7);
    _grid_target_position = _grid_position;
    _path.clear();
    _spr_path.clear();
    _path.push_back(_grid_position);
    set_grid_position(_grid_position);
}

void Player::move_to(int grid_position_x, int grid_position_y) {
    move_to(bn::point(grid_position_x, grid_position_y));
}

void Player::move_to(bn::point grid_position) {
    if(!_moving) {
        _moving = true;
        _grid_target_position = grid_position;
    }
}

void Player::update_move_to() {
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

void Player::follow_path() {
    if(!_path.empty()) {
        bn::point next_position = _path.front();
        move_to(next_position);
        _path.erase(_path.begin());
    }
}

int Player::get_movement_cost(int x, int y) {
    int obstacle = _grid_manager->get_obstacle_grid_value(x, y);

    if(obstacle == 0) {
        return 1; // Terreno normal
    }

    if(obstacle == 2) {
        return 4; // Terreno difícil
    }

    return INT_MAX; // Terreno no transitable
}

bn::vector<bn::point, MAX_PATH_SIZE> Player::find_path_to(bn::point end_position) {  //DIJKSTRA
    int dist[GRID_HEIGHT][GRID_WIDTH];
    bool visited[GRID_HEIGHT][GRID_WIDTH] = {};
    bn::point parent[GRID_HEIGHT][GRID_WIDTH];

    bn::vector<bn::point, MAX_PATH_SIZE> path;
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
        _grid_manager->get_obstacle_grid_value(current.x(), current.y()-1) != 1) //no hay un obstáculo? 
        {
            int movement_cost = get_movement_cost(current.x(), current.y() - 1);
            int new_dist = dist[current.y()][current.x()] + movement_cost;
            if (new_dist < dist[current.y()-1][current.x()]) {
                dist[current.y()-1][current.x()] = new_dist;
                parent[current.y()-1][current.x()] = current;
            } //distancia del vecino vs la nueva
        }
        
        //checa la casilla de abajo
        if(current.y() < GRID_HEIGHT - 1 &&
        !visited[current.y()+1][current.x()] &&
        _grid_manager->get_obstacle_grid_value(current.x(), current.y()+1) != 1)
        {
            int movement_cost = get_movement_cost(current.x(), current.y() + 1);
            int new_dist = dist[current.y()][current.x()] + movement_cost;
            if (new_dist < dist[current.y()+1][current.x()]) {
                dist[current.y()+1][current.x()] = new_dist;
                parent[current.y()+1][current.x()] = current;
            }
        }
        
        //checa la casilla izquierda
        if(current.x() > 0 &&
        !visited[current.y()][current.x()-1] &&
        _grid_manager->get_obstacle_grid_value(current.x()-1, current.y()) != 1)
        {
            int movement_cost = get_movement_cost(current.x()-1, current.y());
            int new_dist = dist[current.y()][current.x()] + movement_cost;
            if (new_dist < dist[current.y()][current.x()-1]) {
                dist[current.y()][current.x()-1] = new_dist;
                parent[current.y()][current.x()-1] = current;
            }
        }
        
        //checa la casilla derecha
        if(current.x() < GRID_WIDTH - 1&&
        !visited[current.y()][current.x()+1] &&
        _grid_manager->get_obstacle_grid_value(current.x()+1, current.y()) != 1)
        {
            int movement_cost = get_movement_cost(current.x()+1, current.y());
            int new_dist = dist[current.y()][current.x()] + movement_cost;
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

void Player::draw_path() {
    _spr_path.clear();
    for(int i = 1; i < _path.size(); i++) {
        if(i == _path.size()-1) {
            _spr_path.push_back(bn::sprite_items::visual_path_end.create_sprite(get_position_from_grid(_path[i])));
        } else {
            _spr_path.push_back(bn::sprite_items::visual_path.create_sprite(get_position_from_grid(_path[i])));
        }
            _spr_path.at(i-1).set_bg_priority(0);
    }
}

void Player::update_choosing_path() {
    bn::point prev_grid_target_position = _grid_target_position;
    if(bn::keypad::up_pressed() && _grid_target_position.y() > 0 &&
    _grid_manager->get_obstacle_grid_value(_grid_target_position.x(),_grid_target_position.y()-1) != 1)
    {
        if(_path.size() > 1 && _path[_path.size()-2].y() < _grid_target_position.y()) {
            _path.pop_back();
            _grid_target_position = _grid_target_position - bn::point(0,1);
        } else if (_path.size()-1 < _energy) {
            _grid_target_position = _grid_target_position - bn::point(0,1);
        }
    } else if(bn::keypad::down_pressed() && _grid_target_position.y() < GRID_HEIGHT - 1 &&
    _grid_manager->get_obstacle_grid_value(_grid_target_position.x(),_grid_target_position.y()+1) != 1) 
    {
        if(_path.size() > 1 && _path[_path.size()-2].y() > _grid_target_position.y()) {
            _path.pop_back();
            _grid_target_position = _grid_target_position + bn::point(0,1);
        } else if (_path.size()-1 < _energy) {
            _grid_target_position = _grid_target_position + bn::point(0,1);
        }
    } else if(bn::keypad::left_pressed() && _grid_target_position.x() > 0 &&
    _grid_manager->get_obstacle_grid_value(_grid_target_position.x()-1,_grid_target_position.y()) != 1)
    {
        if(_path.size() > 1 && _path[_path.size()-2].x() < _grid_target_position.x()) {
            _path.pop_back();
            _grid_target_position = _grid_target_position - bn::point(1,0);
        } else if (_path.size()-1 < _energy) {
            _grid_target_position = _grid_target_position - bn::point(1,0);
        }
    } else if(bn::keypad::right_pressed() && _grid_target_position.y() < GRID_WIDTH - 1 &&
    _grid_manager->get_obstacle_grid_value(_grid_target_position.x()+1,_grid_target_position.y()) != 1)
    {
        if(_path.size() > 1 && _path[_path.size()-2].x() > _grid_target_position.x()) {
            _path.pop_back();
            _grid_target_position = _grid_target_position + bn::point(1,0);
        } else if (_path.size()-1 < _energy) {
            _grid_target_position = _grid_target_position + bn::point(1,0);
        }
    } else if(bn::keypad::a_pressed()) {
        _state = PLAYERSTATE::FOLLOWING_PATH;
    }

    if(prev_grid_target_position != _grid_target_position) {
        _path = find_path_to(_grid_target_position);
        draw_path();
    }
    
}

void Player::update_following_path() {
    if(!_moving) {
        follow_path();
        if(_path.empty()) {
            _spr_path.clear();
            _state = PLAYERSTATE::CHOOSING_PATH;
        }
    }
}

void Player::update() {
    if(_moving) {
        update_move_to();
    }
    switch (_state)
    {
    case PLAYERSTATE::CHOOSING_PATH:
        update_choosing_path();
        break;
    case PLAYERSTATE::FOLLOWING_PATH:
        update_following_path();
        break;
    default:
        break;
    }
}
