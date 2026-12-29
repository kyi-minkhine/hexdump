# hexdump

A tiny C util that shows the raw bytes of a file.

## Build

    make

## Usage

    ./build/hexdump [-l|-o|-f] [-b|-x|-c] <file>

| Option | Meaning |
|---|---|
| `-l` | dump line by line |
| `-o` | dump with offsets (default) |
| `-f` | dump how often each byte appears |
| `-b` | show bytes in binary |
| `-x` | show bytes in hex (default) |
| `-c` | show bytes in character |

## Example

    $ printf 'hello\n' > test/test.txt
    $ ./build/hexdump test/test.txt
    00000000 | 68 65 6c 6c 6f 0a

## Clean

    make clean
