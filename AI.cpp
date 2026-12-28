#include <tuple>
#include <bits/stdc++.h>

#include "AI.h"
#include "maze.h"
#include "player.h"
#include "enemy.h"


extern bool done;

void add_position(vector<vector<vector<tuple<int, int>>>>& all_paths, int x, int y) {
    vector<vector<tuple<int, int>>> path;
    path.push_back({{x, y}}); // needs to add vector with a tuple
    all_paths.push_back(path);
}

bool check_vector(vector<vector<vector<tuple<int, int>>>>& all_paths, tuple<int, int> coords) {
    for (int i=0; i < all_paths.size(); i++) { //loop outer vector
        for (int j=0; j < all_paths[i].size(); j++) { // loop middle vector
            for (int k=0; k < all_paths[i][j].size(); k++) { // loop inner vector 
                if (all_paths[i][j][k] == coords) {
                    return false;
                }
            }
        }
    }
    return true;
}

bool check_temp_vec(vector<tuple<int, int>>& temp_vec, tuple<int, int> coords) {
    for (int i=0; i < temp_vec.size(); i++) { //loop vector
                if (temp_vec[i] == coords) {
                    return false;
                }
            }
    return true;
}

bool check_enemies(vector<vector<tuple<int, int>>> all_aura, tuple<int, int> coords) {
    for (int i=0; i < all_aura.size(); i++) { //loop outer vector
        for (int j=0; j < all_aura[i].size(); j++) { // loop inner vector 
                if (all_aura[i][j] == coords) {
                    return false;
                }
            }
        }
    return true;
}

// for each direction, get last vector, which contains all possible moves from last loop/round
// check all possible routes from there and add all to new vector
// add entire vector to the end of that direction
// if options contain a treasure, terminate early and return that direction
// if new vector is empty, this direction is a dead end, remove this direction to save computation
bool look_around_treasure(vector<vector<vector<tuple<int, int>>>>& all_paths, vector<vector<tuple<int, int>>> all_aura, vector<vector<tuple<int, int>>>& cur_path, char maze[20][20], tuple<int, int>& result, bool& dead_end) {
    vector<tuple<int, int>> temp_vec;
    // Retrieve the last step
    vector<tuple<int, int>>& last_step = cur_path.back();

    // Explore every position in the last step
    for (auto& position : last_step) {
    int x = get<0>(position);
    int y = get<1>(position);

    	if (maze[y - 1][x] == '.' && check_vector(all_paths, {x, y - 1}) && check_temp_vec(temp_vec, {x, y - 1}) && check_enemies(all_aura, {x, y - 1})) {
            temp_vec.push_back({x, (y - 1)});
	}
    	if (maze[y - 1][x] == 'T') {
    		result = cur_path.front().front();
            return true;
	}
    	if (maze[y][x - 1] == '.' && check_vector(all_paths, {x - 1, y}) && check_temp_vec(temp_vec, {x - 1, y}) && check_enemies(all_aura, {x - 1, y})) {
    		temp_vec.push_back({(x - 1), y});
    	}
	    if (maze[y][x - 1] == 'T') {
    		result = cur_path.front().front();
            return true;
	}
    	if (maze[y + 1][x] == '.' && check_vector(all_paths, {x, y + 1}) && check_temp_vec(temp_vec, {x, y + 1}) && check_enemies(all_aura, {x, y + 1})) {
    		temp_vec.push_back({x, (y + 1)});
    	}
	    if (maze[y + 1][x] == 'T') {
    		result = cur_path.front().front();
            return true;
	}
    	if (maze[y][x + 1] == '.' && check_vector(all_paths, {x + 1, y}) && check_temp_vec(temp_vec, {x + 1, y}) && check_enemies(all_aura, {x + 1, y})) {
    		temp_vec.push_back({(x + 1), y});
    	}
    	if (maze[y][x + 1] == 'T') {
    		result = cur_path.front().front();
            return true;
    	}
    }
    dead_end = temp_vec.empty();
    if (!dead_end) {
        cur_path.push_back(temp_vec);
    }
    return false;
}

