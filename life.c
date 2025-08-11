#include <stdlib.h>
#include <unistd.h>

#include "life.h"

int main(int argc, char **argv) {
    return life(argc, argv);
}

int life(int argc, char **argv) {
    LifeContext ctx = {0};
    char **board = NULL;

    CHECK( parse_args(argc, argv, &ctx) );
    CHECK( init_board(&board, &ctx) );
    CHECK( parse_commands(board, &ctx) );
    CHECK( simulate_life(board, &ctx) );
    CHECK( print_board(board, &ctx) );

    free_life(board, &ctx);
    return 1;

    error:
        free_life(board, &ctx);
        return 0;
}

int parse_args(int argc, char **argv, LifeContext *ctx) {
    if (argc != 4)
        return 0;
    
    ctx->width = atoi(argv[1]);
    ctx->height = atoi(argv[2]);
    ctx->iterations = atoi(argv[3]);
    
    if (ctx->width <= 0 || ctx->height <= 0 || ctx->iterations < 0)
        return 0;
    
    ctx->pen_x = 0;
    ctx->pen_y = 0;
    ctx->pen_down = 0;
    
    return 1;
}

int init_board(char ***board_ptr, LifeContext *ctx) {
    *board_ptr = (char **)calloc(ctx->height, sizeof(char *));
    if (!(*board_ptr))
        return 0;
    
    for (int i = 0; i < ctx->height; ++i) {
        (*board_ptr)[i] = (char *)calloc(ctx->width, sizeof(char));
        if (!(*board_ptr)[i]) {
            for (int k = 0; k < i; ++k) 
                free((*board_ptr)[k]);
            free(*board_ptr);
            return 0;
        }
    }
    return 1;
}

int parse_commands(char **board, LifeContext *ctx) {
    char c;
    while (read(0, &c, 1) == 1) {
        switch (c) {
            case 'w':
                if (ctx->pen_y > 0) ctx->pen_y--;
                break;
            case 'a':
                if (ctx->pen_x > 0) ctx->pen_x--;
                break;
            case 's':
                if (ctx->pen_y < ctx->height - 1) ctx->pen_y++;
                break;
            case 'd':
                if (ctx->pen_x < ctx->width - 1) ctx->pen_x++;
                break;
            case 'x':
                ctx->pen_down = !ctx->pen_down;
                break;
            default:
                continue;
        }
        if (ctx->pen_down && valid_position(ctx->pen_x, ctx->pen_y, ctx)) {
            board[ctx->pen_y][ctx->pen_x] = 1;
        }
    }
    return 1;
}

int valid_position(int x, int y, LifeContext *ctx) {
    return x >= 0 && x < ctx->width && y >= 0 && y < ctx->height;
}

int simulate_life(char **board, LifeContext *ctx) {
    char **next_board = NULL;
    
    for (int iteration = 0; iteration < ctx->iterations; ++iteration) {
        CHECK( init_board(&next_board, ctx) );
        CHECK( apply_rules(board, next_board, ctx) );
        
        // Swap boards
        for (int i = 0; i < ctx->height; ++i) {
            char *temp = board[i];
            board[i] = next_board[i];
            next_board[i] = temp;
        }
        
        free_life(next_board, ctx);
        next_board = NULL;
    }
    return 1;

    error:
        if (next_board) 
            free_life(next_board, ctx);
        return 0;
}

int apply_rules(char **current, char **next, LifeContext *ctx) {
    for (int y = 0; y < ctx->height; ++y) {
        for (int x = 0; x < ctx->width; ++x) {
            int neighbors = count_neighbors(current, x, y, ctx);
            int alive = current[y][x];
            
            if (alive && (neighbors == 2 || neighbors == 3)) {
                next[y][x] = 1;
            } else if (!alive && neighbors == 3) {
                next[y][x] = 1;
            } else {
                next[y][x] = 0;
            }
        }
    }
    return 1;
}

int count_neighbors(char **board, int x, int y, LifeContext *ctx) {
    int count = 0;
    
    for (int dy = -1; dy <= 1; ++dy) {
        for (int dx = -1; dx <= 1; ++dx) {
            if (dx == 0 && dy == 0) continue;
            
            int nx = x + dx;
            int ny = y + dy;
            
            if (valid_position(nx, ny, ctx) && board[ny][nx]) {
                count++;
            }
        }
    }
    return count;
}

int print_board(char **board, LifeContext *ctx) {
    for (int y = 0; y < ctx->height; ++y) {
        for (int x = 0; x < ctx->width; ++x) {
            if (board[y][x]) {
                putchar('0');
            } else {
                putchar(' ');
            }
        }
        putchar('\n');
    }
    return 1;
}

void free_life(char **board, LifeContext *ctx) {
    if (board) {
        for (int i = 0; i < ctx->height; ++i) {
            if (board[i]) {
                free(board[i]);
            }
        }
        free(board);
    }
}