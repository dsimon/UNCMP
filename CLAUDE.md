# CLAUDE.md - AI Assistant Guide for UNCMP

## Project Overview

**UNCMP v1.20** is a historical ARC archive decompression utility written in C by Derron Simon in 1989-1990. This is a vintage MS-DOS application that extracts files from ARC format archives, one of the first widely-used lossless data compression formats for PCs.

### Key Facts
- **Language**: ANSI C (with MS-DOS specific extensions)
- **Original Platform**: MS-DOS 3.30 on 80386
- **Total Lines of Code**: ~2,248 lines (C source + headers)
- **License**: Public Domain (with retained copyright)
- **Build Systems**: Microsoft C 5.1, Quick C 2.0, Turbo C 2.0
- **Memory Model**: SMALL (originally HUGE for Turbo C v1.03-1.04)
- **Architecture**: Modular, performance-optimized

## Historical Context

**CRITICAL**: This is 1989-1990 vintage code. When working with this codebase:

1. **Do not "modernize" without explicit request** - The code uses period-appropriate patterns
2. **Respect the optimization philosophy** - Speed was prioritized over portability
3. **Preserve historical artifacts** - Manual `register` keywords, inline macros, far pointers, etc.
4. **Understand the constraints** - 1MB RAM, MS-DOS filesystem, 16-bit architecture
5. **This is NOT malware** - It's a legitimate decompression utility from the early PC era

## Codebase Structure

### Directory Layout
```
UNCMP/
├── Core Application
│   ├── UNCMP.C          # Main entry point, command-line parsing
│   ├── UNCMP.H          # Global function prototypes and defines
│   ├── GLOBAL.H         # External variable declarations
│   └── GLOBAL.C         # Global variable definitions
│
├── Archive Format
│   ├── ARCHEAD.H        # Archive header structure definition
│   └── GETHEAD.C        # Archive header reading
│
├── Decompression Algorithms (by ARC type)
│   ├── STORE.C          # Type 1-2: No compression
│   ├── RLE.C            # Type 3: RLE compression
│   ├── HUFFMAN.C        # Type 4: Squeezing (Huffman + RLE)
│   ├── SLZW12.C         # Type 5-7: Static LZW 12-bit
│   ├── DLZW1213.C       # Type 8-9: Dynamic LZW 9-12/13 bit
│   ├── GETCODE.C        # C version of getcode() for DLZW
│   ├── GETCODE.ASM      # x86 assembly getcode() (8088/286)
│   └── GETCODE3.ASM     # 80386 assembly getcode()
│
├── Core Operations
│   ├── DISPATCH.C       # Dispatches to correct decompression routine
│   ├── DOUNCMP.C        # Core decompression orchestration
│   ├── PACK.C           # Packing/unpacking utilities
│   └── OUTPUT.C         # File output handling
│
├── File Management
│   ├── FILELIST.C       # File list management (filtering, wildcards)
│   ├── LISTARC.C        # Archive listing functionality
│   └── TESTARC.C        # Archive integrity testing
│
├── Utilities
│   ├── CRC.C            # CRC calculation for integrity checking
│   ├── ERRORS.C         # Error handling routines
│   ├── LICENSE.C        # License display
│   └── STUBS.C          # MSC/QC optimization stubs
│
├── Build System
│   ├── MAKEFILE         # Generic NDMAKE45 makefile
│   ├── MAKEFILE.MSC     # Microsoft C MAKE syntax
│   ├── MAKEFILE.QC      # Quick C NMAKE syntax
│   ├── MAKEFILE.TCC     # Turbo C MAKE syntax
│   ├── MAKE286.MSC      # 80286 build
│   ├── MAKE386.MSC      # 80386 build
│   ├── LINK.LST         # Linker file list
│   ├── LINK386.LST      # 386 linker file list
│   ├── TLINK.LST        # Turbo linker file list
│   ├── UNCMP.MAK        # Quick C IDE project
│   ├── UNCMP.PRJ        # Turbo C project
│   └── UNCMP.TC         # Turbo C configuration
│
├── Documentation
│   ├── README.md        # Modern GitHub README
│   ├── PROGRAMR.MAN     # Programmer's manual
│   ├── USER.MAN         # User manual
│   ├── README.103       # v1.03 release notes
│   └── README.104       # v1.04 release notes
│
└── Binary
    └── UNCMP.EXE        # Compiled executable (LZEXE compressed)
```

