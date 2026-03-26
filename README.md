# C Weather CLI

> **Getting started on Windows?** See [WINDOWS_GETTING_STARTED.md](WINDOWS_GETTING_STARTED.md) — tool installation, build, tests, and VS Code setup in one place.
>
> **Building on macOS/Linux?** See [CROSS_PLATFORM_BUILD.md](CROSS_PLATFORM_BUILD.md) for platform-specific setup and troubleshooting.
>
> **IDE Support:** This project is configured for [Visual Studio Code](VSCODE_SETUP.md) and works on Windows, macOS, and Linux. See [VSCODE_SETUP.md](VSCODE_SETUP.md) for advanced features.

## Requirements

Minimal system-level tools only — **no package managers or virtual environments needed**. All C library dependencies (cJSON, Unity testing framework) are automatically fetched at build time via CMake `FetchContent`.

### Minimum requirements
- **CMake** 3.20 or later
- **C Compiler** with C11 support:
  - **Windows:** GCC 11+ (via MinGW) — install with `choco install mingw`
  - **macOS:** GCC 11+ or Clang 14+ (via Homebrew) — ships with Xcode
  - **Linux:** GCC 11+ or Clang 14+
- **libcurl** development library

### Install by platform

**Windows (Chocolatey)**
```cmd
REM First-time setup (as Administrator):
scripts\setup-windows.bat
REM Or manually:
choco install cmake mingw curl
```

**macOS (Homebrew)**
```bash
brew install cmake curl
```

**Ubuntu/Debian**
```bash
sudo apt-get install build-essential cmake libcurl4-openssl-dev
```

### Optional (development) requirements
- **clang-format**: Code formatting
- **clang-tidy**: Static analysis
- **valgrind**: Memory leak detection (Linux only)

**macOS**
```bash
brew install clang-format
```

**Ubuntu/Debian**
```bash
sudo apt-get install clang-format clang-tidy valgrind
```

## What is this?

A C command-line application that fetches and displays current weather for any city using the OpenMeteo API. Run it from the terminal to get temperature (Celsius or Fahrenheit), humidity, wind speed, and weather description.

---

## Quick Start

### Windows

```cmd
REM Install tools (one-time, as Administrator):
scripts\setup-windows.bat

REM Build:
mingw32-make build

REM Run:
build\weather_cli.exe London
```

### macOS/Linux

```bash
# Install tools
brew install cmake curl           # macOS
sudo apt-get install cmake libcurl4-openssl-dev   # Ubuntu/Debian

# Build
make build

# Run
./build/weather_cli London
```

---

## Build

The project uses a cross-platform **Makefile** as the primary build entrypoint.

| Command | Windows | macOS/Linux | What it does |
|---------|---------|------------|-------------|
| Build (debug) | `mingw32-make build` | `make build` | Compile with debug symbols |
| Release | `mingw32-make release` | `make release` | Optimised release build |
| Tests | `mingw32-make test` | `make test` | Build and run unit tests |
| Run | `mingw32-make run CITY=Paris` | `make run CITY=Paris` | Build and run for a city |
| Clean | `mingw32-make clean` | `make clean` | Delete build directory |
| Help | `mingw32-make help` | `make help` | Show all targets |

---

## Usage

Run from the project root after building:

```bash
# macOS/Linux
./build/weather_cli London
./build/weather_cli "New York" --fahrenheit
./build/weather_cli --json Tokyo

# Windows
.\build\weather_cli.exe London
.\build\weather_cli.exe "New York" --fahrenheit
.\build\weather_cli.exe --json Tokyo
```

### Command-line help

```bash
./build/weather_cli --help
```

Example output:

```
Usage: weather_cli [OPTIONS] <city>

Arguments:
  city                 Name of the city to get weather for

Options:
  -h, --help          Show help message
  -v, --version       Show version
  -d, --debug         Enable debug logging
  -f, --fahrenheit    Show temperature in Fahrenheit
  -j, --json          Output as JSON
```

### Supported Cities

London, Paris, New York, Tokyo, Berlin, Amsterdam, Stockholm, Helsinki, Madrid, Rome

To add more cities, edit the `CITY_DATABASE` array in `src/weather_client.c`.

**No API key required.** The project uses [OpenMeteo](https://open-meteo.com), which is free and requires no registration.

---

## Tests

This project uses the **Unity** testing framework, automatically downloaded via CMake's `FetchContent`.

**Quick testing commands:**
```bash
# Windows
mingw32-make test

# macOS/Linux
make test
```

Or run the test binary directly:
```bash
# Windows
.\build\weather_cli_tests.exe

# macOS/Linux
./build/tests/weather_cli_tests
```

Expected output:
```
Running tests...
100% tests passed, 0 tests failed out of 1
All tests passed
```

The testing approach includes:
- **Unit testing** with mocked dependencies for isolation
- **Error path testing** for all WcResult error codes
- **Input validation** testing for NULL, empty, and oversized inputs
- **Memory safety** testing (no leaks, proper cleanup)

---

## Development

### Code style

- This project uses **clang-format** for formatting
- Maximum line length is **100 characters** (configured in `.clang-format`)
- Target: **C11** standard

To auto-format code:
```bash
clang-format -i src/*.c include/*.h tests/*.c
```

### Build variants

```bash
# Debug build (with debug symbols)
make build

# Release build (optimized)
make release

# Clean rebuild
make clean && make build

# Verbose build (see all compiler commands)
cmake --build build --verbose
```

---

## Project Structure

```
copilot-c/
├── .github/
│   ├── copilot-instructions.md    # Project AI guidelines
│   ├── agents/                    # Custom agent definitions
│   │   ├── Implementer.agent.md
│   │   ├── Lead Developer.agent.md
│   │   └── QA Specialist.agent.md
│   ├── instructions/              # Language/test rules
│   │   ├── c.instructions.md
│   │   └── tests.instructions.md
│   ├── prompts/                   # Reusable slash commands
│   │   ├── implement.prompt.md
│   │   ├── lead-plan.prompt.md
│   │   ├── ask_advice.prompt.md
│   │   └── report_to_lead.prompt.md
│   └── workflows/                 # CI/CD configuration
├── .github-copilot-exercises/     # Hands-on exercises
│   ├── vscode/
│   │   ├── github_copilot_exercises.md    # Beginner exercises
│   │   └── github_copilot_exercises_2.md  # Advanced agent exercises
│   └── other_ides/
├── include/                       # Public headers
│   ├── weather_data.h
│   ├── weather_client.h
│   ├── weather_service.h
│   ├── config_util.h
│   └── exceptions.h
├── src/                           # Implementation
│   ├── main.c
│   ├── weather_data.c
│   ├── weather_client.c
│   ├── weather_service.c
│   ├── config_util.c
│   └── exceptions.c
├── tests/                         # Unit tests (Unity framework)
│   ├── test_main.c
│   └── CMakeLists.txt
├── .clang-format                  # Code style configuration
├── CMakeLists.txt                 # Build system
├── Makefile                       # Convenience targets
└── VSCODE_SETUP.md             # VS Code setup guide
```


