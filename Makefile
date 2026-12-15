CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -O2
COMMON = src/bits.c src/gpio.c
.PHONY: all run test clean
all: build/bits build/gpio build/test

build:
	mkdir -p build

build/%: examples/%.c $(COMMON) include/lab.h | build
	$(CC) $(CFLAGS) -Iinclude $< $(COMMON) -o $@

build/test: tests/test.c $(COMMON) include/lab.h | build
	$(CC) $(CFLAGS) -Iinclude $< $(COMMON) -o $@

run: build/bits build/gpio
	./build/bits
	./build/gpio

test: build/test
	./build/test

clean:
	rm -rf build
