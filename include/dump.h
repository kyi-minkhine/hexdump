// License: MIT
//
// hexdump/include/dump.h
// Copyright 2026 Kyi Min Khine. All rights reserved.

#ifndef hexdump_dump_h
#define hexdump_dump_h

typedef enum {
    MODE_NOT_EXIST = -1, // error handling when wrong input or invalid expression
    MODE_LINES,          // read by line
    MODE_OFFSET,         // read by offset
    MODE_FREQUENCY,      // read by unique with numbers of apperance
} DumpMode;

typedef enum {
    FORMAT_NOT_EXIST = -1,
    FORMAT_BINARY,
    FORMAT_HEX,
    FORMAT_CHAR,
} DumpFormat;

DumpMode getMode(int opt);
DumpFormat getFormat(int opt);
void dump(FILE* f, DumpMode mode, DumpFormat format);

#endif
