// Modified_Game_fixed.c
// Compile on Windows (MinGW-w64): gcc Modified_Game_fixed.c -o Modified_Game_fixed.exe

#include <stdio.h>
#include <conio.h>
#include <windows.h>
#include <stdlib.h>
#include <time.h>

void clear_screen_fast() {
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    COORD pos = {0, 0};
    SetConsoleCursorPosition(h, pos);
}

int choose_difficulty() {
    clear_screen_fast();
    printf("Choose Difficulty:\n");
    printf("1. Easy\n");
    printf("2. Normal\n");
    printf("3. Hard\n");
    printf("Enter choice (1-3): ");
    int c = getchar();
    // flush remaining input
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) { }
    if (c == '1') return 160; // easy: slower
    if (c == '3') return 80;  // hard: faster
    return 120;               // default Normal
}

int main() {
    system("color 4F");
    srand((unsigned)time(NULL));

    int base_delay = choose_difficulty();
    int delay_ms = base_delay;
    const int MIN_DELAY = 40;
    const int SPEEDUP_STEP = 10;
    const int SPEEDUP_SCORE_STEP = 50;

    const int NUM_ROWS = 10;
    const int LAST_ROW = NUM_ROWS - 1;

    int x = 1;              // player lane (0..2)
    int step = 0;           // obstacle vertical pos (0..LAST_ROW)
    int obstaclePos = rand() % 3;

    int score = 0;
    int lives = 3;

    while (1) {
        // ---- INPUT ----
        if (_kbhit()) {
            int ch = getch();
            if (ch == 0 || ch == 0xE0) {
                int code = getch();
                if (code == 75 && x > 0) x--;       // LEFT
                else if (code == 77 && x < 2) x++;  // RIGHT
            } else {
                if (ch == 'q' || ch == 'Q') {
                    printf("\nQuitting...\n");
                    break;
                }
            }
        }

        // ---- DRAW ----
        clear_screen_fast();
        printf("|--- --- ---|\n");

        for (int i = 0; i < NUM_ROWS; i++) {
            if (i == step) {
                if (obstaclePos == 0)
                    printf("| O         |\n");
                else if (obstaclePos == 1)
                    printf("|    O      |\n");
                else
                    printf("|       O   |\n");
            } else {
                printf("|           |\n");
            }
        }

        // ---- PLAYER ----
        if (x == 0)
            printf("| A         |\n");
        else if (x == 1)
            printf("|    A      |\n");
        else
            printf("|       A   |\n");

        // ---- HUD ----
        printf("\nScore: %d    Lives: %d    Speed Delay: %d ms\n", score, lives, delay_ms);
        printf("Use LEFT/RIGHT arrow keys to move. Press 'q' to quit.\n");

        // ---- COLLISION ----
        // When obstacle is on LAST_ROW, it is at the player's row
        if (step == LAST_ROW && x == obstaclePos) {
            lives--;
            if (lives <= 0) {
                Sleep(900);
                clear_screen_fast();
                printf("\nGAME OVER!\n");
                printf("Final Score: %d\n", score);
                break;
            } else {
                Sleep(700);
                // respawn obstacle at top
                step = 0;
                obstaclePos = rand() % 3;
                continue; // skip the Sleep(delay_ms) below for this loop
            }
        }

        Sleep(delay_ms);

        // move obstacle down
        step++;

        // avoided obstacle (it passed the player)
        if (step > LAST_ROW) {
            step = 0;
            obstaclePos = rand() % 3;
            score += 10;

            // speed up every SPEEDUP_SCORE_STEP points
            if (score % SPEEDUP_SCORE_STEP == 0) {
                if (delay_ms - SPEEDUP_STEP >= MIN_DELAY)
                    delay_ms -= SPEEDUP_STEP;
                else
                    delay_ms = MIN_DELAY;
            }
        }
    }

    return 0;
}
