#ifndef MOVE_H
#define MOVE_H
#include <stdbool.h>
#include "board.h"

typedef struct {
    short row;
    short col;
} Position;

bool is_legal_move(Cell player, Position from, Position to, Position shot_to, const Board *board);
void do_move(Position from, Position to, Position shot_to, Board *board);
#endif // MOVE_H