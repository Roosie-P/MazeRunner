
#include <vector>
#include <cstdlib>
#include <tuple>

#include "enemy.h"
#include "player.h"

int Enemy::get_x() {
    return x;
}
int Enemy::get_y() {
    return y;
}

void Enemy::set_x(int new_x) { 
    x = new_x;
}
void Enemy::set_y(int new_y) {
    y = new_y;
}

vector<int> Enemy::find_all_enemies(char maze[20][20]) {
    vector<int> locations;
    for (int i = 0; i < 20; i++) {
        for (int j = 0; j < 20; j++) {
            char cur = maze[i][j];
            if (cur == 'E') {
                locations.push_back(j);
                locations.push_back(i);
            }
        }
    }
    return locations;
}

void Enemy::move_enemy(Enemy& enemy, Player& player, char maze[20][20], int safezone_x, int safezone_y) {
    
    int x = get_x();
    int y = get_y();

    // determine allowed positions
    vector<int> dirs;

    if ((maze[y - 1][x] == '.' || maze[y - 1][x] == 'P') && !((y - 1) == safezone_y && x == safezone_x)) {
        dirs.push_back(0); // up
    }
    if ((maze[y][x - 1] == '.' || maze[y][x - 1] == 'P') && !(y == safezone_y && (x - 1) == safezone_x)) {
        dirs.push_back(1); // left
    }
    if ((maze[y + 1][x] == '.' || maze[y + 1][x] == 'P') && !((y + 1) == safezone_y && x == safezone_x)) {
        dirs.push_back(2); // right
    }
    if ((maze[y][x + 1] == '.' || maze[y][x + 1] == 'P') && !(y == safezone_y && (x + 1) == safezone_x)) {
        dirs.push_back(3); // down
    }

    if (dirs.empty()) {
        return;
    }

    //generate random direction
    int index = rand() % dirs.size();
    int num = dirs[index];
    char move;

    // translate random number into directional character
    if (num == 0) {
        move = 'w';
    }
    else if (num == 1) {
        move = 'a';
    }
    else if (num == 2) {
        move = 's';
    }
    else {
        move = 'd';
    }

    // UP
    if (move == 'w') {
        char new_pos = maze[y - 1][x];
        maze[y][x] = '.'; // remove E from current position
        maze[y - 1][x] = 'E'; // move E to new position
        set_y(y - 1); // update enemy position
    }
    
    // LEFT
    else if (move == 'a') {
        char new_pos = maze[y][x - 1];
        maze[y][x] = '.'; // remove E from current position
        maze[y][x - 1] = 'E'; // move E to new position
        set_x(x - 1); // update enemy position
    } 
    
    // DOWN
    else if (move == 's') {
        char new_pos = maze[y + 1][x];
        maze[y][x] = '.'; // remove E from current position
        maze[y + 1][x] = 'E'; // move E to new position
        set_y(y + 1); // update enemy position
    }
    
    // RIGHT
    else if (move == 'd') {
        char new_pos = maze[y][x + 1];
        maze[y][x] = '.'; // remove E from current position
        maze[y][x + 1] = 'E'; // move E to new position
        set_x(x + 1); // update enemy position
    }

    if (enemy.get_x() == player.get_x() && enemy.get_y() == player.get_y()) {
        player.die(player, maze, safezone_x, safezone_y);
    }
}

vector<tuple<int, int>> Enemy::get_aura() {
    vector<tuple<int, int>> aura;
    x = get_x();
    y = get_y();

    aura.push_back({x, y-1});
    aura.push_back({x-1, y});
    aura.push_back({x, y+1});
    aura.push_back({x+1, y});
    return aura;
}