## Architecture & Data Flow

### Command Processing Flow
```
main() [UNCMP.C]
    ↓
Parse command-line flags (-x, -t, -v, -p, -o, -w, -n, -c)
    ↓
Open archive file
    ↓
Read archive headers [GETHEAD.C]
    ↓
For each file in archive:
    ├─→ List mode: list_arc() [LISTARC.C]
    ├─→ Test mode: test_file() [TESTARC.C]
    ├─→ Extract mode: extract_file() [UNCMP.C]
    │       ↓
    │   Check file list filter [FILELIST.C]
    │       ↓
    │   Dispatch by archive type [DISPATCH.C]
    │       ↓
    │   ┌─────────────────────────────────┐
    │   │ Decompression Dispatcher        │
    │   ├─────────────────────────────────┤
    │   │ Type 1-2 → store_decomp()       │
    │   │ Type 3   → rle_decomp()         │
    │   │ Type 4   → sq_decomp()          │
    │   │ Type 5-7 → slzw_decomp()        │
    │   │ Type 8-9 → dlzw_decomp()        │
    │   │ Type 10  → NOT SUPPORTED (PAK)  │
    │   └─────────────────────────────────┘
    │       ↓
    │   Output to file [OUTPUT.C]
    │       ↓
    │   CRC verification [CRC.C]
    └─→ Console mode: con_output() [UNCMP.C]
```

### ARC Format Support

| Type | Description | Module | Status |
|------|-------------|--------|--------|
| 1 | Uncompressed (old header) | STORE.C | ✓ Supported |
| 2 | Uncompressed (new header) | STORE.C | ✓ Supported |
| 3 | RLE compression | RLE.C | ✓ Supported |
| 4 | Huffman + RLE (Squeezing) | HUFFMAN.C | ✓ Supported |
| 5 | Static LZW 12-bit (no RLE) | SLZW12.C | ✓ Supported |
| 6 | Static LZW 12-bit (with RLE) | SLZW12.C | ✓ Supported |
| 7 | Static LZW 12-bit (RLE, new hash) | SLZW12.C | ✓ Supported |
| 8 | Dynamic LZW 9-12 bit (with RLE) | DLZW1213.C | ✓ Supported |
| 9 | Dynamic LZW 9-13 bit (no RLE) | DLZW1213.C | ✓ Supported |
| 10 | Dynamic LZW 2-13 bit (PAK crushing) | - | ✗ NOT SUPPORTED |
| 11 | Sliding-Windows Huffman (distilling) | - | ✗ NOT SUPPORTED |

## Key Technical Conventions

### Memory Management

```c
// Far pointer allocation for large data structures
// (required in SMALL memory model with 64k data segment limit)

// Dynamic allocation moved to far heap in v1.10+
table = (int FAR *) fmalloc(TABLE_SIZE * sizeof(int));
if (table == NULL) mem_error();

// Always free on cleanup
ffree(table);
```

**Key Points:**
- SMALL model: 64k code, 64k data (requires far pointers for large arrays)
- COMPACT model: 64k code, 1MB data (for ANSI C ports)
- Dynamic allocation introduced in v1.10 (was static in v1.03-1.04)
- `fmalloc()`/`ffree()` for far memory (MSC), `farmalloc()`/`farfree()` (Turbo C)

### Compiler Directives

```c
// Multi-compiler support via conditional compilation
#if defined(__TURBOC__)
    // Turbo C specific code
#elif defined(QC) || defined(MSC)
    // Microsoft C / Quick C code
#else
    // Generic ANSI C
#endif

// Memory model keywords
#define PASCAL pascal    // Calling convention (args right-to-left)
#define NEAR   near      // 16-bit pointer (same segment)
#define FAR    far       // 32-bit pointer (segment:offset)
```

### Performance Optimizations

