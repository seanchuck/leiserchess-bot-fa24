// Copyright (c) 2022 MIT License by 6.172 / 6.106 Staff

#ifndef LOOKUP_H
#define LOOKUP_H

#define OPEN_BOOK_DEPTH 9

// NOTE: THESE WERE CALCULATED WITH GO DEPTH 9, TRYING EMPIRICALLY FOUND POSIITONS

// each 2 is a (move_history, best_move)
int lookup_sizes[OPEN_BOOK_DEPTH] = {2, 14, 36, 88, 144, 0, 220, 602, 536};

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
  'd2Ub5Uf2L', 'e4d3', 'd2Ub5Ua3b4', 'b7R', 'd2Ub5Uf2e1', 'f5e6', 'd2Ub5Uc3b4', 'b7R', 'd0Ue4d3e3U', 'b7R', 'd0Ub7Ue3U', 'a4L', 'd0Ud5Lg3f4', 'f5e6', 'd0Rb7Ra3b4', 'e4d3', 'a3b4b7Re3d4', 'f5e6', 'd2Ub5Ud0R', 'a4b3', 'd0Ua4Le3U', 'b7U', 'b2Ra4b3e3d4', 'b7R', 'd0Ud5Lf2R', 'g4f3', 'd0Rb7Rc3R', 'a4b3', 'd2Uf5Lf2e1', 'b7R', 'd0Ub7Uc3U', 'a4L', 'd2Ub5Ue3d4', 'b7R', 'a3b4b7Rd0R', 'e4d3', 'e3d4a4b3d2U', 'b5U', 'd0Ud5e6e3R', 'e4d5', 'd2Ue4Ud0U', 'f5L', 'c3Ub5Ud0e1', 'b7U', 'd0Rb7Re3d4', 'a4b3', 'd0Ue4d3c3U', 'a4b3', 'd0Ub5c6c3R', 'a4b3', 'd2Ub5Uh2g1', 'b7R', 'd2Uf5Lc3U', 'a4b3', 'd0Rc4d3d0c1', 'a4b3', 'd2Ub5c6d0U', 'f5e6', 'd2Uf5Lc3b4', 'b7R', 'e3d4b7Ra3b4', 'f5e6', 'd0c1a4b3c3U', 'b5R', 'e3d4b7Rf2e3', 'f5e6', 'd0Ub5c6e3U', 'a4b3', 'd0Ud5c6c3R', 'e4d5', 'd2Ub5Uh2L', 'a4b3', 'e3d4b7Rd0R', 'a4b3', 'c3b4b7Rd0c1', 'd5c6', 'e3d4a4b3d4d6', 'b7R', 'e3d4a4b3a3b4', 'c4a4', 'd0Ua4Ld0c1', 'b5R', 'd2Ub5Ug3f4', 'e4d3', 'd0Ub5c6a3b4', 'b7R', 'a3b4b7Rc3R', 'c4b3', 'a3b4b7Rd0L', 'c4b3', 'c3Rb5Ue3d4', 'b7U', 'd0Ra4b3b2c1', 'b5R', 'd0c1a4b3c1L', 'b7R', 'd0Rc4d3e3d4', 'd3d1', 'd0Re4d3d0c1', 'b5R', 'a3b4e4d3d0c1', 'b7R', 'd2Ub5Ue3f4', 'c4d3', 'd0Ud5e6c3R', 'e4d5', 'c3b4b7Rd0R', 'f5e6', 'c3Ub5Ud2U', 'a4b3', 'c3b4b7Rd2L', 'f5e6'
};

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

// TODO: Ben's moves
const char* lookup_table_depth_6[] = {};

const char* lookup_table_depth_7[] = {
  'd2Ub5Uf2Le4d3d0Ud3d1', 'c3U', 'd2Ub5Uf2e1f5e6h2g1e4d3', 'd0U', 'd2Ub5Ua3b4b7Re3d4f5e6', 'g3f4', 'd2Ub5Ua3b4b7Rf2e1f5e6', 'h2g1', 'd2Ub5Uf2e1f5e6a3b4b7R', 'h2g1', 'd2Ub5Uf2Lc4d3d0Ud3d1', 'e3d4', 'd2Ub5Ua3b4b7Rd0Re4d3', 'f2e1', 'd2Ub5Ua3b4b7Re3d4c4b3', 'b4L', 'd2Ub5Uc3b4b7Rb4b6b7a6', 'a3a5', 'd2Ub5Uf2Lc4d3f2e1h5g6', 'd0U', 'd2Ub5Uf2e1f5e6c3b4b7R', 'b4b6', 'd2Ub5Uf2Ld5c6e3f4c4d3', 'f2e1', 'd2Ub5Uf2Ld5Rc3b4b7U', 'd0U', 'd2Ub5Uf2Le4d3d0Ub7R', 'f2e1', 'd2Ub5Uc3b4b7Rf2Le4d3', 'd0L', 'd2Ub5Uc3b4b7Rb4b6f5e6', 'd0c1', 'd2Ub5Uf2Ld5Rd0Ub7U', 'c3b4', 'd2Ub5Uc3b4e4d3d0c1c4b3', 'b4b6', 'd2Ub5Uf2e1f5e6h2g1a4b3', 'd0U', 'd2Ub5Uf2Ld5c6g3f4e4d3', 'c3U', 'd2Ub5Uc3b4e4d3d2c3d5c6', 'd0U', 'd2Ub5Uf2e1f5e6a3b4e4d3', 'h2L', 'd2Ub5Uf2e1f5e6h2g1b7R', 'd0U', 'd2Ub5Ua3b4b7Re3d4e4d3', 'c3e3', 'd2Ub5Uf2Lc4d3f2e1f5e6', 'a3b4', 'd2Ub5Uc3b4b7Rf2e1d5c6', 'h2g1', 'd2Ub5Ud0Rb7Ra3b4e4d3', 'd0c1', 'd2Ub5Uc3b4e4d3d0c1c4U', 'c1U', 'd2Ub5Ua3b4b7Re3d4a4b3', 'c3a3', 'd2Ub5Uf2e1f5e6h2Ld5c6', 'g3h4', 'd2Ub5Uf2Lc4d3d0Ub7R', 'f2e1', 'd2Ub5Uf2e1f5e6g3f4b7R', 'h2g1', 'd2Ub5Ua3b4b7Re3f4f5e6', 'd0R', 'd2Ub5Uc3b4e4d3b4b6d3d1', 'd0c1', 'd2Ub5Uc3b4b7Rf2e1f5e6', 'b4b6', 'd2Ub5Ua3b4b7Rg3f4e4d3', 'f2e1', 'd2Uf5Lf2e1b7Rd0Uh5g6', 'h2g1', 'd2Ub5Uc3b4e4d3f2e1d3U', 'b4L', 'd2Ub5Uf2e1f5e6g3f4a4b3', 'h2g1', 'd2Ub5Uf2Le4d3d0Ud5R', 'f2e1', 'd2Ub5Uf2Ld5Ra3b4b7U', 'd0U', 'd2Ub5Uf2Lc4d3f2e1d3L', 'e3L', 'd2Ub5Uf2Lc4d3b2c1a4a2', 'd0U', 'd2Ub5Ua3b4b7Rg3f4g4h3', 'f2e1', 'd2Ub5Ua3b4b7Re3f4b7a6', 'b4L', 'd2Ub5Uc3b4e4d3f2e1g4h3', 'd0U', 'd2Uf5Lf2e1h5g6d0Ub7R', 'h2g1', 'd2Ub5Ud0Ra4b3f2e1f5e6', 'c3b4', 'd2Ub5Uf2Lc4d3d0Ud5R', 'f2e1', 'd2Ub5Ud0Ra4b3b2c1e4d3', 'g3f4', 'd2Ub5Uf2Ld5e6e3f4c4d3', 'a3b4', 'd2Ub5Ud0Ra4b3g3f4b3b1', 'c3b4', 'd2Ub5Uh2g1b7Rf2e1e4d3', 'd0U', 'd2Ub5Uf2e1f5e6g3h4b7R', 'h2g3', 'd2Ub5Uf2Le4d3a3b4d3d1', 'd0U', 'd2Ub5Ue3d4b7Ra3b4f5e6', 'g3f4', 'd2Uf5Lc3b4b7Rg3h4e4d3', 'd0c1', 'd2Ue4Ud0Ua4b3g3Ub7c6', 'c3c5', 'd2Ue4Ud0Ua4b3g3Ub3b1', 'g3f4', 'd2Ub5Ua3b4b7Re3f4c4d3', 'f2e1', 'd2Ub5Uf2Ld5e6g3f4e4d3', 'a3b4', 'd2Uf5Lc3Ua4b3f2e1b7R', 'd0U', 'd2Ub5Ua3b4b7Re3f4c4b3', 'f4U', 'd2Ub5Ud0Ra4b3f2Re4d3', 'b2c1', 'd2Ub5Uc3b4b7Rf2e1h5g6', 'h2L', 'd2Ub5Uh2La4b3f2e1d5R', 'c3b4', 'd2Ub5Uf2Lc4d3b2c1d5c4', 'd0U', 'd2Ub5Ua3b4b7Re3f4g4h3', 'f4U', 'd2Ub5Uf2Ld5Rd0Ue4d3', 'f2e1', 'd2Ub5Ue3d4a4b3f2Lc4d3', 'b2c1', 'd2Ub5Ue3d4b7Rf2e3f5e6', 'c3b4', 'd2Ue4Ud0Ua4b3g3Ue4d5', 'e3U', 'd2Ub5Ug3f4c4d3f4f6b7R', 'd2c1', 'd2Ub5Uf2Lc4d3f2e1b7R', 'd0U', 'd2Ub5Uc3b4b7Rg3f4e4d3', 'd0c1', 'd2Uf5Lc3Ub7Rd0Ua4b3', 'g3f4', 'd2Ub5Uf2e1f5e6a3b4c4b3', 'b4b6', 'd2Ub5Uf2Le4d3a3b4d5c6', 'g3f4', 'd2Ub5Uc3b4e4d3b4b6g4f3', 'd2c3', 'd2Ub5Uf2Lc4d3f2e1a4b3', 'a3b4', 'd2Ub5Ud0Ra4b3b2c1b3c2', 'c1b2', 'd2Ub5Uf2Lb7Rd0Ue4d3', 'f2e1', 'd2Ub5Uf2e1f5e6h2Lb7R', 'd0U', 'd2Ub5c6d0Ua4b3f2e1b3b1', 'c3U', 'd2Ub5c6d0Ua4b3f2e1g4h3', 'e3e5', 'd2Ub5c6d0Ua4b3f2e1c6U', 'e3e5', 'd2Ub5Uf2e1d5c6h2g1b7R', 'd0U', 'd2Ub5Ua3b4b7Re3d4h5g6', 'b4L', 'd2Ub5Uc3b4b7Rf2Lg4h3', 'd0U', 'd2Ub5Ue3d4b7Rf2Lc4d3', 'd0U', 'd2Ub5Ud0Ra4b3f2Le4d3', 'b2c1', 'd2Ub5Uf2Lc4d3b2c1d3U', 'a3b4', 'd2Ub5Uc3b4b7Rf2Ld5c6', 'd0U', 'd2Ub5Uf2Ld5c6g3f4b7R', 'a3b4', 'd2Ub5Uf2e1f5e6g3h4a4b3', 'h4U', 'd2Ub5Uf2Ld5Ra3b4e4d3', 'b2c1', 'd2Ub5Uc3b4e4d3d0c1d5e4', 'b4b6', 'd2Ub5Ua3b4b7Re3f4e4d3', 'c3e3', 'd2Ub5Ua3b4b7Rf2e1h5g6', 'h2g1', 'd2Ub5Uf2Le4d3a3b4b7R', 'b2c1', 'd2Ub5Ue3f4c4d3a3b4d3d1', 'd0L', 'd2Ub5Ud0Re4d3f2e1f5e4', 'a3b4', 'd2Ub5Ud0Re4d3c3b4d3d1', 'd0c1', 'd2Ub5Uf2Lc4d3f2e1d5c4', 'c3b4', 'd2Ub5Uc3b4e4d3d0c1c4L', 'c1U', 'd2Ub5Uc3b4e4d3f2e1d5c6', 'h2g1', 'd2Ub5Uf2e1f5e6h2g1c4b3', 'd0U', 'd2Ub5Uc3b4e4d3d0c1d3d1', 'c1U', 'd2Ub5Ua3b4b7Rf2Le4d3', 'b2c1', 'd2Ub5Uc3b4e4d3d0Lb7R', 'd0c1'
};

