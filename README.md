# Dynamic Embedded Logger

A small C++17 logging library for loops where performance matters. Logging can be switched on and off while the program runs, and a disabled log call costs very little.

## Highlights

- **Cheap when off:** each call is gated by one global flag. When it is `false`, `logger()` is not called and its arguments are not evaluated.
- **Per-subsystem severity:** `SYSTEM`, `NAV` and `MOTOR` each have their own threshold, adjustable at runtime.
- **Tested:** GoogleTest unit tests, Robot Framework integration tests and a disassembly check.
- **Small:** one header and one source file, using only the C++ standard library.

## Overview

A log call looks like this:

```cpp
log_enabled && logger(LOG_NAV, LOG_LEVEL_INFO, "Position updated");
```

C++ evaluates the right side of the `&&` only if the left side is `true`. When `log_enabled` is `false`, the program reads the flag, branches and moves on. A plain `if (log_enabled)` compiles to the same check here; `&&` is just a compact way to write it on one line.

When logging is on, `logger()` compares the message's level with the subsystem's threshold and prints only if it passes. A subsystem that doesn't exist is rejected. A `nullptr` message is treated as a fault. Its level is raised to at least `ERROR`, and it is reported even if the subsystem's threshold would filter it out. Nothing is reported while `log_enabled` is `false`, or if the level is `NONE` or the subsystem doesn't exist.

The cost when disabled is near zero, not zero.

If you are looking for true zero overhead, use macros. A preprocessor macro controlled by a build setting can leave log calls out of the compiled program entirely. The trade-off is that you can't turn logging back on without rebuilding.

## Usage

```cpp
#include "embedded_logger.h"

set_system_log_level(LOG_NAV, LOG_LEVEL_INFO);   // NAV logs INFO and more severe
setting();                                       // toggles logging on or off

log_enabled && logger(LOG_NAV, LOG_LEVEL_INFO, "Position updated");
// prints: System: NAV    INFO: Position updated

log_enabled && logger(LOG_NAV, LOG_LEVEL_DEBUG, "Raw sensor dump");
// prints nothing: DEBUG is below the NAV threshold
```

Logging starts off, and every threshold starts at `LOG_LEVEL_NONE`.

- **Levels, most to least severe:** `CRITICAL`, `ERROR`, `WARNING`, `INFO`, `DEBUG` (each prefixed `LOG_LEVEL_`).
- **Subsystems:** `LOG_SYSTEM`, `LOG_NAV`, `LOG_MOTOR`. To add one, put it before `LOG_MAX` in `embedded_logger.h`, then add its name in `get_log_subsystem_string()` and a starting threshold in `system_thresholds`.

## Getting started

### Prerequisites

- Linux or WSL
- G++ with C++17 support
- CMake 3.24 or later
- GoogleTest and gcovr
- Python 3 with Robot Framework, for the integration tests
- `objdump` (part of binutils), for the disassembly check

On Ubuntu:

```bash
sudo apt-get install g++ cmake binutils libgtest-dev gcovr python3-venv
python3 -m venv ~/.venvs/logger
source ~/.venvs/logger/bin/activate
pip install -r integration/requirements.txt
```

### Build and test everything

From the project's top folder:

```bash
./test/run_all.sh
```

This deletes any pre-existing `build/` and `results/`, makes a Debug build, then runs the unit tests with a coverage report, the integration tests and the disassembly check. It stops at the first failure.

### Run the demo

After building:

```bash
./build/bin/embedded_logger_bin
```

## Verifying the overhead claim

```bash
./test/verify_zero_overhead.sh
```

The script makes an optimized (`-O2`) build and checks that the demo's logging function can return before it reaches any call to `logger()`. See [test/Proof.md](test/Proof.md).

## Limitations

- The overhead has been checked only on x86-64 with GCC, not on embedded hardware.
- Not thread-safe.
- Output goes to `printf`.
- The header can be used from C++ only.

## Author

Built by **Benjamin Woodruff** from a starter C++ project template, as a way to learn about low-overhead logging.

## License

GPL-3.0. See [LICENSE.txt](LICENSE.txt).