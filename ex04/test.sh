#!/bin/zsh
# Test script for Sed is for losers
set -e

# Build
make -C .

# Run tests
./replace test.txt Hello Hi

echo "Result in test.txt.replace:"
cat test.txt.replace
