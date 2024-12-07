// Copyright (c) 2022 MIT License by 6.172 / 6.106 Staff

#define _POSIX_C_SOURCE 200809L
#include "eval.h"

#include <float.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#include "move_gen.h"
#include "tbassert.h"
#include "util.h"

// #define UINT8_MAX 255

// -----------------------------------------------------------------------------
// Evaluation
// -----------------------------------------------------------------------------

typedef struct {
  int32_t inner;
} ev_score_t;  // Static evaluator uses "hi res" values

void update_float(ev_score_t* accumulator, float inc) {
  accumulator->inner += (int32_t)(PAWN_EV_VALUE * inc);
}

void update_int(ev_score_t* accumulator, int inc) {
  accumulator->inner += PAWN_EV_VALUE * inc;
}

void update_ev_score(ev_score_t* accumulator, ev_score_t other) {
  accumulator->inner += other.inner;
}

int32_t get(ev_score_t accumulator) { return accumulator.inner; }

ev_score_t apply_weight(ev_score_t accumulator, int weight) {
  return (ev_score_t){(int32_t)(((int64_t)accumulator.inner) *
                                ((int64_t)weight) / ((int64_t)WEIGHT_SCALE))};
}

int RANDOMIZE;

int PMAT_weight = WEIGHT_SCALE;
int PDOPP_weight;
int PDMON_weight;
int MFACE_weight;
int MCEDE_weight;
int LCOVERAGE_weight;
int PMID_weight;
int MMID_weight;
int MOVES_weight;
int PSAFE_weight;
int PBLOCK_weight;
int PISO_weight;
int PBOX_weight;

enum heuristics_t {
  PMAT,
  PDOPP,
  PDMON,
  MFACE,
  MCEDE,
  LCOVERAGE,
  PMID,
  MMID,
  PBLOCK,
  PISO,
  PBOX,
  NUM_HEURISTICS
};

char* heuristic_strs[NUM_HEURISTICS] = {
    "PMAT", "PDOPP", "PDMON",  "MFACE", "MCEDE", "LCOVERAGE",
    "PMID", "MMID",  "PBLOCK", "PISO",  "PBOX",
};

// Heuristics for static evaluation - described in the leiserchess codewalk
// slides

float mface_pair(coord_t fil, coord_t rnk, piece_t piece, square_t opp_sq) {
  int bonus = 0;
  int delta_fil = fil_of(opp_sq) - fil;
  int delta_rnk = rnk_of(opp_sq) - rnk;
  if (piece.monarch_ori.is_file_dir) {
    bonus = piece.monarch_ori.file_dir.is_north ? delta_rnk : -delta_rnk;
  } else {
    bonus = piece.monarch_ori.rank_dir.is_east ? delta_fil : -delta_fil;
  }
  return ((float)bonus) / (abs(delta_rnk) + abs(delta_fil));
}

// MFACE heuristic: bonus (or penalty) for Monarch facing toward the other
// Monarch
float mface(position_t* p, coord_t fil, coord_t rnk) {
  square_t sq = square_of(fil, rnk);
  piece_t piece = get_piece_at(&p->board, sq);
  color_t c = piece.color;
  float total = 0;
  square_t opp_sq = get_monarch(&p->board, opp_color(c));
  if (get_piece_at(&p->board, opp_sq).typ == MONARCH) {
    total += mface_pair(fil, rnk, piece, opp_sq);
  }
  return total;
}

