#ifndef ENEMY_H_
#define ENEMY_H_

#include <vector>
#include <utility>

using namespace std;


class Enemy {
    private:
    int x;
    int y;

    public:
        int get_x();
        int get_y();

        void set_x(int new_x);
        void set_y(int new_y);

        vector<int> find_all_enemies(char maze[20][20]);

        void move_enemy(char maze[20][20], int safezone_x, int safezone_y);
    };

#endif /*ENEMY_H_*/