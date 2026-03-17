# C Weather CLI - AI Agent Instructions

## Architecture Overview

**3-Layer CLI Application** with strict separation of concerns:
- **Entry Point** (`src/main.c`): Orchestrates argument parsing → logging setup → error handling → exit codes
- **Service Layer** (`src/weather_service.c`): Business logic with basic function pointers for dependency injection
- **Client Layer** (`src/weather_client.c`): HTTP API abstraction via function pointer interface
- **Data Models** (`src/weather_data.c`): Immutable structures with `__post_init__`-like validation functions
- **Configuration** (`src/config_util.c`): Environment-based config with security-first design

**Critical insight**: The function pointer `weather_client` interface allows swapping API providers without touching service layer. Opaque pointers with `_create()` and `_destroy()` functions enable testing with mocks.

## Prerequisites & Tool Installation

**Required Tools** (analogous to `requirements.txt` for Python):

| Tool | Version | Purpose | Platforms |
|------|---------|---------|-----------|
| **CMake** | 3.15+ | Build configuration and generation | All |
| **GCC/Clang** | C11 support | C compiler | All |
| **libcurl** | Latest | HTTP requests for API calls | All |
| **cJSON** | 1.7+ | JSON parsing | All |
| **Unity** | 2.5+ | Unit testing framework | All (automatic via FetchContent) |
| **clang-format** | Latest | Code formatting (optional) | All |
| **valgrind** | Latest | Memory leak detection (Linux only) | Linux |
| **make** | Any | Build automation (included with Makefile) | macOS/Linux |

### Installation by Platform

**macOS (Homebrew)**
```bash
# Core build tools
brew install cmake gcc

# Runtime dependencies
brew install curl cjson

# Optional: code quality tools
brew install clang-format
```

**Ubuntu/Debian**
```bash
# Core build tools
sudo apt-get install build-essential cmake

# Runtime dependencies
sudo apt-get install libcurl4-openssl-dev libcjson-dev

# Optional: code quality tools
sudo apt-get install clang-format valgrind
```

**CentOS/RHEL**
```bash
# Core build tools
sudo yum install gcc cmake

# Runtime dependencies
sudo yum install curl-devel cjson-devel

# Optional: code quality tools
sudo yum install clang-tools-extra valgrind
```

**Windows (MSVC via vcpkg)**
```bash
# Core setup (run once)
git clone https://github.com/Microsoft/vcpkg.git
./vcpkg/bootstrap-vcpkg.bat

# Install dependencies
./vcpkg install curl cjson --triplet x64-windows
```

**Verification** (run after installation):
```bash
cmake --version          # Should be 3.15+
gcc --version            # Should support C11
curl-config --version    # Verify libcurl
```

## Non-Negotiable Patterns

### 1. Dependency Injection for Testing
**Every service** must accept optional dependencies through opaque pointers:
```c
WeatherService* service = weather_service_create_with_client(mock_client);
// Tests can inject mocks; production uses real implementation
```
**Why**: Enables unit testing with Unity without real API calls. See `tests/test_weather_service.c` for examples.

### 2. Security-First Configuration
**Never** hardcode or log secrets. Configuration pattern from `config_util.c`:
- Load from env vars using `getenv()`
- Support multiple key name variants: `OPENWEATHERMAP_API_KEY`, `OPEN_WEATHER_API_KEY`, etc.
- Redact in logs: `_redact_api_key()` replaces keys with `"REDACTED"`
- Fail fast: Raise `ConfigException` via error codes if missing

### 3. Immutable Data with Validation
**All data structures** use immutable patterns with validation:
```c
typedef struct {
    char city[256];           // Fixed-size, immutable
    double temperature_celsius;
    char description[512];
    bool is_valid;
} WeatherData;

// Validation in creation function
WcResult weather_data_create(const char* city, double temp, const char* desc, WeatherData* out);
```
**Why**: Fixed buffers prevent certain attacks. Validation in creation catches bad data immediately. `is_valid` flag prevents use of partially-constructed data.

### 4. Strict Error Codes (No Exceptions)
**All functions** return `WcResult` error codes. Configuration in headers:
```c
typedef enum {
    WC_SUCCESS = 0,
    WC_ERROR_INVALID_INPUT,
    WC_ERROR_NETWORK,
    WC_ERROR_API_KEY,
    WC_ERROR_PARSE,
    WC_ERROR_NOT_FOUND,
    WC_ERROR_MEMORY
} WcResult;
```
**Before committing**: Ensure all error paths are tested in Unity tests.

