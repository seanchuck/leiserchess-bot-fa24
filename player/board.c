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

// BITBOARDS: stored in backwards order: 
// rank 0 file 0 is at bit 63
// rank 1 file 0 is at bit 62
// rank 0 file 1 is at bit 55
// rank 7 file 7 is at bit 0

// index above is the number of trailing bits from the current square

// imagine the pictures in the handouts but turned 90 degrees CCW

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

// Precomputed bitboards as ULLs, calculated with laser_precomp.py
// ORDER: (0,0) is BOTTOM LEFT and (7,7) is TOP RIGHT. 
// bitboards are backwards and upside-down 
// order in each square is NORTH, EAST, SOUTH, WEST (same order given by cardinal_dir_to_index)
uint64_t laser_paths[8][8][4] = {
  {
    { 254ULL, 72340172838076672ULL, 0ULL, 0ULL, },
    { 65024ULL, 72340172838076416ULL, 0ULL, 1ULL, },
    { 16646144ULL, 72340172838010880ULL, 0ULL, 257ULL, },
    { 4261412864ULL, 72340172821233664ULL, 0ULL, 65793ULL, },
    { 1090921693184ULL, 72340168526266368ULL, 0ULL, 16843009ULL, },
    { 279275953455104ULL, 72339069014638592ULL, 0ULL, 4311810305ULL, },
    { 71494644084506624ULL, 72057594037927936ULL, 0ULL, 1103823438081ULL, },
    { 18302628885633695744ULL, 0ULL, 0ULL, 282578800148737ULL, },
  },
  {
    { 252ULL, 144680345676153344ULL, 1ULL, 0ULL, },
    { 64512ULL, 144680345676152832ULL, 256ULL, 2ULL, },
    { 16515072ULL, 144680345676021760ULL, 65536ULL, 514ULL, },
    { 4227858432ULL, 144680345642467328ULL, 16777216ULL, 131586ULL, },
    { 1082331758592ULL, 144680337052532736ULL, 4294967296ULL, 33686018ULL, },
    { 277076930199552ULL, 144678138029277184ULL, 1099511627776ULL, 8623620610ULL, },
    { 70931694131085312ULL, 144115188075855872ULL, 281474976710656ULL, 2207646876162ULL, },
    { 18158513697557839872ULL, 0ULL, 72057594037927936ULL, 565157600297474ULL, },
  },
  {
    { 248ULL, 289360691352306688ULL, 3ULL, 0ULL, },
    { 63488ULL, 289360691352305664ULL, 768ULL, 4ULL, },
    { 16252928ULL, 289360691352043520ULL, 196608ULL, 1028ULL, },
    { 4160749568ULL, 289360691284934656ULL, 50331648ULL, 263172ULL, },
    { 1065151889408ULL, 289360674105065472ULL, 12884901888ULL, 67372036ULL, },
    { 272678883688448ULL, 289356276058554368ULL, 3298534883328ULL, 17247241220ULL, },
    { 69805794224242688ULL, 288230376151711744ULL, 844424930131968ULL, 4415293752324ULL, },
    { 17870283321406128128ULL, 0ULL, 216172782113783808ULL, 1130315200594948ULL, },
  },
  {
    { 240ULL, 578721382704613376ULL, 7ULL, 0ULL, },
    { 61440ULL, 578721382704611328ULL, 1792ULL, 8ULL, },
    { 15728640ULL, 578721382704087040ULL, 458752ULL, 2056ULL, },
    { 4026531840ULL, 578721382569869312ULL, 117440512ULL, 526344ULL, },
    { 1030792151040ULL, 578721348210130944ULL, 30064771072ULL, 134744072ULL, },
    { 263882790666240ULL, 578712552117108736ULL, 7696581394432ULL, 34494482440ULL, },
    { 67553994410557440ULL, 576460752303423488ULL, 1970324836974592ULL, 8830587504648ULL, },
    { 17293822569102704640ULL, 0ULL, 504403158265495552ULL, 2260630401189896ULL, },
  },
  {
    { 224ULL, 1157442765409226752ULL, 15ULL, 0ULL, },
    { 57344ULL, 1157442765409222656ULL, 3840ULL, 16ULL, },
    { 14680064ULL, 1157442765408174080ULL, 983040ULL, 4112ULL, },
    { 3758096384ULL, 1157442765139738624ULL, 251658240ULL, 1052688ULL, },
    { 962072674304ULL, 1157442696420261888ULL, 64424509440ULL, 269488144ULL, },
    { 246290604621824ULL, 1157425104234217472ULL, 16492674416640ULL, 68988964880ULL, },
    { 63050394783186944ULL, 1152921504606846976ULL, 4222124650659840ULL, 17661175009296ULL, },
    { 16140901064495857664ULL, 0ULL, 1080863910568919040ULL, 4521260802379792ULL, },
  },
  {
    { 192ULL, 2314885530818453504ULL, 31ULL, 0ULL, },
    { 49152ULL, 2314885530818445312ULL, 7936ULL, 32ULL, },
    { 12582912ULL, 2314885530816348160ULL, 2031616ULL, 8224ULL, },
    { 3221225472ULL, 2314885530279477248ULL, 520093696ULL, 2105376ULL, },
    { 824633720832ULL, 2314885392840523776ULL, 133143986176ULL, 538976288ULL, },
    { 211106232532992ULL, 2314850208468434944ULL, 34084860461056ULL, 137977929760ULL, },
    { 54043195528445952ULL, 2305843009213693952ULL, 8725724278030336ULL, 35322350018592ULL, },
    { 13835058055282163712ULL, 0ULL, 2233785415175766016ULL, 9042521604759584ULL, },
  },
  {
    { 128ULL, 4629771061636907008ULL, 63ULL, 0ULL, },
    { 32768ULL, 4629771061636890624ULL, 16128ULL, 64ULL, },
    { 8388608ULL, 4629771061632696320ULL, 4128768ULL, 16448ULL, },
    { 2147483648ULL, 4629771060558954496ULL, 1056964608ULL, 4210752ULL, },
    { 549755813888ULL, 4629770785681047552ULL, 270582939648ULL, 1077952576ULL, },
    { 140737488355328ULL, 4629700416936869888ULL, 69269232549888ULL, 275955859520ULL, },
    { 36028797018963968ULL, 4611686018427387904ULL, 17732923532771328ULL, 70644700037184ULL, },
    { 9223372036854775808ULL, 0ULL, 4539628424389459968ULL, 18085043209519168ULL, },
  },
  {
    { 0ULL, 9259542123273814016ULL, 127ULL, 0ULL, },
    { 0ULL, 9259542123273781248ULL, 32512ULL, 128ULL, },
    { 0ULL, 9259542123265392640ULL, 8323072ULL, 32896ULL, },
    { 0ULL, 9259542121117908992ULL, 2130706432ULL, 8421504ULL, },
    { 0ULL, 9259541571362095104ULL, 545460846592ULL, 2155905152ULL, },
    { 0ULL, 9259400833873739776ULL, 139637976727552ULL, 551911719040ULL, },
    { 0ULL, 9223372036854775808ULL, 35747322042253312ULL, 141289400074368ULL, },
    { 0ULL, 0ULL, 9151314442816847872ULL, 36170086419038336ULL, },
  },
};

