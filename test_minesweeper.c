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
static const int FAR_SAFE_X = 0, FAR_SAFE_Y = 4; // safe, far away

/*Test field/ board resets*/

// Check that the game representation is as expected after reseting the game.
static void test_field_reset_fresh_game()
{

    reset_field();
    GameOverview o = get_game_overview();

    check_equal(o.state, GAME_ACTIVE, __LINE__);
    check_equal(o.last_move, MOVE_VALID, __LINE__);
    check_equal(o.flags_used, 0, __LINE__);
    check_equal(o.mines_left, NUMBER_MINES, __LINE__);
    check_equal(o.tiles_revealed, 0, __LINE__);
    check_equal(o.safe_tiles_left, SAFE_CELLS, __LINE__);
    check_equal(o.moves_used, 0, __LINE__);

    for (int y = 0; y < GAME_SIZE_Y; y++)
        for (int x = 0; x < GAME_SIZE_X; x++)
            check_equal(o.tiles[y][x], VIEW_HIDDEN, __LINE__);
}

// Check that the game representation is as expected after playing the game for a bit and resetting it.
static void test_field_reset_after_game_start()
{
    reset_field();
    reveal_tile(SAFE_X, SAFE_Y);
    toggle_flag(MINE2_X, MINE2_Y);
    reveal_tile(MINE_X, MINE_Y);
    reset_field();

    GameOverview o = get_game_overview();
    check_equal(o.state, GAME_ACTIVE, __LINE__);
    check_equal(o.last_move, MOVE_VALID, __LINE__);
    check_equal(o.flags_used, 0, __LINE__);
    check_equal(o.tiles_revealed, 0, __LINE__);
    check_equal(o.moves_used, 0, __LINE__);
    check_equal(o.tiles[SAFE_Y][SAFE_X], VIEW_HIDDEN, __LINE__);
    check_equal(o.tiles[MINE2_Y][MINE2_X], VIEW_HIDDEN, __LINE__);
    check_equal(o.tiles[MINE_Y][MINE_X], VIEW_HIDDEN, __LINE__);
}

// Check that reseting the field multiple times does not result in a compounding increase in the number of nearby mines.
static void test_field_reset_zeros_counts()
{

    reset_field();
    reset_field();

    check_equal(reveal_tile(THREE_X, THREE_Y), MOVE_VALID, __LINE__);
    check_equal(get_tile(THREE_X, THREE_Y), VIEW_3, __LINE__);
    check_equal(reveal_tile(MINE_X, MINE_Y), MOVE_HIT_MINE, __LINE__);
}

/*Test positions of mines and safe positions*/

// Check that it is possible to hit each mine. 
static void test_mine_positions()
{

    for (int i = 0; i < NUMBER_MINES; i++)
    {
        reset_field();
        check(is_mine(mine_position_x[i], mine_position_y[i]), __LINE__);
        check_equal(reveal_tile(mine_position_x[i], mine_position_y[i]), MOVE_HIT_MINE, __LINE__);
        check_equal(get_game_state(), GAME_LOST, __LINE__);

        GameOverview o = get_game_overview();
        int shown = 0;
        for (int y = 0; y < GAME_SIZE_Y; y++)
        {
            for (int x = 0; x < GAME_SIZE_X; x++)
            {
                if (o.tiles[y][x] == VIEW_MINE)
                {
                    shown++;
                    check(is_mine(x, y), __LINE__);
                }
            }
        }
        check_equal(shown, NUMBER_MINES, __LINE__);
    }
}

// test every other position and see that it is safe.
static void test_safe_positions()
{

    for (int y = 0; y < GAME_SIZE_Y; y++)
    {
        for (int x = 0; x < GAME_SIZE_X; x++)
        {
            if (is_mine(x, y))
                continue;
            reset_field();
            check_equal(reveal_tile(x, y), MOVE_VALID, __LINE__);
            check_equal(get_tile(x, y), get_number(x, y), __LINE__);
            check_equal(get_game_state(), GAME_ACTIVE, __LINE__);
        }
    }
}

/*Test revealing of tiles*/

