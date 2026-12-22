#include "minesweeper.h"

static TileState board[GAME_SIZE_Y][GAME_SIZE_X];

static GameState current_game_state;
static MoveResult last_move_result;

static int flags_used;
static int tiles_revealed;
static int moves; 

/*Helper Methods*/

// Check if the input position is valid and within the range of the game board
static bool check_valid_pos(int x, int y){

    return x >= 0 && x < GAME_SIZE_X && y >= 0 && y < GAME_SIZE_Y;
}

// Cleanup and updates at the end of the players turn
static MoveResult turn_over(MoveResult r , bool change_made){

    last_move_result = r;
    if (change_made){
        moves ++;
    }

    return r;
}

// Check if the player has won the game or not.
static void check_win_condition(void){

    // To win, the game must be active and the number of revealed tiles must equal SAFE_CELLS
    if (current_game_state != GAME_ACTIVE || tiles_revealed != SAFE_CELLS) return;
    
    current_game_state = GAME_WON;

    // Place flags on all the mines if the player has won
    for(int i = 0; i < NUMBER_MINES; i++){

        int x_pos = mine_position_x[i];
        int y_pos = mine_position_y[i];

        board[y_pos][x_pos].flagged = true;
    }

    flags_used = NUMBER_MINES;
}   

// Obfuscate the board so the player only knows the public state and not any of the hidden views.
static TileView get_player_view(int x, int y){

    if (board[y][x].revealed){
        return (TileView)board[y][x].adjacent_mines;
    
        
    } else if(current_game_state == GAME_LOST){
        // if the player has lost the game we now reveal all info to the player

        if (board[y][x].mine && board[y][x].flagged){
            return VIEW_FLAG;
        }else if (board[y][x].mine){
            return VIEW_MINE;
        }else if(board[y][x].flagged ){
            return VIEW_MISPLACED_FLAG;
        } else{
            return VIEW_HIDDEN;
        }
    }

    // if the game is still active and the tile has not been revealed we should only show a placed flag or the hidden state
    if(board[y][x].flagged){
        return VIEW_FLAG;
    } else{
        return VIEW_HIDDEN;
    }
}

/*Game Generation*/

// Place the mines into the game board and update the tiles around its count
static void create_field(){

    // iteratre through the number of mines and set mine flag
    for(int i = 0; i < NUMBER_MINES; i++){

        int x_pos = mine_position_x[i];
        int y_pos = mine_position_y[i];

        board[y_pos][x_pos].mine = true;
        

        // update the local region to show a mine is present nearby
        for (int dy = -1; dy<= 1; dy++){

            for (int dx = -1; dx<= 1; dx++){

                if (check_valid_pos(x_pos+dx, y_pos+dy)){
                    board[y_pos+dy][x_pos+dx].adjacent_mines +=1;
                }

            }

        }

    }

}

// Reset the game board ready for the next match
void reset_field(){

    // clear every tile back to its default state
    for (int y = 0; y < GAME_SIZE_Y; y++){

        for (int x = 0; x< GAME_SIZE_X; x++){
            board[y][x].mine = false;
            board[y][x].adjacent_mines = 0;
            board[y][x].revealed = false;
            board[y][x].flagged = 0;

        }

    }

    // clear the overall game state as well
    current_game_state = GAME_ACTIVE;
    last_move_result = MOVE_VALID;
    flags_used = 0;
    tiles_revealed = 0;
    moves = 0;

    // creat the field by placing and updating tile numbers
    create_field();
}


/*Game Actions*/

// Reveal the user requested tile
MoveResult reveal_tile(int x, int y){


    if (current_game_state != GAME_ACTIVE) return turn_over(MOVE_GAME_OVER, 0);

    // if the position is not valid or is already flagged or revealed return an invalid state
    // these checks are done sequentially so performing the valid pos check first
    if(!check_valid_pos(x,y) || board[y][x].flagged || board[y][x].revealed) return turn_over(MOVE_INVALID, 0);


    // if the player has hit a mine return the game lost state
    if (board[y][x].mine){
        current_game_state = GAME_LOST;
        return turn_over(MOVE_HIT_MINE, 1);
    } else{

        // reveal the tile and increment the reveal counter
        board[y][x].revealed = true;
        tiles_revealed ++;

        // check if this move has allowed us to reach the win condition
        check_win_condition();

    
        return turn_over(MOVE_VALID, 1);
    } 
    
}


// Allow the player to place a flag into the board
MoveResult toggle_flag(int x , int y){

    if (current_game_state != GAME_ACTIVE) return turn_over(MOVE_GAME_OVER, 0);

    // check for a valid position and if the tile has already been revealed
    if(!check_valid_pos(x,y) || board[y][x].revealed) return turn_over(MOVE_INVALID, 0);

    // invert the flag state
    board[y][x].flagged = !board[y][x].flagged;

    if (board[y][x].flagged){
        flags_used +=1;
    }else{
        flags_used -=1;
    }

    return turn_over(MOVE_VALID, 1);

}

/*Game Checks*/

// Allow for checking the current state of the game, is it active, won or lost
GameState get_game_state(){
    return current_game_state; 
}

// Get a obfuscated view of the tile the player requested
TileView get_tile(int x, int y){

    if (check_valid_pos(x,y)){
        return get_player_view(x,y);
    }else{
        return VIEW_HIDDEN;
    }
}

// Get a complete overview of the current game
GameOverview get_game_overview(){
    GameOverview game_overview;

    game_overview.state = current_game_state;
    game_overview.last_move = last_move_result;
    game_overview.flags_used = flags_used;
    game_overview.mines_left = NUMBER_MINES - flags_used;
    game_overview.tiles_revealed = tiles_revealed;
    game_overview.safe_tiles_left = SAFE_CELLS - tiles_revealed;
    game_overview.moves_used = moves;

    for (int y = 0; y < GAME_SIZE_Y; y++){

        for (int x = 0; x< GAME_SIZE_X; x++){
            game_overview.tiles[y][x] = get_player_view(x,y);
        }

    }

    return game_overview;

}

