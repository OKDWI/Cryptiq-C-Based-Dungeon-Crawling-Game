#ifndef DUNGEON_H
#define DUNGEON_H

#define MAP_SIZE 123

typedef struct
{
    int is_wall;
    int has_monster;
    int is_exit;
    int visited;
    int defeated;
    int is_boss;
    int has_loot;
    int loot_type;
} Room;

extern Room dungeon[MAP_SIZE][MAP_SIZE];

void init_dungeon();

#endif
