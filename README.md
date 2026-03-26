# C Weather CLI

## Requirements

This project requires only system-level tools — no package manager or virtual environment needed.

### Minimum requirements
- **CMake** 3.15 or later
- **GCC** or **Clang** (C11 support)
- **libcurl** development library
- **cJSON** development library

### Install by platform

**macOS (Homebrew)**
```bash
brew install cmake curl cjson
```

**Ubuntu/Debian**
```bash
sudo apt-get install build-essential cmake libcurl4-openssl-dev libcjson-dev
```

**Windows (vcpkg)**
```powershell
# Install vcpkg and dependencies (one-time setup)
git clone https://github.com/Microsoft/vcpkg.git C:\vcpkg
cd C:\vcpkg
.\bootstrap-vcpkg.bat
.\vcpkg install curl:x64-windows cjson:x64-windows
.\vcpkg integrate install
```

**For detailed Windows build instructions, see [BUILD_WINDOWS.md](BUILD_WINDOWS.md)**

### Optional (development) requirements
- **clang-format**: Code formatting
- **cppcheck**: Static analysis
- **valgrind**: Memory leak detection (Linux only)

**macOS**
```bash
brew install clang-format cppcheck
```

**Ubuntu/Debian**
```bash
sudo apt-get install clang-format cppcheck valgrind
```

## What is this?

A C command-line application that fetches and displays current weather for any city using the OpenMeteo API. Run it from the terminal to get the city name, temperature (Celsius or Fahrenheit), humidity, wind speed, and weather description.

## Installation

### 1. Clone the repository

```bash
git clone <repository-url>
cd copilot-c
```

### 2. No API key required

This project uses the **OpenMeteo API** (https://open-meteo.com) which is completely free with no registration or API key required.

### 3. Build the project

**Using Makefile (simplest):**
```bash
make build
```

**Using CMake directly:**
```bash
# macOS/Linux
cmake -B build
cmake --build build

# Windows (with vcpkg)
cmake -B build -DCMAKE_TOOLCHAIN_FILE=C:/vcpkg/scripts/buildsystems/vcpkg.cmake
cmake --build build --config Release
```

## Usage

Run from the project root after building:

```bash
./build/weather_cli London
./build/weather_cli "New York"
./build/weather_cli --fahrenheit Tokyo
./build/weather_cli --debug Paris
```

Or use the Makefile shortcut:

```bash
make run CITY=London
make run CITY="New York"
```

## Command-line help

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
└── GETTING_STARTED.md             # Detailed learning guide
```

## Development commands

- **Build:**
  ```bash
  cmake --build build
  ```
- **Run all tests:**
  ```bash
  ctest --test-dir build -V
  ```
- **Run tests with failure output:**
  ```bash
  ctest --test-dir build -V --output-on-failure
  ```
- **Format code with clang-format:**
  ```bash
  clang-format -i src/*.c include/*.h tests/test_*.c
  ```
- **Static analysis with cppcheck:**
  ```bash
  cppcheck --enable=all --suppress=missingIncludeSystem -I include/ src/
  ```
- **Build with strict warnings:**
  ```bash
  cmake -B build -DCMAKE_C_FLAGS="-Wall -Wextra"
  cmake --build build
  ```

## Testing

This project uses the **Unity** testing framework, automatically downloaded via CMake's `FetchContent`.

**Quick testing commands:**
- Run all tests: `ctest --test-dir build -V`
- Run specific test: `ctest --test-dir build -V -R test_weather_data`
- Run binary directly: `./build/tests/weather_cli_tests`

The testing approach includes:
- **Unit testing** with mocked dependencies for isolation
- **Error path testing** for all WcResult error codes
- **Input validation** testing for NULL, empty, and oversized inputs
- **Memory safety** testing (no leaks, proper cleanup)

## Code style

- This project uses **clang-format** for formatting and **cppcheck** for static analysis.
- The maximum line length is **100 characters** (configured in `.clang-format`).
- Target: **C11** standard with POSIX compatibility.

To check code style:
```bash
cppcheck --enable=all --suppress=missingIncludeSystem -I include/ src/
```

To auto-format code:
```bash
clang-format -i src/*.c include/*.h tests/test_*.c
```

---

For a detailed learning guide including GitHub Copilot exercises, see [GETTING_STARTED.md](GETTING_STARTED.md).
