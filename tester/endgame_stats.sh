#!/bin/bash

# Directory containing the generated PGN files
PGN_DIR="../tests/test_files"

# Script to analyze endgame stats
ENDGAME_STATS_SCRIPT="../tests/endgame_stats.py"

# Check if the PGN directory exists
if [ ! -d "$PGN_DIR" ]; then
  echo "Error: PGN directory $PGN_DIR does not exist."
  exit 1
fi

# Check if the endgame stats script exists
if [ ! -f "$ENDGAME_STATS_SCRIPT" ]; then
  echo "Error: Endgame stats script $ENDGAME_STATS_SCRIPT not found."
  exit 1
fi

# Iterate over all PGN files in the directory
for PGN_FILE in "$PGN_DIR"/*.pgn; do
  # Check if there are any PGN files
  if [ ! -e "$PGN_FILE" ]; then
    echo "No PGN files found in $PGN_DIR."
    exit 1
  fi

  # Separator for clarity
  echo "============================================="
  echo "GETTING ENDGAME STATS FOR: $(basename "$PGN_FILE" | tr '[:lower:]' '[:upper:]')"
  echo "============================================="

  # Run the endgame stats script
  python3 "$ENDGAME_STATS_SCRIPT" "$PGN_FILE"

  # Capture the exit status
  if [ $? -ne 0 ]; then
    echo "---------------------------------------------"
    echo "ERROR PROCESSING: $(basename "$PGN_FILE" | tr '[:lower:]' '[:upper:]')"
    echo "---------------------------------------------"
    exit 1
  fi
done

echo "============================================="
echo "ALL ENDGAME STATS COLLECTED SUCCESSFULLY"
echo "============================================="
