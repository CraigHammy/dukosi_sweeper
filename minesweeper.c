#include "minesweeper.h"
#include <stdio.h>

static TileState board[GAME_SIZE_Y][GAME_SIZE_X];

static GameState current_game_state;
static MoveResult last_move_result;

static flags_used;
static tiles_revealed;
static moves; 

/*Helper Methods*/

static bool check_value_pos(int x, int y){

    return x >= 0 && x < GAME_SIZE_X && y >= 0 && y < GAME_SIZE_Y;
}

static GameState turn_over(MoveResult r , bool change_made){

    last_move_result = r;
    if (change_made){
        moves ++;
    }

    return 0;
}

static void check_win_condition(void){

    // to win the game the game must be active or the number of reveaed tiles should the saem as the safe cells
    if (current_game_state != GAME_ACTIVE || tiles_revealed != SAFE_CELLS) return;
    
    current_game_state = GAME_WON;

    for(int i = 0; i < NUMBER_MINES; i++){

        int x_pos = mine_position_x[i];
        int y_pos = mine_position_y[i];

        board[y_pos][x_pos].flagged = true;
    }

    flags_used = NUMBER_MINES;
}   


/*Game Generation*/

void create_field(){

    for(int i = 0; i < NUMBER_MINES; i++){

        int x_pos = mine_position_x[i];
        int y_pos = mine_position_y[i];

        board[y_pos][x_pos].mine = true;
        
        for (int dy = -1; dy<= 1; dy++){

            for (int dx = -1; dx<= 1; dx++){

                if (check_value_pos(x_pos+dx, y_pos+dy)){
                    board[y_pos+dy][x_pos+dx].adjacent_mines +=1;
                }

            }

        }

    }

}

void reset_field(){

    for (int y = 0; y < GAME_SIZE_Y; y++){

        for (int x = 0; x< GAME_SIZE_X; x++){
            board[y][x].mine = false;
            board[y][x].adjacent_mines = 0;
            board[y][x].revealed = false;
            board[y][x].flagged = 0;

        }

    }

    current_game_state = GAME_ACTIVE;

    flags_used = 0;
    tiles_revealed = 0;
    moves = 0;

}


/*Game Actions*/

MoveResult reveal_tile(int x, int y){


    if (current_game_state != GAME_ACTIVE) return turn_over(MOVE_GAME_OVER, 0);
    // if the position is not valid or is already flagged or revealed return an invalid state
    // these checks are done sequentially so performing the valid pos check first
    if(!check_value_pos(x,y) || board[y][x].flagged || board[y][x].revealed) return turn_over(MOVE_INVALID, 0);


    // if the player has hit a mine return the game lost state
    if (board[y][x].mine){
        current_game_state = GAME_LOST;
        return turn_over(MOVE_HIT_MINE, 1);;
    } else{

        // reveal the tile and increment the reveal counter
        board[y][x].revealed = true;
        tiles_revealed ++;

        // check if this move have allowed us to reach the win condition
        check_win_condition();

        // 
        return turn_over(MOVE_VALID, 1);
    } 
    
}

MoveResult toggle_flag(int x , int y){

    if (current_game_state != GAME_ACTIVE) return turn_over(MOVE_GAME_OVER, 0);

    // check for a valid position and if the tile has already been revealed
    if(!check_value_pos(x,y) || board[y][x].revealed) return turn_over(MOVE_INVALID, 0);

    // invert the flag state
    board[y][x].flagged = !board[y][x].flagged;

    if (board[y][x].flagged){
        flags_used +=1;
    }else{
        flags_used -=1;
    }

    return turn_over(MOVE_VALID, 1);

}


GameState get_game_state(){
    return current_game_state; 
}

