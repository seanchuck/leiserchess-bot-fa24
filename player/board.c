#include "board.h"

#include "tbassert.h"
#include "util.h"
#include <string.h>
#include "zob.h"

board_t init_board() {
  board_t result = (board_t){
      .color_to_move = WHITE,
      .zob_key = 0,
      .black_pawns = 0,  // locations of tangerine pieces on the gameboard
      .white_pawns = 0,  // locations of lavender pieces on the gameboard
      .north = 0,        // 1 for north
      .east = 0,         // 1 for east

      // 2 bits for orientation (00 = NE, 01 = SE, 10 = SW, 11 = NW); 6 bits for
      // position
      .white_monarch = {.sq = {0}, .dir = {0}},
      .black_monarch = {.sq = {0}, .dir = {0}}
  };

  for (int i = 0; i < ARR_SIZE; i++) {
    result.pieces[i] = NULL_PIECE;
    result.pieces[i].typ = INVALID;
  }
  
  for (coord_t fil = 0; fil < BOARD_WIDTH; fil++) {
    for (coord_t rnk = 0; rnk < BOARD_WIDTH; rnk++) {
      square_t sq = square_of(fil, rnk);
      result.pieces[square_to_index(sq)].typ = EMPTY;
      result.zob_key =
          toggle_piece(result.zob_key, sq, get_piece_at(&result, sq));
    }
  }
  return result;
}

// --- - -- - - -- -- -- --- BITBOARD HELPERS  - - -- -- - -- -- - -- -
// Must be CONSISTENT: (0,0) is BOTTOM LEFT and (7,7) is TOP RIGHT

int file_from_board_index(int index){return index / BOARD_WIDTH;}
int rank_from_board_index(int index){return index % BOARD_WIDTH;}
int get_board_index(int file, int rank) {return file * BOARD_WIDTH + rank;}

// TODO: change square to not be padded
// Gets the value at bit <idx> in <bitmap>
int get_val_in_bitmap(uint64_t bitmap, square_t sq) {
  int file = fil_of(sq);
  int rnk = rnk_of(sq);

  // enables us to index in blocks of 8 bits
  uint8_t* array = (uint8_t*)&bitmap;
  return (array[file] >> rnk) & 1ULL;
}

// Set the value at bit <idx> in <bitmap>
void set_val_in_bitmap(uint64_t *bitmap, square_t sq, char val) {
  int file = fil_of(sq);
  int rnk = rnk_of(sq);

  uint8_t* array = (uint8_t*)bitmap;
  if (val == 0) {
    array[file] &= ~(1ULL << rnk);
  } else {
    array[file] |= (1ULL << rnk);
  }
}


// - -- -- -- - - --- -- -GENERAL BOARD FUNCTIONS -- -- - -- -- -- -- - --

piece_t get_piece_at(const board_t* board, square_t sq) {
  return board->pieces[square_to_index(sq)];
}

bool is_null_piece(const piece_t piece) {
  return !memcmp(&NULL_PIECE, &piece, sizeof(piece_t));
}

// prints an error if the bit and piece reps for the 
// passed in board aren't equivalent
void equivalent(const board_t* board) {
  for (coord_t fil = 0; fil < BOARD_WIDTH; fil++) {
    for (coord_t rnk = 0; rnk < BOARD_WIDTH; rnk++) {
      square_t sq = square_of(fil, rnk);
      piece_t piece = get_piece_at(board, sq);
      if (piece.typ == PAWN) {
        if (!(piece.color == BLACK ? get_val_in_bitmap(board->black_pawns, sq) : get_val_in_bitmap(board->white_pawns, sq)))
          printf("WRONG PAWN POSITION %d %d \n", fil, rnk);
      } else if (piece.typ == MONARCH) {
        if (sq.val != (piece.color == BLACK ? board->black_monarch.sq.val : board->white_monarch.sq.val))
          printf("WRONG MONARCH POSITION %d %d \n", fil, rnk);
      } else if (piece.typ == EMPTY)  {
        // if (sq.val == board->black_monarch.sq.val || sq.val == board->white_monarch.sq.val || get_val_in_bitmap(board->black_pawns, sq) || get_val_in_bitmap(board->white_pawns, sq)) {
          // printf("INVALID EMPTY \n");
        // }
      }
    }
  }
}

void set_piece_at(board_t* board, square_t sq, piece_t piece) {
  // old piece rep
  board->zob_key = toggle_piece(
      toggle_piece(board->zob_key, sq, get_piece_at(board, sq)), sq, piece);
  board->pieces[square_to_index(sq)] = piece;

  uint64_t* board_to_move =
      (piece.color == BLACK) ? &(board->black_pawns) : &(board->white_pawns);
  monarch_t* monarch_to_move =
      (piece.color == BLACK) ? &(board->black_monarch) : &(board->white_monarch);

  // clear both bitboards since we don't know which one a null/empty piece
  // actually corresponds to
  if (is_null_piece(piece) || piece.typ == EMPTY) {
    set_val_in_bitmap(&(board->black_pawns), sq, 0);
    set_val_in_bitmap(&(board->white_pawns), sq, 0);
    if (sq.val == board->black_monarch.sq.val) {
      board->black_monarch.sq = INVALID_SQUARE;
    } else if (sq.val == board->white_monarch.sq.val) {
      board->white_monarch.sq = INVALID_SQUARE;
    }
  }

  if (piece.typ == PAWN) {
    set_val_in_bitmap(board_to_move, sq, 1);
    set_val_in_bitmap(&board->north, sq, (piece.pawn_ori.file_component.is_north) ? 1 : 0);
    set_val_in_bitmap(&board->east, sq, (piece.pawn_ori.rank_component.is_east) ? 1 : 0);
  } else if (piece.typ == MONARCH) {
    (*monarch_to_move).sq = sq;
    (*monarch_to_move).dir = piece.monarch_ori;
  }
  // equivalent(board);
}

