# Windows Guide

Everything you need to set up, build, test, and run the Weather CLI (C) on Windows.  
Complete first-time setup takes **5–15 minutes**.

---

## Prerequisites

**Tools required:**

| Tool | Version | Install |
|------|---------|---------|
| MinGW GCC | 11 or later | `choco install mingw` |
| CMake | 3.20 or later | `choco install cmake` |
| libcurl | any recent | `choco install curl` |

If you don't have Chocolatey, install it first by running this in PowerShell **as Administrator**:

```powershell
Set-ExecutionPolicy Bypass -Scope Process -Force
[System.Net.ServicePointManager]::SecurityProtocol = [System.Net.ServicePointManager]::SecurityProtocol -bor 3072
iex ((New-Object System.Net.WebClient).DownloadString('https://community.chocolatey.org/install.ps1'))
```

### Automated setup (one-time, requires Administrator)

```cmd
scripts\setup-windows.bat
```

This script installs Chocolatey (if absent), then MinGW GCC, CMake, and libcurl. cJSON is fetched automatically by CMake.

### Verify installation

```cmd
gcc --version        # GCC 11 or later
cmake --version      # 3.20 or later
curl --version       # any recent version
```

---

## Build

Use `mingw32-make` (ships with MinGW) from the project root:

```cmd
mingw32-make build
```

Executable: `build\weather_cli.exe`

**All available targets:**

| Command | What it does |
|---------|-------------|
| `mingw32-make build` | Debug build (default) |
| `mingw32-make release` | Optimised release build |
| `mingw32-make test` | Build and run all unit tests |
| `mingw32-make run CITY=Paris` | Build and run for a city |
| `mingw32-make clean` | Delete the `build/` directory |
| `mingw32-make help` | Show all targets |

---

## Run

```cmd
build\weather_cli.exe London
build\weather_cli.exe "New York" --fahrenheit
build\weather_cli.exe Tokyo --json
build\weather_cli.exe --help
```

**No API key required.** The project uses [OpenMeteo](https://open-meteo.com), which is free and requires no registration.

Example output:
```
Weather in London: 5.0°C (feels like 5.0°C), Overcast
Humidity: 69%, Pressure: 1013.2 hPa
Wind: 13.0 m/s at 0 degrees
```

---

## Tests

```cmd
mingw32-make test
```

Expected output:

```
Running tests...
100% tests passed, 0 tests failed out of 1
Test project C:\Users\...\build
    Start 1: weather_cli_tests
1/1 Test #1: weather_cli_tests ................   Passed    0.88 sec
Total Test time (real) =   0.94 sec
```

Or run the test binary directly:

```cmd
build\weather_cli_tests.exe
```

---

## Manual CMake Build

If you prefer to call CMake directly (without the Makefile):

```cmd
cmake -B build -G "Unix Makefiles" -DCMAKE_C_COMPILER=gcc -DCMAKE_MAKE_PROGRAM=mingw32-make -DCMAKE_BUILD_TYPE=Debug
cmake --build build -j 4
```

---

## VS Code Setup

### Required extensions

When you open the project, click **Install All** for recommended extensions, or install manually:

- **C/C++ Extension Pack** (`ms-vscode.cpptools-extension-pack`) — IntelliSense, debugging
- **CMake Tools** (`ms-vscode.cmake-tools`) — CMake integration
- **CMake** (`twxs.cmake`) — CMake language support

Optional:
- **GitHub Copilot** (`github.copilot`)
- **GitHub Copilot Chat** (`github.copilot-chat`)

### Open the project

```cmd
code .
```

Or **File → Open Folder** and select the `copilot-c` directory.

### Build from VS Code

Press `Ctrl+Shift+B` (runs the default CMake build task).

### Debug from VS Code

1. Open `src/main.c`
2. Click the left margin to set a breakpoint
3. Press `F5` → select **Debug Weather CLI (Windows)**

### Tests in VS Code

Click the **Testing** icon in the Activity Bar (flask) → click the play button to run all tests.

---

## Troubleshooting

### "mingw32-make: command not found"

**Cause:** MinGW is not in your system PATH.

**Solution:**
1. Reinstall MinGW: `choco uninstall mingw` then `choco install mingw`
2. Restart your terminal/PowerShell
3. Verify: `mingw32-make --version`

### "cmake: command not found"

**Cause:** CMake is not in your system PATH.

**Solution:**
1. Reinstall CMake: `choco uninstall cmake` then `choco install cmake`
2. Restart your terminal/PowerShell
3. Verify: `cmake --version`

### "libcurl not found" or "libcurl-x64.dll missing"

**Cause:** curl is not installed or in the wrong location.

**Solution:**
1. Install via Chocolatey: `choco install curl`
2. Verify: `curl --version`
3. Rebuild: `mingw32-make clean && mingw32-make build`

### Build fails with "float-conversion" error

**Cause:** GCC strict warnings on third-party code.

**Solution:** This is automatically handled in CMakeLists.txt (suppressions for cJSON). Clean rebuild:
```cmd
if exist build rmdir /s /q build
mingw32-make build
```

### "C0000135" exit code when running exe

**Cause:** Missing .dll files at runtime.

**Solution:** Rebuild and ensure the build directory has the DLLs:
```cmd
mingw32-make build
dir build\*.dll   # Should show libcurl-x64.dll
```

---

## Getting Help

- **Build issues:** See `CMakeLists.txt` for platform-specific configuration
- **API errors:** Check OpenMeteo docs: https://open-meteo.com/en/docs
- **City not found:** See `src/weather_client.c` to add more cities
- **VS Code:** See [VSCODE_SETUP.md](VSCODE_SETUP.md) for debugging and advanced features
