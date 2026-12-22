#ifndef MINESWEEPER_H
#define MINESWEEPER_H

#define GAME_SIZE_X   10
#define GAME_SIZE_Y   10
#define NUMBER_MINES 10

#define SAFE_CELLS  ((GAME_SIZE_X * GAME_SIZE_Y) - NUMBER_MINES)

// Fixed Mine Positions 
static const int mine_position_x[NUMBER_MINES] = {3, 1, 0, 2, 7, 3, 0, 9, 7, 8};
static const int mine_position_y[NUMBER_MINES] = {2, 1, 5, 1, 4, 5, 1, 2, 9, 5};

/*Types*/

typedef enum{

    GAME_ACTIVE, // is there a game currently in play?
    GAME_WON, // did the player just win the game?
    GAME_LOST // did the player just lose the game?

}GameState;


typedef struct
{
    bool mine; // is the tile a mine?
    char adjacent_mines; // how many adjacent mines are there?
    bool revealed; // has the player revealed this square?
    bool flagged; // has the player flagges this square?

}TileState;

typedef enum{
    MOVE_VALID, // a valid move was performed such as placing a flag or unveiling a square within the defined grid
    MOVE_INVALID, // the plater tried to access a square out of bounds, tried to reveal an already revealed tile or one with a flag on it
    MOVE_HIT_MINE, // the move was valid but hit a mine
    MOVE_GAME_OVER // the game is already over and not been reset either win or loss

}MoveResult;


/*Game Generation*/

void create_field();
void reset_field();

/*Game Actions*/

MoveResult reveal_tile(int x, int y);
MoveResult toggle_flag(int x, int y);


/*Game Checks*/

GameState get_game_state();

#endif