// License: MIT
//
// hexdump/include/dump.h
// Copyright 2026 Kyi Min Khine. All rights reserved.

#ifndef hexdump_dump_h
#define hexdump_dump_h

typedef enum {
    DUMP_NOT_EXIST = -1, // error handling when wrong input or invalid expression
    DUMP_LINES,          // read by line
    DUMP_OFFSET,         // read by offset
    DUMP_FREQUENCY,      // read by unique with numbers of apperance
} DumpMode;

DumpMode getMode(int opt);
void dump(FILE* f, DumpMode mode);

#endif
