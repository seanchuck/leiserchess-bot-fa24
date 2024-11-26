BOARD_WIDTH = 8

# DIRS = ("N", "E", "S", "W")
DIRS = ("W", "E")

def get_laser_bitboards(row, col):
  output = []

  for direction in DIRS:
    bitboard = ["0"]*BOARD_WIDTH*BOARD_WIDTH

    if direction == "N":
      for r in range(0, row):
        bitboard[r*BOARD_WIDTH+col] = "1"

    if direction == "S":
      for r in range(row+1, BOARD_WIDTH):
        bitboard[r*BOARD_WIDTH+col] = "1"

    if direction == "E":
      for c in range(col+1, BOARD_WIDTH):
        bitboard[row*BOARD_WIDTH+c] = "1"

    if direction == "W":
      for c in range(0, col):
        bitboard[row*BOARD_WIDTH+c] = "1"

    output.append(int("".join(bitboard), 2))
    # output.append("".join(bitboard))

  return output

if __name__ == "__main__":
    print(f"uint64_t laser_paths[{BOARD_WIDTH}][{BOARD_WIDTH}][{len(DIRS)}] = " + "{")
    for r in range(BOARD_WIDTH):
        print("  {")
        for c in range(BOARD_WIDTH):
            move_list = "    { "
            for bitboard in get_laser_bitboards(r,c):
              move_list += f"{bitboard}ULL, "
            move_list += "},"
            print(move_list)
        print("  },")
    print("};")