void super_step_laser(const board_t* board, laser_t* laser) {
  if (laser->is_hit || square_eq(laser->sq, INVALID_SQUARE)) return;

  // check for correctness (endianness, monarch locations, etc)
  uint64_t all_pieces = board->black_pawns | board->white_pawns;
  set_val_in_bitmap(&all_pieces, board->black_monarch.sq, 1);
  set_val_in_bitmap(&all_pieces, board->white_monarch.sq, 1);

  int dir_idx = cardinal_dir_to_index(laser->beam_dir);
  uint64_t laser_map = laser_paths[rnk_of(laser->sq)][fil_of(laser->sq)][dir_idx];

  uint64_t overlap = all_pieces & laser_map;

  // laser runs off the edge of the board
  if (overlap == 0) {
    laser->sq = INVALID_SQUARE;
    return;
  }
  
  // get laser location on all pieces bitboard
  // North/west shooting should use the most bot-right bit (LSB)
  // South/east shooting should use the most top-left bit (MSB)
  int index;

  bool is_north = laser->beam_dir.is_file_dir && laser->beam_dir.file_dir.is_north;
  bool is_east =  !laser->beam_dir.is_file_dir && laser->beam_dir.rank_dir.is_east;

  if (is_north || is_east) { // LSB
    index = __builtin_ctzl(overlap); 
  }
  else { // MSB
    index = (BOARD_WIDTH*BOARD_WIDTH-1) - __builtin_clzl(overlap);
  }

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