```c
// Manual register allocation (author's choice over compiler optimization)
register int i;
register unsigned char c;

// Inline macro for hot path (CRC calculation)
#define add1crc(x) crc = ((crc >> 8) & 0x00FF) ^ crctab[(crc ^ x) & 0x00FF];

// Assembly language for critical paths (v1.20+)
// getcode() implemented in GETCODE.ASM / GETCODE3.ASM
```

**Philosophy (per PROGRAMR.MAN:172)**: Speed prioritized over portability. Inline functions replaced function calls for I/O operations.

### File I/O Patterns

```c
// 16k buffered I/O
#define OUTBUFSIZE 16384
#define INBUFSIZE  16384

// Binary mode required for compressed data
FILE *in = fopen(arcname, "rb");

// DOS-specific: File timestamp preservation
// MS-DOS specific code in UNCMP.C for setftime()
```

### Global State

The application uses global variables (defined in GLOBAL.C, declared in GLOBAL.H):

```c
unsigned int state;        // Current state machine state
unsigned int crc;          // Running CRC value
long sizeleft;            // Bytes remaining to process
int errors;               // Error count
char path[63];            // Extract path
int crctab[];             // CRC lookup table
struct archive_header archead;  // Current file header

// Command-line flags
char warning;             // Show warnings (-w toggles off)
char overwrite;           // Auto-overwrite (-o)
char testinteg;           // Test integrity (-t)
char listarchive;         // List mode (-v/-l)
char console;             // Output to console (-p)
char extractnew;          // Extract only newer (-n)
```

## Development Workflows

### Building the Project

#### Modern Development (Git)
```bash
# Clone repository
git clone <repository-url>
cd UNCMP

# For historical reference only - requires period compilers
# See build instructions below for modern compilation
```

#### Original Build Methods (1990)

**Microsoft C 5.1:**
```bash
make -f MAKEFILE.MSC
# or for 286 optimizations
make -f MAKE286.MSC
# or for 386 optimizations
make -f MAKE386.MSC
```

**Quick C 2.0:**
```bash
nmake -f MAKEFILE.QC
# or load UNCMP.MAK in QC IDE
```

**Turbo C 2.0:**
```bash
make -f MAKEFILE.TCC
# or load UNCMP.PRJ in TC IDE
# Remember to pack executable: EXEPACK UNCMP.EXE
```

**Generic ANSI C:**
```bash
ndmake45 -f MAKEFILE
```

#### Post-Build Processing (v1.20)
```bash
# Original release used LZEXE v0.90 for 33% size reduction
LZEXE UNCMP.EXE
```

### Testing Approach

