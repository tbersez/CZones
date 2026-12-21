# CZones Agent Instructions

## Project goal

Implement the board game **Amazons** in C.

## Game rules

The implementation must follow these rules:

- The board is typically 10x10, but represent the size explicitly so another
  board size can be used.
- One player controls White amazons and the other controls Black amazons.
- A turn consists of moving one amazon and then firing an arrow.
- Amazons move any number of empty squares horizontally, vertically, or
  diagonally.
- The arrow is fired from the amazon's destination square and moves any number
  of empty squares in one of the eight directions.
- Amazons cannot cross or land on occupied squares or arrow-blocked squares.
- The firing square becomes blocked after the arrow lands.
- A player with no valid move (move an amazon then shot) loses.
- The game ends on the first player's inability to move.