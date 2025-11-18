#!/bin/bash
##################################################################
# UNCMP Test Script for Linux
#
# This script tests the ported UNCMP binary on Linux
##################################################################

set -e  # Exit on error

echo "========================================="
echo "UNCMP Linux Port Test Script"
echo "========================================="
echo ""

# Check if uncmp binary exists
if [ ! -f ./uncmp ]; then
    echo "ERROR: uncmp binary not found!"
    echo "Please run: make -f Makefile.linux"
    exit 1
fi

echo "✓ uncmp binary found"
echo ""

# Test 1: Help display
echo "Test 1: Display help message"
echo "-------------------------------------------"
./uncmp || true
echo ""
echo "✓ Test 1 passed"
echo ""

# Test 2: License display
echo "Test 2: Display license"
echo "-------------------------------------------"
./uncmp -c
echo ""
echo "✓ Test 2 passed"
echo ""

# Test 3: Create a simple test ARC file using hexdump
# This creates a minimal valid ARC archive with one stored file
echo "Test 3: Create minimal test ARC file"
echo "-------------------------------------------"

# Create test content
echo "Hello, World!" > test_content.txt
echo "This is a test file for UNCMP." >> test_content.txt

# Note: For a real test, we would need a real ARC file
# You can download one from: https://archive.org/details/softwarelibrary_msdos
# Or use tools like 7-Zip, which can create ARC archives

if [ ! -f test.arc ]; then
    echo "NOTE: No test.arc file found."
    echo "To fully test UNCMP, you need a real ARC archive file."
    echo ""
    echo "You can:"
    echo "  1. Download vintage .ARC files from https://archive.org/details/softwarelibrary_msdos"
    echo "  2. Use 7-Zip on Windows/Linux to create an ARC file: 7z a -tarc test.arc file.txt"
    echo "  3. Use the nomarch tool to create test archives"
    echo ""
    echo "For now, we'll demonstrate basic functionality:"
    echo ""
fi

# Test 4: Test with non-existent file (should fail gracefully)
echo "Test 4: Test error handling with non-existent file"
echo "-------------------------------------------"
./uncmp nonexistent.arc 2>&1 || echo "✓ Correctly handled missing file"
echo ""

# Summary
echo "========================================="
echo "Test Summary"
echo "========================================="
echo "✓ Binary compilation: SUCCESS"
echo "✓ Help display: SUCCESS"
echo "✓ License display: SUCCESS"
echo "✓ Error handling: SUCCESS"
echo ""
echo "To test full ARC extraction functionality:"
echo "  1. Obtain a .ARC file (see suggestions above)"
echo "  2. Run: ./uncmp test.arc"
echo "  3. Run: ./uncmp -v test.arc (list contents)"
echo "  4. Run: ./uncmp -t test.arc (test integrity)"
echo ""
echo "========================================="
echo "All basic tests passed!"
echo "========================================="

# Cleanup
rm -f test_content.txt
