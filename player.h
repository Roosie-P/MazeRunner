
#ifndef PLAYER_H_
#define PLAYER_H_

using namespace std;

class Maze; 

class Player {
    private:
        int x;
        int y;
        int lives = 3;
        int score = 0;
        int turns = 0;
        int treasure_collected = 0;
        int treasure_remaining = 5;
    public:
        int get_x();
        int get_y();
        void set_x(int new_x);
        void set_y(int new_y);
        void find_p(char maze[20][20]);
        
        int get_lives();
        int get_score();
        int get_turn();
        int get_treasure_collected();
        int get_treasure_remaining();
        void sub_lives();
        void add_score();
        void add_turn();
        void add_treasure_collected();
        void sub_treasure_remaining();
        bool move_player(Player& player, Maze& maze_class, char maze[20][20], int safezone_x, int safezone_y);
        void die(Player& player, char maze[20][20], int safezone_x, int safezone_y);
    };

#endif /*PLAYER_H_*/