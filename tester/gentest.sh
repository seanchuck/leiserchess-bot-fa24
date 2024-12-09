#!/bin/bash

#-------------------------------------
# DEFAULTS: 50 GAME ROUNDS ON FIS 5 1
#-------------------------------------

# Usage: ./gentest.sh <path_to_binary_1> <path_to_binary_2> [game_rounds]


# Example: ./gentest.sh ../bin/leiserchess_abcd ../bin/leiserchess_1234 50
#
#   - Plays bots with binaries leiserchess_abcd and leiserchess_1234 
#     against each other for 50 iterations
#       - Creates a testfile gentest_abcd_1234.txt in output directory
#       - Runs make test with gentest_abcd_1234.txt as the argument 

# Ensure at least 2 args are passed in
if [ "$#" -lt 2 ]; then
    echo "Usage: $0 <path_to_binary_1> <path_to_binary_2> [game_rounds]"
    exit 1
fi

path1=$1
path2=$2

# overwrite default_game_rounds if 3rd argument is passed
default_game_rounds=50
game_rounds=${3:-$default_game_rounds}

hash1=$(basename "$path1")
hash2=$(basename "$path2")

# abbreviates the hash names to just be four chars after leiserchess
short_hash1=$(echo "$hash1" | sed -E 's/leiserchess_([a-zA-Z0-9]{12}).*/\1/')
short_hash2=$(echo "$hash2" | sed -E 's/leiserchess_([a-zA-Z0-9]{12}).*/\1/')

# recommend making a directory in tests just for your generated tests
output_dir="../tests/gentests"
mkdir -p "$output_dir"

# Generated file name
output_file="$output_dir/gentest_${short_hash1}_${short_hash2}.txt"

# Default test file configurations
cat << EOF > "$output_file"
cpus = 2
game_rounds = $game_rounds
adjudicate = 400
verbose = false

player = bot_$short_hash1
invoke = $path1
fis = 30 1

player = bot_$short_hash2
invoke = $path2
fis = 30 1
EOF

echo "Test file generated: $output_file"

# Run autotester with the generated test file
echo "Running make test with TEST_FILE=$output_file..."
make test TEST_FILE="$output_file"
