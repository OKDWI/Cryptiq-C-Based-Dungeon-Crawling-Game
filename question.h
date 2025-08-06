#ifndef QUESTION_H
#define QUESTION_H

typedef struct
{
    char text[256];       // The question text
    char options[4][256]; // The four options (A, B, C, D)
    int correct_answer;   // Index of correct answer (0-3)
} Question;

extern Question question_bank[]; // Array to store all questions
extern int total_questions;      // To store the total number of questions

void load_questions(const char *filename);
void print_fight_screen(const Question *q);
void print_boss_screen(const Question *q, int boss_health);
int ask_question();
void boss_battle();

#endif