float mcede_pair(coord_t fil, coord_t rnk, square_t opp_sq) {
  int delta_fil = fil_of(opp_sq) - fil;
  int delta_rnk = rnk_of(opp_sq) - rnk;
  int penalty = 0;
  if (delta_fil >= 0 && delta_rnk >= 0) {  // NE quadrant
    penalty = (BOARD_WIDTH - fil) * (BOARD_WIDTH - rnk);
  } else if (delta_fil >= 0 && delta_rnk <= 0) {  // SE quadrant
    penalty = (BOARD_WIDTH - fil) * (rnk + 1);
  } else if (delta_fil <= 0 && delta_rnk <= 0) {  // SW quadrant
    penalty = (fil + 1) * (rnk + 1);
  } else if (delta_fil <= 0 && delta_rnk >= 0) {  // NW quadrant
    penalty = (fil + 1) * (BOARD_WIDTH - rnk);
  } else {
    tbassert(false,
             "You need some direction in life!\n");  // Shouldn't happen.
  }
  return ((float)penalty) / (BOARD_WIDTH * BOARD_WIDTH);
}

// MCEDE heuristic: penalty for ceding opp Monarch room to move.
float mcede(position_t* p, coord_t fil, coord_t rnk) {
  piece_t piece = get_piece_at(&p->board, square_of(fil, rnk));
  color_t c = piece.color;
  float total = 0;
  tbassert(piece.typ == MONARCH, "piece.typ = %d\n", piece.typ);

  square_t opp_sq = get_monarch(&p->board, opp_color(c));
  if (get_piece_at(&p->board, opp_sq).typ == MONARCH) {
    total += mcede_pair(fil, rnk, opp_sq);
  }
  return total;
}

// Marks the path/line-of-sight of the laser until it hits a piece or goes off
// the board.
// Increment for each time you touch a square with the laser
//
// p : Current board state.
// c : Color of monarch shooting laser.
// laser_map : End result will be stored here. Every square on the
//             path of the laser is marked with mark_mask.
// mark_mask : What each square is marked with.
void add_laser_path(position_t* p, color_t c, uint8_t* laser_map) {
  laser_t laser = get_laser_origin(&p->board, c);
  uint8_t length = 1;
  while (!square_eq(laser.sq, INVALID_SQUARE) && !laser.is_hit) {
    square_t start = laser.sq;
    cardinal_dir_t dir = laser.beam_dir;

    super_step_laser(&p->board, &laser);

    square_t end = laser.sq;

    for (square_t curr = take_cardinal_step(start, dir); square_in_bounds(curr); curr = take_cardinal_step(curr, dir)) {
      if (laser_map[square_to_index(curr)] > length) {
        laser_map[square_to_index(curr)] = length;
      }
      length++;
      if (square_eq(curr, end)) break;
    }
  }
}

// (0,0 is 2 instead 1 because of special case)
// note, this is symmetric
// maybe reorganize to not include duplicates? might reduce cache misses
float mult_dists[] = {
  2.0, 0.5, 0.333333, 0.25, 0.2, 0.166667, 0.142857, 0.125, 
  0.5, 0.25, 0.166667, 0.125, 0.1, 0.083333, 0.071429, 0.0625, 
  0.333333, 0.166667, 0.111111, 0.083333, 0.066667, 0.055556, 0.047619, 0.041667, 
  0.25, 0.125, 0.083333, 0.0625, 0.05, 0.041667, 0.035714, 0.03125, 
  0.2, 0.1, 0.066667, 0.05, 0.04, 0.033333, 0.028571, 0.025, 
  0.166667, 0.083333, 0.055556, 0.041667, 0.033333, 0.027778, 0.02381, 0.020833, 
  0.142857, 0.071429, 0.047619, 0.035714, 0.028571, 0.02381, 0.020408, 0.017857, 
  0.125, 0.0625, 0.041667, 0.03125, 0.025, 0.020833, 0.017857, 0.015625, 
};

float mult_dist(square_t a, square_t b) {
  int delta_fil = abs(fil_of(a) - fil_of(b));
  int delta_rnk = abs(rnk_of(a) - rnk_of(b));
  return mult_dists[delta_rnk*BOARD_WIDTH+delta_fil];
}

