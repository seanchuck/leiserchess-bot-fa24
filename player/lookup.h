// Copyright (c) 2022 MIT License by 6.172 / 6.106 Staff

#ifndef LOOKUP_H
#define LOOKUP_H

// #define OPEN_BOOK_DEPTH 2
#define OPEN_BOOK_DEPTH 3

// NOTE: THESE WERE CALCULATED WITH GO DEPTH 9-10

// int lookup_sizes[OPEN_BOOK_DEPTH] = {2, 6};
// int lookup_sizes[OPEN_BOOK_DEPTH] = {2, 6, 6, 2};
int lookup_sizes[OPEN_BOOK_DEPTH] = {2, 6, 6};


// Move histories are paired with their best moves in the lookup tables
// IE: lookup_table_depth_n[] = {move_history1, best_move1, move_history2,
// best_move2, ...}
// a move history is the concatenation of the move strings, e.g.
// a lookup_table_depth_3[] could look like: {"move1move2", "move3", ...}
const char* lookup_table_depth_1[] = {"", "d2U"};
const char* lookup_table_depth_2[] = {"d2U", "b5U", "d0U", "d5L", "d0R", "b7R"};
const char* lookup_table_depth_3[] = {"d2Ub5U", "c3b4", "d0Ud5L", "g3f4", "d0Rb7R", "a3b4"};
// const char* lookup_table_depth_4[] = {"d2Ub5Uc3b4", "b7R"};

const char** lookup_tables[OPEN_BOOK_DEPTH] = {lookup_table_depth_1,
                                               lookup_table_depth_2,
                                               lookup_table_depth_3,
                                               };

#endif  // LOOKUP_H
