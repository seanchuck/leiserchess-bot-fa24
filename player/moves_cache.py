# move is just (x, y)
class Moves:
    def __init__(self):
        self.cardinals = []  # List of (x, y) tuples
        self.ordinals = []  # List of SortableMove instances

    def __str__(self):
        # Generate the string for actual moves
        move_count = len(self.ordinals)
        ordinals_str = ",\n      ".join(str(move) for move in self.ordinals)
        
        # Add padding up to size 4 with explicit empty move representation
        padding = ""
        if move_count < 4:
            padding = ",\n      " + ",\n      ".join(
                ["{.key = 0, .mv = {.typ = EMPTY, .rot = NO_ROT, .from_sq = {.val = 0}, .to_sq = {.val = 0}}}"] 
                * (4 - move_count)
            )

        return f"{{.len = {move_count}, .move_list = {{\n      {ordinals_str}{padding}\n    }}}}"

class SortableMove:
    def __init__(self):
        self.key = 0
        self.typ = "PAWN"
        self.rot = "NO_ROT"
        self.from_sq = 0
        self.to_sq = 0

    def __str__(self):
        return (f"{{.key = {self.key}, .mv = {{.typ = {self.typ}, .rot = {self.rot}, "
                f".from_sq = {{.val = {self.from_sq}}}, .to_sq = {{.val = {self.to_sq}}}}}}}")

def get_moves(coord):
    output = Moves()
    output.ordinals = ordinal_moves(coord)  # Ordinals become SortableMove instances
    return output

def ordinal_moves(coord):
    dirs = [(+1, +1), (+1, -1), (-1, +1), (-1, -1)]  # Diagonal moves
    return make_move(coord, dirs)

def cardinal_moves(coord):
    dirs = [(+2, 0), (-2, 0), (0, +2), (0, -2)]  # Cardinal moves
    return make_move(coord, dirs)

def make_move(coord, dirs):
    output = []

    for dx, dy in dirs:
        new_coord = (coord[0] + dx, coord[1] + dy)
        if 0 <= new_coord[0] < 8 and 0 <= new_coord[1] < 8:  # Ensure within 8x8 board bounds
            new_move = SortableMove()
            # Adjust for the 8x8 board being offset in the 16x16 board
            new_move.from_sq = ((coord[0] + 4) * 16 + (coord[1] + 4))  # Adjust indices to 16x16 board
            new_move.to_sq = ((new_coord[0] + 4) * 16 + (new_coord[1] + 4))  # Adjust indices to 16x16 board
            output.append(new_move)
    return output

if __name__ == "__main__":
    print("{")
    for x in range(8):
        print("  {")
        for y in range(8):
            moves = get_moves((x, y))
            print(f"    {moves},")
        print("  },")
    print("}")


