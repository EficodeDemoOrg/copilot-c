# VS Code Setup Guide

This guide explains how to set up and use Visual Studio Code for developing the Weather CLI (C) project.

## Prerequisites

### 1. Install VS Code

Download and install VS Code:
- [Download VS Code](https://code.visualstudio.com/)

### 2. Install Required Extensions

When you open the project in VS Code, you'll be prompted to install recommended extensions. Click **Install All** or install them manually:

**Required:**
- **C/C++** (`ms-vscode.cpptools`) - IntelliSense, debugging, code browsing
- **CMake Tools** (`ms-vscode.cmake-tools`) - CMake integration
- **CMake** (`twxs.cmake`) - CMake language support

**Recommended:**
- **GitHub Copilot** (`github.copilot`) - AI pair programming
- **GitHub Copilot Chat** (`github.copilot-chat`) - AI chat assistant

### 3. Platform-Specific Requirements

**macOS:**
```bash
brew install cmake curl
xcode-select --install  # For C compiler
```

**Linux:**
```bash
sudo apt-get install build-essential cmake libcurl4-openssl-dev gdb
```

**Windows:**
- CMake 3.20+, MinGW GCC, libcurl (auto-installed by `scripts\setup-windows.bat`)
- Or manually: `choco install mingw cmake curl`

## Opening the Project

1. Open VS Code
2. **File → Open Folder...**
3. Select `copilot-c` directory
4. When prompted, install recommended extensions
5. CMake Tools will auto-configure the project

## Building the Project

### Method 1: Using CMake Tools Extension (Recommended)

**Configure:**
1. Press `Cmd+Shift+P` (macOS) or `Ctrl+Shift+P` (Windows/Linux)
2. Type "CMake: Configure"
3. Select your compiler kit (GCC, Clang, etc.)

**Build:**
1. Press `Cmd+Shift+P` / `Ctrl+Shift+P`
2. Type "CMake: Build"
3. Or click **Build** in the status bar

**Quick Build:**
- Press `Cmd+Shift+B` (macOS) or `Ctrl+Shift+B` (Windows/Linux)
- Select "CMake: Build"

### Method 2: Using Tasks

Press `Cmd+Shift+P` / `Ctrl+Shift+P` and run:
- **Tasks: Run Build Task** → "CMake: Build"
- **Tasks: Run Task** → "CMake: Clean Rebuild" (clean build)

### Method 3: Using the integrated terminal

Open integrated terminal (`Ctrl+\``):
```bash
# macOS/Linux
make build

# Windows
mingw32-make build
```

## Running the Application

### From VS Code UI

1. Open [src/main.c](src/main.c)
2. Press `F5` or click **Run → Start Debugging**
3. Select debug configuration:
   - **Debug Weather CLI (macOS/Linux)**
   - **Debug Weather CLI (Windows)**

### From Tasks

Press `Cmd+Shift+P` / `Ctrl+Shift+P`:
- **Tasks: Run Task** → "Run Weather CLI"

This will build and run with default city (London).

### From Terminal

```bash
# macOS/Linux
./build/weather_cli London

# Windows
.\build\weather_cli.exe London
```

## Debugging

### Debug Main Application

1. Set breakpoints by clicking left of line numbers
2. Press `F5` to start debugging
3. Choose configuration:
   - **Debug Weather CLI (macOS/Linux)**
   - **Debug Weather CLI (Windows)**

**Debug with different city:**
1. Edit [.vscode/launch.json](.vscode/launch.json)
2. Change `"args": ["London"]` to your city
3. Save and press `F5`

### Debug Tests

1. Open a test file (e.g., [tests/test_main.c](tests/test_main.c))
2. Set breakpoints
3. Press `F5` and select:
   - **Debug Tests (macOS/Linux)**
   - **Debug Tests (Windows)**

### Debug Controls

- **F5** - Start/Continue
- **F10** - Step Over
- **F11** - Step Into
- **Shift+F11** - Step Out
- **Shift+F5** - Stop

## Running Tests

### Using CMake Tools

1. Open Command Palette: `Cmd+Shift+P` / `Ctrl+Shift+P`
2. Type "CTest: Run Tests"
3. Or select **Tasks: Run Task** → "CTest: Run All Tests"

### From Terminal

```bash
# macOS/Linux
ctest --test-dir build -V --output-on-failure

# Windows
ctest --test-dir build -C Debug -V --output-on-failure
```

### Using VS Code Test Explorer

1. Click the **Testing** icon in the Activity Bar (flask icon)
2. Click **Refresh Tests** to discover tests
3. Click the play button to run all tests
4. Click the bug icon next to a test to debug it

## Code Navigation

**Go to Definition:**
- `F12` or right-click → "Go to Definition"

**Find All References:**
- `Shift+F12` or right-click → "Find All References"

**Quick Info:**
- Hover over a symbol
- Or press `Ctrl+K` then `Ctrl+I`

**Search Across Workspace:**
- `Cmd+Shift+F` (macOS) / `Ctrl+Shift+F` (Windows/Linux)

## Code Formatting

### Auto-format on Save

1. Open **File → Preferences → Settings** (or `Cmd+,` / `Ctrl+,`)
2. Search for "Format on Save"
3. Check the box

### Manual Formatting

1. Select code (or press `Ctrl+A` for all)
2. Press `Shift+Alt+F` (or `Shift+Option+F` on macOS)

### Using Tasks

Press `Cmd+Shift+P` / `Ctrl+Shift+P`:
- **Tasks: Run Task** → "Format Code (clang-format)"

Requires `clang-format` installed:
```bash
# macOS
brew install clang-format

# Linux
sudo apt-get install clang-format

# Windows
choco install clang-tools
```

## Integrated Terminal

Open a new terminal:
- `Ctrl+\`` (backtick) or **Terminal → New Terminal**

Use the terminal to run build commands, tests, or the app directly.

## Keyboard Shortcuts (Quick Reference)

| Action | macOS | Windows/Linux |
|--------|-------|---------------|
| Command Palette | `Cmd+Shift+P` | `Ctrl+Shift+P` |
| Quick Build | `Cmd+Shift+B` | `Ctrl+Shift+B` |
| Debug | `Cmd+F5` | `F5` |
| Step Over | `F10` | `F10` |
| Step Into | `F11` | `F11` |
| Go to Line | `Cmd+G` | `Ctrl+G` |
| Find | `Cmd+F` | `Ctrl+F` |
| Replace | `Cmd+H` | `Ctrl+H` |
| Format Document | `Shift+Option+F` | `Shift+Alt+F` |

## Settings

All VS Code settings for this project are stored in [.vscode/settings.json](.vscode/settings.json). Key settings:

- **CMake.buildDirectory**: `${workspaceFolder}/build`
- **C_Cpp.default.cStandard**: `c11`
- **editor.formatOnSave**: `true`
- **editor.rulers**: `[100]` (highlight 100-char line)

## Troubleshooting

### CMake fails to configure

**Symptom:** "CMake Error: No generator specified"

**Solution:**
1. Press `Cmd+Shift+P` / `Ctrl+Shift+P`
2. Type "CMake: Delete Cache and Reconfigure"
3. Select your compiler kit (GCC, Clang, etc.)

### IntelliSense not working

**Symptom:** Unresolved includes, no code suggestions

**Solution:**
1. Rebuild the project: `Ctrl+Shift+B`
2. Restart VS Code: `Cmd+Shift+P` / `Ctrl+Shift+P` → "Developer: Reload Window"
3. Check IntelliSense: Click the flame icon in status bar

### Debug breakpoints not stopping

**Symptom:** Breakpoints show a red circle with an X

**Solution:**
1. Rebuild in debug mode: `mingw32-make build` (Windows) or `make build` (macOS/Linux)
2. Delete `.vscode/c_cpp_properties.json` and reconfigure CMake
3. Check `.vscode/launch.json` has correct executable path

### "cc1.exe: all warnings being treated as errors"

**Cause:** GCC strict warnings on fetched dependencies

**Solution:** Already handled in CMakeLists.txt. Force rebuild:
```bash
# macOS/Linux
make clean && make build

# Windows
mingw32-make clean && mingw32-make build
```

---

For platform-specific setup issues, see:
- **Windows:** [WINDOWS_GETTING_STARTED.md](WINDOWS_GETTING_STARTED.md)
- **macOS/Linux:** Use Homebrew or apt-get as shown in this guide