const char* lookup_table_depth_8[] = {
  'd2Ub5Uf2Le4d3d0Ud3d1c3U', 'c4b3', 'd2Ub5Uf2e1f5e6h2g1e4d3d0U', 'b7R', 'd0Ub7Ue3Ua4Ld0e1d5e4e1R', 'c4d5', 'd2Ub5Ua3b4b7Rf2e1f5e6h2g1', 'e4d3', 'd2Ub5Ua3b4b7Re3d4f5e6g3f4', 'd5c6', 'd2Ub5Uf2Lc4d3d0Ud3d1e3d4', 'g4h3', 'd2Ub5Ua3b4b7Rd0Re4d3f2e1', 'f5e6', 'd0Ue4d3e3Ub7Rc3Ra4b3d0c1', 'd5e4', 'd2Ub5Uc3b4b7Rb4b6b7a6a3a5', 'g4h3', 'd2Ub5Ua3b4b7Re3d4c4b3b2c1', 'f5e6', 'd2Ub5Uf2e1f5e6a3b4b7Rh2g1', 'e4d3', 'd2Ub5Uf2Le4d3d0Ud3d1c3b4', 'b7R', 'd2Ub5Uf2Lc4d3f2e1h5g6d0U', 'b7R', 'd0Ue4d3e3Ua4b3c3Rb7Rd0c1', 'd5e4', 'd2Ub5Uf2e1f5e6c3b4b7Rb4b6', 'b7a6', 'd2Ub5Uf2Ld5c6e3f4c4d3b2c1', 'a4a2', 'd2Ub5Ua3b4b7Re3d4f5e6f2e1', 'e4d3', 'd2Ub5Ua3b4b7Rf2e1f5e6h2L', 'd5c6', 'd2Ub5Uc3b4b7Rf2Le4d3d0U', 'd3d1', 'd2Ub5Uf2Le4d3d0Ub7Rc3U', 'a4b3', 'd2Ub5Uc3b4b7Rb4b6f5e6f2L', 'e4d3', 'd2Ub5Uf2Ld5Rc3b4b7Ub4b6', 'e4d3', 'd0Ub7Ue3Ua4Ld0e1f5e4c3R', 'g4R', 'd0Ua4Le3Ub7Ud0e1d5e4e1R', 'c4d5', 'd2Ub5Uf2e1f5e6h2g1a4b3d0U', 'e4d3', 'd2Ub5Uf2Ld5Rd0Ub7Uc3b4', 'd5c6', 'd2Ub5Uf2e1f5e6a3b4b7Rd0R', 'c4b3', 'd2Ub5Uc3b4e4d3d0c1c4b3b4b6', 'b7U', 'd2Ub5Uc3b4e4d3d2c3d5c6d0U', 'f5e4', 'd0Ud5Lg3f4f5e6h2g3b7Re3U', 'a4b3', 'd0Rb7Ra3b4e4d3d0c1b7a6g3L', 'c4b3', 'd2Ub5Uf2Ld5Rc3b4b7Ud0U', 'd5c6', 'd2Ub5Uf2Ld5Rd0Ub7Ua3b4', 'c4d3', 'd2Ub5Uf2e1f5e6h2g1b7Rd0U', 'e4d3', 'd0Ud5Lg3f4f5g4h2g3a4b3c3R', 'e4f3', 'd2Ub5Ua3b4b7Re3d4e4d3c3e3', 'a4b3', 'd2Ub5Uf2Ld5c6g3f4e4d3d0L', 'b7R', 'd2Ub5Uf2Lc4d3f2e1f5e6a3b4', 'b7R', 'd0Ud5Lg3f4a4b3c3b4b3b1d0c1', 'b7U', 'd0Ud5Lg3f4a4b3c3b4e4d3e3U', 'b7R', 'd2Ub5Uc3b4b7Rf2e1d5c6h2g1', 'e4d5', 'd0Rb7Ra3b4e4d3d0c1b7a6g3h4', 'c4b3', 'b2Ra4b3e3d4b7Ud4d6b3Lb2c3', 'e4U', 'd2Ub5Uf2e1f5e6a3b4b7Re3d4', 'c4b3', 'd0Ub7Uc3Ua4Lc3d4c4Ld4d6', 'a4b3', 'd2Ub5Uf2Le4d3d0Ub7Rf2e1', 'a4b3', 'd2Ub5Ua3b4b7Re3d4a4b3c3a3', 'e4d3', 'd2Ub5Uc3b4e4d3d0c1c4b3d2c3', 'd3c4', 'd2Ub5Uf2e1f5e6a3b4b7Rh2L', 'e4U', 'd2Ub5Uc3b4e4d3d0c1c4Uc1U', 'b7U', 'd0Ud5Lg3f4a4b3c3b4b7Rd0c1', 'h5g6', 'd0Ud5Lg3f4a4b3c3b4e4d3e3d4', 'd3e2', 'd2Ub5Uf2e1f5e6g3f4b7Rh2g3', 'a4b3', 'd2Ub5Uf2e1f5e6h2Ld5c6h2g1', 'a4b3', 'd2Ub5Uc3b4b7Rf2Le4d3d0c1', 'd5c6', 'd0Ud5Lf2Rg4f3h2g1a4b3c3R', 'b3b1', 'd2Ub5Uc3b4e4d3b4b6d3d1d0c1', 'b7U', 'd2Ub5Uf2Le4d3d0Ud3d1a3b4', 'b7a6', 'd0Ud5Lg3f4a4b3c3b4f5g4d0c1', 'b7U', 'd2Ub5Ua3b4b7Re3f4f5e6d0R', 'e4L', 'd2Ub5Uc3b4b7Rf2e1f5e6b4b6', 'b7a6', 'd2Ub5Ua3b4b7Re3d4f5e6f2R', 'd5c6', 'd0Ue4d3e3Ua4b3c3Rd5e4d0c1', 'f5e6', 'd2Ub5Ua3b4b7Rg3f4e4d3f2e1', 'f5e6', 'd2Uf5Lf2e1b7Rd0Uh5g6h2g1', 'g4U', 'd0Ud5Lg3f4a4b3c3b4f5e6d0c1', 'b7U', 'd2Ub5Uc3b4e4d3f2e1d3Ub4b6', 'b7R', 'd2Ub5Ud0Rb7Ra3b4e4d3d0c1', 'b7c6', 'd0Rb7Rc3Ra4b3d0Rd5e6c3d4', 'f5e4', 'd2Ub5Uf2Lc4d3d0Ud3d1f2e1', 'd5c6', 'd0Ud5Lf2Rg4f3h2g1a4b3b2c1', 'b7R', 'd2Ub5Uf2e1f5e6g3f4a4b3h2g3', 'd5R', 'd2Ub5Uf2Lc4d3d0Ub7Rc3U', 'e4U', 'd2Ub5Ua3b4b7Rf2e1f5e6e3d4', 'c4b3', 'd2Ub5Uf2Ld5Ra3b4b7Ub4b6', 'e4d3', 'd2Ub5Uf2Ld5c6g3f4e4d3a3b4', 'd3d1', 'd0Ud5Lf2Rg4f3h2g1a4b3e3U', 'b3b1', 'd2Ub5Uf2e1f5e6a3b4e4d3g3h4', 'd3f3', 'd2Ub5Uc3b4b7Rb4b6f5e6f2e1', 'b7a6', 'd2Ub5Ud0Rb7Ra3b4e4d3f2e1', 'f5e6', 'd0Ub7Ue3Uc4Le3d2b7c6a3a5', 'g4U', 'd2Ub5Uf2Le4d3d0Ud5Rc3b4', 'd3d1', 'b2Ra4b3e3d4b7Ud4d6b3Lf2U', 'e4U', 'd2Ub5Uf2e1f5e6a3b4b7Rd0L', 'c4b3', 'd2Ub5Uf2Lc4d3b2c1a4a2d0U', 'b7R', 'd2Ub5Uc3b4b7Rb4b6f5e6d0c1', 'b7a6', 'd2Ub5Uf2Lc4d3f2e1d3Le3d4', 'd5c6', 'd2Ub5Ua3b4b7Rg3f4g4h3f2e1', 'c4d3', 'd0Ud5Lg3f4f5g6h2g3b7Rc3R', 'e4R', 'a3b4b7Re3d4b5c6d2Uf5e6g3f4', 'c4d3', 'd2Ub5Uf2e1f5e6h2g1e4d3a3b4', 'c4b3', 'd2Ub5Uc3b4e4d3f2e1g4h3d0U', 'b7R', 'd2Ub5Ua3b4b7Rd0Re4d3d0c1', 'b7c6', 'd2Ub5Uf2e1f5e6a3b4e4d3h2g1', 'c4b3', 'd2Uf5Lf2e1h5g6d0Ub7Rh2g1', 'a4b3', 'd0Ud5e6e3Re4d5g3f4a4b3b2c1', 'b7R', 'b2Ra4b3e3d4b7Ud4d6b3Lb2c1', 'c4U', 'd2Ub5Ud0Ra4b3b2c1e4d3g3f4', 'b7R', 'd2Ub5Uf2Ld5e6e3f4c4d3d0U', 'd3d1', 'd2Ub5Ua3b4b7Re3d4c4b3b4L', 'f5e6', 'd2Ub5Uf2Lc4d3d0Ub7Rf2e1', 'd3L', 'd0Ue4d3e3Ub7Rc3Rd5e4c3d2', 'd3d1', 'd2Ub5Uf2e1f5e6a3b4e4d3b4b6', 'd5U', 'd0Rc4d3d0c1b7Rc3Rd3Rd2e1', 'b7a6', 'a3b4b7Rd0Re4d3d0c1b7a6b4L', 'f5e6', 'd2Ub5Uf2Ld5c6e3f4c4d3d0U', 'd3d1', 'a3b4b7Re3d4b5c6d4Lc4b3d4c5', 'd5c4', 'd2Ub5Uf2Ld5c6e3f4c4d3g3h4', 'd3d1', 'd2Uf5Lc3b4b7Rg3h4e4d3d0c1', 'd3U', 'd0Ud5Lg3f4b7Re3Ue4g4f2R', 'a4b3', 'd2Ub5Uf2Ld5c6g3f4e4d3b2c1', 'a4a2', 'd0Ub7Ue3Ue4d3b2Rb7c6c3d2', 'd3L', 'a3b4b7Re3d4h5g6d0Lg4f3h2g1', 'b5c6', 'd2Ub5Uf2Lc4d3d0Ud5Rf2e1', 'b7U', 'd0Rb7Ra3b4e4d3d0c1b7a6g3U', 'c4b3', 'd0Ue4d3c3Ua4b3c3e3g4f3b2U', 'b7R', 'a3b4b7Re3d4f5e6g3f4g4f3d2U', 'f3f5', 'e3d4a4b3d2Ub5Ud0Rb3b1f2e3', 'd5c6', 'd0Ub5c6e3Uc4Ue3d4e4Lc3b4', 'a4b5', 'd2Ue4Ud0Ua4b3g3Ub7c6c3c5', 'e4d5', 'd2Ue4Ud0Ua4b3g3Ub3b1g3f4', 'c4b5', 'd2Ub5Ua3b4b7Re3f4c4d3f2e1', 'f5e6', 'd2Ub5Uf2e1f5e6a3b4b7Rb4b6', 'b7a6', 'a3b4b7Re3d4b5c6d2Uf5e6f2e1', 'd5U', 'd2Ub5Uh2g1b7Rf2e1e4d3a3b4', 'g4f3', 'd2Ub5Uf2e1f5e6g3h4b7Rh4U', 'a4b3', 'd2Ub5Uf2Ld5e6g3f4e4d3a3b4', 'd3d1', 'd2Uf5Lc3Ua4b3f2e1b7Rd0U', 'h5g6', 'd0Ud5Lg3f4b7Re3Uf5e6d0e1', 'a4b3', 'a3b4b7Re3d4b5c6d2Uf5e6f2e3', 'h5g6', 'd0Ud5e6e3Re4d5g3f4a4b3f2g3', 'f5e4', 'd0Ub5c6c3Ra4b3c3d2b3b1d0c1', 'c4b3', 'd0Ud5Lg3f4a4b3c3b4b3b1e3U', 'b7R', 'd0Rb7Rc3Ra4b3d0Re4d3d0c1', 'f5e4', 'd2Ub5Ua3b4b7Re3f4c4b3f2L', 'e4d3', 'd2Ub5Uf2Le4d3a3b4d3d1d0L', 'c4b3', 'd2Ub5Uf2e1f5e6a3b4e4d3d0c1', 'b7R', 'd2Ub5Uf2Le4d3d0Ud3d1g3f4', 'a4b3', 'd2Ub5Ua3b4b7Re3f4b7a6b4L', 'c4b3', 'a3b4b7Re3d4b5c6g3f4f5e6d0R', 'g4f3', 'd0Rb7Ra3b4e4d3g3f4d3d1d0c1', 'd1U', 'd0Ud5Lg3f4f5g4h2g3a4b3e3U', 'b3b1', 'd2Ub5Uh2La4b3f2e1d5Rd0U', 'b3b1', 'd0Ud5Lg3f4f5e6h2g3a4b3c3b4', 'b7R', 'd2Ub5Uf2Lc4d3b2c1d5c4a3b4', 'b7U', 'd2Ub5Ua3b4b7Re3f4g4h3f4U', 'c4d3', 'e3d4a4b3d2Ub5Uf2e3f5e6b2c1', 'b7R', 'd0Ud5Lg3f4a4b3c3b4b5Rb4b6', 'b7U', 'd0Ue4d3e3Ua4b3c3Rf5e6d0c1', 'd5e4', 'd2Ub5Uf2Le4d3d0Ud3d1e3U', 'd5e4', 'd0Ud5Lg3f4f5e6h2g3b7Rc3R', 'a4b3', 'd2Ub5Ud0Ra4b3f2e1f5e6a3b4', 'c4a4', 'a3b4b7Re3d4b5c6b2c1f5e6f2e3', 'c4U', 'd2Ub5Ue3d4a4b3f2Lc4d3d0U', 'd3d1', 'a3b4b7Rd0Re4d3d0c1b7a6g3L', 'c4b3', 'd0Rb7Re3d4f5e6g3f4a4b3b2c1', 'd5U', 'd0Rb7Re3d4a4b3b2c1f5e6f2R', 'g4f3', 'e3d4b7Ra3b4f5e6f2Ue6f7d0R', 'c4d3', 'd0Rb7Ra3b4e4d3d0c1b7a6c3U', 'd3c2', 'd0c1a4b3c3Uc4Ld2Rb5Ra3b4', 'c4a4', 'd0Ub7Ue3Ue4d3a3a5g4f3b2R', 'b7c6', 'd2Ub5Uc3b4e4d3d0c1c4Ug3f4', 'd3c2', 'd0Rb7Re3d4a4b3b2c1f5e6f2g1', 'c4d3', 'd0Rb7Re3d4f5e6f2Ra4b3b2c1', 'g4f3', 'e3d4b7Ra3b4f5e6f2e1e4d3c3e3', 'a4b3', 'e3d4b7Rd0Rf5e6g3f4a4b3b2c1', 'd5U', 'd2Ub5Ue3d4b7Rf2e3f5e6d2e1', 'h5g6', 'b2Ra4b3e3d4b7Ud4d6b3Ld2c1', 'e4R', 'c3b4b7Rd0c1d5c6c1Uc4b3c1b0', 'b5U', 'e3d4a4b3d4d6b7Rd0Rb7c6b2c1', 'c4U', 'a3b4b7Rd0Re4d3d0c1b7a6g3U', 'c4b3', 'e3d4a4b3a3b4c4a4d4Rb7Rd0U', 'e4U', 'd0Ue4d3c3Ua4b3c3e3f5e4b2c3', 'c4c2', 'e3d4b7Rf2e3a4b3d0Rf5e6b2c1', 'e4d3', 'd0Ub5c6c3Rb7Ra3a5g4f3f2e1', 'd5U', 'd2Ue4Ud0Ua4b3g3Ue4d5e3L', 'b3c2', 'a3b4b7Re3d4f5e6f2e1b5c6d4L', 'c4U', 'd0Rb7Rc3Rb5Ue3d4b7Rf2e3', 'f5e4', 'd0Ua4Ld0c1c4b3c1d0b7Ud0e1', 'e4d3', 'd2Ub5Ug3f4c4d3f4f6b7Rd0c1', 'b7a6', 'd0Rb7Ra3b4e4d3d0c1b7a6b4L', 'f5e6', 'd0Ub5c6a3b4e4d3c3Rb7Rd0c1', 'c4b3', 'a3b4b7Re3d4h5g6d2Uf5e6g3f4', 'g4R', 'd2Ub5Ud0Ra4b3g3f4b3b1f4U', 'c4d3', 'd2Ub5Ud0Ra4b3g3f4b3b1f4R', 'e4d3', 'a3b4b7Rc3Rc4b3d2Lb5c6d0U', 'b3b5', 'a3b4b7Re3d4b7a6d0Rc4Ud4d6', 'a4L', 'd0Rb7Rc3Ra4b3d0Rd5Lg3f4', 'e4g4', 'd2Ub5Uf2e1f5e6a3b4b7Rg3h4', 'e4U', 'd2Ub5Uf2Lc4d3f2e1b7Rd0U', 'd3L', 'd2Ub5Ua3b4b7Rf2e1f5e6d0R', 'c4b3', 'a3b4b7Rd0Re4d3g3f4d3d1d0c1', 'd1U', 'd0Rb7Rc3Rf5e6d0Rd5Rc3d4', 'd5e4', 'd2Ub5Ud0Ra4b3g3f4b3b1f4f6', 'e4d3', 'd2Ub5Uc3b4b7Rg3f4e4d3d0U', 'd3d1', 'd0Rb7Ra3b4e4d3d0c1b7c6g3f4', 'c4b3', 'd0Ue4d3e3Ua4b3c3Rd5e4g3f4', 'f5e6', 'a3b4b7Rd0Le4d3d0c1b7a6e3U', 'c4b3', 'd2Uf5Lc3Ub7Rd0Ua4b3g3f4', 'h5g6', 'd2Ub5Uf2e1f5e6a3b4c4b3b4b6', 'b7R', 'd2Ub5Uf2Le4d3a3b4d5c6g3f4', 'd3d1', 'e3d4a4b3d2Ub5Uf2Ld5e6g3f4', 'c4d3', 'c3Rb5Ue3d4b7Uf2e3f5e4h2R', 'c4d3', 'd2Ub5Uc3b4e4d3b4b6g4f3d2c3', 'b7U', 'd0c1a4b3c3Ub5Rc1Ub7Uc3b4', 'c4U', 'd2Ub5Uf2Lc4d3f2e1a4b3a3b4', 'd5c6', 'd2Ub5Ud0Ra4b3b2c1b3c2f2e1', 'h5g6', 'd2Ub5Uf2Lb7Rd0Ue4d3c3U', 'a4b3', 'd2Ub5Uf2e1f5e6h2Lb7Rd0U', 'd5U', 'd0Ra4b3b2c1d5Ud2Lc4d3a3b4', 'b3c4', 'd2Ub5c6d0Ua4b3f2e1b3b1c3U', 'b7R', 'd2Ub5c6d0Ua4b3f2e1g4h3e3e5', 'b7R', 'd2Ub5c6d0Ua4b3f2e1c6Ue3e5', 'h5g6', 'd2Ub5Ua3b4b7Re3f4b7a6f2e1', 'g4h3', 'd2Ub5Uf2e1d5c6h2g1b7Rd0U', 'e4d5', 'd0Ud5c6c3Re4d5f2Ra4b3c3d4', 'b3b1', 'd2Ub5Uf2Lc4d3f2e1d3Le3L', 'f5e6', 'd0c1a4b3c1Le4Rc3Ub5Rc1L', 'b7U', 'd2Ub5Uf2e1f5e6a3b4e4d3h2L', 'b7R', 'd2Ub5Ud0Ra4b3f2Re4d3b2c1', 'b7R', 'a3b4b7Re3d4b5c6g3f4c4d3d4c5', 'd5c4', 'd2Ub5Uc3b4b7Rf2e1h5g6h2g1', 'g4f3', 'd2Ub5Ud0Ra4b3f2e1f5e6g3h4', 'b3b1', 'd0Rb7Ra3b4e4d3d2c1b7a6c1R', 'f5e6', 'd2Ub5Ua3b4b7Re3d4h5g6d0L', 'f5e6', 'd2Ub5Uc3b4b7Rf2Lg4h3d0U', 'e4d3', 'd2Ub5Ue3d4b7Rf2Lc4d3d0U', 'd3d1', 'd2Ub5Uf2e1f5e6g3h4b7Rh2g3', 'e4U', 'd0Ud5Lg3f4a4b3e3Ub3b1d0e1', 'c4c2', 'd2Ub5Ud0Ra4b3f2Le4d3b2c1', 'b7R', 'd2Ub5Uf2Lc4d3b2c1d3Ua3b4', 'b7U', 'd2Ub5Uc3b4b7Rf2Ld5c6d0U', 'b7R', 'd0Rb7Rc3Re4Ue3d4f5e6g3f4', 'a4b3', 'a3b4b7Re3d4b5c6d2Ud5Ug3f4', 'f5e6', 'd2Ub5Uh2g1b7Rf2e1e4d3d0U', 'f5e6', 'd2Ub5Uf2Ld5c6g3f4b7Rd0U', 'e4d3', 'd2Ub5Uf2Le4d3a3b4d3d1d0U', 'b7a6', 'd0Ue4d3c3Ua4b3c3e3g4f3d0c1', 'b3U', 'd2Ub5Uf2Lc4d3f2e1h5g6a3b4', 'b7R', 'd2Ub5Ua3b4b7Re3f4b7a6f2e3', 'e4d3', 'd2Ub5Uf2e1f5e6g3h4a4b3h4R', 'e4d3', 'd2Ub5Uf2Ld5Ra3b4e4d3b2c1', 'b7U', 'd2Ub5Uc3b4e4d3d0c1d5e4b4b6', 'd3d1', 'd2Ub5Ua3b4b7Re3f4e4d3c3e3', 'a4b3', 'd0Rc4d3e3d4d5c4d2Uf5Ld2e3', 'd3d5', 'd0Re4d3d0c1f5e4c3Rd3d1c1U', 'a4b3', 'd2Ub5Uf2e1f5e6h2Ld5c6g3h4', 'a4b3', 'a3b4e4d3d0c1f5e4c3Ua4b3b4b6', 'b3b1', 'd2Ub5Uf2Ld5c6e3f4c4d3d0L', 'b7R', 'd2Ub5Ua3b4b7Rf2e1h5g6h2g1', 'e4d3', 'd0Ud5c6c3Re4d5f2Rb5Re3U', 'b7U', 'd0Ue4d3e3Ud5e4e3Rb7Rc3U', 'a4b3', 'd2Ub5Uc3b4b7Rf2e1h5g6h2L', 'e4d3', 'd2Ub5Uf2Le4d3d0Ub7Rc3b4', 'd3d1', 'd2Ub5Ud0Ra4b3f2e1f5e6h2g1', 'e4d3', 'd0Rb7Rc3Re4Ue3d4f5e6f2R', 'd5c6', 'a3b4b7Re3d4f5e6f2e1b5c6d2U', 'd5U', 'd2Ub5Uf2Le4d3a3b4b7Rb2c1', 'g4h3', 'd2Ub5Ud0Ra4b3f2Re4d3d2c1', 'b7R', 'a3b4b7Re3d4b5c6g3f4f5e6d0U', 'e4f3', 'd2Ub5Uf2e1f5e6h2g1a4b3c3b4', 'b7R', 'd2Ub5Ue3f4c4d3a3b4d3d1d0c1', 'b7a6', 'd2Ub5Uf2Le4d3d0Ud5Ra3b4', 'd3d1', 'd0Ud5e6c3Re4d5f2Rg4Ua3b4', 'b7R', 'd2Ub5Uf2Ld5c6g3f4e4d3c3U', 'd3d1', 'd2Ub5Uf2Lc4d3d0Ub7Rb2c1', 'a4a2', 'd2Ub5Ua3b4b7Re3f4f5e6c3U', 'e4U', 'd2Ub5Ud0Re4d3f2e1f5e4a3b4', 'b7R', 'd2Ub5Ud0Re4d3c3b4d3d1d0c1', 'b7U', 'e3d4a4b3d2Ub5Ud0Rb7Rf2e3', 'f5e6', 'd2Ub5Ue3d4b7Ra3b4f5e6f2R', 'd5c6', 'd2Ub5Ue3d4b7Ra3b4f5e6f2e1', 'c4b3', 'e3d4b7Rf2e3f5e6d2Uh5g6d0c1', 'e4d3', 'd2Ub5Ue3d4b7Ra3b4f5e6g3f4', 'e4L', 'd2Ub5Uf2Lc4d3f2e1d5c4h2g1', 'a4b3', 'd2Ub5Ua3b4b7Rd0Re4d3g3f4', 'd3d1', 'd2Ub5Uf2Ld5Rd0Ue4d3c3b4', 'd3d1', 'd2Ub5Uf2Ld5Rd0Ue4d3a3b4', 'd3d1', 'c3b4b7Rd0Rf5e6g3f4e4d3d2c3', 'd5c6', 'd2Ub5Uc3b4e4d3d0c1c4Lb4b6', 'b7U', 'd2Ub5Uc3b4e4d3f2e1d5c6d0L', 'f5R', 'd0Ue4d3e3Ub7a6c3Ra6Rd0c1', 'c4U', 'd2Ub5Ua3b4b7Re3d4f5e6f2L', 'e6f7', 'd2Ub5Uf2e1f5e6h2g1c4b3d0U', 'e4d3', 'd0Rb7Ra3b4f5e6f2e1e4Ue3L', 'd5U', 'd2Ub5Uc3b4e4d3d0c1d3d1c1U', 'b5L', 'd2Ub5Ua3b4b7Rf2Le4d3b2c1', 'g4h3', 'd0Ue4d3e3Ua4b3c3Rd5e4c3d2', 'd3d1', 'd0Ue4d3e3Ua4b3c3Rb5Ud0c1', 'd5e4', 'd0Rb7Ra3b4b7a6d2Uf5Le3d4', 'c4b3', 'd2Ub5Uf2Lc4d3d0Ud3d1e3f4', 'b7R', 'd2Ub5Uc3b4e4d3d0Lb7Rd0c1', 'c4b3', 'd0Ud5Lg3f4a4b3c3b4e4g4f2R', 'b5c6', 'd0Ud5Lg3f4a4b3c3b4h5g6h2g3', 'b7R', 'd2Ub5Uf2Lc4d3d0Ud5Ra3b4', 'd3d1', 'c3Ub5Ud2Ua4b3g3f4b7Rf4R', 'g4f3', 'c3b4b7Rd2Lf5e6b2Ue4d3d0c1', 'c4b3', 'd0Ud5Lg3f4a4b3c3b4f5g6d0c1', 'b7U', 'd0Ud5Lg3f4a4b3c3Re4g4f2R', 'g4f3', 'd0Ud5Lg3f4a4b3e3Ub3b1c3b4', 'b7R', 'a3b4b7Re3d4h5g6h2Rf5e6f2e1', 'c4b3'
};

