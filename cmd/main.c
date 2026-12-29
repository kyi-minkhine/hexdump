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
    fprintf(stderr, "  %s [-l|-o|-f] [-b|-x|-c] <file>\n", bin);
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printHelp(argv[0]);
        return 1;
    }

    DumpMode mode = MODE_OFFSET;
    DumpFormat format = FORMAT_HEX;
    int opt;

    while ((opt = getopt(argc, argv, "lofbxc")) != -1) {
        switch (opt) {
            case 'l':
            case 'o':
            case 'f':
                mode = getMode(opt);
                break;
            case 'b':
            case 'x':
            case 'c':
                format = getFormat(opt);
                break;
            default:
                printHelp(argv[0]);
                return 1;
        }

        if (mode == MODE_NOT_EXIST || format == FORMAT_NOT_EXIST) {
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

    dump(f, mode, format);

    fclose(f);

    return 0;
}