// Manhattan distance
int manhattan_dist(square_t a, square_t b) {
  int delta_fil = abs(fil_of(a) - fil_of(b));
  int delta_rnk = abs(rnk_of(a) - rnk_of(b));
  return delta_fil + delta_rnk;
}

// precomputed for off-board weights
// 4-symmetric (corners)
// maybe reorganize to not include duplicates? might reduce cache misses
float edge_mult_dists[] = {
  3.695282, 3.415856, 3.31429, 3.278029, 3.278029, 3.31429, 3.415856, 3.695282, 
  3.415856, 3.045188, 2.899972, 2.845159, 2.845159, 2.899972, 3.045188, 3.415856, 
  3.31429, 2.899972, 2.734099, 2.670556, 2.670556, 2.734099, 2.899972, 3.31429, 
  3.278029, 2.845159, 2.670556, 2.603333, 2.603333, 2.670556, 2.845159, 3.278029, 
  3.278029, 2.845159, 2.670556, 2.603333, 2.603333, 2.670556, 2.845159, 3.278029, 
  3.31429, 2.899972, 2.734099, 2.670556, 2.670556, 2.734099, 2.899972, 3.31429, 
  3.415856, 3.045188, 2.899972, 2.845159, 2.845159, 2.899972, 3.045188, 3.415856, 
  3.695282, 3.415856, 3.31429, 3.278029, 3.278029, 3.31429, 3.415856, 3.695282, 
};

float laser_coverage(position_t* p, color_t color) {
  position_t np;
  sortable_move_t moves[MAX_NUM_MOVES];
  int num_moves = generate_all_with_color(p, moves, color);
  int i;

  // board is size 64, so these vals will never exceed 255
  uint8_t coverage_map[ARR_SIZE];
  uint8_t avoid_map[ARR_SIZE];

  // initialization
  for (int i = 0; i < ARR_SIZE; ++i) {
    coverage_map[i] = UINT8_MAX;
    avoid_map[i] = UINT8_MAX;
  }

  add_laser_path(p, color, coverage_map);
  //  TODO: copy coverage_map to avoid_map instead of recomputing the same path?
  add_laser_path(p, color, avoid_map);

  // increment laser path for each possible move
  for (i = 0; i < num_moves; i++) {
    // keep in mind: monarch moves, pawn jumps
    move_t mv = moves[i].mv; 
    
    // this should only print on null moves
    // if (mv.typ == EMPTY) printf("rot %d | file %d rank %d -> file %d rank %d\n", mv.rot, mv.from_sq.file, mv.from_sq.rank, mv.to_sq.file, mv.to_sq.rank);

    // pawn rotation, not in laser path
    int is_pawn = get_val_in_bitmap(p->board.black_pawns | p->board.white_pawns, mv.from_sq);
    if (is_pawn && mv.rot != NO_ROT && avoid_map[square_to_index(mv.from_sq)] == UINT8_MAX) continue;

    // pawn move not to or from laser path (need to also check jumping over a pawn in the laser path)
    // NOTE: this doesnt cover jumping moves (tradeoff between speed and accuracy)
    // if (is_pawn && avoid_map[square_to_index(mv.from_sq)] == UINT8_MAX && avoid_map[square_to_index(mv.to_sq)] == UINT8_MAX) continue;
    
    move_piece(p, &np, mv);                    // make the move
    add_laser_path(&np, color, coverage_map);  // increment laser path
  }

  // initialize coverage map
  float result = 0;

  // get square of monarch
  square_t monarch_sq = get_monarch(&p->board, color);
  // get square of opposing monarch
  square_t opp_monarch_sq = get_monarch(&p->board, opp_color(color));
  // if both monarchs are alive
  square_t black_monarch = get_monarch(&p->board, BLACK);
  square_t white_monarch = get_monarch(&p->board, WHITE);
  if (!is_invalid(black_monarch) && !is_invalid(white_monarch)) {
    // add in everything on board
    for (coord_t fil = 0; fil < BOARD_WIDTH; ++fil) {
      for (coord_t rnk = 0; rnk < BOARD_WIDTH; ++rnk) {
        square_t sq = square_of(fil, rnk);
        int index = square_to_index(sq);
        if (coverage_map[index] < UINT8_MAX) {
          tbassert(mult_dist(sq, opp_monarch_sq) > 0,
                   "mult_distance must be positive");
          result += (((manhattan_dist(monarch_sq, sq)) /
                      ((float)coverage_map[index]))) *
                    mult_dist(sq, opp_monarch_sq);
        }
      }
    }
  }

  // add in off-board weights
  // add in top row
  // PRECOMPUTED ABOVE
  // when is this conditional not true?
  if (get_piece_at(&p->board, opp_monarch_sq).typ == MONARCH) {
    int8_t file = fil_of(opp_monarch_sq);
    int8_t rank = rnk_of(opp_monarch_sq);
    // maybe take min to reduce cache misses? (only access top left corner)
    result += edge_mult_dists[rank*BOARD_WIDTH+file];
  }

  return result;
}

