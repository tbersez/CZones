#include <stdio.h>
#include "board.h"
#include "move.h"

int main() {
    Board board;
    Cell turn = WHITE;

    initialize_board(&board);
    print_board(&board);
    Position from = {0, 3};
    Position to = {8, 3};
    Position shot_to = {7, 3};
    if (is_legal_move(turn, from, to, shot_to, &board)) {
        do_move(from, to, shot_to, &board);
    } else {
        printf("Illegal move!\n");
    }
    print_board(&board);

    return 0;
}