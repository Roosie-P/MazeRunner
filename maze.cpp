#include <iostream>
#include <windows.h>

#include "maze.h"
#include "player.h"

using namespace std;

void Maze::find_x(char maze[20][20]) {
    for (int i = 0; i < 20; i++) {
        for (int j = 0; j < 20; j++) {
            char cur = maze[i][j];
            if (cur == 'X') {
                x_exit = j;
                y_exit = i;
            }
        }
    }
}

int Maze::get_x_exit() {
    return x_exit;
}

int Maze::get_y_exit() {
    return y_exit;
}


int Maze::maze_error_check(vector<vector<char>> maze) {
	// check rows
	if (maze.size() != 20) {
	    cerr << "Error: maze contains " << maze.size() << " rows instead of 20." << endl;
	    return 1;
	}

	// check elements per row + border validity + character validity
	int P = 0;
	int T = 0;
	int E = 0;
	int X = 0;

	for (int i = 0; i < 20; ++i) {
		// check if each row has 20 characters
	    if (maze[i].size() != 20) {
	        cerr << "Error: row " << i + 1 << " contains " << maze[i].size() << " elements instead of 20." << endl;
	        return 1;
	    }

	    // check borders of row 2-19: first and last char must be "#"
	    if (maze[i][0] != '#' || maze[i][19] != '#') {
	        cerr << "Error: incorrect border generation." << endl;
	        return 1;
	    }

    	// check borders of first and last row: all chars must be "#"
	    for (int j = 0; j < 20; ++j) {
	        if (maze[0][j] != '#' || maze[19][j] != '#') {
                cerr << "Error: incorrect border generation." << endl;
	            return 1;
	        }
	    }

	    // check character validity
	    for (int j = 1; j < 19; ++j) { // minimise complexity: don't need to check first and last rows anymore
	    	char cur = maze[i][j];

	    	if (cur == '.' || cur == '#') {
	    	    continue;
	    	}
	    	else if (cur == 'P') {
	    	    P++;
	    	}
	    	else if (cur == 'E') {
	    	    E++;
	    	}
	    	else if (cur == 'T') {
	    	    T++;
	    	}
	    	else if (cur == 'X') {
	    	    X++;
	    	}
	    	else {
	    	    cerr << "Error: invalid character '" << cur << "' in maze on line " << i + 1 << "." << endl;
	    	    return 1;
	    	}
	    }
	}

	if (P != 1) {
		cerr << "Error: maze must contain 1x P." << endl;
		return 1;
	}
	if (T != 5) {
		cerr << "Error: maze must contain 5x T." << endl;
		return 1;
	}
	if (E != 3) {
		cerr << "Error: maze must contain 3x E." << endl;
		return 1;
	}
	if (X != 1) {
		cerr << "Error: maze must contain 1x X." << endl;
		return 1;
	}

	return 0;
}

int Maze::maze_display(Player& player, char arr[20][20]) {

    HANDLE display = GetStdHandle(STD_OUTPUT_HANDLE); //

	cout << endl << endl;
	for (int i = 0; i < 20; ++i) {
		for (int j = 0; j < 20; ++j) {
            if (arr[i][j] == 'P') {
                SetConsoleTextAttribute(display, FOREGROUND_BLUE | FOREGROUND_INTENSITY);
            }
            else if (arr[i][j] == 'T') {
                SetConsoleTextAttribute(display, FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY);
            }
            else if (arr[i][j] == 'E') {
                SetConsoleTextAttribute(display, FOREGROUND_RED | FOREGROUND_INTENSITY);
            }
            else if (arr[i][j] == 'X') {
                SetConsoleTextAttribute(display, FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY);
            }
            else if (arr[i][j] == '#') {
                SetConsoleTextAttribute(display, FOREGROUND_GREEN | FOREGROUND_INTENSITY);
            }
            else if (arr[i][j] == '.') {
                SetConsoleTextAttribute(display, 0);
            }
			cout << arr[i][j];
		}
		cout << endl;
	}
	
	SetConsoleTextAttribute(display, FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);

    cout << "HINT: press P to enable AI mode." << endl;
	cout << "Turn: " << player.get_turn() << endl;
	cout << "Lives: " << player.get_lives() << endl;
	cout << "Score: " << player.get_score() << endl;
	cout << "Treasure collected: " << player.get_treasure_collected() << endl;
	cout << "Treasure remaining: " << player.get_treasure_remaining() << endl;
	cout << endl << endl;
	return 0;
}

bool Maze::win(Player& player, Maze& maze) {
    if (player.get_x() == maze.get_x_exit() && player.get_y() == maze.get_y_exit()) {
		if (player.get_treasure_remaining() == 0) {
			return true;
			}
		cout << "You have not collected all treasures yet!" << endl;
	}
	return false;
}