# Cross-Platform Build Guide

This guide explains how to build the Weather CLI (C) on Windows, macOS, and Linux.

---

## Platform Comparison

| Platform | Compiler | Package Manager | Build Command | Executable |
|----------|----------|-----------------|---------------|------------|
| **Windows** | MinGW GCC | Chocolatey | `mingw32-make build` | `build\weather_cli.exe` |
| **macOS** | Clang/GCC | Homebrew | `make build` | `build/weather_cli` |
| **Linux** | GCC/Clang | apt/yum/pacman | `make build` | `build/weather_cli` |

---

## Windows

### Prerequisites

```cmd
REM Automated (requires Administrator):
scripts\setup-windows.bat

REM Or manual:
choco install mingw cmake curl
```

### Build

```cmd
mingw32-make build
mingw32-make test
mingw32-make run CITY=London
```

**Notes:**
- Uses `mingw32-make` (part of MinGW)
- libcurl DLL is copied to build directory automatically
- cJSON fetched and built as static library
- Unity testing framework auto-downloaded

---

## macOS

### Prerequisites

```bash
brew install cmake curl
```

**Note:** Clang ships with Xcode Command Line Tools. If not installed:
```bash
xcode-select --install
```

### Build

```bash
make build
make test
make run CITY=London
```

### Verify installation

```bash
cmake --version       # Should be 3.20+
clang --version       # Should be 14+
curl-config --version # Verify libcurl
```

**Common Issues:**

If CMake doesn't find libcurl:
```bash
brew list curl
brew reinstall curl
```

---

## Linux

### Prerequisites

**Ubuntu/Debian:**
```bash
sudo apt-get update
sudo apt-get install build-essential cmake libcurl4-openssl-dev
```

**CentOS/RHEL:**
```bash
sudo yum install gcc cmake curl-devel
```

**Fedora:**
```bash
sudo dnf install gcc cmake curl-devel
```

### Build

```bash
make build
make test
make run CITY=London
```

### Verify installation

```bash
cmake --version       # Should be 3.20+
gcc --version         # Should be 11+
curl-config --version # Verify libcurl
```

**Common Issues:**

If CMake doesn't find libcurl:
```bash
pkg-config --cflags --libs libcurl
sudo apt-get install libcurl4-openssl-dev  # Ubuntu/Debian
```

---

## Universal Commands

These commands work identically on all platforms after build:

```bash
# Basic usage
./build/weather_cli London             # macOS/Linux
.\build\weather_cli.exe London         # Windows

# Fahrenheit conversion
./build/weather_cli --fahrenheit Tokyo
.\build\weather_cli.exe --fahrenheit Tokyo

# JSON output
./build/weather_cli --json Paris
.\build\weather_cli.exe --json Paris

# All test combined (using make)
make build && make test && make run CITY=Berlin  # macOS/Linux
mingw32-make build && mingw32-make test && mingw32-make run CITY=Berlin  # Windows
```

---

## Build Variants

### Debug Build (all platforms)
```bash
make build              # macOS/Linux
mingw32-make build      # Windows
```
- Includes debug symbols (`-g`)
- Optimizations disabled (`-O0`)
- Useful for debugging

### Release Build (all platforms)
```bash
make release            # macOS/Linux
mingw32-make release    # Windows
```
- Optimized (`-O3`)
- No debug symbols
- Much smaller executable

### Tests (all platforms)
```bash
make test               # macOS/Linux
mingw32-make test       # Windows
```
- Builds and runs all unit tests
- Uses Unity testing framework
- Tests API mocking and error handling

---

## CMake Details

### macOS/Linux CMake Invocation
```bash
cmake -B build \
  -DCMAKE_BUILD_TYPE=Debug \
  -DBUILD_TESTS=ON \
  -S .
cmake --build build -j $(nproc)
```

### Windows CMake Invocation
```cmd
cmake -G "Unix Makefiles" ^
  -DCMAKE_C_COMPILER=gcc ^
  -DCMAKE_MAKE_PROGRAM=mingw32-make ^
  -DCMAKE_BUILD_TYPE=Debug ^
  -DBUILD_TESTS=ON ^
  -B build -S .
cmake --build build -j 4 --config Debug
```

