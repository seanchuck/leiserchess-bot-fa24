#!/bin/bash

# Directory containing the test files
TEST_DIR="../tests/test_files"

# Check if the directory exists
if [ ! -d "$TEST_DIR" ]; then
  echo "Error: Test directory $TEST_DIR does not exist."
  exit 1
fi

# Iterate over all text files in the test directory
for TEST_FILE in "$TEST_DIR"/*.txt; do
  # Check if any text files exist
  if [ ! -e "$TEST_FILE" ]; then
    echo "No test files found in $TEST_DIR."
    exit 1
  fi
  
  # Separator for clarity
  echo "---------------------------------------------"
  echo "RUNNING TEST: $(basename "$TEST_FILE" | tr '[:lower:]' '[:upper:]')"
  echo "---------------------------------------------"
  
  # Run the test
  make test TEST_FILE="$TEST_FILE"
  
  # Capture the exit status
  if [ $? -ne 0 ]; then
    echo "---------------------------------------------"
    echo "TEST FAILED: $(basename "$TEST_FILE" | tr '[:lower:]' '[:upper:]')"
    echo "---------------------------------------------"
    exit 1
  fi
done

echo "---------------------------------------------"
echo "ALL TESTS COMPLETED SUCCESSFULLY"
echo "---------------------------------------------"