bool look_around_exit(vector<vector<vector<tuple<int, int>>>>& all_paths, vector<vector<tuple<int, int>>> all_aura, vector<vector<tuple<int, int>>>& cur_path, char maze[20][20], tuple<int, int>& result, bool& dead_end) {
    vector<tuple<int, int>> temp_vec;
    // Retrieve the last step
    vector<tuple<int, int>>& last_step = cur_path.back();

    // Explore every position in the last step
    for (auto& position : last_step) {
    int x = get<0>(position);
    int y = get<1>(position);

    	if (maze[y - 1][x] == '.' && check_vector(all_paths, {x, y - 1}) && check_temp_vec(temp_vec, {x, y - 1}) && check_enemies(all_aura, {x, y - 1})) {
    		temp_vec.push_back({x, (y - 1)});
	}
    	if (maze[y - 1][x] == 'X') {
    		result = cur_path.front().front();
            return true;
	}
    	if (maze[y][x - 1] == '.' && check_vector(all_paths, {x - 1, y}) && check_temp_vec(temp_vec, {x - 1, y}) && check_enemies(all_aura, {x - 1, y})) {
    		temp_vec.push_back({(x - 1), y});
    	}
	    if (maze[y][x - 1] == 'X') {
    		result = cur_path.front().front();
            return true;
	}
    	if (maze[y + 1][x] == '.' && check_vector(all_paths, {x, y + 1}) && check_temp_vec(temp_vec, {x, y + 1}) && check_enemies(all_aura, {x, y + 1})) {
    		temp_vec.push_back({x, (y + 1)});
    	}
	    if (maze[y + 1][x] == 'X') {
    		result = cur_path.front().front();
            return true;
	}
    	if (maze[y][x + 1] == '.' && check_vector(all_paths, {x + 1, y}) && check_temp_vec(temp_vec, {x + 1, y}) && check_enemies(all_aura, {x + 1, y})) {
    		temp_vec.push_back({(x + 1), y});
    	}
    	if (maze[y][x + 1] == 'X') {
    		result = cur_path.front().front();
            return true;
    	}
    }

    dead_end = temp_vec.empty();
    if (!dead_end) {
        cur_path.push_back(temp_vec);
    }
    return false;
}

bool AI_move(Player& player, Maze& maze_class, Enemy& enemy1, Enemy& enemy2, Enemy& enemy3, char maze[20][20], tuple<int, int>& next_move) {
    // create nested vector to store all positions around all enemies, to prevent collision with them
    vector<tuple<int, int>> aura1 = enemy1.get_aura();
    vector<tuple<int, int>> aura2 = enemy2.get_aura();
    vector<tuple<int, int>> aura3 = enemy3.get_aura();

    vector<vector<tuple<int, int>>> all_aura;
    all_aura.push_back(aura1);
    all_aura.push_back(aura2);
    all_aura.push_back(aura3);

    vector<tuple<int, int>> failsafe; // when all branches "die" (all are dead ends), choose from here
    vector<vector<vector<tuple<int, int>>>> path_finder;
    // store coords of possible moves (as tuples) in double nested vector
    // <one direction <all possibilities in that direction, in that round <coords as tuple>>>


    if (player.get_treasure_remaining() > 0) {  
        if (AI_initial_moves_treasure(player, path_finder, all_aura, maze, next_move, failsafe)) {
            return true;
        }
        while (!path_finder.empty()) {
            for (auto i = path_finder.begin(); i != path_finder.end();) {
                bool dead_end = false; // argument to decide whether to cut a branch if its dead 
                if (look_around_treasure(path_finder, all_aura, *i, maze, next_move, dead_end)) {
                    return true;
            }
            if (dead_end) {
                i = path_finder.erase(i);
            }
             else {
            ++i;
        }
        }
    }
    }

    else {
        
        if (AI_initial_moves_exit(player, path_finder, all_aura, maze, next_move, failsafe)) {
            return true;
        }
        while (!path_finder.empty()) {
            for (auto i = path_finder.begin(); i != path_finder.end();) {
                bool dead_end = false; // argument to decide whether to cut a branch if its dead 
                if (look_around_exit(path_finder, all_aura, *i, maze, next_move, dead_end)) {
                    return true;
            }
            if (dead_end) {
                i = path_finder.erase(i);
            }
             else {
            ++i;
        }
        }
    }
    }
return false;
}

