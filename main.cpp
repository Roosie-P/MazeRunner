//============================================================================
// Name        : testing.cpp
// Author      : TateryBoi
// Version     :
// Copyright   : Your copyright notice
// Description : Hello World in C++, Ansi-style
//============================================================================

#include <iostream>
#include <fstream> // import txt
#include <cctype> // lower char

#include <bits/stdc++.h> // enemy direction
#include <string>
#include <vector> // temp maze
#include <windows.h> // sleep
#include <cstdlib> // clear console

#include "enemy.h"
#include "maze.h"
#include "player.h"
#include "AI.h"


using namespace std;

// int check_dir() {
// 	// get cwd
// 	const size_t size = 1024;
// 	char buffer[size];

// 	if (_getcwd(buffer, size) != 0) {
// 		clog << "Log: current working directory: " << buffer << endl;
// 	}
// 	else {
// 		cerr << "Error getting current working directory" << endl;
// 		return 1;
// 	}
// 	return 0;

// }

bool AI_mode = false;
bool done = false;

int main() {
	
	//load maze

	string filename = "maze_random_spaces.txt";

	if (filename.substr(filename.find_last_of(".") + 1) != "txt") { // check if file is .txt
	    cerr << "Error: file must be a .txt file." << endl;
	    return 1;
	}

	ifstream maze_file("mazes\\" + filename);

	// read file
	vector<vector<char>> vect_maze;
	string line;

	if (maze_file.is_open()) {
		while(getline(maze_file, line)) { // read a line
			vector<char> temp_row; // create temp row and put it in per char
	        for (char c : line) {
	        	if (c != ' ') { // handle possible unseen spaces at end of row
	        		temp_row.push_back(c);
	        	}
	        }
	        if (!temp_row.empty()) { // handle possible unseen spaces on 21st row
	        	vect_maze.push_back(temp_row); // add temp row to temp maze
	        }
	    }
		maze_file.close();
	}
	else {
		cerr << "Error: unable to open file." << endl;
		return 1;
	}

	Maze maze;

	if (maze.maze_error_check(vect_maze) != 0) {
	    return 1;
	}

	// create array maze and copy vector over
	char maze_arr[20][20];

	for (int i = 0; i < 20; ++i) {
	    for (int j = 0; j < 20; ++j) {
	        maze_arr[i][j] = vect_maze[i][j];
	    }
	}


	// title screen
	// cout << "----------------------------------    Welcome to    ----------------------------------\n\n";
	// cout << "███    ███  █████  ███████ ███████ ██████  ██    ██ ███    ██ ███    ██ ███████ ██████\n"
	// 		"████  ████ ██   ██    ███  ██      ██   ██ ██    ██ ████   ██ ████   ██ ██      ██   ██\n"
	// 		"██ ████ ██ ███████   ███   █████   ██████  ██    ██ ██ ██  ██ ██ ██  ██ █████   ██████\n"
	// 		"██  ██  ██ ██   ██  ███    ██      ██   ██ ██    ██ ██  ██ ██ ██  ██ ██ ██      ██   ██\n"
	// 		"██      ██ ██   ██ ███████ ███████ ██   ██  ██████  ██   ████ ██   ████ ███████ ██   ██\n\n";
	// cout << "---------------------------------------------------------------------------------------"<< endl;
	// cout << "Loading '" << filename << "'..." << endl;

	// Sleep(4000);
	// system("cls");

	// --------------------------------------------

	// Find P
	Player player;
	maze.find_x(maze_arr);
	player.find_p(maze_arr);
	int safezone_x = player.get_x();
	int safezone_y = player.get_y();
	
	// Initialize enemies
	Enemy enemy_1, enemy_2, enemy_3;
	vector<int> locs = enemy_1.find_all_enemies(maze_arr);
	enemy_1.set_x(locs[0]);
	enemy_1.set_y(locs[1]);
	enemy_2.set_x(locs[2]);
	enemy_2.set_y(locs[3]);
	enemy_3.set_x(locs[4]);
	enemy_3.set_y(locs[5]);

	srand(time(0));


	while (true) {

	maze.maze_display(player, maze_arr);


	tuple<int, int> next_move{};

	// AI move
	if (AI_mode == true) {
		if (AI_move(player, maze, enemy_1, enemy_2, enemy_3, maze_arr, next_move)) {
			int next_x = get<0>(next_move);
			int next_y = get<1>(next_move);
			maze_arr[player.get_y()][player.get_x()] = '.'; // remove P from current position
			maze_arr[next_y][next_x] = 'P'; // move P to new position
			player.set_y(next_y); // update player position
			player.set_x(next_x);
		}
		player.add_turn();
		if (done) {
		cout << "You've won!" << endl;
		break;
		}
	}
	// Player move
	else if (!player.move_player(player, maze, maze_arr, safezone_x, safezone_y)) { 
		break;
	}

	enemy_1.move_enemy(enemy_1, player, maze_arr, safezone_x, safezone_y);
	enemy_2.move_enemy(enemy_2, player, maze_arr, safezone_x, safezone_y);
	enemy_3.move_enemy(enemy_3, player, maze_arr, safezone_x, safezone_y);
	
	if (player.get_lives() == 0) {
		cout << "You lose!" << endl;
		break;
	}
} 

	cout << "check!";

	return 0;
}
