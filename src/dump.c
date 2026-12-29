// License: MIT
//
// hexdump/src/dump.c
// Copyright 2026 Kyi Min Khine. All rights reserved.

#include "common.h"
#include "dump.h"

static void dumpLines(FILE* f) {
    size_t offset = 0;
    int c;

    printf("%08zx  ", offset);
    while ((c = fgetc(f)) != EOF) {
        printf("%02x ", c);
        offset++;

        if (c == '\n') printf("\n%08zx  ", offset);
    }
    printf("\n");
}

static void dumpOffset(FILE* f) {
    const size_t BUFF = 16;
    const uint8_t BYTE = 1;

    uint8_t buf[BUFF];
    size_t offset = 0;
    size_t n;

    while ((n = fread(buf, BYTE, BUFF, f)) > 0) {
        printf("%08zx  ", offset);

        for (size_t i = 0; i < BUFF; i++) {
            if (i < n) printf("%02x ", buf[i]);
            else printf("   ");
            if (i == ((BUFF / 2) - 1)) printf(" ");
        }
        printf("\n");

        offset += n;
    }
}

static void dumpFrequency(FILE* f) {
    const size_t BUFF = 256;

    size_t counts[BUFF] = {}; // one counter per byte value
    int c;

    while ((c = fgetc(f)) != EOF) {
        counts[c]++;
    }

    for (size_t i = 0; i < BUFF; i++) {
        if (counts[i] != 0) printf("%02zx - %zi\n", i, counts[i]);
    }
    printf("\n");
}

DumpMode getMode(int opt) {
    switch (opt) {
        case 'l': return DUMP_LINES;
        case 'o': return DUMP_OFFSET;
        case 'f': return DUMP_FREQUENCY;

        default: return DUMP_NOT_EXIST;
    }
}

void dump(FILE* f, DumpMode mode) {
    switch (mode) {
        case DUMP_LINES:     dumpLines(f);     break;
        case DUMP_OFFSET:    dumpOffset(f);    break;
        case DUMP_FREQUENCY: dumpFrequency(f); break;
        case DUMP_NOT_EXIST: break;
    }
}