**Manual Testing (1990 era):**
1. Create test archives with various compression types
2. Test extraction: `UNCMP test.arc`
3. Test listing: `UNCMP -v test.arc`
4. Test integrity: `UNCMP -t test.arc`
5. Test selective extraction: `UNCMP test.arc *.txt`
6. Test path extraction: `UNCMP test.arc c:\output\`
7. Verify CRC checksums match

**Module Testing:**
- `TESTARC.C` provides integrity checking via CRC validation
- No automated test suite (not common in 1989)
- Testing focused on real-world ARC files from SEA ARC, PKARC

### Version History

| Version | Date | Key Changes |
|---------|------|-------------|
| 1.03 | 1989 | First release, most portable code |
| 1.04 | 1989 | Speed optimizations, inline putc_pak(), NEAR defines |
| 1.10 | 1990 | Dynamic far memory allocation, SMALL model, console output |
| 1.12 | 1990 | (Not released) Removed GNU license, added -n flag |
| **1.20** | **3-17-90** | **Assembly getcode(), 386 support, LZEXE compression** |

## AI Assistant Guidelines

### When Working with This Codebase

#### DO:
1. **Respect historical context** - This is a snapshot of 1989-1990 software engineering
2. **Preserve optimization strategies** - Manual `register`, inline macros, assembly code
3. **Maintain portability layer** - Keep multi-compiler support (#ifdef blocks)
4. **Follow existing style** - K&R C style, compact formatting
5. **Document ARC format knowledge** - Reference PROGRAMR.MAN:62-74 for compression types
6. **Test with real ARC files** - If making changes, validate against actual archives
7. **Understand memory constraints** - 1MB RAM, 64k data segments
8. **Read the manuals first** - PROGRAMR.MAN and USER.MAN contain critical context

#### DON'T:
1. **Don't modernize unless asked** - No automatic refactoring to C99/C11
2. **Don't remove "inefficiencies"** - They may be intentional optimizations
3. **Don't change memory model** - SMALL model is deliberate (v1.10+ decision)
4. **Don't add dependencies** - Keep it self-contained
5. **Don't assume bugs** - Compiler warnings were acknowledged in PROGRAMR.MAN:136
6. **Don't implement PAK support** - Type 10/11 specs were proprietary (see PROGRAMR.MAN:188)
7. **Don't remove assembly code** - It's a performance-critical optimization

### Common Queries & Responses

**Q: Why are there compiler warnings?**
A: Per PROGRAMR.MAN:136-138, data conversion warnings from MSC/QC and precision warnings from Turbo C are expected and should be ignored.

**Q: Why manual `register` keywords everywhere?**
A: Per PROGRAMR.MAN:151-157, the author found human judgment outperformed compiler optimization for register allocation in 1990.

**Q: Why inline macros instead of functions?**
A: Per PROGRAMR.MAN:152-153, replacing functions with inline code (especially for I/O) was a deliberate speed optimization. See `add1crc` macro in UNCMP.H:77.

**Q: Why assembly language?**
A: The `getcode()` function in DLZW1213.C is the hot path for type 8-9 decompression. Assembly versions (GETCODE.ASM, GETCODE3.ASM) provide significant speedup. Hand-coded 386 version was on the wish list (PROGRAMR.MAN:109).

**Q: Can this support ZIP/LZH/other formats?**
A: The author considered it (PROGRAMR.MAN:116), but UNCMP is specifically designed for ARC format. Adding other formats would require significant architectural changes.

**Q: Why far pointers?**
A: SMALL memory model limits data segment to 64k. Decompression tables exceed this, requiring FAR pointers into extended memory segments (segment:offset addressing).

### Code Reading Guide

**Start here for understanding:**
1. `README.md` - Modern overview
2. `PROGRAMR.MAN` - Programmer's manual (comprehensive!)
3. `USER.MAN` - User perspective and features
4. `UNCMP.H` - Function prototypes and key defines
5. `ARCHEAD.H` - Archive format structure
6. `UNCMP.C` - Main entry point and command processing
7. `DISPATCH.C` - See how archive types route to algorithms

**For decompression algorithms:**
1. `DLZW1213.C` - Most complex (dynamic LZW)
2. `SLZW12.C` - Static LZW variants
3. `HUFFMAN.C` - Classic Huffman coding
4. `RLE.C` - Run-length encoding
5. `STORE.C` - Simplest (uncompressed)

**For understanding data flow:**
1. Follow a file from `main()` through extraction
2. Trace CRC calculation path (`CRC.C`, `add1crc` macro)
3. Examine file filtering (`FILELIST.C`, `compare_files()`)

## Git Conventions

### Branch Strategy
- `main` - Historical source code as released in 1990
- Feature branches for modern ports/enhancements: `feature/<description>`
- Bug fixes: `fix/<issue>`

### Commit Messages
Use conventional format respecting the historical nature:
```
<type>: <description>