// note, this is symmetric
// maybe reorganize to not include duplicates? might reduce cache misses
float h_dists[] = {
  2.0, 1.5, 1.333333, 1.25, 1.2, 1.166667, 1.142857, 1.125, 
  1.5, 1.0, 0.833333, 0.75, 0.7, 0.666667, 0.642857, 0.625, 
  1.333333, 0.833333, 0.666667, 0.583333, 0.533333, 0.5, 0.47619, 0.458333, 
  1.25, 0.75, 0.583333, 0.5, 0.45, 0.416667, 0.392857, 0.375, 
  1.2, 0.7, 0.533333, 0.45, 0.4, 0.366667, 0.342857, 0.325, 
  1.166667, 0.666667, 0.5, 0.416667, 0.366667, 0.333333, 0.309524, 0.291667, 
  1.142857, 0.642857, 0.47619, 0.392857, 0.342857, 0.309524, 0.285714, 0.267857, 
  1.125, 0.625, 0.458333, 0.375, 0.325, 0.291667, 0.267857, 0.25, 
};

// Harmonic-ish distance: 1/(|dx|+1) + 1/(|dy|+1)
float h_dist(square_t a, square_t b) {
  int delta_fil = abs(fil_of(a) - fil_of(b));
  int delta_rnk = abs(rnk_of(a) - rnk_of(b));
  return h_dists[delta_rnk*BOARD_WIDTH+delta_fil];
}

int get_centrality(coord_t fil, coord_t rnk) {
  int centrality = 0;
  if (rnk < BOARD_WIDTH - 1 - rnk) {
    centrality += rnk;
  } else {
    centrality += BOARD_WIDTH - 1 - rnk;
  }
  if (fil < BOARD_WIDTH - 1 - fil) {
    centrality += fil;
  } else {
    centrality += BOARD_WIDTH - 1 - fil;
  }
  return centrality;
}

