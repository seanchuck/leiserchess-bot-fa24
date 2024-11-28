# import numpy as np

BOARD_WIDTH = 8

DIRS = ("N", "E", "S", "W")

def get_laser_bitboards(rank, file):
  row = BOARD_WIDTH-1 - file
  col = BOARD_WIDTH-1 - rank

  output = []

  for direction in DIRS:
    bitboard = ["0"]*BOARD_WIDTH*BOARD_WIDTH

    if direction == "N":
      for c in range(col-1, -1, -1):
        bitboard[row*BOARD_WIDTH+c] = "1"

    if direction == "S":
      for c in range(col+1, BOARD_WIDTH):
        bitboard[row*BOARD_WIDTH+c] = "1"

    if direction == "E":
      for r in range(row-1, -1, -1):
        bitboard[r*BOARD_WIDTH+col] = "1"

    if direction == "W":
      for r in range(row+1, BOARD_WIDTH):
        bitboard[r*BOARD_WIDTH+col] = "1"


    output.append(int("".join(bitboard), 2))
    # output.append("".join(bitboard))

  return output

if __name__ == "__main__":
  print(f"uint64_t laser_paths[{BOARD_WIDTH}][{BOARD_WIDTH}][{len(DIRS)}] = " + "{")
  for r in range(BOARD_WIDTH):
      print("  {")
      for f in range(BOARD_WIDTH):
          move_list = "    { "
          for bitboard in get_laser_bitboards(r,f):
            move_list += f"{bitboard}ULL, "
          move_list += "},"
          print(move_list)
      print("  },")
  print("};")



  # TEST: laser board
  # file = 3
  # rank = 0
  # print(f"RANK {rank}, FILE {file}\n")
  # for bbi, bb in enumerate(get_laser_bitboards(rank,file)):
  #   print(f"{DIRS[bbi]}:")
  #   board = str(bin(bb))[2:]
  #   board = "0"*(BOARD_WIDTH**2 - len(board)) + board
  #   print_board = ""
  #   for b, bit in enumerate(board):
  #     print_board += f"{bit} "
  #     if b % BOARD_WIDTH == BOARD_WIDTH-1:
  #       print_board += "\n"
  #   print(print_board)


  # board = [[0 for file in range(8)] for rank in range(7, -1, -1)]
  # for row in board:
  #   print(row)


  # TEST: board layout
  # int file_from_board_index(int index){return index / BOARD_WIDTH;}
  # int rank_from_board_index(int index){return index % BOARD_WIDTH;}
  # int get_board_index(int file, int rank) {return file * BOARD_WIDTH + rank;}

  # index = 8
  # file = 0
  # rank = 7
  # print(index // BOARD_WIDTH)
  # print(index % BOARD_WIDTH)
  # print(file * BOARD_WIDTH + rank)

  # board = [[file*8+rank for file in range(8)] for rank in range(7, -1, -1)]
  # for row in board:
  #   print(row)



  # STARTING BOARD
  # starting = str(bin(2600868470926648344))[2:]
  # starting = "0"*(64-len(starting)) + starting
  # for i in range(8):
  #   row = ""
  #   for j in range(8):
  #     row += f"{starting[i*8+j]} "
  #   print(row)
    