bool AI_initial_moves_treasure(Player& player, vector<vector<vector<tuple<int, int>>>>& path_finder, vector<vector<tuple<int, int>>> all_aura, char maze[20][20], tuple<int, int>& next_move, vector<tuple<int, int>>& failsafe) {
    
    // get curr player pos
    int p_x = player.get_x();
    int p_y = player.get_y();
    // determine initial allowed paths from player pos
    if (maze[p_y - 1][p_x] == '.' && check_enemies(all_aura, {p_x, p_y - 1})) {
        add_position(path_finder, p_x, (p_y - 1)); // up
    }
    else if ((maze[p_y - 1][p_x] == '.' || (maze[p_y - 1][p_x] == '#') && check_enemies(all_aura, {p_x, p_y - 1}))) {
        failsafe.push_back({p_x, (p_y - 1)});
    }
    else if (maze[p_y - 1][p_x] == 'T' && check_enemies(all_aura, {p_x, p_y - 1})) {
        player.add_score();
        player.add_treasure_collected();
        player.sub_treasure_remaining();
        next_move = {p_x, p_y - 1};
        return true;
    }
    if (maze[p_y][p_x - 1] == '.') {
        add_position(path_finder, (p_x - 1), p_y); // left
    }
    else if ((maze[p_y][p_x - 1] == '.' || (maze[p_y][p_x - 1] == '#')) && check_enemies(all_aura, {p_x - 1, p_y})) {
        failsafe.push_back({(p_x - 1), p_y});
    }
    else if (maze[p_y][p_x - 1] == 'T' && check_enemies(all_aura, {p_x - 1, p_y})) {
        player.add_score();
        player.add_treasure_collected();
        player.sub_treasure_remaining();
        next_move = {p_x - 1, p_y};
        return true;
    }
    if (maze[p_y + 1][p_x] == '.' && check_enemies(all_aura, {p_x, p_y + 1})) {
        add_position(path_finder, p_x, (p_y + 1)); // right
    }
    else if ((maze[p_y + 1][p_x] == '.' || (maze[p_y + 1][p_x] == '#')) && check_enemies(all_aura, {p_x, p_y + 1})) {
        failsafe.push_back({p_x, (p_y + 1)});
    }
    else if (maze[p_y + 1][p_x] == 'T' && check_enemies(all_aura, {p_x, p_y + 1})) {
        player.add_score();
        player.add_treasure_collected();
        player.sub_treasure_remaining();
        next_move = {p_x, p_y + 1};
        return true;
    }
    if (maze[p_y][p_x + 1] == '.' && check_enemies(all_aura, {p_x + 1, p_y})) {
        add_position(path_finder, (p_x + 1), p_y); // down
    }
    else if ((maze[p_y][p_x + 1] == '.' || (maze[p_y][p_x + 1] == '#')) && check_enemies(all_aura, {p_x + 1, p_y})) {
        failsafe.push_back({(p_x + 1), p_y});
    }
    else if (maze[p_y][p_x + 1] == 'T' && check_enemies(all_aura, {p_x + 1, p_y})) {
        player.add_score();
        player.add_treasure_collected();
        player.sub_treasure_remaining();
        next_move = {p_x + 1, p_y};
        return true;
    }
return false;
}

bool AI_initial_moves_exit(Player& player, vector<vector<vector<tuple<int, int>>>>& path_finder, vector<vector<tuple<int, int>>> all_aura, char maze[20][20], tuple<int, int>& next_move, vector<tuple<int, int>>& failsafe) {
    
    // get curr player pos
    int p_x = player.get_x();
    int p_y = player.get_y();
    // determine initial allowed paths from player pos
    if (maze[p_y - 1][p_x] == '.' && check_enemies(all_aura, {p_x, p_y - 1})) {
        add_position(path_finder, p_x, (p_y - 1)); // up
    }
    else if ((maze[p_y - 1][p_x] == '.' || (maze[p_y - 1][p_x] == '#')) && check_enemies(all_aura, {p_x, p_y - 1})) {
        failsafe.push_back({p_x, (p_y - 1)});
    }
    else if (maze[p_y - 1][p_x] == 'X') {
        next_move = {p_x, p_y - 1};
        done = true;
        return true;
    }
    if (maze[p_y][p_x - 1] == '.' && check_enemies(all_aura, {p_x - 1, p_y})) {
        add_position(path_finder, (p_x - 1), p_y); // left
    }
    else if ((maze[p_y][p_x - 1] == '.' || (maze[p_y][p_x - 1] == '#')) && check_enemies(all_aura, {p_x - 1, p_y})) {
        failsafe.push_back({(p_x - 1), p_y});
    }
    else if (maze[p_y][p_x - 1] == 'X') {
        next_move = {p_x - 1, p_y};
        done = true;
        return true;
    }
    if (maze[p_y + 1][p_x] == '.' && check_enemies(all_aura, {p_x, p_y + 1})) {
        add_position(path_finder, p_x, (p_y + 1)); // right
    }
    else if ((maze[p_y + 1][p_x] == '.' || (maze[p_y + 1][p_x] == '#')) && check_enemies(all_aura, {p_x, p_y + 1})) {
        failsafe.push_back({p_x, (p_y + 1)});
    }
    else if (maze[p_y + 1][p_x] == 'X') {
        next_move = {p_x, p_y + 1};
        done = true;
        return true;
    }
    if (maze[p_y][p_x + 1] == '.' && check_enemies(all_aura, {p_x + 1, p_y})) {
        add_position(path_finder, (p_x + 1), p_y); // down
    }
    else if ((maze[p_y][p_x + 1] == '.' || (maze[p_y][p_x + 1] == '#')) && check_enemies(all_aura, {p_x + 1, p_y})) {
        failsafe.push_back({(p_x + 1), p_y});
    }
    else if (maze[p_y][p_x + 1] == 'X') {
        next_move = {p_x + 1, p_y};
        done = true;
        return true;
    }
return false;
}

