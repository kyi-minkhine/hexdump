// License: MIT
//
// hexdump/src/dump.c
// Copyright 2026 Kyi Min Khine. All rights reserved.

#include <ctype.h>

#include "common.h"
#include "dump.h"

static void dumpFormat(DumpFormat format, int c) {
    switch (format) {
        case FORMAT_BINARY: printf("%08b ", c); break;
        case FORMAT_HEX: printf("%02x ", c); break;
        case FORMAT_CHAR: putchar(isprint(c) ? c : 0); break;
        case FORMAT_NOT_EXIST: break;
    }
}

static void dumpLines(FILE* f, DumpFormat format) {
    size_t offset = 0;
    int c;

    printf("%08zx | ", offset);
    while ((c = fgetc(f)) != EOF) {
        dumpFormat(format, c);
        offset++;

        if (c == '\n') printf("\n%08zx | ", offset);
    }
    printf("\n");
}

static void dumpOffset(FILE* f, DumpFormat format) {
    const size_t BUFF = 16;
    const uint8_t BYTE = 1;

    uint8_t buf[BUFF];
    size_t offset = 0;
    size_t n;

    while ((n = fread(buf, BYTE, BUFF, f)) > 0) {
        printf("%08zx | ", offset);

        for (size_t i = 0; i < BUFF; i++) {
            if (i < n) dumpFormat(format, buf[i]);
            else printf("   ");
            if (i == ((BUFF / 2) - 1)) printf(" ");
        }
        printf("\n");

        offset += n;
    }
}

static void dumpFrequency(FILE* f, DumpFormat format) {
    const size_t BUFF = 256;

    size_t counts[BUFF] = {}; // one counter per byte value
    int c;

    while ((c = fgetc(f)) != EOF) {
        counts[c]++;
    }

    for (size_t i = 0; i < BUFF; i++) {
        if (counts[i] != 0) {
            dumpFormat(format, i);
            printf("| %zi\n", counts[i]);
        }
    }
    printf("\n");
}

DumpMode getMode(int opt) {
    switch (opt) {
        case 'l': return MODE_LINES;
        case 'o': return MODE_OFFSET;
        case 'f': return MODE_FREQUENCY;

        default: return MODE_NOT_EXIST;
    }
}

DumpFormat getFormat(int opt) {
    switch (opt) {
        case 'b': return FORMAT_BINARY;
        case 'x': return FORMAT_HEX;
        case 'c': return FORMAT_CHAR;

        default: return FORMAT_NOT_EXIST;
    }
}

void dump(FILE* f, DumpMode mode, DumpFormat format) {
    switch (mode) {
        case MODE_LINES:     dumpLines(f, format);     break;
        case MODE_OFFSET:    dumpOffset(f, format);    break;
        case MODE_FREQUENCY: dumpFrequency(f, format); break;
        case MODE_NOT_EXIST: break;
    }
}
