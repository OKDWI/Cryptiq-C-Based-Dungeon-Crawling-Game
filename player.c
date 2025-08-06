#include "player.h"
#include "dungeon.h"
#include "question.h"
#include <stdio.h>
#include <stdlib.h>
#include <windows.h>

Player *p = NULL; // Global pointer to the player struct

void init_player(Player *p)
{
    p->health = 100;
    p->x = 5;
    p->y = 5;          // '@' start position in the layout
    p->has_armour = 0; // Initialize armour status
}

void game_over_screen()
{
    system("cls");
    printf("\n\n\n");
    printf("#############################################\n");
    printf("#                                           #\n");
    printf("#               GAME OVER!                  #\n");
    printf("#         You have been defeated.           #\n");
    printf("#                                           #\n");
    printf("#############################################\n");
    printf("\n\n");
    Sleep(1000000); // Pause for 3 seconds before exiting
    exit(0);        // End the program
}

void exit_screen()
{
    system("cls");
    printf("\n\n\n");
    printf("#############################################\n");
    printf("#                                           #\n");
    printf("#            You reached the EXIT!          #\n");
    printf("#         Congratulations, adventurer       #\n");
    printf("#                                           #\n");
    printf("#############################################\n");
    printf("\n\n");
    Sleep(1000000); // Pause for 3 seconds before exiting
    exit(0);        // End the program
}

void fade_out()
{
    const char *fade[] = {".", ":", "+", "#", "#"};
    for (int f = 0; f < 5; f++)
    {
        system("cls");
        for (int i = 0; i < 25; i++)
        {
            for (int j = 0; j < 80; j++)
                printf("%s", fade[f]);
            printf("\n");
        }
        Sleep(50);
    }
    system("cls");
}

void fade_in()
{
    Sleep(1000);   // Pause to simulate fade-in
    system("cls"); // Clear the screen initially
    Sleep(100);    // Small delay to simulate fade-in start

    // Slowly fade in (showing the monster ASCII gradually)
    for (int i = 0; i < 10; i++)
    {
        printf("\n"); // Create space to simulate fade-in
        Sleep(50);    // Pause to simulate fading in
    }
}

void move_player(Player *p, char direction)
{
    int new_x = p->x;
    int new_y = p->y;

    if (direction == 'w')
        new_x--;
    else if (direction == 's')
        new_x++;
    else if (direction == 'a')
        new_y--;
    else if (direction == 'd')
        new_y++;

    if (new_x < 0 || new_y < 0 || new_x >= MAP_SIZE || new_y >= MAP_SIZE)
        return;

    if (!dungeon[new_x][new_y].is_wall)
    {
        p->x = new_x;
        p->y = new_y;
        dungeon[p->x][p->y].visited = 1;

        // Trigger monster encounter if there's a monster
        if (dungeon[p->x][p->y].has_monster)
        {
            // Clear the screen before the fight screen
            fade_out();                   // Fade out before the fight screen
            fade_in();                    // Fade in the fight screen
            int correct = ask_question(); // Call to the function
            if (correct)
            {
                dungeon[p->x][p->y].has_monster = 0; // Monster defeated
                system("cls");
            }
            else
            {
                p->health -= (10 - (5 * p->has_armour)); // Lose health
                p->x = new_x;
                p->y = new_y;
                if (direction == 'w')
                    p->x++;
                else if (direction == 's')
                    p->x--;
                else if (direction == 'a')
                    p->y++;
                else if (direction == 'd')
                    p->y--;
                if (p->health <= 0)
                {
                    game_over_screen();
                }
                system("cls");
            }
        }

        if (dungeon[p->x][p->y].has_loot)
        {
            if (dungeon[p->x][p->y].loot_type == 1)
            {
                printf("You found some Armour!\n");
                p->has_armour = 1; // Player gains armour
            }
            else if (dungeon[p->x][p->y].loot_type == 2)
            {
                printf("You found an Health Potion!\n");
                if (p->health + 10 <= 100)
                    p->health += 10; // Heal the player
            }
            else
                printf("You found some unknown loot!\n");
            dungeon[p->x][p->y].has_loot = 0;
        }

        if (dungeon[p->x][p->y].is_boss)
        {
            fade_out();
            fade_in();
            boss_battle();
        }

        if (dungeon[p->x][p->y].is_exit)
        {
            exit_screen();
            Sleep(100000);
        }
    }
}

// Add the function to print player stats
void print_player_stats(Player player)
{
    int max_health_blocks = 10;
    int health_blocks = (player.health * max_health_blocks) / 100;
    printf("Player Health: %d\n", player.health);
    printf("+------------------------------+\n");
    printf("|        PLAYER STATS         |\n");
    printf("+------------------------------+\n");

    printf("| Health: ");
    for (int i = 0; i < max_health_blocks; i++)
    {
        if (i < health_blocks)
            printf("##");
        else
            printf("  ");
    }
    printf("|\n");

    printf("+------------------------------+\n");
    if (player.has_armour)
    {
        printf("| Armour: Yes                 |\n");
    }
    else
    {
        printf("| Armour: No                  |\n");
    }
    printf("+------------------------------+\n");
}