void toggle_color_to_move(board_t* board) {
  board->color_to_move = opp_color(board->color_to_move);
  board->zob_key = swap_color_to_move(board->zob_key);
}

uint64_t recompute_zob(const board_t* board) {
  uint64_t recomputed_key = 0;
  for (coord_t fil = 0; fil < BOARD_WIDTH; fil++) {
    for (coord_t rnk = 0; rnk < BOARD_WIDTH; rnk++) {
      square_t sq = square_of(fil, rnk);
      recomputed_key =
          toggle_piece(recomputed_key, sq, get_piece_at(board, sq));
    }
  }
  if (board->color_to_move == BLACK) {
    recomputed_key = swap_color_to_move(recomputed_key);
  }
  return recomputed_key;
}

// check zob key is valid and mark board as used
void check_board_zob(const board_t* board) {
  // checks that zob hash is correct
  tbassert(board->zob_key == recompute_zob(board),
           "board->zob_key: %" PRIu64 ", zob-key: %" PRIu64 "\n",
           board->zob_key, recompute_zob(board));

  // marks this board state (as repr. by zob) as used
  MARK_USED(board);
}

square_t get_monarch(const board_t* board, color_t c) {
  return (c == WHITE) ? board->white_monarch.sq : board->black_monarch.sq;
}

void rotate_piece(board_t* board, piece_t* p, square_t sq, rot_t rot) {
  if (p->typ == PAWN) {
    p->pawn_ori = rotate_ordinal(p->pawn_ori, rot);
    set_val_in_bitmap(&board->north, sq, (p->pawn_ori.file_component.is_north) ? 1 : 0);
    set_val_in_bitmap(&board->east, sq, (p->pawn_ori.rank_component.is_east) ? 1 : 0);
  } else {
    p->monarch_ori = rotate_cardinal(p->monarch_ori, rot);
    if (p->color == WHITE) {
      board->white_monarch.dir = p->monarch_ori;
    } else {
      board->black_monarch.dir = p->monarch_ori;
    }
  }
}

laser_t get_laser_origin(const board_t* board, color_t c) {
  square_t sq = get_monarch(board, c);
  piece_t piece = get_piece_at(board, sq);
  if (piece.typ == EMPTY || piece.typ == INVALID) {
    return (laser_t){.sq = INVALID_SQUARE};
  }
  tbassert(piece.typ == MONARCH, "ptype: %d\n", piece.typ);
  return (laser_t){.sq = sq, .beam_dir = piece.monarch_ori, .is_hit = false};
}

void step_laser(const board_t* board, laser_t* laser) {
  if (laser->is_hit || square_eq(laser->sq, INVALID_SQUARE)) return;

  laser->sq = take_cardinal_step(laser->sq, laser->beam_dir);
  piece_t piece = get_piece_at(board, laser->sq);
  switch (piece.typ) {
    case EMPTY:
      break;
    case PAWN: {
      cardinal_dir_t inverted_beam = rotate_cardinal(laser->beam_dir, UTURN);
      cardinal_dir_t mirror_rank_dir =
          cardinal_of_rank_dir(piece.pawn_ori.rank_component);
      cardinal_dir_t mirror_file_dir =
          cardinal_of_file_dir(piece.pawn_ori.file_component);

      if (cardinal_dir_eq(inverted_beam, mirror_rank_dir)) {
        laser->beam_dir = mirror_file_dir;  // column bounce
      } else if (cardinal_dir_eq(inverted_beam, mirror_file_dir)) {
        laser->beam_dir = mirror_rank_dir;  // row bounce
      } else {
        laser->is_hit = true;  // kills the pawn
      }
      break;
    }
    case MONARCH:
      laser->is_hit = true;  // kills the monarch
      break;
    case INVALID:  // Ran off edge of board
      laser->sq = INVALID_SQUARE;
      break;
    default:  // Shouldn't happen, man!
      tbassert(false, "Like porkchops and whipped cream.\n");
      break;
  }
}

static const char* color_strs[3] = {"White", "Black"};
const char* color_to_str(color_t c) { return color_strs[c]; }

color_t opp_color(color_t c) {
  if (c == WHITE) {
    return BLACK;
  } else {
    return WHITE;
  }
}

void print_board(const board_t* board_ptr) {
  for(int i = 0; i < ARR_WIDTH; i++){
    for(int j = 0; j < ARR_WIDTH; j++){
      piece_t piece = get_piece_at(board_ptr, (square_t){.val = i*ARR_WIDTH+j});
      if (piece.typ != INVALID) {
        printf("%d ", piece.typ);
      }
    }
    printf("\n");
  }
}