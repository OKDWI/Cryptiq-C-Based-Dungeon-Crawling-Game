#include <stdio.h>
#include <stdlib.h> // For system() function
#include "dungeon.h"
#include "player.h"
#include "render.h"
#include "question.h"
#include <time.h>
#include <windows.h>

void move_cursor_top_left()
{
    printf("\033[H");
}

int main()
{
    int fm = 0;
    srand(time(NULL));
    p = malloc(sizeof(Player)); // Allocate global player pointer
    if (!p)
    {
        printf("Failed to allocate memory for player!\n");
        return 1;
    }
    init_dungeon();
    init_player(p);
    load_questions("questions.txt");

    char input;
    while (1)
    {
        // Clear the screen before rendering the new dungeon
        if (fm != 2)
        {
            system("cls");
            fm += 1; // Set flag to indicate first render
        }
        else
        {
            move_cursor_top_left();
        }

        // Render the map
        render_map(p);
        // Display player stats
        print_player_stats(*p);
        printf("Enter your move (WASD): ");
        scanf(" %c", &input);
        printf("\n");

        // Handle player movement
        move_player(p, input);
    }

    free(p); // Free memory when done (though this is unreachable here)
    return 0;
}