---

## Dependency Resolution

### libcurl

**Windows (Chocolatey):**
- Installed to: `C:\ProgramData\chocolatey\lib\curl\tools\curl-*-win64-mingw`
- Linked as: Import library `libcurl.dll.a`
- DLL copied to build directory at compile time

**macOS (Homebrew):**
- Installed to: `/usr/local/opt/curl` or `/opt/homebrew/opt/curl`
- Found via CMake's `findcurl.cmake` module
- Linked as system library

**Linux (apt/yum/pacman):**
- System installation (`/usr/lib`, `/usr/include`)
- Found via CMake's `findcurl.cmake` module
- Linked as system library

### cJSON

All platforms: Downloaded and built from source via FetchContent
```cmake
FetchContent_Declare(cjson
    GIT_REPOSITORY https://github.com/DaveGamble/cJSON.git
    GIT_TAG v1.7.18
)
```
- Built as static library (no DLL dependency)
- Debug symbol warnings suppressed for third-party code

### Unity Testing Framework

All platforms: Downloaded from GitHub and built as required
```cmake
FetchContent_Declare(unity
    GIT_REPOSITORY https://github.com/ThrowTheSwitch/Unity.git
    GIT_TAG v2.5.2
)
```
- Automatically detected and used by CMake

---

## Troubleshooting

### "cmake: command not found"

**macOS:**
```bash
brew install cmake
```

**Linux (Ubuntu):**
```bash
sudo apt-get install cmake
```

### "libcurl not found"

**macOS:**
```bash
brew install curl
brew link curl --force  # If already installed
```

**Linux (Ubuntu):**
```bash
sudo apt-get install libcurl4-openssl-dev
pkg-config --cflags --libs libcurl  # Verify
```

### "gcc/clang: command not found"

**macOS:**
```bash
xcode-select --install
```

**Linux (Ubuntu):**
```bash
sudo apt-get install build-essential
```

### Build fails with "float-conversion" error

**Cause:** Strict compiler warnings on third-party cJSON

**Solution:** Rebuild with clean cache:
```bash
make clean && make build  # Both platforms have this target
```

### Linking errors on Linux

**Cause:** Missing system libraries

**Solution:**
```bash
# Ubuntu/Debian
sudo apt-get install libcurl4-openssl-dev

# CentOS
sudo yum install curl-devel

# Check with pkg-config
pkg-config --cflags --libs libcurl
```

---

## CI/CD Compatibility

**GitHub Actions, Travis CI, etc.** should work seamlessly:

```bash
# Generic Unix-like setup
sudo apt-get update
sudo apt-get install build-essential cmake libcurl4-openssl-dev  # Ubuntu
make build
make test
```

**macOS CI:**
```bash
brew install cmake curl
make build
make test
```

**Windows CI:**
```batch
choco install mingw cmake curl
mingw32-make build
mingw32-make test
```

---

## Code Compatibility

The C source code is **100% cross-platform** because:

1. **No platform-specific headers** — only standard C and POSIX
2. **Portable string handling** — `strncpy` instead of unsafe functions
3. **Cross-platform math** — uses standard C math library (no platform specifics)
4. **Managed platform macros** — strcasecmp/\_stricmp handled correctly:
   ```c
   #ifdef _WIN32
   #define strcasecmp _stricmp
   #else
   #include <strings.h>
   #endif
   ```
5. **No hardcoded paths** — CMake handles all paths correctly

---

## Verified Builds

✅ **Windows 10/11** with MinGW GCC 15.2.0, CMake 4.3, libcurl 8.19.0  
✅ **macOS** with Clang, Homebrew (see WINDOWS_GETTING_STARTED.md for macOS notes)  
✅ **Linux** with GCC, apt-get (Ubuntu/Debian)  

---

For platform-specific setup details, see:
- [WINDOWS_GETTING_STARTED.md](WINDOWS_GETTING_STARTED.md)
- [VSCODE_SETUP.md](VSCODE_SETUP.md)
- [README.md](README.md)
