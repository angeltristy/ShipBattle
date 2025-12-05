#ifndef __GAMEBOARD_H__
#define __GAMEBOARD_H__

#include <stdio.h>
#include <stdlib.h>
#include <err.h>
#include "rand_num.h"

#define RESULT_HIT 1
#define RESULT_MISS 2
#define RESULT_REPEAT 3

typedef struct board_position {
    unsigned int row;
    unsigned int col;
} BoardPosition;

typedef struct game_board {
    unsigned int width;
    unsigned int height;
    unsigned int num_ships;
    unsigned int num_shots;
    char** grid_positions;
    char** game_state;
} Gameboard;

Gameboard* create_gameboard(int width, int height);
void print_game_state(Gameboard* gameboard);
int check_for_hit(Gameboard* gameboard, BoardPosition board_position);
void record_hit(Gameboard* gameboard, BoardPosition board_position);
void record_miss(Gameboard* gameboard, BoardPosition board_position);
int is_victory(Gameboard* gameboard);
void destroy_gameboard(Gameboard* gameboard);


#endif
