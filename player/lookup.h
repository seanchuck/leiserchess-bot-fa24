// Copyright (c) 2022 MIT License by 6.172 / 6.106 Staff

#ifndef LOOKUP_H
#define LOOKUP_H

#define OPEN_BOOK_DEPTH 5

// NOTE: THESE WERE CALCULATED WITH GO DEPTH 9, TRYING EMPIRICALLY FOUND POSIITONS

// each 2 is a (move_history, best_move)
int lookup_sizes[OPEN_BOOK_DEPTH] = {2, 14, 36, 88, 144};

// Move histories are paired with their best moves in the lookup tables
// IE: lookup_table_depth_n[] = {move_history1, best_move1, move_history2,
// best_move2, ...}
// a move history is the concatenation of the move strings, e.g.
// a lookup_table_depth_3[] could look like: {"move1move2", "move3", ...}
const char* lookup_table_depth_1[] = {
    "", "d2U"
    };
const char* lookup_table_depth_2[] = {
    "d2U", "b5U", 
    "d0U", "d5L", 
    "d0R", "b7R", 
    "a3b4", "b7R", 
    "b2R", "b7R", 
    "e3d4", "b7R", 
    "c3U", "b5U"};
    
const char* lookup_table_depth_3[] = {
    "d2Ub5U", "c3b4", 
    // "d0Ub7U", "e3U", 
    // "d0Ue4d3", "e3U", 
    // "d0Ud5L", "g3f4", 
    // "d0Rb7R", "a3b4", 
    // "a3b4b7R", "c3R", 
    // "b2Ra4b3", "d2L", 
    "d2Uf5L", "f2e1", 
    // "d0Ub5c6", "a3a5",
    // "d0Ua4L", "e3U", 
    // "e3d4a4b3", "d2U", 
    "d2Ue4U", "d0U", 
    // "c3Ub5U", "d2L", 
    // "e3d4b7R", "c3U", 
    // "d0c1a4b3", "c1L", 
    "d2Ub5c6", "d0U", 
    // "d0Ud5e6", "c3R", 
    // "d0Rc4d3", "c3R"
    };
const char* lookup_table_depth_4[] = {
//     "d2Ub5Uf2L", "e4d3", 
//     "d2Ub5Ua3b4", "b7R", 
//     "d2Ub5Uf2e1", "f5e6", 
//     "d2Ub5Uc3b4", "b7R", 
//     "d0Ub7Ue3U", "a4L", 
//     "d0Ue4d3e3U", "a4b3", 
//     "d0Ud5Lg3f4", "a4b3", 
//     "d0Rb7Ra3b4", "e4d3", 
//     "d2Ub5Ud0R", "a4b3", 
//     "b2Ra4b3e3d4", "b7R", 
//     "a3b4b7Re3d4", "b5c6", 
//     "d0Ud5Lf2R", "g4f3", 
//     "d0Rb7Rc3R", "f5e6", 
//     "a3b4b7Rd0R", "e4d3",
//     "d2Uf5Lf2e1", "b7R", 
//     "d2Ue4Ud0U", "f5L", 
//     "d0Ua4Le3U", "b7U", 
//     "c3Ub5Ud0e1", "b7U", 
//     "d0Rb7Re3d4", "f5e6",
//     "d0Ue4d3c3U", "a4b3",
//     "d2Ub5Ue3d4", "b7R",
//     "e3d4a4b3d2U", "b5U",
//     "d0Ub5c6c3R", "a4b3", 
//     "d2Uf5Lc3U", "a4b3", 
//     "d2Ub5c6d0U", "f5e6", 
//     "e3d4b7Ra3b4", "f5e6",
//     "d0c1a4b3c3U", "b5R", 
//     "d0Ub5c6e3U", "a4b3", 
//     "d2Ub5Uh2g1", "b7R", 
//           "d0Ud5e6e3R", "e4d5", 
//           "d0Rc4d3d0c1", "a4b3",
//            "e3d4b7Rd0R", "f5e6",
//             "c3b4b7Rd0c1", "e4U",
//              "e3d4a4b3d4d6", "b7R",
//               "e3d4a4b3a3b4", "c4a4",
//                "e3d4b7Rf2e3", "f5e6", 
//                "d0Ua4Ld0c1", "b5R", 
//                "d2Ub5Ug3f4", "e4d3", 
//                "d0Ub5c6a3b4", "b7R", 
//                "a3b4b7Rc3R", "c4b3",
//                 "a3b4b7Rd0L", "e4d3",
//                  "c3Rb5Ue3d4", "b7U", 
//                  "d0Ra4b3b2c1", "b5R",
//                   "d0Ud5c6c3R", "e4d5"
//     };
'd2Ub5Uf2L', 'e4d3', 'd2Ub5Ua3b4', 'b7R', 'd2Ub5Uf2e1', 'f5e6', 'd2Ub5Uc3b4', 'b7R', 'd0Ue4d3e3U', 'b7R', 'd0Ub7Ue3U', 'a4L', 'd0Ud5Lg3f4', 'f5e6', 'd0Rb7Ra3b4', 'e4d3', 'a3b4b7Re3d4', 'f5e6', 'd2Ub5Ud0R', 'a4b3', 'd0Ua4Le3U', 'b7U', 'b2Ra4b3e3d4', 'b7R', 'd0Ud5Lf2R', 'g4f3', 'd0Rb7Rc3R', 'a4b3', 'd2Uf5Lf2e1', 'b7R', 'd0Ub7Uc3U', 'a4L', 'd2Ub5Ue3d4', 'b7R', 'a3b4b7Rd0R', 'e4d3', 'e3d4a4b3d2U', 'b5U', 'd0Ud5e6e3R', 'e4d5', 'd2Ue4Ud0U', 'f5L', 'c3Ub5Ud0e1', 'b7U', 'd0Rb7Re3d4', 'a4b3', 'd0Ue4d3c3U', 'a4b3', 'd0Ub5c6c3R', 'a4b3', 'd2Ub5Uh2g1', 'b7R', 'd2Uf5Lc3U', 'a4b3', 'd0Rc4d3d0c1', 'a4b3', 'd2Ub5c6d0U', 'f5e6', 'd2Uf5Lc3b4', 'b7R', 'e3d4b7Ra3b4', 'f5e6', 'd0c1a4b3c3U', 'b5R', 'e3d4b7Rf2e3', 'f5e6', 'd0Ub5c6e3U', 'a4b3', 'd0Ud5c6c3R', 'e4d5', 'd2Ub5Uh2L', 'a4b3', 'e3d4b7Rd0R', 'a4b3', 'c3b4b7Rd0c1', 'd5c6', 'e3d4a4b3d4d6', 'b7R', 'e3d4a4b3a3b4', 'c4a4', 'd0Ua4Ld0c1', 'b5R', 'd2Ub5Ug3f4', 'e4d3', 'd0Ub5c6a3b4', 'b7R', 'a3b4b7Rc3R', 'c4b3', 'a3b4b7Rd0L', 'c4b3', 'c3Rb5Ue3d4', 'b7U', 'd0Ra4b3b2c1', 'b5R', 'd0c1a4b3c1L', 'b7R', 'd0Rc4d3e3d4', 'd3d1', 'd0Re4d3d0c1', 'b5R', 'a3b4e4d3d0c1', 'b7R', 'd2Ub5Ue3f4', 'c4d3', 'd0Ud5e6c3R', 'e4d5', 'c3b4b7Rd0R', 'f5e6', 'c3Ub5Ud2U', 'a4b3', 'c3b4b7Rd2L', 'f5e6'};

