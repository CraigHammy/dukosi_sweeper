#include "minesweeper.h"
#include <stdio.h>
#include <stdlib.h>

static int checks = 0;
static int failures = 0;
static int failed_tests = 0;

static bool current_failed = false;

static int test_number = 0;
static int check_number = 0;

/* Test helper methods*/

static void check(bool condition, int line_number)
{

    checks++;
    check_number++;

    if (!condition)
    {
        failures++;
        current_failed = true;
        printf("FAIL: Test %d, Check %d, Line %d\n", test_number, check_number, line_number);
    }
}

static void check_equal(int actual_value, int expected_value, int line_number)
{

    checks++;
    check_number++;

    if (actual_value != expected_value)
    {
        failures++;
        current_failed = true;
        printf("FAIL: Equality Test %d, Check %d, Line %d, Got %d, Expected %d\n", test_number, check_number, line_number, actual_value, expected_value);
    }
}

static void begin_test()
{
    test_number++;
    check_number = 0;
    current_failed = false;
}

static void end_test()
{

    if (current_failed)
    {
        failed_tests++;
        printf("Failed Test %d\n", test_number);
    }
    else
    {
        printf("Passed Test %d\n", test_number);
    }
}

// Marks a mine in SOLUTION
static const int MINE = -1;

static const int SOLUTION[GAME_SIZE_Y][GAME_SIZE_X] = {
    {1, 1, 1, 0, 1, 1, 1, 0},
    {2, -1, 2, 0, 2, -1, 3, 1},
    {2, -1, 2, 0, 2, -1, -1, 1},
    {1, 1, 1, 0, 1, 2, 2, 1},
    {0, 0, 0, 0, 1, 1, 1, 0},
    {1, 1, 2, 1, 3, -1, 3, 1},
    {1, -1, 2, -1, 3, -1, -1, 1},
    {1, 1, 2, 1, 2, 2, 2, 1},
};

static bool is_mine(int x, int y)
{
    return SOLUTION[y][x] == MINE;
}

static int get_number(int x, int y)
{
    return SOLUTION[y][x];
}

// Reveal every safe tile, in order, to win the game
static void reveal_all_safe_tiles(void)
{
    for (int y = 0; y < GAME_SIZE_Y; y++)
        for (int x = 0; x < GAME_SIZE_X; x++)
            if (!is_mine(x, y))
                reveal_tile(x, y);
}

// we keep a list of different mines and safe squares to test with. If we ever change the game field we can modify them here instead of in the tests
static const int MINE_X = 5, MINE_Y = 1;         // a mine
static const int MINE2_X = 1, MINE2_Y = 1;       // another mine
static const int FAR_MINE_X = 6, FAR_MINE_Y = 6; // a mine elsewhere
static const int SAFE_X = 0, SAFE_Y = 1;         // safe, shows 2
static const int SAFE2_X = 2, SAFE2_Y = 1;       // another safe tile
static const int THREE_X = 6, THREE_Y = 1;       // safe, shows 3
static const int ZERO_X = 3, ZERO_Y = 0;         // safe, shows 0
static const int FAR_SAFE_X = 0, FAR_SAFE_Y = 4; // safe, far away

/*Test field/ board resets*/
static void test_field_reset_fresh_game(){

}

static void test_field_reset_after_game_start(){

}

static void test_field_reset_zeros_counts(){

} 


/*Test positions of mines and safe positions*/
static void test_mine_positions(){

}

static void test_safe_positions(){

}

/*Test revealing of tiles*/

static void test_safe_tile_reveal(){

}

static void test_no_flood_fill(){

}

static void test_safe_tile_double_reveal(){

}

static void test_flagged_tile_reveal(){

}

static void test_mine_lose_reveal(){

}

/*Test flag behavour*/

static void test_flag_toggle(){

}

static void test_flag_hides_tile(){

}

static void test_flag_stops_reveal(){

}

/*Test gameplay winning and losing*/

static void test_loss_reveals_board(){

}

static void test_win_by_completion(){

}

static void test_win_with_flags(){

}

static void test_lockout_after_game_loss(){

}

static void test_lockout_after_game_win(){

}

/*Test out of bounds input */

static void test_off_board_input(){

}


int main(){

    printf("Begin Tests");

}