[optional body explaining historical context]
```

Examples:
- `docs: Add CLAUDE.md for AI assistant guidance`
- `fix: Correct memory leak in slzw_decomp (preserves 1990 style)`
- `port: Add modern GCC makefile (non-invasive changes)`

### What Belongs in Git
- ✓ Source files (*.C, *.H, *.ASM)
- ✓ Documentation (*.MAN, *.md, README.*)
- ✓ Build scripts (MAKEFILE*, *.MAK, *.PRJ, *.TC, *.LST)
- ✓ Historical binary (UNCMP.EXE - for reference)
- ✗ Build artifacts (*.OBJ, *.MAP, *.BAK)
- ✗ Temporary files (*.TMP, *.$$)

## Key Files Reference

| File | Lines | Purpose | Critical? |
|------|-------|---------|-----------|
| UNCMP.C | ~250 | Main entry, command-line parsing | ✓ |
| DLZW1213.C | ~200 | Dynamic LZW (types 8-9) | ✓ |
| SLZW12.C | ~280 | Static LZW (types 5-7) | ✓ |
| HUFFMAN.C | ~110 | Huffman coding (type 4) | ✓ |
| DISPATCH.C | ~70 | Algorithm dispatcher | ✓ |
| GETHEAD.C | ~55 | Archive header parser | ✓ |
| FILELIST.C | ~145 | File filtering/wildcards | ○ |
| CRC.C | ~100 | CRC calculation | ○ |
| OUTPUT.C | ~55 | File output | ○ |
| GETCODE.ASM | ~230 | x86 assembly optimization | ○ |
| GETCODE3.ASM | ~230 | 386 assembly optimization | ○ |

**Legend:** ✓ = Core logic, ○ = Supporting

## External References

### ARC Format Specification
- Wikipedia: https://en.wikipedia.org/wiki/ARC_(file_format)
- Archive header structure: `ARCHEAD.H:18-28`
- Type descriptions: `PROGRAMR.MAN:62-74`

### Historical Software
- **ARC**: Original archiver by System Enhancement Associates (SEA)
- **PKARC**: Phil Katz's ARC-compatible archiver (later became PKZIP)
- **PAK**: NoGate Consultants (used proprietary types 10-11)
- **LZEXE v0.90**: EXE compressor used for distribution

### Development Tools (1990)
- **Microsoft C 5.1** (MSC): Primary compiler
- **Microsoft Quick C 2.0** (QC): Development/testing
- **Turbo C 2.0**: Alternative compiler (Borland)
- **EC Editor**: Text editor from C Source
- **GRiDCASE 1530**: 80386 portable, MS-DOS 3.30, 1MB RAM

## Wish List / Known Limitations

From PROGRAMR.MAN:95-106:

### Not Implemented
- ✗ Encrypted (garbled) file support
- ✗ Type 10 crushing (PAK format - specs unavailable)
- ✗ Type 11 distilling (Sliding-Windows Huffman)
- ✗ Wildcard archive names (`UNCMP *.arc *.c`)
- ✗ Self-extracting archive capability

### Possible Enhancements
- Hand-coded 80386 assembly getcode() (auto-generated exists)
- Faster RLE decoding with large buffer handling
- Support for ZIP/LZH formats (architectural change)

### Design Decisions (Won't Change)
- Speed prioritized over portability (PROGRAMR.MAN:172-185)
- Manual optimizations over compiler automatic optimization
- Inline macros for hot paths

## Contact Information (Historical)

**Original Author:** Derron Simon (1990)
- Address: P.O. Box 179, Gradyville, PA 19342
- Phone: (215)459-2981, (215)459-3631
- GEnie: D.SIMON
- CompuServe: 72571,1524
- Distribution BBS: PAL Software BBS, Rydal Board BBS

**Note:** This is historical information. The author was 18 years old in 1990 and looking for colleges to major in computer science.

## Modern Usage

This codebase is primarily of **historical and educational value**. For production ARC file handling in modern environments, consider:
- Using modern archival tools (7-Zip, WinRAR support ARC)
- Studying the algorithms for compression education
- Porting to modern C (with care to preserve behavior)
- Analyzing 1989-1990 software engineering practices

## Summary

UNCMP is a well-documented, performance-optimized ARC decompression utility from the early PC era. When working with this code:

1. **Read PROGRAMR.MAN first** - It explains all design decisions
2. **Preserve historical integrity** - This is a time capsule
3. **Respect the optimization philosophy** - Speed was the priority
4. **Test thoroughly** - CRC validation is built-in for integrity
5. **Document any changes** - Maintain the spirit of comprehensive documentation

The code is clean, well-commented, and represents solid 1989-1990 era C programming practices. Treat it with the respect due to a carefully crafted historical artifact.

---

*This CLAUDE.md was created in 2025 to help AI assistants understand and work effectively with this historical codebase while preserving its integrity and educational value.*
