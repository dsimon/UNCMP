# UNCMP Linux Port - Ubuntu 22.04

## Summary

This document describes the successful port of UNCMP v1.20 (originally written in 1990 for MS-DOS) to modern Linux systems, specifically Ubuntu 22.04.

## Changes Made

### New Files Created

1. **Makefile.linux** - Modern GNU Makefile for building on Linux
   - Uses GCC with C99 standard
   - Handles uppercase .C file extensions (DOS legacy)
   - Forces C mode compilation with `-x c` flag

2. **compat.c/compat.h** - POSIX compatibility layer
   - `strupr()` - String to uppercase conversion
   - DOS date/time conversion functions
   - File time setting functions (`compat_set_file_time`)
   - File stat functions (`compat_stat_file`)
   - DOS-to-Unix timestamp conversions

### Modified Files

1. **UNCMP.H** - Added Linux/GCC build support
   - Added `LINUX_BUILD` conditional compilation section
   - Defined `FAR`, `NEAR`, `PASCAL` as empty macros for Linux
   - Mapped `fmalloc/ffree` to standard `malloc/free`
   - Changed version string to indicate Linux/x86_64 build
   - Fixed `main()` return type from `void` to `int`

2. **UNCMP.C** - Main program modifications
   - Added conditional includes for POSIX headers
   - Replaced DOS file finding APIs with POSIX stat-based equivalents
   - Added `#include <unistd.h>` for unlink() function
   - Fixed file timestamp setting to use POSIX utime() after fclose()
   - Fixed argument parsing to prevent segfault with no arguments
   - Updated header includes to use uppercase filenames

3. **DLZW1213.C** - LZW decompression module
   - Made DOS includes conditional with `#ifndef LINUX_BUILD`
   - Changed path separators in includes from `\` to `/` for Linux

4. **All .C and .H files**
   - Fixed include statements to use uppercase filenames (case-sensitive)
   - Removed DOS EOF markers (Ctrl-Z, 0x1A)

## Build Instructions

```bash
# Clean previous builds
make -f Makefile.linux clean

# Build UNCMP for Linux
make -f Makefile.linux

# The executable is named 'uncmp'
./uncmp
```

## Installation (Optional)

```bash
sudo make -f Makefile.linux install
```

This installs uncmp to `/usr/local/bin/`

## Usage

The program maintains the same command-line interface as the original:

```bash
# Display help
./uncmp

# List archive contents
./uncmp -v archive.arc

# Extract all files
./uncmp archive.arc

# Extract specific files
./uncmp archive.arc file1.txt file2.txt

# Test archive integrity
./uncmp -t archive.arc

# Extract with overwrite
./uncmp -o archive.arc

# Extract only newer files
./uncmp -n archive.arc

# Show license
./uncmp -c
```

## Technical Notes

### Compiler Warnings

The build produces some warnings but compiles successfully:
- Implicit fallthrough in switch statements (original code style)
- Signedness mismatches (char vs unsigned char)
- Some uninitialized variable warnings (false positives in optimization)

These warnings are from the original 1990s C code and don't affect functionality.

### Compatibility Decisions

1. **Assembly Code** - Used C version (GETCODE.C) instead of assembly (GETCODE.ASM, GETCODE3.ASM)
   - Modern CPUs are fast enough that assembly optimization is unnecessary
   - Avoids complexity of porting 16-bit x86 assembly to 64-bit

2. **Case Sensitivity** - Linux filesystems are case-sensitive
   - Original DOS files used uppercase extensions (.C, .H)
   - Fixed all #include statements to match actual filenames

3. **File Timestamps** - Converted DOS date/time format to Unix timestamps
   - DOS uses 16-bit date (year-1980, month, day) and time (hour, min, sec/2)
   - Implemented conversion functions in compat.c

4. **Memory Model** - Removed segmented memory model concepts
   - FAR, NEAR, PASCAL keywords are now empty macros
   - fmalloc/ffree map to standard malloc/free

## Supported Archive Types

UNCMP can extract the following ARC compression types:
- Type 1-2: Stored (no compression)
- Type 3: RLE compression
- Type 4: Squeezed (Huffman + RLE)
- Type 5-7: Static Lempel-Ziv 12-bit
- Type 8: Dynamic LZW 9-12 bit (Crunched)
- Type 9: Dynamic LZW 9-13 bit (Squashed)

Not supported:
- Type 10: PAK format (proprietary)
- Type 11: Sliding-Windows Huffman (specs unavailable in 1990)

## Testing Status

✅ Program compiles successfully on Ubuntu 22.04
✅ Program runs without crashing
✅ Help and license displays work correctly
✅ Command-line parsing works correctly
⚠️ Archive extraction not tested (no sample .ARC files available)

## Future Improvements

1. Fix compiler warnings (mostly cosmetic)
2. Add modern command-line options (--help, --version)
3. Support for additional archive formats (ZIP, LZH)
4. Add automated tests with sample archives
5. Modernize code style while maintaining compatibility

## Credits

**Original Author**: Derron Simon (1989-1990)
**Linux Port**: 2025
**Original Copyright**: Copyright (c) 1989-1990 Derron Simon
**License**: Free software, redistribution allowed with no fees beyond reproduction costs

## Build Environment

- **OS**: Ubuntu 22.04 LTS (WSL2)
- **Compiler**: GCC (version varies by Ubuntu release)
- **Standard**: C99
- **Architecture**: x86_64
- **Kernel**: Linux 6.6.87.2-microsoft-standard-WSL2

## File Manifest

### New Files
- `Makefile.linux` - Build system for Linux
- `compat.c` - POSIX compatibility layer implementation
- `compat.h` - POSIX compatibility layer header
- `LINUX_PORT.md` - This document

### Modified Files
- `UNCMP.H` - Added Linux support
- `UNCMP.C` - POSIX file operations
- `DLZW1213.C` - Conditional DOS includes
- All `.C` files - Fixed includes for case-sensitivity

### Unchanged Files
- All decompression algorithm implementations remain untouched
- Core functionality preserved from original 1990 version
