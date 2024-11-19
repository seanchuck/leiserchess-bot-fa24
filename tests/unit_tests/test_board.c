#include "../../player/board.h"
#include "../../player/fen.h"
#include "../../player/zob.h"
#include "../../player/options.h"
#include <assert.h>
#include <stdio.h>

uint64_t INITIAL_ZOB_KEY = 13394636874197526523UL;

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

// Tests that the zobrist hashing is initialized correctly
void test_zobrist() {
    position_t p;
    fen_to_pos(&p, STARTPOS_FEN);
    board_t board = p.board;
    uint64_t zob_key = board.zob_key;
    assert(zob_key == INITIAL_ZOB_KEY);
}   

// Tests rotating a piece
void test_rotate_piece() {
    piece_t piece = (piece_t){.color = WHITE, .typ = MONARCH, .monarch_ori = (cardinal_dir_t){.is_file_dir = true, .file_dir = {true}}};
    rotate_piece(&piece, UTURN);
    assert(piece.monarch_ori.is_file_dir == true);
    assert(piece.monarch_ori.file_dir.is_north == false);
}

int main(void) {
    RESET_RNG = 1;
    init_zob();

    test_get_board();
    test_get_empty();
    test_get_monarch();
    test_get_pawn();
    test_set_piece();
    test_toggle_color();
    test_zobrist();
    test_rotate_piece();
}