// Copyright (c) 2022 MIT License by 6.172 / 6.106 Staff

#ifndef LOOKUP_H
#define LOOKUP_H

#define OPEN_BOOK_DEPTH 5

// NOTE: THESE WERE CALCULATED WITH GO DEPTH 9, TRYING EMPIRICALLY FOUND POSIITONS

int lookup_sizes[OPEN_BOOK_DEPTH] = {2, 8, 10, 16, 16};

// Move histories are paired with their best moves in the lookup tables
// IE: lookup_table_depth_n[] = {move_history1, best_move1, move_history2,
// best_move2, ...}
// a move history is the concatenation of the move strings, e.g.
// a lookup_table_depth_3[] could look like: {"move1move2", "move3", ...}
const char* lookup_table_depth_1[] = {
  "", "d2U",
  };
const char* lookup_table_depth_2[] = {
  "d0U", "d5L",
  "d0R", "b7R",
  "a3b4", "b7R",
  "d2U", "b5U",
  };
const char* lookup_table_depth_3[] = {
  "d0Ue4d3", "e3U",
  "d0Ud5L", "g3f4",
  "d0Rb7R", "a3b4",
  "a3b4b7R", "e3d4",
  "d2Ub5U", "c3b4",
  };
const char* lookup_table_depth_4[] = {
  "d2Ub5Ua3b4", "b7R",
  "d2Ub5Uf2e1", "f5e6",
  "d2Ub5Uf2L", "e4d3",
  "d0Ue4d3e3U", "b7R",
  "d0Ud5Lg3f4", "a4b3",
  "d0Rb7Ra3b4", "e4d3",
  "a3b4b7Re3d4", "f5e6",
  "d2Ub5Uc3b4", "b7R",
  };
const char* lookup_table_depth_5[] = {
  "d2Ub5Ua3b4b7R", "f2e1",
  "d2Ub5Uf2e1f5e6", "h2g1",
  "d2Ub5Uf2Le4d3", "d0U",
  "d0Ue4d3e3Ub7R", "c3R",
  "d0Ud5Lg3f4a4b3", "c3b4",
  "d0Rb7Ra3b4e4d3", "d2c1",
  "a3b4b7Re3d4f5e6", "g3f4",
  "d2Ub5Uc3b4b7R", "f2e1",
  };

const char** lookup_tables[OPEN_BOOK_DEPTH] = {
  lookup_table_depth_1,
  lookup_table_depth_2,
  lookup_table_depth_3,
  lookup_table_depth_4,
  lookup_table_depth_5,
  };

#endif  // LOOKUP_H