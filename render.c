#include "render.h"
#include "dungeon.h"
#include <stdio.h>

#define VIEWPORT_SIZE 20

void render_map(Player *p)
{
    int half = VIEWPORT_SIZE / 2;
    int start_x = p->x - half;
    int start_y = p->y - half;

    // Clamp to dungeon boundaries
    if (start_x < 0)
        start_x = 0;
    if (start_y < 0)
        start_y = 0;
    if (start_x + VIEWPORT_SIZE > MAP_SIZE)
        start_x = MAP_SIZE - VIEWPORT_SIZE;
    if (start_y + VIEWPORT_SIZE > MAP_SIZE)
        start_y = MAP_SIZE - VIEWPORT_SIZE;

    for (int i = 0; i < VIEWPORT_SIZE; i++)
    {
        // Top border
        for (int j = 0; j < VIEWPORT_SIZE; j++)
        {
            printf("+---");
        }
        printf("+\n");

        // Contents
        for (int j = 0; j < VIEWPORT_SIZE; j++)
        {
            int x = start_x + i;
            int y = start_y + j;
            printf("|");
            if (p->x == x && p->y == y)
            {
                printf(" @ ");
            }
            else if (dungeon[x][y].is_wall)
            {
                printf("###");
            }
            else if (dungeon[x][y].is_exit)
            {
                printf(" E ");
            }
            else if (dungeon[x][y].has_monster)
            {
                printf(" M ");
            }
            else if (dungeon[x][y].is_boss)
            {
                printf(" B ");
            }
            else if (dungeon[x][y].has_loot)
            {
                if (dungeon[x][y].loot_type == 1)
                    printf(" A ");
                else if (dungeon[x][y].loot_type == 2)
                    printf(" H "); // Health loot
                else
                    printf(" ? "); // Unknown loot
            }
            else
            {
                printf("   ");
            }
        }
        printf("|\n");
    }

    // Bottom border
    for (int j = 0; j < VIEWPORT_SIZE; j++)
    {
        printf("+---");
    }
    printf("+\n");
}