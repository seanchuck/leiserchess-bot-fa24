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
      .tr_black_pawns = 0, 
      .tr_white_pawns = 0,  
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

// TODO: change square to not be paddedfile_from_board_index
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
  if(!square_in_bounds(sq)) return (piece_t){.typ = INVALID};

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
        if (square_eq(sq, (piece.color == BLACK ? board->black_monarch.sq : board->white_monarch.sq)))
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
  uint64_t* tr_board_to_move =
      (piece.color == BLACK) ? &(board->tr_black_pawns) : &(board->tr_white_pawns);

  monarch_t* monarch_to_move =
      (piece.color == BLACK) ? &(board->black_monarch) : &(board->white_monarch);

  // clear both bitboards since we don't know which one a null/empty piece
  // actually corresponds to
  if (is_null_piece(piece) || piece.typ == EMPTY) {
    set_val_in_bitmap(&(board->black_pawns), sq, 0);
    set_val_in_bitmap(&(board->white_pawns), sq, 0);

    set_val_in_bitmap(&(board->tr_black_pawns), tr_square(sq), 0);
    set_val_in_bitmap(&(board->tr_white_pawns), tr_square(sq), 0);

    if (square_eq(get_monarch(board, BLACK), sq)) {
      board->black_monarch.sq = INVALID_SQUARE;
    } else if (square_eq(get_monarch(board, WHITE), sq)) {
      board->white_monarch.sq = INVALID_SQUARE;
    }
  }

  if (piece.typ == PAWN) {
    set_val_in_bitmap(board_to_move, sq, 1);
    set_val_in_bitmap(tr_board_to_move, tr_square(sq), 1);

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

void rotate_piece(piece_t* p, rot_t rot) {
  if (p->typ == PAWN) {
    p->pawn_ori = rotate_ordinal(p->pawn_ori, rot);
  } else {
    p->monarch_ori = rotate_cardinal(p->monarch_ori, rot);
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

// WEST, EAST (also NORTH, SOUTH)
// we can use the same board for west and north because 
// we store the bitboard and its transpose
// we can use the transpose for north and south lasers
uint64_t laser_paths[8][8][2] = {
  {
    { 0ULL, 9151314442816847872ULL, },
    { 9223372036854775808ULL, 4539628424389459968ULL, },
    { 13835058055282163712ULL, 2233785415175766016ULL, },
    { 16140901064495857664ULL, 1080863910568919040ULL, },
    { 17293822569102704640ULL, 504403158265495552ULL, },
    { 17870283321406128128ULL, 216172782113783808ULL, },
    { 18158513697557839872ULL, 72057594037927936ULL, },
    { 18302628885633695744ULL, 0ULL, },
  },
  {
    { 0ULL, 35747322042253312ULL, },
    { 36028797018963968ULL, 17732923532771328ULL, },
    { 54043195528445952ULL, 8725724278030336ULL, },
    { 63050394783186944ULL, 4222124650659840ULL, },
    { 67553994410557440ULL, 1970324836974592ULL, },
    { 69805794224242688ULL, 844424930131968ULL, },
    { 70931694131085312ULL, 281474976710656ULL, },
    { 71494644084506624ULL, 0ULL, },
  },
  {
    { 0ULL, 139637976727552ULL, },
    { 140737488355328ULL, 69269232549888ULL, },
    { 211106232532992ULL, 34084860461056ULL, },
    { 246290604621824ULL, 16492674416640ULL, },
    { 263882790666240ULL, 7696581394432ULL, },
    { 272678883688448ULL, 3298534883328ULL, },
    { 277076930199552ULL, 1099511627776ULL, },
    { 279275953455104ULL, 0ULL, },
  },
  {
    { 0ULL, 545460846592ULL, },
    { 549755813888ULL, 270582939648ULL, },
    { 824633720832ULL, 133143986176ULL, },
    { 962072674304ULL, 64424509440ULL, },
    { 1030792151040ULL, 30064771072ULL, },
    { 1065151889408ULL, 12884901888ULL, },
    { 1082331758592ULL, 4294967296ULL, },
    { 1090921693184ULL, 0ULL, },
  },
  {
    { 0ULL, 2130706432ULL, },
    { 2147483648ULL, 1056964608ULL, },
    { 3221225472ULL, 520093696ULL, },
    { 3758096384ULL, 251658240ULL, },
    { 4026531840ULL, 117440512ULL, },
    { 4160749568ULL, 50331648ULL, },
    { 4227858432ULL, 16777216ULL, },
    { 4261412864ULL, 0ULL, },
  },
  {
    { 0ULL, 8323072ULL, },
    { 8388608ULL, 4128768ULL, },
    { 12582912ULL, 2031616ULL, },
    { 14680064ULL, 983040ULL, },
    { 15728640ULL, 458752ULL, },
    { 16252928ULL, 196608ULL, },
    { 16515072ULL, 65536ULL, },
    { 16646144ULL, 0ULL, },
  },
  {
    { 0ULL, 32512ULL, },
    { 32768ULL, 16128ULL, },
    { 49152ULL, 7936ULL, },
    { 57344ULL, 3840ULL, },
    { 61440ULL, 1792ULL, },
    { 63488ULL, 768ULL, },
    { 64512ULL, 256ULL, },
    { 65024ULL, 0ULL, },
  },
  {
    { 0ULL, 127ULL, },
    { 128ULL, 63ULL, },
    { 192ULL, 31ULL, },
    { 224ULL, 15ULL, },
    { 240ULL, 7ULL, },
    { 248ULL, 3ULL, },
    { 252ULL, 1ULL, },
    { 254ULL, 0ULL, },
  },
};

void super_step_laser(const board_t* board, laser_t* laser) {
  if (laser->is_hit || square_eq(laser->sq, INVALID_SQUARE)) return;

  square_t laser_sq;

  // check for correctness (endianness, monarch locations, etc)
  uint64_t all_pieces;
  uint64_t laser_map;

  if (laser->beam_dir.is_file_dir) { // north/south
    laser_sq = tr_square(laser->sq);

    all_pieces = board->tr_black_pawns & board->tr_white_pawns;
    set_val_in_bitmap(&all_pieces, tr_square(board->black_monarch.sq), 1);
    set_val_in_bitmap(&all_pieces, tr_square(board->black_monarch.sq), 1);

    int is_south = (int)(!laser->beam_dir.file_dir.is_north);
    laser_map = laser_paths[rnk_of(laser_sq)][fil_of(laser_sq)][is_south];
  } 
  else { // west/east
    laser_sq = laser->sq;

    all_pieces = board->black_pawns & board->white_pawns;
    set_val_in_bitmap(&all_pieces, board->black_monarch.sq, 1);
    set_val_in_bitmap(&all_pieces, board->white_monarch.sq, 1);

    int is_east = (int)(laser->beam_dir.file_dir.is_north);
    laser_map = laser_paths[rnk_of(laser_sq)][fil_of(laser_sq)][is_east];
  }

  uint64_t overlap = all_pieces & laser_map;

  // laser runs off the edge of the board
  if (overlap == 0) {
    laser->sq = INVALID_SQUARE;
    return;
  }
  
  // get laser location on all pieces bitboard
  int index = __builtin_ctzll(overlap); // Is this correct? (just copied what move gen did)

  int fil = file_from_board_index(index);
  int rnk = rank_from_board_index(index);

  square_t sq = square_of(fil, rnk);
  laser->sq = sq;
  piece_t piece = get_piece_at(board, sq);

  // laser hits monarch
  if (piece.typ == MONARCH) {
    laser->is_hit = true;
    return;
  }

  // laser hits pawn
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
  for(int rank = ARR_WIDTH-1; rank >= 0; rank--){
    for(int file = 0; file < ARR_WIDTH; file++){
      piece_t piece = get_piece_at(board_ptr, square_of(file, rank));
      printf("%d ", piece.typ);
    }
    printf("\n");
  }
}