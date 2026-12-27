#ifndef MAZE_H_
#define MAZE_H_

#include <vector>

using namespace std;

class Player;

class Maze {
    private:
        int x_exit;
        int y_exit;
    public:
        void find_x(char maze[20][20]);
        int get_x_exit();
        int get_y_exit();
        int maze_error_check(vector<vector<char>> maze);
        int maze_display(Player& player, char arr[20][20]);
        bool win(Player& player, Maze& maze);
};

#endif /*MAZE_H_*/