const char* lookup_table_depth_5[] = {
    'd2Ub5Uf2Le4d3', 'd0U', 'd2Ub5Ua3b4b7R', 'f2e1', 'd2Ub5Uf2e1f5e6', 'h2g1', 'd2Ub5Uf2Lc4d3', 'f2e1', 'd2Ub5Uc3b4b7R', 'f2e1', 'd2Ub5Uc3b4e4d3', 'f2e1', 'd2Ub5Uf2Ld5R', 'd0U', 'd2Ub5Uf2Ld5c6', 'g3f4', 'd2Ub5Ud0Ra4b3', 'b2c1', 'd2Ub5Ud0Rb7R', 'a3b4', 'd2Uf5Lf2e1b7R', 'd0U', 'd2Ub5Ue3d4b7R', 'f2L', 'd2Ub5Uf2Ld5e6', 'e3f4', 'd2Ue4Ud0Ua4b3', 'g3U', 'd2Uf5Lf2e1h5g6', 'd0U', 'd2Ub5Uh2g1b7R', 'f2e1', 'd2Ub5c6d0Ua4b3', 'f2e1', 'd2Uf5Lc3b4b7R', 'd0U', 'd2Uf5Lc3Ua4b3', 'f2e1', 'd2Ub5Uh2La4b3', 'f2e1', 'd2Ub5Ud0Re4d3', 'c3b4', 'd2Ub5Ue3d4a4b3', 'f2L', 'd2Ub5Ug3f4c4d3', 'a3b4', 'd2Uf5Lc3Ub7R', 'd0U', 'd2Ub5Uf2Lb7R', 'd0U', 'd2Ub5Uf2e1d5c6', 'h2g1', 'd2Ub5Ue3f4c4d3', 'a3b4'
};
    // "d2Ub5Ua3b4b7R", "e3d4", 
    // "d2Ub5Uf2Le4d3", "d0U", 
    // "d2Ub5Uf2e1f5e6", "g3h4", 
    // "d2Ub5Uf2Lc4d3", "f2e1", 
    // "d0Ub7Ue3Ua4L", "d0e1",
    //  "d2Ub5Uc3b4b7R", "b4b6",
    //   "d2Ub5Uf2Ld5R", "c3b4",
    //    "d0Ue4d3e3Ub7R", "c3R",
    //     "d0Ue4d3e3Ua4b3", "c3R",
    //      "d2Ub5Uc3b4e4d3", "f2e1", 
    //      "d0Rb7Ra3b4e4d3", "d2c1",
    //       "d0Ud5Lg3f4a4b3", "c3b4",
    //        "d2Ub5Uf2Ld5c6", "g3f4",
    //         "b2Ra4b3e3d4b7U", "c3U",
    //          "d0Ud5Lg3f4f5g4", "h2g3",
    //           "d0Ud5Lg3f4f5e6", "h2g3", 
    //           "d0Ud5Lf2Rg4f3", "h2g1", 
    //           "a3b4b7Re3d4b5c6", "g3f4",
    //            "d2Ub5Ud0Ra4b3", "c3b4", 
    //            "d2Ub5Ud0Rb7R", "a3b4",
    //             "d0Rb7Rc3Ra4b3", "d0R",
    //              "a3b4b7Rd0Re4d3", "g3L",
    //               "d2Ue4Ud0Ua4b3", "g3U",
    //                "d0Ua4Le3Ub7U", "d0e1",
    //                 "c3Ub5Ud0e1b7U", "a3b4",
    //                  "d0Ub7Ue3Uc4L", "e3d2", 
    //                  "d0Ue4d3c3Ua4b3", "c3e3",
    //                   "d2Ub5Uf2Ld5e6", "e3f4", 
    //                   "d2Uf5Lf2e1b7R", "d0U", 
    //                   "d0Ub7Ue3Ue4d3", "b2R", 
    //                   "a3b4b7Re3d4h5g6", "d0L",
    //                    "a3b4b7Re3d4f5e6", "g3f4", 
    //                    "e3d4a4b3d2Ub5U", "f2L",
    //                    "d2Ub5c6d0Ua4b3", "f2e1",
    //                     "d0Rb7Re3d4f5e6", "f2R",
    //                      "d0Rb7Re3d4a4b3", "d4d6", 
    //                      "e3d4b7Ra3b4f5e6", "d0c1",
    //                       "d2Ub5Ue3d4b7R", "f2L",
    //                        "d0Ub5c6e3Uc4U", "e3d4", 
    //                        "d2Ub5Uh2g1b7R", "f2e1",
    //                         "d2Uf5Lc3Ua4b3", "g3f4",
    //                          "d0Ud5Lg3f4b7R", "e3U",
    //                           "d0Ud5Lg3f4f5g6", "h2g3", 
    //                           "d0Ud5e6e3Re4d5", "g3f4", 
    //                           "d0Rc4d3d0c1b7R", "c3R", 
    //                           "d0Ub5c6c3Ra4b3", "c3d2", 
    //                           "d2Uf5Lf2e1h5g6", "d0U", 
    //                           "d2Ub5Ue3d4a4b3", "f2L", 
    //                           "d0c1a4b3c3Uc4L", "d2U", 
    //                           "e3d4b7Rd0Rf5e6", "f2L", 
    //                           "c3b4b7Rd0c1d5c6", "c1L", 
    //                           "e3d4a4b3d4d6b7R", "d2L", 
    //                           "e3d4a4b3a3b4c4a4", "d2U",
    //                            "e3d4b7Rf2e3a4b3", "b2c1", 
    //                            "d0Ub5c6c3Rb7R", "a3a5", 
    //                            "d0Rb7Rc3Rb5U", "e3d4", 
    //                            "d0Ua4Ld0c1c4b3", "c1d0",
    //                             "d2Ub5Ug3f4c4d3", "a3b4",
    //                              "d0Ub5c6a3b4e4d3", "e3U", 
    //                              "a3b4b7Rc3Rc4b3", "d2L", 
    //                              "a3b4b7Re3d4b7a6", "d2U", 
    //                              "d0Rb7Rc3Rf5e6", "a3b4", 
    //                              "a3b4b7Rd0Le4d3", "d0c1",
    //                               "d2Uf5Lc3Ub7R", "d0U", 
    //                               "c3Rb5Ue3d4b7U", "f2e3",
    //                                "d0c1a4b3c3Ub5R", "c1U",
    //                                 "d2Ub5Uf2Lb7R", "d0U", 
    //                                 "d0Ra4b3b2c1d5U", "d2L",
    //                                  "d2Ub5Uf2e1d5c6", "h2g1", 
    //                                  "d0Ud5c6c3Re4d5", "f2R",
    //                                   "d0c1a4b3c1Le4R", "e3d4", 
    //                                   "d0Rb7Rc3Re4U", "e3d4"
    // };


const char** lookup_tables[OPEN_BOOK_DEPTH] = {
  lookup_table_depth_1,
  lookup_table_depth_2,
  lookup_table_depth_3,
  lookup_table_depth_4,
  lookup_table_depth_5,
  };

#endif  // LOOKUP_H