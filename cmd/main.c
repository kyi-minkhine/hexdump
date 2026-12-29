// License: MIT
//
// hexdump/cmd/main.c
// Copyright 2026 Kyi Min Khine. All rights reserved.

// A hex dump shows the raw bytes inside a file, written as numbers.
// It is a text-based view of raw computer data (from memory, a file,
// or a storage device) shown in hexadecimal. Common use cases include
// debugging, file inspection, safe data transfer, reverse engineering
// and digital forensics.

#include <unistd.h>

#include "common.h"
#include "dump.h"

void printHelp(char* bin) {
    fprintf(stderr, "Usage:\n");
    fprintf(stderr, "  %s [-l | -o | -f] <file>\n", bin);
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printHelp(argv[0]);
        return 1;
    }

    DumpMode mode = DUMP_OFFSET;
    int opt;

    while ((opt = getopt(argc, argv, "lof")) != -1) {
        mode = getMode(opt);

        if (mode == DUMP_NOT_EXIST) {
            printHelp(argv[0]);
            return 1;
        }
    }

    if (optind >= argc) {
        printHelp(argv[0]);
        return 1;
    }

    FILE* f = fopen(argv[optind], "rb");
    if (f == NULL) {
        perror(argv[1]);
        return 1;
    }

    dump(f, mode);

    fclose(f);

    return 0;
}
