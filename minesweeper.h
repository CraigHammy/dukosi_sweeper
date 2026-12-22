#ifndef MINESWEEPER_H
#define MINESWEEPER_H

#define GAME_SIZE_X   10
#define GAME_SIZE_Y   10
#define NUMBER_MINES 10

// Fixed Mine Positions 
static const int mine_position_x[NUMBER_MINES] = {3, 1, 0, 2, 7, 3, 0, 9, 7, 8};
static const int mine_position_y[NUMBER_MINES] = {2, 1, 5, 1, 4, 5, 1, 2, 9, 5};

/*Types*/

typedef struct
{
    bool mine; // is the cell a mine?
    char adjacent_mines; // how many adjacent mines are there?
    bool revealed; // has the player revealed this square?
    bool flagged; // has the player flagges this square?

}CellState;

typedef enum{
    MOVE_VALID, // a valid move was performed such as placing a flag or unveiling a square within the defined grid
    MOVE_INVALID, // the plater tried to access a square out of bounds, tried to reveal an already revealed tile or one with a flag on it
    MOVE_HIT_MINE, // the move was valid but hit a mine
    MOVE_GAME_OVER // the game is already over and not been reset either win or loss

}MoveResult;

/*Game State*/

CellState game_state[GAME_SIZE_Y][GAME_SIZE_X] = {0};

/*Game Generation*/

void create_field();
void destroy_field();
void reset_field();

/*Game Actions*/

MoveResult reveal_tile(int x, int y);
MoveResult toggle_flag(int x, int y);

#endif