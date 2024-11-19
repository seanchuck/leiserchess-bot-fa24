#include "../../player/board.h"
#include <assert.h>
#include <stdio.h>


// Tests that board is created with no errors
void test_get_board() {
    board_t board = init_board();
    assert(&board);
}

// Tests getting empty square at defined areas
void test_get_empty() {
    int row = 7;
    int col = 7;
    square_t square = (square_t){.val = row * 8 + col};
    board_t board = init_board();
    piece_t piece = get_piece_at(&board, square);
    assert(piece.typ == EMPTY);
}

// Tests getting monarch square at defined areas
void test_get_monarch() {
    int row = 0;
    int col = 1;
    square_t square = (square_t){.val = row * 8 + col};
    board_t board = init_board();
    piece_t piece = get_piece_at(&board, square);
    assert(piece.typ == MONARCH && piece.color == WHITE);
}
// Tests getting pawn square at defined areas
void test_get_pawn() {
    int row = 4;
    int col = 2;
    square_t square = (square_t){.val = row * 8 + col};
    board_t board = init_board();
    piece_t piece = get_piece_at(&board, square);
    assert(piece.typ == MONARCH && piece.color == BLACK);
}

// Tests setting pawn at defined areas
void test_set_piece() {
    int row = 4;
    int col = 2;
    square_t square = (square_t){.val = row * 8 + col};
    board_t board = init_board();
    set_piece_at(&board, square, (piece_t){.color = BLACK, .typ = PAWN, .pawn_ori = (ordinal_dir_t){.file_component = {true}, .rank_component = {true}}});
    piece_t piece = get_piece_at(&board, square);
    assert(piece.typ == PAWN && piece.color == BLACK);
}

// Tests toggling color to move
void test_toggle_color() {
    board_t board = init_board();
    color_t color = board.color_to_move;
    toggle_color_to_move(&board);
    assert(board.color_to_move != color);
}




int main(void) {
    board_t board = init_board();
    int row = 4;
    int col = 2;
    square_t square = (square_t){.val = row * 8 + col};
    uint64_t zob_initial = board.zob_key;
    // make a move on the board
    set_piece_at(&board, square, (piece_t){.color = MONARCH, .typ = EMPTY});
    uint64_t zob_final = recompute_zob(&board);
    printf("%lu\n", zob_initial);
    printf("%lu\n", zob_final);
    return 0;
}