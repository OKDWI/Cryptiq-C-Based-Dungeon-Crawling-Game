#ifndef PLAYER_H
#define PLAYER_H

typedef struct
{
    int x, y;
    int health;
    int has_armour;
} Player;

void init_player(Player *p);
void move_player(Player *p, char direction);
void print_player_stats(Player player);
void game_over_screen();

extern Player *p; // Global pointer to the player struct

#endif
