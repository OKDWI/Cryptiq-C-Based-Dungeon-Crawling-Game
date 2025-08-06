#include "question.h"
#include "player.h"
#include "dungeon.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "monster.h"

Question question_bank[1000];
int total_questions = 0;

// Function to load questions from a file
void load_questions(const char *filename)
{
    FILE *file = fopen(filename, "r");
    if (!file)
    {
        printf("Failed to open question file!\n");
        return;
    }

    while (fscanf(file, "%255[^\n]\n", question_bank[total_questions].text) == 1)
    {
        // Read the 4 options
        for (int i = 0; i < 4; i++)
        {
            fscanf(file, "%255[^\n]\n", question_bank[total_questions].options[i]);
        }

        // Read the correct answer as a character (A, B, C, or D)
        char correct_answer_char;
        fscanf(file, "%c\n", &correct_answer_char);

        // Convert the correct answer to an index (0-3)
        switch (correct_answer_char)
        {
        case 'A':
        case 'a':
            question_bank[total_questions].correct_answer = 0;
            break;
        case 'B':
        case 'b':
            question_bank[total_questions].correct_answer = 1;
            break;
        case 'C':
        case 'c':
            question_bank[total_questions].correct_answer = 2;
            break;
        case 'D':
        case 'd':
            question_bank[total_questions].correct_answer = 3;
            break;
        default:
            question_bank[total_questions].correct_answer = -1;
            break;
        }

        // Read and verify the separator line
        char separator[5]; // Assuming the separator is 4 characters long (e.g., "----")
        if (fscanf(file, "%4s\n", separator) != 1 || strcmp(separator, "----") != 0)
        {
            printf("Error: Invalid separator or end of file reached.\n");
            break;
        }

        total_questions++;
    }

    fclose(file);
}

void print_fight_screen(const Question *q)
{
    const char *monster_art = get_random_monster_art();
    printf("%s\n", monster_art);

    // Print question and options in boxes
    printf("+--------------------+--------------------+--------------------+--------------------+\n");
    printf("%s\n", q->text);
    printf("+--------------------+--------------------+--------------------+--------------------+\n");
    printf("| 1. %-14s | 2. %-14s | 3. %-14s | 4. %-14s |\n",
           q->options[0], q->options[1], q->options[2], q->options[3]);
    printf("+--------------------+--------------------+--------------------+--------------------+\n");
    printf("Enter your choice (1-4): ");
}

void print_boss_screen(const Question *q, int boss_health)
{
    const char *boss_art = get_boss_art();
    printf("%s\n", boss_art);
    print_boss_stats(boss_health);

    // Print question and options in boxes
    printf("+--------------------+--------------------+--------------------+--------------------+\n");
    printf("%s\n", q->text);
    printf("+--------------------+--------------------+--------------------+--------------------+\n");
    printf("| 1. %-14s | 2. %-14s | 3. %-14s | 4. %-14s |\n",
           q->options[0], q->options[1], q->options[2], q->options[3]);
    printf("+--------------------+--------------------+--------------------+--------------------+\n");
    printf("Enter your choice (1-4): ");
}

// Function to ask a question
int ask_question()
{
    // Pick a random question from the question bank
    int random_index = rand() % total_questions;
    Question *q = &question_bank[random_index];

    // Call the function to display the question
    print_fight_screen(q);

    // Get player's answer
    int answer;
    scanf("%d", &answer);

    // Check if the answer is correct
    if (answer - 1 == q->correct_answer)
    {
        printf("Correct! You defeat the monster.\n");
        return 1; // Correct answer, monster defeated
    }
    else
    {
        printf("Wrong! You lose 10 health.\n");
        return 0; // Incorrect answer, lose health
    }
}

void boss_battle()
{
    int boss_health = 10;
    for (int i = 0; i < 10; i++)
    {
        while (boss_health != 0 && p->health != 0)
        {
            int random_index = rand() % total_questions;
            Question *q = &question_bank[random_index];

            system("cls");
            print_boss_screen(q, boss_health);
            int answer;
            scanf("%d", &answer);
            if (answer - 1 == q->correct_answer)
            {
                system("cls");
                for (int i = 0; i < 25; i++)
                {
                    for (int j = 0; j < 80; j++)
                        printf("#");
                    printf("\n");
                }
                boss_health--;
            }
            else
            {
                printf("Wrong! You lose 10 health.\n");
                p->health -= 10;
                if (p->health <= 0)
                {
                    game_over_screen();
                }
            }
        }
    }

    // If boss is defeated, remove boss from current tile
    if (boss_health == 0)
    {
        dungeon[p->x][p->y].is_boss = 0;
    }
}