#include <iostream>

#include "maze.h"
#include "player.h"

extern bool AI_mode;

int Player::get_x() {
    return x;
}
int Player::get_y() {
    return y;
}

void Player::set_x(int new_x) { 
    x = new_x;
}
void Player::set_y(int new_y) {
    y = new_y;
}

void Player::find_p(char maze[20][20]) {
    for (int i = 0; i < 20; i++) {
        for (int j = 0; j < 20; j++) {
            char cur = maze[i][j];
            if (cur == 'P') {
                x = j;
                y = i;
            }
        }
    }
} 


int Player::get_lives() {
    return lives;
}
int Player::get_score() {
    return score;
}
int Player::get_turn() {
    return turns;
}
int Player::get_treasure_collected() {
    return treasure_collected;
}
int Player::get_treasure_remaining() {
    return treasure_remaining;
}
void Player::sub_lives() {
    lives -= 1;
}
void Player::add_score() {
    score += 10;
}
void Player::add_turn() {
    turns += 1;
}
void Player::add_treasure_collected() {
    treasure_collected += 1;
}
void Player::sub_treasure_remaining() {
    treasure_remaining -= 1;
}

bool Player::move_player(Player& player, Maze& maze_class, char maze[20][20], int safezone_x, int safezone_y) {
	// input move 
	cout << "Please enter your move: ";
	char move;
	cin >> move;
	move = tolower(move);

	if (move == 'q') {
		clog << "Quitting game..." << endl;
		return false;
	}

    if (move == 'p') {
		if (AI_mode == false) {
        clog << "Enabling AI mode." << endl;
        AI_mode = true;
		}
		else if (AI_mode == true) {
        clog << "Disabling AI mode." << endl;
        AI_mode = false;
		cout << "Please enter your move: ";
		cin >> move;
		move = tolower(move);
		}
		return true;
    }


	int x = player.get_x();
	int y = player.get_y();

	// UP
	if (move == 'w') {
		char new_pos = maze[y - 1][x];
		if (new_pos != '#') {
			if (new_pos == 'T') {
				player.add_score();
				player.add_treasure_collected();
				player.sub_treasure_remaining();
			}
			else if (new_pos == 'X') {
				if (player.get_treasure_remaining() == 0) {
				maze[y][x] = '.'; // remove P from current position
				maze[y - 1][x] = 'P'; // move P to new position
				player.set_y(y - 1); // update player position
				return false;
				}
				cout << "You have not collected all treasures yet!" << endl;
			}

			if (new_pos == 'E') {
				player.die(player, maze, safezone_x, safezone_y);
			}
			else {
				if (player.get_x() == maze_class.get_x_exit() && player.get_y() == maze_class.get_y_exit()) {
					maze[y][x] = 'X'; // Restore exit
				}
				else {
					maze[y][x] = '.'; // remove P from current position
				} 
				maze[y - 1][x] = 'P'; // move P to new position
				player.set_y(y - 1); // update player position
		} 
	}
}

	// LEFT
	else if (move == 'a') {
		char new_pos = maze[y][x - 1];
		if (new_pos != '#') {
			if (new_pos == 'T') {
				player.add_score();
				player.add_treasure_collected();
				player.sub_treasure_remaining();
			}
			else if (new_pos == 'X') {
				if (player.get_treasure_remaining() == 0) {
				maze[y][x] = '.'; // remove P from current position
				maze[y][x - 1] = 'P'; // move P to new position
				player.set_x(x + 1); // update player position
				return false;
				}
				cout << "You have not collected all treasures yet!" << endl;
			}

			if (new_pos == 'E') {
				player.die(player, maze, safezone_x, safezone_y);
			}
			else {
				if (player.get_x() == maze_class.get_x_exit() && player.get_y() == maze_class.get_y_exit()) {
					maze[y][x] = 'X'; // Restore exit
				}
				else {
					maze[y][x] = '.'; // remove P from current position
				} 
				maze[y][x - 1] = 'P'; // move P to new position
				player.set_x(x - 1); // update player position
		} 
		}
	}
	// DOWN
	else if (move == 's') {
		char new_pos = maze[y + 1][x];
		if (new_pos != '#') {
			if (new_pos == 'T') {
				player.add_score();
				player.add_treasure_collected();
				player.sub_treasure_remaining();
			}
			else if (new_pos == 'X') {
				if (player.get_treasure_remaining() == 0) {
				maze[y][x] = '.'; // remove P from current position
				maze[y + 1][x] = 'P'; // move P to new position
				player.set_y(y + 1); // update player position
				return false;
				}
				cout << "You have not collected all treasures yet!" << endl;
			}

			if (new_pos == 'E') {
				player.die(player, maze, safezone_x, safezone_y);
			}
			else {
				if (player.get_x() == maze_class.get_x_exit() && player.get_y() == maze_class.get_y_exit()) {
					maze[y][x] = 'X'; // Restore exit
				}
				else {
					maze[y][x] = '.'; // remove P from current position
				} 
				maze[y + 1][x] = 'P'; // move P to new position
				player.set_y(y + 1); // update player position
		} 
		}
	} 
	// RIGHT
	else if (move == 'd') {
		char new_pos = maze[y][x + 1];
		if (new_pos != '#'){
			if (new_pos == 'T') {
				player.add_score();
				player.add_treasure_collected();
				player.sub_treasure_remaining();
			}
			else if (new_pos == 'X') {
				if (player.get_treasure_remaining() == 0) {
				maze[y][x] = '.'; // remove P from current position
				maze[y][x + 1] = 'P'; // move P to new position
				player.set_x(x + 1); // update player position
				return false;
				}
				cout << "You have not collected all treasures yet!" << endl;
			}

			if (new_pos == 'E') {
				player.die(player, maze, safezone_x, safezone_y);
			}
			else {
				if (player.get_x() == maze_class.get_x_exit() && player.get_y() == maze_class.get_y_exit()) {
					maze[y][x] = 'X'; // Restore exit
				}
				else {
					maze[y][x] = '.'; // remove P from current position
				} 
				maze[y][x + 1] = 'P'; // move P to new position
				player.set_x(x + 1); // update player position
		} 
		}
	}

	else {
		cerr << "Error: please input a valid move. W (up), A (left), S (down), D (right) or P (AI mode). Or Q to quit." << endl;
	}

player.add_turn();
return true;
};

void Player::die(Player& player, char maze[20][20], int safezone_x, int safezone_y) {
	player.sub_lives();
				maze[y][x] = '.'; // remove P from current position
				maze[safezone_y][safezone_x] = 'P'; // move P to starter position
				player.set_y(safezone_y); // update player position
				player.set_x(safezone_x);
}
