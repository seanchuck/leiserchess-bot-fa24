#pragma once

#include "coords.h"
#include <stdio.h>


// The board is centered in a ARR_WIDTH x ARR_WIDTH array, with the
// (ample) excess height and width being used for sentinels.
#define ARR_WIDTH 8
#define ARR_SIZE (ARR_WIDTH * ARR_WIDTH)

// Board is BOARD_WIDTH x BOARD_WIDTH
#define BOARD_WIDTH 8
#define FIL_ORIGIN ((ARR_WIDTH - BOARD_WIDTH) / 2)
#define RNK_ORIGIN ((ARR_WIDTH - BOARD_WIDTH) / 2)

// -----------------------------------------------------------------------------
// Pieces
// -----------------------------------------------------------------------------

#define MAX_PAWNS (BOARD_WIDTH * BOARD_WIDTH)  // maximum number of Pawns total
#define MAX_MONARCHS 1  // maximum number of Monarchs per color

#define PIECE_INDEX_BITS 6  // Bitwidth of index returned by piece_index()

typedef enum { EMPTY, PAWN, MONARCH, INVALID } ptype_t;
typedef enum { WHITE = 0, BLACK = 1 } color_t;

typedef struct {
  color_t color;
  ptype_t typ;
  union {
    ordinal_dir_t pawn_ori;
    cardinal_dir_t monarch_ori;
  };
} piece_t;

#define NULL_PIECE ((piece_t){0})

// Board representation is square-centric with sentinels.
//
// https://www.chessprogramming.org/Board_Representation
// https://www.chessprogramming.org/Mailbox
// https://www.chessprogramming.org/10x12_Board

// // Original board rep
// typedef struct {
//   piece_t pieces[ARR_SIZE];
//   color_t color_to_move;
//   uint64_t zob_key;
// } board_t;

typedef struct {
  square_t sq;
  cardinal_dir_t dir;
} monarch_t;

// currently optimizing for function speed
typedef struct {
  // Original board rep
  color_t color_to_move;
  uint64_t zob_key;

  // Board rep augmentation, in column-major order
  // In line with chess board convention:
  //  LSB is (0, 0), which is bottom left corner
  //  MSB is (7, 7), which is top left corner
  uint64_t white_pawns;  // locations of white (tangerine) pieces on the gameboard
  monarch_t white_monarch;
  uint64_t black_pawns;  // locations of black (lavender) pieces on the gameboard
  monarch_t black_monarch;
  uint64_t north;   // 1 for north
  uint64_t east;    // 1 for east

  // 2 bits for orientation (00 = NE, 01 = SE, 10 = SW, 11 = NW); 6 bits for
  // position

} board_t;

typedef struct {
  square_t sq;
  cardinal_dir_t beam_dir;
  bool is_hit;
} laser_t;

board_t init_board();

int file_from_board_index(int index);
int rank_from_board_index(int index);
int get_board_index(int file, int rank);

void toggle_color_to_move(board_t* board);
void check_board_zob(const board_t* board);
square_t get_monarch(const board_t* board, color_t c);

void equivalent(const board_t* board);

void set_val_in_bitmap(uint64_t *bitmap, square_t sq, char val);
int get_val_in_bitmap(uint64_t bitmap, square_t sq);

inline __attribute__((always_inline)) piece_t get_piece_at(const board_t* board, square_t sq) {
  if (!square_in_bounds(sq))
    return (piece_t){.typ=INVALID};

  uint64_t pawns = board->black_pawns | board->white_pawns;
  int is_pawn = get_val_in_bitmap(pawns, sq);
  
  int is_black_monarch = square_eq(sq, board->black_monarch.sq);
  int is_white_monarch = square_eq(sq, board->white_monarch.sq);

  if (!is_pawn && !is_black_monarch && !is_white_monarch) {
    return (piece_t){.typ=EMPTY};
  }
  
  if (is_pawn) {
    color_t color = get_val_in_bitmap(board->black_pawns, sq); // 1 == BLACK
    ordinal_dir_t ori = {.file_component = {.is_north = get_val_in_bitmap(board->north, sq)}, .rank_component = {.is_east = get_val_in_bitmap(board->east, sq)}};
    return (piece_t){.color = color, .typ = PAWN, .pawn_ori = ori};
  } else {
    color_t color = is_black_monarch;
    cardinal_dir_t ori = (square_eq(sq, board->black_monarch.sq)) ? board->black_monarch.dir : board->white_monarch.dir;
    return (piece_t){.color = color, .typ = MONARCH, .monarch_ori = ori};
  }
}
void set_piece_at(board_t* board, square_t sq, piece_t piece);

void rotate_piece(piece_t* p, rot_t rot);

laser_t get_laser_origin(const board_t* board, color_t c);
void step_laser(const board_t* board, laser_t* laser);
void super_step_laser(const board_t* board, laser_t* laser);

const char* color_to_str(color_t c);
color_t opp_color(color_t c);
uint64_t recompute_zob(const board_t* board);
void print_board(const board_t* board_ptr);