#ifndef MINESWEEPER_H
#define MINESWEEPER_H

#include <stdbool.h>


#define GAME_SIZE_X   8
#define GAME_SIZE_Y   8
#define NUMBER_MINES 10

#define SAFE_CELLS  ((GAME_SIZE_X * GAME_SIZE_Y) - NUMBER_MINES)

// Fixed Mine Positions 
static const int mine_position_x[NUMBER_MINES] = {1, 1, 5, 5, 6, 1, 3, 5, 5, 6};
static const int mine_position_y[NUMBER_MINES] = {1, 2, 1, 2, 2, 6, 6, 5, 6, 6};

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
    bool flagged; // has the player flagged this square?

}TileState;

typedef enum{
    MOVE_VALID, // a valid move was performed such as placing a flag or unveiling a square within the defined grid
    MOVE_INVALID, // the player tried to access a square out of bounds, tried to reveal an already revealed tile or one with a flag on it
    MOVE_HIT_MINE, // the move was valid but hit a mine
    MOVE_GAME_OVER // the game is already over and not been reset either win or loss

}MoveResult;


typedef enum{
    VIEW_0 = 0, VIEW_1, VIEW_2, VIEW_3, VIEW_4, VIEW_5, VIEW_6, VIEW_7, VIEW_8, //view representing the number of mines nearby
    VIEW_HIDDEN, // view representing a tile yet to be revealed
    VIEW_FLAG, // the tile has had a flag placed on it
    VIEW_MINE, // show the tile as a mine once the game has been lost
    VIEW_MISPLACED_FLAG, // show a flag that was on a safe cell when the game has been lost
}TileView;

typedef struct{
    GameState state;
    MoveResult last_move;
    int flags_used;
    int mines_left;
    int tiles_revealed;
    int safe_tiles_left;
    int moves_used;
    TileView tiles[GAME_SIZE_Y][GAME_SIZE_X]; 
}GameOverview;

/*Game Generation*/

void reset_field();

/*Game Actions*/

MoveResult reveal_tile(int x, int y);
MoveResult toggle_flag(int x, int y);


/*Game Checks*/

GameState get_game_state();
TileView get_tile(int x, int y);
GameOverview get_game_overview();


#endif