// Check that revealing a safe tile works and the game overview is updated.
static void test_safe_tile_reveal()
{

    reset_field();
    check_equal(reveal_tile(SAFE_X, SAFE_Y), MOVE_VALID, __LINE__);

    GameOverview o = get_game_overview();
    check_equal(o.tiles[SAFE_Y][SAFE_X], VIEW_2, __LINE__);
    check_equal(o.last_move, MOVE_VALID, __LINE__);
    check_equal(o.tiles_revealed, 1, __LINE__);
    check_equal(o.safe_tiles_left, SAFE_CELLS - 1, __LINE__);
    check_equal(o.moves_used, 1, __LINE__);
}

// Check that after revealing a tile we cannot reveal it again.
static void test_safe_tile_double_reveal()
{

    reset_field();
    reveal_tile(SAFE_X, SAFE_Y);
    check_equal(reveal_tile(SAFE_X, SAFE_Y), MOVE_INVALID, __LINE__);

    GameOverview o = get_game_overview();
    check_equal(o.last_move, MOVE_INVALID, __LINE__);
    check_equal(o.tiles_revealed, 1, __LINE__);
    check_equal(o.moves_used, 1, __LINE__);
}

// Check that it is not possible to reveal a tile with a flag on it.
static void test_flagged_tile_reveal()
{

    reset_field();
    toggle_flag(SAFE_X, SAFE_Y);
    check_equal(reveal_tile(SAFE_X, SAFE_Y), MOVE_INVALID, __LINE__);

    GameOverview o = get_game_overview();
    check_equal(o.tiles[SAFE_Y][SAFE_X], VIEW_FLAG, __LINE__);
    check_equal(o.tiles_revealed, 0, __LINE__);
    check_equal(o.moves_used, 1, __LINE__); // only the flag counted
}

// Check that all mines are revealed if the game is lost.
static void test_mine_lose_reveal()
{

    reset_field();
    check_equal(reveal_tile(MINE_X, MINE_Y), MOVE_HIT_MINE, __LINE__);

    GameOverview o = get_game_overview();
    check_equal(o.state, GAME_LOST, __LINE__);
    check_equal(o.last_move, MOVE_HIT_MINE, __LINE__);
    check_equal(o.moves_used, 1, __LINE__);
    check_equal(o.tiles[MINE_Y][MINE_X], VIEW_MINE, __LINE__);
}

/*Test flag behavour*/

// Check that the flag toggle logic works by playing a flag and removing it.
static void test_flag_toggle()
{

    reset_field();
    check_equal(toggle_flag(MINE_X, MINE_Y), MOVE_VALID, __LINE__);
    GameOverview o = get_game_overview();
    check_equal(o.tiles[MINE_Y][MINE_X], VIEW_FLAG, __LINE__);
    check_equal(o.flags_used, 1, __LINE__);
    check_equal(o.mines_left, NUMBER_MINES - 1, __LINE__);
    check_equal(o.moves_used, 1, __LINE__);

    check_equal(toggle_flag(MINE_X, MINE_Y), MOVE_VALID, __LINE__);
    o = get_game_overview();
    check_equal(o.tiles[MINE_Y][MINE_X], VIEW_HIDDEN, __LINE__);
    check_equal(o.flags_used, 0, __LINE__);
    check_equal(o.mines_left, NUMBER_MINES, __LINE__);
    check_equal(o.moves_used, 2, __LINE__);

    reveal_tile(SAFE_X, SAFE_Y);
    check_equal(toggle_flag(SAFE_X, SAFE_Y), MOVE_INVALID, __LINE__);
    check_equal(get_tile(SAFE_X, SAFE_Y), VIEW_2, __LINE__);
    check_equal(get_game_overview().flags_used, 0, __LINE__);
}

// Check that placing a flag does not reveal the "hidden" state of the tile and shows as a flag.
static void test_flag_hides_tile()
{

    reset_field();
    toggle_flag(SAFE_X, SAFE_Y);
    toggle_flag(MINE_X, MINE_Y);
    check_equal(get_tile(SAFE_X, SAFE_Y), VIEW_FLAG, __LINE__);
    check_equal(get_tile(MINE_X, MINE_Y), VIEW_FLAG, __LINE__);
}

