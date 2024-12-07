BOARD_WIDTH = 8

# FOR H_DIST

# float h_dist(square_t a, square_t b) {
#   int delta_fil = abs(fil_of(a) - fil_of(b));
#   int delta_rnk = abs(rnk_of(a) - rnk_of(b));
#   float x = (1.0 / (delta_fil + 1)) + (1.0 / (delta_rnk + 1));
#   return x;
# }

print("float h_dists[] = {")
for df in range(BOARD_WIDTH):
  print_str = "  "
  for dr in range(BOARD_WIDTH):
    calc = (1 / (df + 1)) + (1 / (dr + 1))
    calc = round(calc, 6)
    print_str += f"{calc}, "
  print(print_str)
print("};")



# FOR MULT_DIST

# float mult_dist(square_t a, square_t b) {
#   float delta_fil = abs(fil_of(a) - fil_of(b));
#   float delta_rnk = abs(rnk_of(a) - rnk_of(b));
#   if (delta_fil == 0 && delta_rnk == 0) {
#     return 2;
#   }
#   float x = (1 / (delta_fil + 1)) * (1 / (delta_rnk + 1));
#   return x;
# }

# print("float mult_dists[] = {")
# for df in range(BOARD_WIDTH):
#   print_str = "  "
#   for dr in range(BOARD_WIDTH):
#     calc = (1 / (df + 1)) * (1 / (dr + 1))
#     calc = round(calc, 6)
#     print_str += f"{calc}, "
#   print(print_str)
# print("};")
  


# FOR LCOVERAGE

# if (get_piece_at(&p->board, opp_monarch_sq).typ == MONARCH) {
#     coord_t rnk = -1;
#     coord_t fil;
#     for (fil = -1; fil < BOARD_WIDTH + 1; fil++) {
#       result += mult_dist(square_of(fil, rnk), opp_monarch_sq);
#     }
#     // add in bottom row
#     rnk = BOARD_WIDTH;
#     for (fil = -1; fil < BOARD_WIDTH + 1; fil++) {
#       result += mult_dist(square_of(fil, rnk), opp_monarch_sq);
#     }

#     // add in left col (minus top and bottom)
#     fil = -1;
#     for (rnk = 0; rnk < BOARD_WIDTH; rnk++) {
#       result += mult_dist(square_of(fil, rnk), opp_monarch_sq);
#     }

#     // add in right col (minus top and bottom)
#     fil = BOARD_WIDTH;
#     for (rnk = 0; rnk < BOARD_WIDTH; rnk++) {
#       result += mult_dist(square_of(fil, rnk), opp_monarch_sq);
#     }
#   }


# print("float edge_mult_dists[] = {")
# for fil in range(BOARD_WIDTH):
#   print_str = "  "
#   for rnk in range(BOARD_WIDTH):
#     res = 0
    
#     ernk = -1
#     for efil in range(-1, BOARD_WIDTH+1):
#       delta_fil = abs(fil - efil)
#       delta_rnk = abs(rnk - ernk)
#       if (delta_fil == 0 and delta_rnk == 0):
#         res += 2
#       else: 
#         res += (1 / (delta_fil + 1)) * (1 / (delta_rnk + 1))

#     ernk = BOARD_WIDTH
#     for efil in range(-1, BOARD_WIDTH+1):
#       delta_fil = abs(fil - efil)
#       delta_rnk = abs(rnk - ernk)
#       if (delta_fil == 0 and delta_rnk == 0):
#         res += 2
#       else: 
#         res += (1 / (delta_fil + 1)) * (1 / (delta_rnk + 1))

#     efil = -1
#     for ernk in range(0, BOARD_WIDTH):
#       delta_fil = abs(fil - efil)
#       delta_rnk = abs(rnk - ernk)
#       if (delta_fil == 0 and delta_rnk == 0):
#         res += 2
#       else: 
#         res += (1 / (delta_fil + 1)) * (1 / (delta_rnk + 1))

#     efil = BOARD_WIDTH
#     for ernk in range(0, BOARD_WIDTH):
#       delta_fil = abs(fil - efil)
#       delta_rnk = abs(rnk - ernk)
#       if (delta_fil == 0 and delta_rnk == 0):
#         res += 2
#       else: 
#         res += (1 / (delta_fil + 1)) * (1 / (delta_rnk + 1))

#     res = round(res, 6)
#     print_str += f"{res}, "
#   print(print_str)
# print("};")
