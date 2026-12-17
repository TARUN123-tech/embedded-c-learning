# Embedded C & Firmware Engineering Lab

A host-based C11 firmware learning portfolio covering register-style bit operations, simulated GPIO, fixed-size FIFO buffering, nonblocking button debouncing and finite state machines. No board is required for these exercises.

## Quick start
Requires GCC or Clang, GNU Make and a POSIX shell (WSL on Windows).

```sh
git clone -b portfolio-upgrade https://github.com/TARUN123-tech/embedded-c-learning.git
cd embedded-c-learning
make all
make test
make run
```

## Modules

| Module | Engineering concepts |
|---|---|
| bits | Bit masks, bounds checking |
| GPIO | Direction, input, output latch |
| ring buffer | Fixed memory, FIFO, wraparound, overflow rejection |
| debounce | Timestamp-based filtering, unsigned timer wraparound |
| LED FSM | OFF/ON/BLINK states without blocking delays |

Headers are in include/, implementations in src/, runnable demos in examples/, and unit tests in tests/. The original test suite contains 8,205 checks; the extended suite covers additional GPIO behavior, FIFO boundaries, debounce and FSM transitions.

## Quality checks

GitHub Actions is configured to build and test with GCC and Clang and run AddressSanitizer and UndefinedBehaviorSanitizer. Check the Actions tab for actual results. Local strict build:

```sh
make clean
make test CFLAGS="-std=c11 -Wall -Wextra -Wpedantic -Werror -g"
```

## Design constraints

GPIO is a software model, not a hardware driver. All pointer arguments require valid objects. The ring buffer rejects writes when full and requires caller synchronization for concurrent access. Debouncing assumes regular sampling and uses milliseconds. No hardware timing, interrupt safety or electrical behavior has been validated.

## Next milestones

See [the roadmap](docs/roadmap.md) for STM32, protocols, FreeRTOS and advanced projects. These are planned rather than completed hardware achievements.

## Practice

Predict the result of setting, clearing and toggling individual bits; change the simulated LED pin; trace the FIFO head and tail through wraparound; inject noisy button samples and predict the accepted edges. Run tests after each change.