// Check that one a flag is placed that the tile cannot be revealed.
static void test_flag_stops_reveal()
{

    reset_field();
    toggle_flag(MINE_X, MINE_Y);
    check_equal(reveal_tile(MINE_X, MINE_Y), MOVE_INVALID, __LINE__);
    check_equal(get_game_state(), GAME_ACTIVE, __LINE__);
    check_equal(get_tile(MINE_X, MINE_Y), VIEW_FLAG, __LINE__);

    toggle_flag(MINE_X, MINE_Y); // remove the flag
    check_equal(reveal_tile(MINE_X, MINE_Y), MOVE_HIT_MINE, __LINE__);
}

/*Test gameplay winning and losing*/

// Check that information is reveal to the player once losing.
static void test_loss_reveals_board()
{

    reset_field();
    toggle_flag(MINE2_X, MINE2_Y); // right flag
    toggle_flag(SAFE2_X, SAFE2_Y); // wrong flag
    reveal_tile(MINE_X, MINE_Y);   // lose

    check_equal(get_tile(MINE2_X, MINE2_Y), VIEW_FLAG, __LINE__);
    check_equal(get_tile(SAFE2_X, SAFE2_Y), VIEW_MISPLACED_FLAG, __LINE__);
    check_equal(get_tile(MINE_X, MINE_Y), VIEW_MINE, __LINE__);
    check_equal(get_tile(FAR_MINE_X, FAR_MINE_Y), VIEW_MINE, __LINE__);
    check_equal(get_tile(FAR_SAFE_X, FAR_SAFE_Y), VIEW_HIDDEN, __LINE__);
}


// Check that if we play through the game and win we reach the win condition logic
static void test_win_by_completion()
{

    reset_field();
    MoveResult last = MOVE_INVALID;

    for (int y = 0; y < GAME_SIZE_Y; y++)
    {
        for (int x = 0; x < GAME_SIZE_X; x++)
        {
            if (!is_mine(x, y))
            {
                check_equal(get_game_state(), GAME_ACTIVE, __LINE__); // not won early
                last = reveal_tile(x, y);
            }
        }
    }

    check_equal(last, MOVE_VALID, __LINE__);
    GameOverview o = get_game_overview();
    check_equal(o.state, GAME_WON, __LINE__);
    check_equal(o.tiles_revealed, SAFE_CELLS, __LINE__);
    check_equal(o.safe_tiles_left, 0, __LINE__);
    check_equal(o.flags_used, NUMBER_MINES, __LINE__); // mines auto-flagged
    check_equal(o.mines_left, 0, __LINE__);
    check_equal(o.moves_used, SAFE_CELLS, __LINE__);

    for (int y = 0; y < GAME_SIZE_Y; y++)
    {
        for (int x = 0; x < GAME_SIZE_X; x++)
        {

            // after a win every mine shows a flag and every safe tile its number
            if (is_mine(x, y))
            {
                check_equal(o.tiles[y][x], VIEW_FLAG, __LINE__);
            }
            else
            {
                check_equal(o.tiles[y][x], get_number(x, y), __LINE__);
            }
        }
    }
}

// Check that if we are able to flag all of the mines and reveal the safe tiles we reach the win condition logic.
static void test_win_with_flags()
{

    reset_field();
    for (int i = 0; i < NUMBER_MINES; i++)
        toggle_flag(mine_position_x[i], mine_position_y[i]);
    reveal_all_safe_tiles();

    GameOverview o = get_game_overview();
    check_equal(o.state, GAME_WON, __LINE__);
    check_equal(o.flags_used, NUMBER_MINES, __LINE__);
    check_equal(o.mines_left, 0, __LINE__);
}

