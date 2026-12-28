#ifndef AI_H_
#define AI_H_

#include <tuple>
#include <vector>
#include <bits/stdc++.h>

using namespace std;

class Player;
class Enemy;
class Maze;

void add_position(vector<vector<vector<tuple<int, int>>>>& all_paths, int x, int y);

bool check_vector(vector<vector<vector<tuple<int, int>>>>& all_paths, tuple<int, int> coords);

bool check_temp_vec(vector<tuple<int, int>>& temp_vec, tuple<int, int> coords);

bool check_enemies(vector<vector<tuple<int, int>>> all_aura, tuple<int, int> coords);

bool look_around_treasure(vector<vector<vector<tuple<int, int>>>>& all_paths, vector<vector<tuple<int, int>>> all_aura, vector<vector<tuple<int, int>>>& cur_path, char maze[20][20], tuple<int, int>& result, bool& dead_end);

bool look_around_exit(vector<vector<vector<tuple<int, int>>>>& all_paths, vector<vector<tuple<int, int>>> all_aura, vector<vector<tuple<int, int>>>& cur_path, char maze[20][20], tuple<int, int>& result, bool& dead_end);

bool AI_move(Player& player, Maze& maze_class, Enemy& enemy1, Enemy& enemy2, Enemy& enemy3, char maze[20][20], tuple<int, int>& next_move);

bool AI_initial_moves_treasure(Player& player, vector<vector<vector<tuple<int, int>>>>& path_finder, vector<vector<tuple<int, int>>> all_aura, char maze[20][20], tuple<int, int>& next_move, vector<tuple<int, int>>& failsafe);

bool AI_initial_moves_exit(Player& player, vector<vector<vector<tuple<int, int>>>>& path_finder, vector<vector<tuple<int, int>>> all_aura, char maze[20][20], tuple<int, int>& next_move, vector<tuple<int, int>>& failsafe);

#endif /*AI_H_*/