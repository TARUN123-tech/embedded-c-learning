# Embedded C learning lab

Practice bit masks and GPIO registers on your laptop. You need a C11 compiler with uint8_t, GNU Make and a POSIX shell. On Windows, open your extracted folder in VS Code using WSL with GCC and Make installed. No board is required.

## First run

From the folder containing Makefile, run these commands in a terminal.

```sh
make run
make test
```

The first command compiles and runs both examples. The second builds the test program and stops on the first failed check. Expect this output between the build commands.

```text
Set 3     0x09
Toggle 0  0x08
Read 3    1
Clear 3   0x00
Button 0  LED 0  OUT 0x00
Button 1  LED 1  OUT 0x20
PASS 8205 checks
```

Use `make all` to compile everything and `make clean` to remove the generated build directory. Keep personal files outside build/.

## Exercise 1 — Change one bit

Open [examples/bits.c](examples/bits.c). Bit 0 is the rightmost bit. Starting with 0x01, setting bit 3 adds the value 8 because that bit was clear. The result is 0x09. Setting it again leaves 0x09 unchanged.

1. Change all three uses of pin 3 to pin 7 and update the printed labels.
2. Predict the four results before running `make run`. Compare with 0x81, 0x80, 1 and 0x00.
3. Read [src/bits.c](src/bits.c). OR sets, AND with an inverted mask clears, XOR toggles and AND tests. Rewrite bit_toggle from memory and run `make test`.

## Exercise 2 — Connect a simulated button to an LED

Open [examples/gpio.c](examples/gpio.c). Pin 2 reads a button. Pin 5 drives an active-high LED. Change led to 7, then run `make run`. A pressed button should now produce 0x80 because 1 shifted left by 7 is 128.

Try commenting out gpio_mode. Why does the LED stay off? Read [src/gpio.c](src/gpio.c) and restore the line. Each bit in dir selects input (0) or output (1). Input pins read in and ignore writes. Output pins read out. Changing direction preserves the output latch. This model uses ordinary memory and omits electrical effects, timing and chip-specific register behavior.

## How the files fit together

[include/lab.h](include/lab.h) declares the functions and Gpio type shared by the examples, tests and implementations. Pass a valid port address such as &port. Pins outside 0 through 7 read false and writes leave the value unchanged.

[Makefile](Makefile) links each program with both source files. [tests/test.c](tests/test.c) checks four operations across 256 byte values and eight pins, then checks invalid indices and GPIO behavior. The tests check the library functions. Compare the example output separately. [.gitignore](.gitignore) keeps generated builds, object files and executables out of normal Git staging.

## Get a local copy

Open a terminal in the folder where you keep projects. Clone once, then enter the project directory.

```sh
git clone https://github.com/TARUN123-tech/embedded-c-learning.git
cd embedded-c-learning
make run test
```

## Save your next exercise

After cloning, edit the LED pin in examples/gpio.c. Run the examples and tests again. Review the working copy with git diff, then stage only that example. A commit records the staged version locally. Push sends commits to the upstream branch configured by git clone.

```sh
make run test
git diff -- examples/gpio.c
git add examples/gpio.c
git diff --cached
git commit -m "Move simulated LED to pin 7"
git push
```
