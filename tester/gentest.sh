#!/bin/bash

# Usage: ./generate_config.sh <path_to_hash1> <path_to_hash2> [game_rounds]

# Check if at least two arguments are passed
if [ "$#" -lt 2 ]; then
    echo "Usage: $0 <path_to_hash1> <path_to_hash2> [game_rounds]"
    exit 1
fi

# Input hashes (full paths)
path1=$1
path2=$2

# Default number of game rounds
default_game_rounds=100

# Use the third argument if provided, otherwise use the default
game_rounds=${3:-$default_game_rounds}

# Extract the basename from the paths
hash1=$(basename "$path1")
hash2=$(basename "$path2")

# Extract the part after 'leiserchess_' and take the first 4 characters
short_hash1=$(echo "$hash1" | sed -E 's/leiserchess_([a-zA-Z0-9]{4}).*/\1/')
short_hash2=$(echo "$hash2" | sed -E 's/leiserchess_([a-zA-Z0-9]{4}).*/\1/')

# Directory to store the file
output_dir="../tests/gentests"

# Ensure the directory exists
mkdir -p "$output_dir"

# Generate the output file name
output_file="$output_dir/gentest_${short_hash1}_${short_hash2}.txt"

# Generate the configuration content
cat << EOF > "$output_file"
cpus = 16
game_rounds = $game_rounds
title = basic
adjudicate = 200
verbose = true

player = bot_$short_hash1
invoke = $path1
fis = 3 0.5

player = bot_$short_hash2
invoke = $path2
fis = 3 0.5
EOF

echo "Configuration file generated: $output_file"

# Run make test with the generated file
echo "Running make test with TEST_FILE=$output_file..."
make test TEST_FILE="$output_file"
