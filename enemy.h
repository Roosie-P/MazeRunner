#ifndef ENEMY_H_
#define ENEMY_H_

#include <vector>

using namespace std;

class Player;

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

        void move_enemy(Enemy& enemy, Player& player, char maze[20][20], int safezone_x, int safezone_y);
        vector<tuple<int, int>> get_aura();
    };

#endif /*ENEMY_H_*/