CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -O2
COMMON = src/bits.c src/gpio.c src/ring_buffer.c src/debounce.c
HEADERS = $(wildcard include/*.h)
EXAMPLES = build/bits build/gpio build/uart_sim build/controller
TESTS = build/test build/test_extended
.PHONY: all run test clean
all: $(EXAMPLES) $(TESTS)
build:
	mkdir -p build
build/%: examples/%.c $(COMMON) $(HEADERS) | build
	$(CC) $(CFLAGS) -Iinclude $< $(COMMON) -o $@
$(TESTS): build/%: tests/%.c $(COMMON) $(HEADERS) | build
	$(CC) $(CFLAGS) -Iinclude $< $(COMMON) -o $@
run: $(EXAMPLES)
	@set -e; for program in $(EXAMPLES); do ./$$program; done
test: $(TESTS)
	@set -e; for program in $(TESTS); do ./$$program; done
clean:
	rm -rf build
