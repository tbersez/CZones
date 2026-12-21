#include <stdio.h>
#include "board.h"

void initialize_board(Board *board) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board->cells[i][j] = EMPTY;
        }
    }
    // Set initial positions for WHITE and BLACK pieces
    board->cells[0][3] = WHITE;
    board->cells[0][6] = WHITE;
    board->cells[3][0] = WHITE;
    board->cells[3][9] = WHITE;
    board->cells[6][0] = BLACK;
    board->cells[6][9] = BLACK;
    board->cells[9][3] = BLACK;
    board->cells[9][6] = BLACK;
}

void print_board(const Board *board) {
    printf("  ");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf(" %2d", i);
    }
    printf("\n");

    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%2d", i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            char cell_char;
            switch (board->cells[i][j]) {
                case EMPTY:
                    cell_char = '.';
                    break;
                case WHITE:
                    cell_char = 'W';
                    break;
                case BLACK:
                    cell_char = 'B';
                    break;
                case ARROW:
                    cell_char = 'A';
                    break;
                default:
                    cell_char = '?';
            }
            printf("  %c", cell_char);
        }
        printf("\n");
    }
}