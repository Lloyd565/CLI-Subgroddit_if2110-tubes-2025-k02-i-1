CC = gcc
CFLAGS = -Wall

SRC := $(wildcard src/*.c src/*/*.c)
OBJS := $(SRC:src/%.c=build/%.o)

all: bin/main

bin/main: $(OBJS)
	mkdir -p bin
	$(CC) $(OBJS) -o $@

build/%.o: src/%.c
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf build bin

run: bin/main
	./bin/main
