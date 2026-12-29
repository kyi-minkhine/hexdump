CC = gcc
CFLAGS = -Wall -Wextra -g -Iinclude

SRC = $(wildcard cmd/*.c src/*.c)
OBJ = $(SRC:%.c=build/%.o)

build/hexdump: $(OBJ)
	$(CC) $(OBJ) -o $@

build/%.o: %.c $(wildcard include/*.h)
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

.PHONY: run clean

run: build/hexdump
	./build/hexdump $(ARG_1) $(ARG_2)

clean:
	rm -rf build
