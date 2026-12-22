#include "minesweeper.h"
#include <stdio.h>


/*Helper Methods*/

static bool check_value_pos(int x, int y){

    return x >= 0 && x < GAME_SIZE_X && y >= 0 && y < GAME_SIZE_Y;
}



/*Game State*/

void create_field(){

    for(int i = 0; i < NUMBER_MINES; i++){

        int x_pos = mine_position_x[i];
        int y_pos = mine_position_y[i];
        
        game_state[y_pos][x_pos].mine = 1;

    }

}

void destroy_field(){

}


void reset_field(){

}


/*Game Actions*/


MoveResult reveal_tile(int x, int y){

}

MoveResult toggle_flag(int x , int y){


}