// Check that after losing the game we cannot take another game action.
static void test_lockout_after_game_loss()
{

    reset_field();
    reveal_tile(MINE_X, MINE_Y); // lose
    GameOverview before = get_game_overview();

    check_equal(reveal_tile(SAFE_X, SAFE_Y), MOVE_GAME_OVER, __LINE__);
    check_equal(toggle_flag(SAFE_X, SAFE_Y), MOVE_GAME_OVER, __LINE__);
    check_equal(reveal_tile(99, 99), MOVE_GAME_OVER, __LINE__); // game over beats invalid

    GameOverview after = get_game_overview();
    check_equal(after.last_move, MOVE_GAME_OVER, __LINE__);
    check_equal(after.state, GAME_LOST, __LINE__);
    check_equal(after.tiles_revealed, before.tiles_revealed, __LINE__);
    check_equal(after.moves_used, before.moves_used, __LINE__);
    check_equal(get_tile(SAFE_X, SAFE_Y), VIEW_HIDDEN, __LINE__);
}

// Check that after winning we cannot take another game action.
static void test_lockout_after_game_win()
{

    reset_field();
    reveal_all_safe_tiles();
    GameOverview before = get_game_overview();

    check_equal(reveal_tile(MINE_X, MINE_Y), MOVE_GAME_OVER, __LINE__);
    check_equal(toggle_flag(MINE_X, MINE_Y), MOVE_GAME_OVER, __LINE__);
    check_equal(get_game_state(), GAME_WON, __LINE__);
    check_equal(get_game_overview().moves_used, before.moves_used, __LINE__);
}

/*Test out of bounds input */

// Check that we cannot try to reveal a tile that is outside the game board.
static void test_off_board_input()
{

    reset_field();
    const int bad[5][2] = {{-1, 0}, {0, -1}, {GAME_SIZE_X, 0}, {0, GAME_SIZE_Y}, {99, 99}};

    for (int i = 0; i < 5; i++)
    {
        int x = bad[i][0], y = bad[i][1];
        check_equal(reveal_tile(x, y), MOVE_INVALID, __LINE__);
        check_equal(toggle_flag(x, y), MOVE_INVALID, __LINE__);
        check_equal(get_tile(x, y), VIEW_HIDDEN, __LINE__);
    }

    GameOverview o = get_game_overview();
    check_equal(o.state, GAME_ACTIVE, __LINE__);
    check_equal(o.moves_used, 0, __LINE__);
    check_equal(o.tiles_revealed, 0, __LINE__);
    check_equal(o.flags_used, 0, __LINE__);
}

static void test_deliberate_fail(){
    check_equal(0,1, __LINE__);
    check(true==false, __LINE__);
}

/*Run every test*/

int main(void)
{
	
    printf("Begin Tests");

    begin_test(); // test 1
    test_field_reset_fresh_game();
    end_test();

    begin_test(); // test 2
    test_field_reset_after_game_start();
    end_test();

    begin_test(); // test 3
    test_field_reset_zeros_counts();
    end_test();

    begin_test(); // test 4
    test_mine_positions();
    end_test();

    begin_test(); // test 5
    test_safe_positions();
    end_test();

    begin_test(); // test 6
    test_safe_tile_reveal();
    end_test();

    begin_test(); // test 7
    test_safe_tile_double_reveal();
    end_test();

    begin_test(); // test 8
    test_flagged_tile_reveal();
    end_test();

    begin_test(); // test 9
    test_mine_lose_reveal();
    end_test();

    begin_test(); // test 10
    test_flag_toggle();
    end_test();

    begin_test(); // test 11
    test_flag_hides_tile();
    end_test();

    begin_test(); // test 12
    test_flag_stops_reveal();
    end_test();

    begin_test(); // test 13
    test_loss_reveals_board();
    end_test();

    begin_test(); // test 14
    test_win_by_completion();
    end_test();

    begin_test(); // test 15
    test_win_with_flags();
    end_test();

    begin_test(); // test 16
    test_lockout_after_game_loss();
    end_test();

    begin_test(); // test 17
    test_lockout_after_game_win();
    end_test();

    begin_test(); // test 18
    test_off_board_input();
    end_test();

    begin_test(); // test 19
    test_off_board_input();
    end_test();

    begin_test(); // test 19
    test_deliberate_fail();
    end_test();


    printf("\n%d/%d tests passed, %d/%d checks failed\n", test_number - failed_tests, test_number, failures, checks);
    // return 1 if anything failed 
    if (failed_tests > 0)
    {
        return 1;
    }
    return 0;
}