// Static evaluation.  Returns score
score_t eval(position_t* p, bool verbose) {
  // verbose = true: print out components of score
  ev_score_t score[2][NUM_HEURISTICS] = {0};
  char sq_str[MAX_CHARS_IN_MOVE];

  board_t board = p->board;

  // PMATerial heuristic: Bonus for each Pawn
  // do a pop count before adding in the monarchs
  int white_pawn_count = __builtin_popcountll(board.white_pawns);
  int black_pawn_count = __builtin_popcountll(board.black_pawns);
  update_int(&score[WHITE][PMAT], white_pawn_count);
  update_int(&score[BLACK][PMAT], black_pawn_count);

  uint64_t black_pieces = board.black_pawns;
  uint64_t white_pieces = board.white_pawns;
  set_val_in_bitmap(&black_pieces, board.black_monarch.sq, 1);
  set_val_in_bitmap(&white_pieces, board.white_monarch.sq, 1);
  
  // all pawns and monarchs on single board
  uint64_t all_pieces = black_pieces | white_pieces;


  while (all_pieces) {
    uint64_t lsb = (all_pieces & -all_pieces); // index of first 1
    int index = __builtin_ctzl(lsb);
    all_pieces &= ~((uint64_t)1 << index); // clear the bit so it is not searched again

    int fil = file_from_board_index(index);
    int rnk = rank_from_board_index(index);

    square_t sq = square_of(fil, rnk);
    piece_t piece = get_piece_at(&p->board, sq);
    color_t c = piece.color;
    ptype_t typ = piece.typ;
    // color_t c = get_val_in_bitmap(white_pieces, sq) ? WHITE : BLACK;
    // ptype_t typ = (square_eq(sq, board.black_monarch.sq) || square_eq(sq, board.white_monarch.sq)) ? MONARCH : PAWN;

    if (verbose) {
      square_to_str(sq, sq_str, MAX_CHARS_IN_MOVE);
    }

    int centrality = get_centrality(fil, rnk);

    switch (typ) {
      case PAWN: {
        // PMATerial heuristic: Bonus for each Pawn
        // update_int(&score[c][PMAT], 1);
        // if (verbose) {
        //   printf("PMATerial bonus for %s Pawn on %s\n", color_to_str(c),
        //           sq_str);
        // }

        // Pawn Distance to MONarch heuristic: sum of harmonic distance of
        // player's pieces to their monarch
        if (!square_eq(get_monarch(&p->board, c), INVALID_SQUARE)) {
          float prox_bonus = h_dist(sq, get_monarch(&p->board, c));
          update_float(&score[c][PDMON], prox_bonus);
          if (verbose) {
            printf("PDMON bonus %.2f for %s Pawn on %s\n", prox_bonus,
                    color_to_str(c), sq_str);
          }
        }
        // Pawn Distance to OPPonent heuristic: sum of harmonic distance of
        // player's pieces to opp monarch
        if (!square_eq(get_monarch(&p->board, opp_color(c)),
                        INVALID_SQUARE)) {
          float prox_bonus = h_dist(sq, get_monarch(&p->board, opp_color(c)));
          update_float(&score[c][PDOPP], prox_bonus);
          if (verbose) {
            printf("PDMON bonus %.2f for %s Pawn on %s\n", prox_bonus,
                    color_to_str(c), sq_str);
          }
        }

        // PMID heuristic: Pawns should try to be close to the center of
        // the board to maximize usefulness
        update_float(&score[c][PMID], centrality);
        if (verbose) {
          printf("PMID bonus %d for %s Pawn on %s\n", centrality,
                  color_to_str(c), sq_str);
        }

        // PBLOCK heuristic: number of potential jumps that are blocked by the
        // pawn touch rule
        int blocked_squares = 0;
        cardinal_dir_t cardinals[] = {
            cardinal_of_file_dir(NORTH), cardinal_of_file_dir(SOUTH),
            cardinal_of_rank_dir(EAST), cardinal_of_rank_dir(WEST)};
        for (int jump_dir = 0; jump_dir < (int)COUNT_OF(cardinals);
              jump_dir++) {
          square_t dest = take_cardinal_step(sq, cardinals[jump_dir]);
          for (int adjacent_dir = 0; adjacent_dir < (int)COUNT_OF(cardinals);
                adjacent_dir++) {
            square_t adjacent =
                take_cardinal_step(dest, cardinals[adjacent_dir]);
            if (!square_eq(adjacent, sq) &&
                get_piece_at(&p->board, adjacent).typ == PAWN &&
                get_piece_at(&p->board, adjacent).color == c) {
              blocked_squares++;
              break;
            }
          }
        }
        update_int(&score[c][PBLOCK], blocked_squares);

        // PISO heuristic: number of pawns that are not protected in any way
        // by another pawn
        if (blocked_squares == 0) {
          update_int(&score[c][PISO], -1);
        }

        // PBOX heuristic: number of pawns in bounding box containing both
        // monarchs
        square_t white_monarch = get_monarch(&p->board, WHITE);
        square_t black_monarch = get_monarch(&p->board, BLACK);
        if (!square_eq(white_monarch, INVALID_SQUARE) &&
            !square_eq(black_monarch, INVALID_SQUARE)) {
          if ((rnk_of(sq) <= rnk_of(white_monarch) ||
                rnk_of(sq) <= rnk_of(black_monarch)) &&
              (rnk_of(sq) >= rnk_of(white_monarch) ||
                rnk_of(sq) >= rnk_of(black_monarch)) &&
              (fil_of(sq) <= fil_of(white_monarch) ||
                fil_of(sq) <= fil_of(black_monarch)) &&
              (fil_of(sq) >= fil_of(white_monarch) ||
                fil_of(sq) >= fil_of(black_monarch))) {
            update_int(&score[c][PBOX], 1);
          }
        }
        break;
      }
      case MONARCH: {
        // MFACE heuristic
        float kface_bonus = mface(p, fil, rnk);
        update_float(&score[c][MFACE], kface_bonus);
        if (verbose) {
          printf("MFACE bonus %.2f for %s Monarch on %s\n", kface_bonus,
                  color_to_str(c), sq_str);
        }

        // MCEDE heuristic
        float penalty = mcede(p, fil, rnk);
        update_float(&score[c][MCEDE], penalty);
        if (verbose) {
          printf("MCEDE penalty %.2f for %s Monarch on %s\n", penalty,
                  color_to_str(c), sq_str);
        }

        // MMID heuristic
        update_int(&score[c][MMID], centrality);
        if (verbose) {
          printf("MMID bonus %d for %s Monarch on %s\n", centrality,
                  color_to_str(c), sq_str);
        }

        break;
      }

        default:
          tbassert(false, "Jose says: no way!\n");  // No way, Jose!
      }
  }

  // LASER_COVERAGE heuristic
  update_float(&score[WHITE][LCOVERAGE], laser_coverage(p, WHITE));
  update_float(&score[BLACK][LCOVERAGE], laser_coverage(p, BLACK));

  int weights[NUM_HEURISTICS] = {PMAT_weight,  PDOPP_weight, PDMON_weight,
                                 MFACE_weight, MCEDE_weight, LCOVERAGE_weight,
                                 PMID_weight,  MMID_weight,  PBLOCK_weight,
                                 PISO_weight,  PBOX_weight};
  ev_score_t total_score[2] = {0};
  for (color_t c = 0; c <= 1; c++) {
    for (int i = 0; i < NUM_HEURISTICS; i++) {
      ev_score_t bonus = apply_weight(score[c][i], weights[i]);
      if (verbose) {
        printf("Total %s score of %d for %s\n", heuristic_strs[i],
               get(score[c][i]), color_to_str(c));
      }
      update_ev_score(&total_score[c], bonus);
      if (verbose) {
        printf("Final %s contribution of %d for %s\n", heuristic_strs[i],
               get(bonus), color_to_str(c));
      }
    }
  }

  int32_t tot = get(total_score[WHITE]) - get(total_score[BLACK]);

  #if !DET
    if (RANDOMIZE) {
      // seed rand_r with a value of 1, as per
      // https://linux.die.net/man/3/rand_r
      static __thread unsigned int seed = 1;
      int z = rand_r(&seed) % (RANDOMIZE * 2 + 1);
      int randomness = z - RANDOMIZE;
      tot = tot + randomness;
      if (verbose) {
        printf("Randomness of %d added\n",
              randomness * (1 - 2 * color_to_move_of(p)));
      }
    }
  #endif

  if (color_to_move_of(p) == BLACK) {
    tot = -tot;
  }

  return tot / EV_SCORE_RATIO;
}
