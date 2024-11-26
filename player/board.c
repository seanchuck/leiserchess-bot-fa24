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
  monarch_t* monarch_to_move =
      (piece.color == BLACK) ? &(board->black_monarch) : &(board->white_monarch);

  // clear both bitboards since we don't know which one a null/empty piece
  // actually corresponds to
  if (is_null_piece(piece) || piece.typ == EMPTY) {
    set_val_in_bitmap(&(board->black_pawns), sq, 0);
    set_val_in_bitmap(&(board->white_pawns), sq, 0);
    if (square_eq(get_monarch(board, BLACK), sq)) {
      board->black_monarch.sq = INVALID_SQUARE;
    } else if (square_eq(get_monarch(board, WHITE), sq)) {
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

uint64_t laser_paths[8][8][4] = {
  {
    { 0, 9151314442816847872, 36170086419038336, 0, },
    { 0, 4539628424389459968, 18085043209519168, 9223372036854775808, },
    { 0, 2233785415175766016, 9042521604759584, 13835058055282163712, },
    { 0, 1080863910568919040, 4521260802379792, 16140901064495857664, },
    { 0, 504403158265495552, 2260630401189896, 17293822569102704640, },
    { 0, 216172782113783808, 1130315200594948, 17870283321406128128, },
    { 0, 72057594037927936, 565157600297474, 18158513697557839872, },
    { 0, 0, 282578800148737, 18302628885633695744, },
  },
  {
    { 9223372036854775808, 35747322042253312, 141289400074368, 0, },
    { 4611686018427387904, 17732923532771328, 70644700037184, 36028797018963968, },
    { 2305843009213693952, 8725724278030336, 35322350018592, 54043195528445952, },
    { 1152921504606846976, 4222124650659840, 17661175009296, 63050394783186944, },
    { 576460752303423488, 1970324836974592, 8830587504648, 67553994410557440, },
    { 288230376151711744, 844424930131968, 4415293752324, 69805794224242688, },
    { 144115188075855872, 281474976710656, 2207646876162, 70931694131085312, },
    { 72057594037927936, 0, 1103823438081, 71494644084506624, },
  },
  {
    { 9259400833873739776, 139637976727552, 551911719040, 0, },
    { 4629700416936869888, 69269232549888, 275955859520, 140737488355328, },
    { 2314850208468434944, 34084860461056, 137977929760, 211106232532992, },
    { 1157425104234217472, 16492674416640, 68988964880, 246290604621824, },
    { 578712552117108736, 7696581394432, 34494482440, 263882790666240, },
    { 289356276058554368, 3298534883328, 17247241220, 272678883688448, },
    { 144678138029277184, 1099511627776, 8623620610, 277076930199552, },
    { 72339069014638592, 0, 4311810305, 279275953455104, },
  },
  {
    { 9259541571362095104, 545460846592, 2155905152, 0, },
    { 4629770785681047552, 270582939648, 1077952576, 549755813888, },
    { 2314885392840523776, 133143986176, 538976288, 824633720832, },
    { 1157442696420261888, 64424509440, 269488144, 962072674304, },
    { 578721348210130944, 30064771072, 134744072, 1030792151040, },
    { 289360674105065472, 12884901888, 67372036, 1065151889408, },
    { 144680337052532736, 4294967296, 33686018, 1082331758592, },
    { 72340168526266368, 0, 16843009, 1090921693184, },
  },
  {
    { 9259542121117908992, 2130706432, 8421504, 0, },
    { 4629771060558954496, 1056964608, 4210752, 2147483648, },
    { 2314885530279477248, 520093696, 2105376, 3221225472, },
    { 1157442765139738624, 251658240, 1052688, 3758096384, },
    { 578721382569869312, 117440512, 526344, 4026531840, },
    { 289360691284934656, 50331648, 263172, 4160749568, },
    { 144680345642467328, 16777216, 131586, 4227858432, },
    { 72340172821233664, 0, 65793, 4261412864, },
  },
  {
    { 9259542123265392640, 8323072, 32896, 0, },
    { 4629771061632696320, 4128768, 16448, 8388608, },
    { 2314885530816348160, 2031616, 8224, 12582912, },
    { 1157442765408174080, 983040, 4112, 14680064, },
    { 578721382704087040, 458752, 2056, 15728640, },
    { 289360691352043520, 196608, 1028, 16252928, },
    { 144680345676021760, 65536, 514, 16515072, },
    { 72340172838010880, 0, 257, 16646144, },
  },
  {
    { 9259542123273781248, 32512, 128, 0, },
    { 4629771061636890624, 16128, 64, 32768, },
    { 2314885530818445312, 7936, 32, 49152, },
    { 1157442765409222656, 3840, 16, 57344, },
    { 578721382704611328, 1792, 8, 61440, },
    { 289360691352305664, 768, 4, 63488, },
    { 144680345676152832, 256, 2, 64512, },
    { 72340172838076416, 0, 1, 65024, },
  },
  {
    { 9259542123273814016, 127, 0, 0, },
    { 4629771061636907008, 63, 0, 128, },
    { 2314885530818453504, 31, 0, 192, },
    { 1157442765409226752, 15, 0, 224, },
    { 578721382704613376, 7, 0, 240, },
    { 289360691352306688, 3, 0, 248, },
    { 144680345676153344, 1, 0, 252, },
    { 72340172838076672, 0, 0, 254, },
  },
};

void super_step_laser(const board_t* board, laser_t* laser) {
  if (laser->is_hit || square_eq(laser->sq, INVALID_SQUARE)) return;

  // check for correctness (endianness, monarch locations, etc)
  uint64_t all_pieces = board->black_pawns & board->white_pawns;
  set_val_in_bitmap(&all_pieces, board->black_monarch.sq, 1);
  set_val_in_bitmap(&all_pieces, board->white_monarch.sq, 1);

  // get laser location on all pieces bitboard
  square_t sq;
  
  // 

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