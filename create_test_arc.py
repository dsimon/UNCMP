#!/usr/bin/env python3
"""
Create a minimal valid ARC archive file for testing UNCMP.
This creates an ARC file with type 2 compression (stored/uncompressed).
"""

import struct
import os

def create_test_arc(output_file="test.arc"):
    """Create a minimal ARC archive with one stored file."""

    # Test file content
    test_content = b"Hello, World!\nThis is a test file for UNCMP.\nTesting ARC format decompression.\n"
    test_filename = "TEST.TXT"

    # Pad filename to 13 bytes
    padded_filename = test_filename.encode('ascii').ljust(13, b'\x00')

    # Calculate CRC (simple implementation for testing)
    def calc_crc(data):
        """Simple CRC-16 calculation"""
        crc = 0
        for byte in data:
            crc = crc ^ byte
            for _ in range(8):
                if crc & 1:
                    crc = (crc >> 1) ^ 0xA001
                else:
                    crc = crc >> 1
        return crc & 0xFFFF

    crc = calc_crc(test_content)

    # DOS date/time (example: 1990-03-17 12:00:00)
    # DOS date: year-1980(7) month(4) day(5)
    # DOS time: hour(5) minute(6) second/2(5)
    dos_date = ((1990-1980) << 9) | (3 << 5) | 17  # March 17, 1990
    dos_time = (12 << 11) | (0 << 5) | 0            # 12:00:00

    # ARC header for stored file (type 2)
    # struct archive_header {
    #     char arcmark;           // 0x1a
    #     char atype;             // 2 = stored (uncompressed)
    #     char name[13];          // filename
    #     unsigned long size;     // compressed size
    #     int date;               // DOS date
    #     int time;               // DOS time
    #     unsigned crc;           // CRC-16
    #     unsigned long length;   // original size
    # };

    header = struct.pack(
        '<BB13sLHHHL',
        0x1a,                    # arcmark
        2,                       # atype (2 = stored/uncompressed)
        padded_filename,         # name[13]
        len(test_content),       # size (compressed)
        dos_date,                # date
        dos_time,                # time
        crc,                     # CRC
        len(test_content)        # length (original)
    )

    # End of archive marker
    end_marker = struct.pack('<BB', 0x1a, 0x00)

    # Write the ARC file
    with open(output_file, 'wb') as f:
        f.write(header)
        f.write(test_content)
        f.write(end_marker)

    print(f"Created test ARC file: {output_file}")
    print(f"  Filename: {test_filename}")
    print(f"  Size: {len(test_content)} bytes")
    print(f"  Type: 2 (stored/uncompressed)")
    print(f"  CRC: 0x{crc:04X}")

if __name__ == "__main__":
    create_test_arc()
