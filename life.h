#ifndef LIFE_H
#define LIFE_H

#include <stdlib.h>
#include <stdio.h>

typedef struct LifeContext {
    int width;
    int height;
    int iterations;
    int pen_x;
    int pen_y;
    int pen_down;
} LifeContext;

// Interface
int life(int argc, char **argv);

// Input
int parse_args(int argc, char **argv, LifeContext *ctx);
int parse_commands(char **board, LifeContext *ctx);

// Board
int init_board(char ***board_ptr, LifeContext *ctx);
int simulate_life(char **board, LifeContext *ctx);
int print_board(char **board, LifeContext *ctx);

// Game Logic
int count_neighbors(char **board, int x, int y, LifeContext *ctx);
int apply_rules(char **current, char **next, LifeContext *ctx);

// Utils
int valid_position(int x, int y, LifeContext *ctx);

// Cleanup
void free_life(char **board, LifeContext *ctx);

// Error checking macro
#define CHECK(x) do { if (!(x)) goto error ; } while (0)

#endif // LIFE_H