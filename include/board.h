#ifndef BOARD_H
#define BOARD_H

#define BOARD_SIZE 10

typedef enum {
    EMPTY,
    WHITE,
    BLACK,
    ARROW,
} Cell;

typedef struct {
    Cell cells[BOARD_SIZE][BOARD_SIZE];
} Board;

void initialize_board(Board *board);
void print_board(const Board *board);

#endif // BOARD_H