const char* lookup_table_depth_9[] = {
  'd2Ub5Uf2Le4d3d0Ud3d1c3Uc4b3', 'g3f4', 'd2Ub5Uf2Le4d3d0Ud3d1c3Ud5e4', 'd0c1', 'd2Ub5Uf2e1f5e6h2g1e4d3d0Ub7R', 'a3b4', 'd2Ub5Uf2Le4d3d0Ud3d1c3Ua4b3', 'd0c1', 'd2Ub5Ua3b4b7Rf2e1f5e6h2g1e4d3', 'd0U', 'd2Ub5Ua3b4b7Re3d4c4b3b2c1f5e6', 'f2L', 'd2Ub5Ua3b4b7Re3d4f5e6g3f4e4L', 'f4R', 'd2Ub5Uf2Lc4d3d0Ud3d1e3d4g4h3', 'a3b4', 'd2Ub5Uf2Lc4d3f2e1h5g6d0Ub7R', 'h2g1', 'd2Ub5Ua3b4b7Rd0Re4d3f2e1h5g6', 'g3f2', 'd2Ub5Uf2e1f5e6a3b4b7Rh2g1e4d3', 'd0U', 'd2Ub5Uf2Le4d3d0Ud3d1c3b4d5c6', 'b4d4', 'd2Ub5Uf2Ld5c6e3f4c4d3b2c1a4a2', 'd0U', 'd2Ub5Uf2e1f5e6c3b4b7Rb4b6b7a6', 'e3L', 'd2Ub5Ua3b4b7Rd0Re4d3f2e1f5e6', 'g3f4', 'd2Ub5Uc3b4b7Rb4b6b7a6a3a5e4d3', 'd0c1', 'd2Ub5Ua3b4b7Re3d4f5e6f2e1c4b3', 'b4L', 'd2Ub5Uf2Lc4d3d0Ud3d1e3d4b7R', 'd0e1', 'd2Ub5Ua3b4b7Rf2e1f5e6h2Ld5c6', 'g3h4', 'd2Ub5Uf2Le4d3d0Ub7Rc3Ua4b3', 'f2e1', 'd2Ub5Uc3b4b7Rb4b6f5e6f2Le4d3', 'd0U', 'd2Ub5Uf2Ld5Rc3b4b7Ub4b6e4d3', 'd0U', 'd2Ub5Ua3b4b7Re3d4f5e6g3f4c4d3', 'd2c1', 'd2Ub5Uc3b4b7Rf2Le4d3d0Ud3d1', 'd0c1', 'd2Ub5Uf2e1f5e6h2g1e4d3d0Ua4b3', 'c3b4', 'd2Ub5Uc3b4e4d3d0c1c4b3b4b6b7U', 'd2c3', 'd2Ub5Uc3b4e4d3d2c3d5c6d0Uf5e4', 'g3U', 'd2Ub5Uf2e1f5e6a3b4b7Rd0Rc4b3', 'b2a1', 'd2Ub5Uf2e1f5e6h2g1a4b3d0Ue4d3', 'c3b4', 'd2Ub5Uc3b4b7Rb4b6b7a6a3a5g4U', 'e3L', 'd2Ub5Uf2Ld5Rd0Ub7Ua3b4e4d3', 'b4b6', 'd2Ub5Uf2e1f5e6h2g1b7Rd0Ue4d3', 'a3b4', 'd2Ub5Uf2Ld5Rc3b4b7Ud0Ue4d3', 'b4b6', 'd2Ub5Uf2Lc4d3f2e1f5e6a3b4b7R', 'h2g1', 'd2Ub5Uf2Ld5Rd0Ub7Uc3b4e4d3', 'b4b6', 'd2Ub5Ua3b4b7Rf2e1f5e6h2g1e4U', 'e3d4', 'd2Ub5Uf2Le4d3d0Ud3d1c3b4b7R', 'd0c1', 'd2Ub5Uc3b4b7Rb4b6b7a6a3a5e4U', 'f2L', 'd2Ub5Uf2e1f5e6a3b4b7Rh2g1d5U', 'd0U', 'd2Ub5Uf2Le4d3d0Ub7Rf2e1a4b3', 'h2g1', 'd2Ub5Ua3b4b7Re3d4e4d3c3e3f5e6', 'f2L', 'd2Ub5Uf2Lc4d3d0Ud3d1e3d4g4U', 'a3b4', 'd2Ub5Ua3b4b7Re3d4a4b3c3a3e4d3', 'd2c3', 'd2Ub5Uf2e1f5e6a3b4b7Re3d4c4b3', 'b4L', 'd2Ub5Uc3b4e4d3d0c1c4Uc1Ub7U', 'd2c3', 'd2Ub5Uf2e1f5e6c3b4b7Rb4b6d5U', 'h2g1', 'd2Ub5Uf2Le4d3d0Ud3d1c3Uc4R', 'a3b4', 'd2Ub5Uc3b4b7Rf2e1d5c6h2g1e4d5', 'd0U', 'd2Ub5Uf2Ld5Rd0Ub7Uc3b4d5c6', 'h2g1', 'd2Ub5Uf2Ld5c6g3f4e4d3d0Lb7R', 'f4f6', 'd2Ub5Ua3b4b7Re3d4f5e6g3f4d5c6', 'f4R', 'd2Ub5Ua3b4b7Rf2e1f5e6h2g1d5U', 'd0U', 'd2Ub5Uf2Le4d3d0Ud3d1c3b4g4f3', 'e3d2', 'd2Ub5Uc3b4b7Rb4b6b7a6a3a5g4h3', 'f2e1', 'd2Ub5Uc3b4e4d3b4b6d3d1d0c1b7U', 'c1L', 'd2Ub5Ua3b4b7Rg3f4e4d3f2e1f5e6', 'h2g3', 'd2Ub5Ua3b4b7Re3d4f5e6g3f4g4h3', 'f2g3', 'd2Ub5Uf2e1f5e6h2Ld5c6h2g1a4b3', 'd0U', 'd2Ub5Uc3b4e4d3f2e1d3Ub4b6b7R', 'a3a5', 'd2Ub5Ud0Rb7Ra3b4e4d3d0c1b7a6', 'c3U', 'd2Ub5Uf2Lc4d3d0Ud3d1f2e1d5c6', 'g3f4', 'd2Ub5Uf2e1f5e6a3b4b7Rh2Ld5c6', 'g3h4', 'd2Ub5Uf2e1f5e6g3f4a4b3h2g3e4d3', 'd0U', 'd2Ub5Uc3b4e4d3d0c1c4b3d2c3d3c2', 'b2d2', 'd2Ub5Uc3b4b7Rf2e1f5e6b4b6h5g6', 'h2L', 'd2Ub5Uf2Ld5Ra3b4b7Ub4b6e4d3', 'f2e1', 'd2Ub5Uf2e1f5e6a3b4e4d3g3h4d3f3', 'h4U', 'd2Ub5Uf2Le4d3d0Ud3d1a3b4b7a6', 'b4L', 'd2Ub5Uf2e1f5e6g3f4b7Rh2g3e4d3', 'a3b4', 'd2Ub5Ua3b4b7Re3f4f5e6d0Re4L', 'f4L', 'd2Ub5Uf2Lc4d3b2c1a4a2d0Ud5R', 'g3L', 'd2Ub5Uc3b4b7Rb4b6f5e6d0c1b7a6', 'c1U', 'd2Ub5Uf2Ld5c6g3f4e4d3a3b4d3d1', 'd0L', 'd2Ub5Uf2Lc4d3f2e1d3Le3d4d5c6', 'd2e3', 'd2Ub5Uc3b4b7Rb4b6f5e6f2e1b7a6', 'e3L', 'd2Uf5Lf2e1b7Rd0Uh5g6h2g1a4b3', 'c3b4', 'd2Ub5Uc3b4b7Rb4b6b7a6a3a5g4R', 'f2e1', 'd2Ub5Uf2e1f5e6a3b4b7Rh2g1c4b3', 'd0U', 'd2Ub5Uc3b4e4d3f2e1g4h3d0Ub7R', 'd0c1', 'd2Ub5Uc3b4b7Rf2Le4d3d0c1d5c6', 'c1U', 'd2Ub5Uf2e1f5e6a3b4e4d3h2g1c4b3', 'c3d4', 'd2Ub5Uf2e1f5e6a3b4b7Rh2Ld5U', 'g3h4', 'd2Ub5Uf2e1f5e6h2g1a4b3d0Ud5R', 'd2c1', 'd2Ub5Ud0Rb7Ra3b4e4d3f2e1f5e6', 'g3h4', 'd2Ub5Ud0Ra4b3b2c1e4d3g3f4b7R', 'f4U', 'd2Ub5Uf2Ld5e6e3f4c4d3d0Ud3d1', 'a3b4', 'd2Ub5Ua3b4b7Rf2e1f5e6e3d4c4b3', 'b4L', 'd2Ub5Ua3b4b7Re3d4f5e6f2Rd5c6', 'g3h4', 'd2Ub5Ua3b4b7Re3d4c4b3b4Lf5e6', 'f2L', 'd2Ub5Uf2e1f5e6a3b4b7Rd0Lc4b3', 'e3d4', 'd2Ub5Ua3b4b7Rd0Re4d3f2e1g4h3', 'd0R', 'd2Ub5Uf2Lc4d3d0Ub7Rf2e1d3L', 'h2g1', 'd2Ub5Uc3b4e4d3d0c1c4b3d2c3d3c4', 'c1U', 'd2Ub5Uf2Lc4d3d0Ud3d1e3d4d5R', 'a3b4', 'd2Ub5Uf2Lc4d3d0Ub7Rc3Ua4b3', 'a3b4', 'd2Ub5Uf2e1f5e6c3b4b7Rb4b6h5g6', 'h2L', 'd2Ub5Uf2Le4d3d0Ud3d1a3b4d5c6', 'f2U', 'd2Ub5Uf2e1f5e6a3b4e4d3b4b6d5U', 'd0L', 'd2Ub5Uf2e1f5e6g3f4b7Rh2g3a4b3', 'd0U', 'd2Ub5Uf2e1f5e6h2g1e4d3a3b4c4b3', 'c3d4', 'd2Ub5Ua3b4b7Rd0Re4d3d0c1b7a6', 'c3U', 'd2Ub5Uf2Ld5c6e3f4c4d3d0Ud3d1', 'c3U', 'd2Uf5Lf2e1h5g6d0Ub7Rh2g1g4U', 'e3f4', 'd2Ub5Ua3b4b7Re3d4e4d3c3e3a4b3', 'f2L', 'd2Ub5Uf2Ld5c6e3f4c4d3g3h4d3d1', 'a3b4', 'd2Ub5Uf2Ld5c6g3f4e4d3b2c1a4a2', 'd0U', 'd2Ub5Ua3b4b7Re3d4f5e6f2Ra4b3', 'c3a3', 'd2Ub5Ua3b4b7Re3d4f5e6f2e1e4d3', 'c3e3', 'd2Ub5Uf2Lc4d3d0Ud5Rf2e1b7U', 'h2g1', 'd2Ub5Uf2Ld5c6e3f4c4d3b2c1b7R', 'a3b4', 'd2Ub5Uf2Lc4d3d0Ub7Rc3Ue4U', 'f2e1', 'd2Ub5Ua3b4b7Re3d4f5e6f2e1a4b3', 'c3a3', 'd2Ub5Uf2Le4d3d0Ud5Rc3b4d3d1', 'b4b6', 'd2Ub5Ua3b4b7Rf2e1f5e6e3d4e4d3', 'c3e3', 'd2Ue4Ud0Ua4b3g3Ub3b1g3f4f5e6', 'c3c5', 'd2Ub5Ua3b4b7Re3d4f5e6f2Rc4d3', 'd2c1', 'd2Ub5Ua3b4b7Re3f4c4d3f2e1f5e6', 'h2g1', 'd2Ub5Uf2e1f5e6a3b4b7Rb4b6b7a6', 'e3L', 'd2Ub5Uf2Ld5c6g3f4e4d3d0Lf5e6', 'f4L', 'd2Ub5Uf2Ld5e6g3f4e4d3a3b4d3d1', 'd0L', 'd2Uf5Lc3Ua4b3f2e1b7Rd0Uh5g6', 'd0c1', 'd2Ub5Ua3b4b7Rg3f4g4h3f2e1h3R', 'f4U', 'd2Ub5Uf2Le4d3d0Ud3d1c3Uc4U', 'd0c1', 'd2Ub5Ua3b4b7Re3f4f5e6d0Rg4f3', 'f2e1', 'd2Ub5Uf2e1f5e6h2Ld5c6h2g1b7U', 'd0U', 'd2Ub5Ua3b4b7Re3f4c4b3f2Lb3b1', 'd0U', 'd2Ub5Uc3b4b7Rf2Le4d3d0c1c4b3', 'd2c3', 'd2Ub5Uc3b4b7Rf2Le4d3d0Uf5e4', 'd0c1', 'd2Ub5Uf2Le4d3a3b4d3d1d0Lc4b3', 'h2g1', 'd2Ub5Uf2e1f5e6a3b4e4d3d0c1b7R', 'e3R', 'd2Ub5Uf2Le4d3d0Ud3d1g3f4a4b3', 'c3b4', 'd2Ub5Ua3b4b7Re3f4b7a6b4Lc4b3', 'b4b6', 'd2Ub5Uf2Le4d3d0Ud5Rc3b4b7U', 'b4b6', 'd2Ub5Uh2La4b3f2e1d5Rd0Ub7U', 'c3b4', 'd2Ub5Uf2Lc4d3b2c1d5c4a3b4b7U', 'b4b6', 'd2Uf5Lf2e1b7Rd0Uh5g6h2g1g4U', 'e3f4', 'd2Ub5Ua3b4b7Re3f4g4h3f4Uc4d3', 'd0U', 'd2Ub5Uc3b4b7Rf2e1d5c6h2g1f5e6', 'd0U', 'd2Ub5Uc3b4b7Rf2Le4d3d0c1d3d1', 'c1L', 'd2Uf5Lc3b4b7Rg3h4e4d3d0c1d5c6', 'c1U', 'd2Ub5Uf2e1f5e6a3b4b7Rd0Re4d3', 'g3h4', 'd2Ub5Uf2Le4d3d0Ud3d1e3Ud5e4', 'g3f4', 'd2Ub5Ud0Ra4b3f2e1f5e6a3b4c4a4', 'b2c1', 'd2Ub5Ue3d4a4b3f2Lc4d3d0Ud3d1', 'd0e1', 'd2Ub5Uc3b4e4d3d0c1c4Ug3f4a4b3', 'c1U', 'd2Ub5Ud0Rb7Ra3b4e4d3f2e1h5g6', 'g3f2', 'd2Ub5Ua3b4b7Re3d4f5e6f2e1h5g6', 'h2g1', 'd2Ub5Ue3d4b7Rf2e3f5e6d2e1h5g6', 'h2g1', 'd2Ub5Ua3b4b7Rf2e1f5e6h2g1g4f3', 'd0U', 'd2Ub5Ua3b4b7Rf2e1f5e6h2Le4U', 'e3d4', 'd2Ue4Ud0Ua4b3g3Ue4d5e3Lb3b1', 'c3c5', 'd2Ub5Ug3f4c4d3f4f6b7Rd0c1a4b3', 'c3R', 'd2Ub5Ud0Ra4b3g3f4b3b1f4Uc4d3', 'd0R', 'd2Ub5Ud0Ra4b3g3f4b3b1f4Re4d3', 'd0R', 'd2Ub5Uf2Ld5Rc3b4b7Ud0Ud5c6', 'h2g1', 'd2Ub5Uf2e1f5e6a3b4b7Rd0Ld5U', 'h2g1', 'd2Ub5Uf2e1f5e6a3b4b7Rg3h4e4U', 'c3L', 'd2Ub5Uf2Lc4d3f2e1b7Rd0Ud3L', 'h2g1', 'd2Ub5Uc3b4e4d3b4b6d3d1d0c1f5e4', 'c1L', 'd2Ub5Ua3b4b7Rf2e1f5e6d0Rc4b3', 'b2c1', 'd2Ub5Uh2g1b7Rf2e1e4d3a3b4c4b3', 'd0U', 'd2Ub5Uf2e1f5e6g3h4b7Rh4Ue4d3', 'c3b4', 'd2Ub5Ud0Ra4b3g3f4b3b1f4f6e4d3', 'c3b4', 'd2Ub5Uc3b4b7Rg3f4e4d3d0Ud3d1', 'd0c1', 'd2Ub5Ua3b4b7Rf2e1f5e6h2g1c4b3', 'd0U', 'd2Uf5Lc3Ub7Rd0Ua4b3g3f4d5L', 'e3d4', 'd2Ub5Uf2e1f5e6a3b4c4b3b4b6h5g6', 'b6L', 'd2Ub5Ua3b4b7Re3d4f5e6g3f4g4f5', 'h2g3', 'd2Ub5Ua3b4b7Rg3f4g4h3f2e1e4g4', 'd0U', 'd2Ub5Uf2Le4d3d0Ud3d1c3Ud5c6', 'd0c1', 'd2Ub5Uf2Le4d3a3b4d5c6g3f4d3d1', 'd0L', 'd2Ub5Ua3b4b7Re3d4f5e6g3f4a4b3', 'c3a3', 'd2Ub5Ua3b4b7Re3d4f5e6g3f4b5c6', 'd4c5', 'd2Ub5Uf2e1f5e6a3b4b7Rh2g1g4f3', 'd0U', 'd2Ub5Uc3b4e4d3b4b6g4f3d2c3b7U', 'd0c1', 'd2Ub5Uf2Lc4d3f2e1a4b3a3b4b7R', 'd0U', 'd2Ub5Ud0Ra4b3b2c1b3c2f2e1c2d1', 'c3d4', 'd2Ub5Uf2Lb7Rd0Ue4d3c3Ua4b3', 'd0c1', 'd2Ub5Uf2e1f5e6h2Lb7Rd0Ue4d3', 'a3b4', 'd2Ub5c6d0Ua4b3f2e1b3b1c3Ue4d5', 'e3d4', 'd2Ub5c6d0Ua4b3f2e1g4h3e3e5h3h1', 'e5d6', 'd2Ub5c6d0Ua4b3f2e1c6Ue3e5b3b1', 'e5d4', 'd2Ub5Ua3b4b7Re3f4b7a6f2e1g4h3', 'd0U', 'd2Ub5Uf2e1d5c6h2g1b7Rd0Ue4d5', 'g1h2', 'd2Ub5Uf2Lc4d3f2e1d3Le3Le4R', 'a3b4', 'd2Uf5Lf2e1b7Rd0Uh5g6h2g1g4f3', 'd2c1', 'd2Ub5Uc3b4b7Rb4b6f5e6f2e1h5g6', 'h2L', 'd2Ub5Ua3b4b7Rf2e1f5e6h2Le4d3', 'd0U', 'd2Ub5Ua3b4b7Rd0Re4d3d0c1d5c6', 'e3L', 'd2Ub5Uf2e1f5e6a3b4e4d3h2Lb7R', 'd0U', 'd2Ub5Ua3b4b7Rf2e1f5e6h2Ld5U', 'g3h4', 'd2Ub5Uc3b4e4d3d0c1c4b3d2c3b7U', 'b4b6', 'd2Ub5Ud0Ra4b3f2Re4d3b2c1b7R', 'd2R', 'd2Ub5Uc3b4b7Rf2e1h5g6h2g1g4U', 'd0U', 'd2Ub5Ud0Ra4b3f2e1f5e6g3h4b3b1', 'h4U', 'd2Ub5Uf2e1f5e6g3h4b7Rh4Ua4b3', 'c3b4', 'd2Ub5Ua3b4b7Re3d4h5g6d0Lc4b3', 'g3f4', 'd2Ub5Uc3b4b7Rf2Lg4h3d0Ue4d3', 'd2c3', 'd2Ub5Ue3d4b7Rf2Lc4d3d0Ug4h3', 'f2e1', 'd2Ub5Uf2e1f5e6g3h4b7Rh2g3e4U', 'c3L', 'd2Ub5Ud0Ra4b3f2Le4d3b2c1b7R', 'd0R', 'd2Ub5Uf2Lc4d3b2c1d3Ua3b4b7U', 'b4b6', 'd2Ub5Uc3b4b7Rf2Ld5c6d0Ub7R', 'h2g1', 'd2Ub5Uh2g1b7Rf2e1e4d3d0Ua4b3', 'c3b4', 'd2Ub5Ua3b4b7Re3d4f5e6g3f4e4d3', 'c3e3', 'd2Ub5Uf2Ld5c6g3f4b7Rd0Ue4d3', 'c3U', 'd2Ub5Uf2Le4d3a3b4d3d1d0Ub7a6', 'b4L', 'd2Ub5Uf2Ld5c6g3f4e4d3d0La4L', 'a3b4', 'd2Ub5Uf2Lc4d3f2e1h5g6a3b4b7R', 'h2g1', 'd2Ub5Ua3b4b7Re3f4b7a6f2e3e4d3', 'b2c1', 'd2Ub5Uf2e1f5e6g3h4a4b3h4Re4d3', 'd0U', 'd2Ub5Uf2Ld5Ra3b4e4d3b2c1b7U', 'b4b6', 'd2Ub5Uc3b4e4d3d0c1d5e4b4b6d3d1', 'c1L', 'd2Ub5Ua3b4b7Re3f4e4d3c3e3b7a6', 'f4U', 'd2Ub5Ua3b4b7Rg3f4g4h3f2e1e4d3', 'd0U', 'd2Ub5Uf2e1f5e6h2Ld5c6g3h4a4b3', 'd0U', 'd2Ub5Ua3b4b7Re3f4f5e6d0Rc4d3', 'd0c1', 'd2Uf5Lf2e1h5g6d0Ub7Rh2g1a4b3', 'c3b4', 'd2Ub5Uc3b4b7Rf2Le4d3d0c1d3c2', 'c1U', 'd2Ub5Uf2e1f5e6a3b4b7Re3d4e4d3', 'c3e3', 'd2Ub5Uf2Ld5c6e3f4c4d3d0Lb7R', 'a3b4', 'd2Ub5Uf2Ld5c6g3f4e4d3d0La4b3', 'b2c1', 'd2Ub5Ua3b4b7Rf2e1h5g6h2g1e4d3', 'd0U', 'd2Ub5Uf2Ld5c6g3f4e4d3a3b4g4f3', 'f2e1', 'd2Ub5Uf2Lc4d3d0Ud3d1e3d4a4b3', 'd0e1', 'd2Ub5Uf2Lc4d3d0Ud3d1e3d4b7U', 'f2U', 'd2Ub5Uc3b4b7Rf2e1f5e6b4b6b7a6', 'e3L', 'd2Ub5Uc3b4b7Rf2e1f5e6b4b6d5U', 'h2g1', 'd2Ub5Uc3b4b7Rf2e1h5g6h2Ld5c6', 'd0U', 'd2Ub5Uc3b4b7Rf2e1d5c6h2g1g4U', 'd0U', 'd2Ub5Uf2Le4d3d0Ub7Rc3b4c4b3', 'b4b6', 'd2Ub5Ud0Ra4b3f2e1f5e6h2g1d5R', 'd0R', 'd2Ub5Uf2Le4d3a3b4b7Rb2c1g4h3', 'd0U', 'd2Ub5Uc3b4b7Rf2Le4d3d0Uc4b3', 'b4b6', 'd2Ub5Uh2g1b7Rf2e1e4d3a3b4g4f3', 'g3f4', 'd2Ub5Ud0Ra4b3f2Re4d3d2c1b7R', 'e3U', 'd2Ub5Uf2e1f5e6h2g1a4b3c3b4d5R', 'd0U', 'd2Ub5Uf2Lc4d3f2e1h5g6d0Ua4b3', 'c3R', 'd2Ub5Ue3f4c4d3a3b4d3d1d0c1d1e0', 'c3U', 'd2Ub5Uf2Le4d3d0Ud5Ra3b4b7U', 'b4b6', 'd2Ub5Uf2Ld5c6g3f4e4d3d0Ld3R', 'f4f6', 'd2Ub5Uf2Ld5c6g3f4e4d3c3Uf5e6', 'd0U', 'd2Ub5Uf2Lc4d3d0Ub7Rb2c1a4a2', 'c3b2', 'd2Ub5Ua3b4b7Re3f4f5e6c3Uc4b3', 'f4R', 'd2Ub5Uf2e1f5e6g3f4b7Rh2g3e4U', 'c3b4', 'd2Ub5Ud0Re4d3f2e1f5e4a3b4b7R', 'e3d4', 'd2Ub5Ud0Re4d3c3b4d3d1d0c1g4f3', 'c1R', 'd2Ub5Ue3d4b7Ra3b4f5e6f2Rc4d3', 'd2e3', 'd2Ub5Ue3d4b7Ra3b4f5e6f2e1c4b3', 'b4L', 'd2Ub5Ue3d4b7Ra3b4f5e6g3f4e4L', 'f4L', 'd2Ub5Uf2e1f5e6h2g1e4d3a3b4b7R', 'd0U', 'd2Ub5Uf2Lc4d3f2e1d5c4h2g1b7c6', 'd0U', 'd2Ub5Ua3b4b7Rd0Re4d3g3f4d3d1', 'd0c1', 'd2Ub5Uf2Ld5Rd0Ue4d3c3b4b7U', 'b4b6', 'd2Ub5Uf2Ld5Rd0Ue4d3a3b4d3d1', 'b4b6', 'd2Ub5Uf2Le4d3d0Ud3d1c3b4b5a6', 'b2L', 'd2Ub5Uc3b4e4d3d0c1c4Lb4b6b7U', 'd2c3', 'd2Ub5Uc3b4e4d3f2e1d5c6d0Lf5R', 'h2g1', 'd2Ub5Ua3b4b7Re3d4f5e6g3f4g4f3', 'd0U', 'd2Ub5Ua3b4b7Re3d4f5e6f2Le6f7', 'h2g1', 'd2Ub5Uf2e1f5e6h2g1c4b3d0Ue4d3', 'e3d4', 'd2Ub5Uc3b4e4d3d0c1d3d1c1Ud5c6', 'b2U', 'd2Ub5Ua3b4b7Rf2Le4d3b2c1g4h3', 'd0U', 'd2Uf5Lc3b4b7Rg3h4e4d3d0c1d3U', 'c1U', 'd2Ub5Uc3b4b7Rb4b6f5e6f2La4b3', 'd0U', 'd2Ub5Uf2Lc4d3d0Ud3d1e3f4b7R', 'g3U', 'd2Ub5Uc3b4e4d3d0Lb7Rd0c1g4U', 'c1L', 'd2Ub5Uf2Lc4d3d0Ud5Ra3b4d3d1', 'b4b6'
};


const char** lookup_tables[OPEN_BOOK_DEPTH] = {
  lookup_table_depth_1,
  lookup_table_depth_2,
  lookup_table_depth_3,
  lookup_table_depth_4,
  lookup_table_depth_5,
  lookup_table_depth_6,
  lookup_table_depth_7,
  lookup_table_depth_8,
  lookup_table_depth_9,
  };

#endif  // LOOKUP_H