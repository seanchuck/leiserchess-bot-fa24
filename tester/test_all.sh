#!/bin/bash

# Directories and paths
BIN_DIR="../bin"
MAIN_BINARY="../player/leiserchess"
SUMMARY_FILE="summary_results.txt"

# Clear or create the summary file
> "$SUMMARY_FILE"

# Loop through each file in the bin directory
for binary in "$BIN_DIR"/*; do
    [ -f "$binary" ] || continue

    binary_name=$(basename "$binary")

    # Run the gentest command and capture the output
    echo "Running gentest for $binary_name with 100 rounds..."
    output=$(./gentest_fast.sh "$MAIN_BINARY" "$binary" 100)

    # Extract the relevant portions from output
    rank_elo=$(echo "$output" | awk '/Rank Name/{flag=1; next} /anchor:/{flag=0} flag' | grep -E '^\s+[0-9]')

    # Append the results to the summary.txt
    echo "Results for $binary_name:" >> "$SUMMARY_FILE"
    echo "$rank_elo" >> "$SUMMARY_FILE"
    echo "" >> "$SUMMARY_FILE"
done

echo "Summary collected in $SUMMARY_FILE"
