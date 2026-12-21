#include <stdio.h>
#include <stdlib.h>
#include "board.h"
#include "move.h"

// Geometry helper functions
bool is_within_bounds(Position pos) {
    // Checks if the position is within the board boundaries.
    return pos.row >= 0 && pos.row < BOARD_SIZE && pos.col >= 0 && pos.col < BOARD_SIZE;
}

bool is_same_position(Position pos1, Position pos2) {
    // Checks if two positions are the same.
    return pos1.row == pos2.row && pos1.col == pos2.col;
}

bool is_empty_cell(Position pos, const Board *board) {
    // Checks if the cell at the given position is empty.
    return board->cells[pos.row][pos.col] == EMPTY;
}

bool is_same_row_column_or_diagonal(Position from, Position to) {
    // Checks if from and to are in the same row, column, or diagonal
    int row_diff = to.row - from.row;
    int col_diff = to.col - from.col;
    return (row_diff == 0 || col_diff == 0 || abs(row_diff) == abs(col_diff));
}

bool is_clear_path(Position from, Position to, const Board *board) {
    // Checks if from -> to is a clear path.
    int row_diff = to.row - from.row;
    int col_diff = to.col - from.col;
    int step_row = (row_diff == 0) ? 0 : (row_diff > 0 ? 1 : -1);
    int step_col = (col_diff == 0) ? 0 : (col_diff > 0 ? 1 : -1);
    for (int i = from.row + step_row, j = from.col + step_col; i != to.row || j != to.col; i += step_row, j += step_col) {
        if (board->cells[i][j] != EMPTY) {
            return false; // Path is blocked
        }
    }
    return true;
}

// Move checks
bool is_legal_queen_move(Position from, Position to, const Board *board) {
    // Queens can move any number of squares along a row, column, or diagonal.
    // The move is legal if:
    // 1. The destination is within the board boundaries.
    // 2. The destination cell is empty.
    // 3. The "path" only contains empty cells (jumps are not allowed).
    // Positions are assumed to be within bounds.
    int row_diff = to.row - from.row;
    int col_diff = to.col - from.col;
    if (row_diff == 0 && col_diff == 0) {
        return false; // No movement
    }
    if (!is_empty_cell(to, board))
    {
        return false; // Destination must be empty
    }
    if (!is_same_row_column_or_diagonal(from, to)) {
        return false; // Not a valid move
    }
    return is_clear_path(from, to, board);
}

bool is_legal_shot(Position from, Position to, Position shot_to, const Board *board) {
    // Queens can shoot an arrow in any direction (row, column, diagonal) from their landing position. The shot is legal if:
    // The shot is legal if:
    // 1. The shot direction is along the same row, column, or diagonal as the queen's landing position.
    // 2. The shot destination is empty.
    // 3. The path from the queen's landing position to the shot destination is clear.
    // Note: A shot from the queen's landing position (to) to the shot destination (shot_to) is always legal.
    if (is_same_position(from, shot_to)) {
        return true;
    }
    if (!is_empty_cell(shot_to, board)) {
        return false; // Destination must be empty
    }
    if (!is_same_row_column_or_diagonal(to, shot_to)) {
        return false; // Not a valid shot direction
    }
    return is_clear_path(to, shot_to, board);
}

bool is_legal_move(Cell player, Position from, Position to, Position shot_to, const Board *board) {
    // A move is legal if:
    // 1. 'from' is one of the current player's queens.
    // 2. The queen can legally move from 'from' to 'to'.
    // 3. The queen can legally shoot an arrow from 'to' to 'shot_to'.
    // Prior to legality checks, ensure that 'from', 'to', and 'shot_to' are within bounds.
    if (!is_within_bounds(from) || !is_within_bounds(to) || !is_within_bounds(shot_to)) {
        return false; // Out of bounds
    }
    if (board->cells[from.row][from.col] != player) {
        return false; // Not one of the player's queens
    }
    return is_legal_queen_move(from, to, board) && is_legal_shot(from, to, shot_to, board);
}

// Move execution
void move_queen(Position from, Position to, Board *board) {
    // Move the queen from 'from' to 'to'.
    board->cells[to.row][to.col] = board->cells[from.row][from.col];
    board->cells[from.row][from.col] = EMPTY;
}

void place_arrow(Position pos, Board *board) {
    // Place an arrow at the specified position.
    board->cells[pos.row][pos.col] = ARROW;
}

void do_move(Position from, Position to, Position shot_to, Board *board) {
    // Execute a move: move the queen and place the arrow.
    move_queen(from, to, board);
    place_arrow(shot_to, board);
}