### 5. Exception Hierarchy and Error Handling
Two semantic error types in `exceptions.c`:
- `ConfigException`: Environment/setup issues (missing API key, invalid config)
- `WeatherApiException`: Runtime API errors (network, 404, 401, timeouts)

**Main.c pattern**: Check specific error codes, log detailed message, print user-friendly message to stderr, return EXIT_FAILURE.

## Testing Requirements (>90% Coverage)

**Test structure mirrors source**: `test_weather_client.c` tests `weather_client.c`

**Every new feature needs tests for**:
1. Happy path (successful execution)
2. All error paths (network errors, invalid inputs, API errors)
3. Input validation edge cases (empty strings, invalid characters, buffer overflows)
4. Security (API keys never logged, buffer bounds checked)

**Mock external dependencies** using simple mocking strategies:
```c
// In tests, mock via dependency injection
static WcResult mock_client_get_weather(const char* city, WeatherData* out) {
    // Return canned test data
    return weather_data_create(city, 15.5, "test", out);
}

void test_service_with_mock() {
    WeatherService* service = weather_service_create_with_client_fn(mock_client_get_weather);
    // Test without real API calls
}
```

**Run tests**: `cd build && make test && ctest -V`

## Code Quality Gate (All Must Pass)

```bash
cd build && make
# Format checks (if using clang-format)
clang-format -i src/*.c include/*.h
cd build && make test
ctest --output-on-failure
# Ensure no memory leaks (valgrind on Linux)
valgrind --leak-check=full ./weather_cli London
```

**Line length**: 100 chars max (enforced in CI)
**Memory management**: RAII-like patterns with `_create()` and `_destroy()` pairs
**String handling**: Always use bounds-checked functions (`strncpy`, fixed buffers)

## CLI Design Standards

**Error output routing**:
- Success/normal output → `stdout` via `printf()`
- Errors → `stderr` via `fprintf(stderr, ...)`
- Exit codes: 0 = success, 1 = any error

**Logging configuration** (in `main.c`):
```c
if (debug_mode) {
    fprintf(stderr, "[DEBUG] Initializing weather service\n");
}
```

**Argument parsing**: Use argparse library or manual parsing with clear help text. Current args: `city` (positional), `--debug` (flag), `--fahrenheit` (flag).

## Adding New Features

**Extending API client** (e.g., forecast endpoint):
1. Add function to `weather_client.c` following: validate input → build URL → request → parse response
2. Use helper functions for inputs, logging, and error handling
3. Return `WcResult` for all errors
4. Handle HTTP codes: 401 (invalid key), 404 (not found), 429 (rate limit), 500+ (server error)

**Adding data structures**: Create functions in `weather_data.c` with `_create()` that validates and `_to_json()`/`_from_json()` for serialization.

**Adding CLI flags**: Extend argument parsing in `main.c`, then pass to `run_weather_cli()`.

**Adding configuration**: Add to `config_util.c` as static-like functions, load from env vars, raise `ConfigException` if required values missing.

## Project Build & Run

**Build system**: CMake 3.15+ with Unity testing framework

**Installation** (development):
```bash
mkdir build && cd build
cmake ..
make
make test       # Run tests
```

**Why CMake?** Cross-platform build system, easy dependency management (libcurl, cJSON), integrates well with CI/CD.

**Configuration**: Create `.env` file with `OPENWEATHERMAP_API_KEY=your_key_here` or set environment variable.

**Run CLI**:
```bash
./build/weather_cli London                    # Basic execution
OPENWEATHERMAP_API_KEY=key ./build/weather_cli London  # With explicit key
./build/weather_cli --debug London            # Debug mode
```

## Development Workflow

**Key files and their roles**:
- `src/main.c`: CLI entry point, argument parsing, error handling
- `src/weather_data.c`: Data structures and serialization
- `src/weather_client.c`: OpenWeatherMap HTTP client
- `src/weather_service.c`: Business logic layer connecting client and data
- `src/config_util.c`: Configuration and environment management
- `src/exceptions.c`: Error code definitions and handling
- `tests/`: Unity test files mirroring source structure

**Testing every change**:
1. Write test first (TDD)
2. Implement feature to pass test
3. Run full test suite: `make test`
4. Check for memory leaks: `valgrind --leak-check=full ./build/weather_cli`
5. Format code: `clang-format -i`
6. Commit with test coverage evidence

**Security considerations**:
- Never log API keys (use `_redact_api_key()`)
- Validate all string inputs for buffer overflow potential
- Use `strncpy()` with explicit size limiting
- Check all pointers before dereference
- Validate JSON parsing results

This comprehensive C implementation demonstrates systems programming principles while maintaining the educational and architectural quality of the original Python project.