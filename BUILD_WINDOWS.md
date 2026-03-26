# Building on Windows

This guide explains how to build the Weather CLI C project on Windows using Visual Studio and vcpkg.

## Prerequisites

### 1. Install Visual Studio 2019 or later
- Download from: https://visualstudio.microsoft.com/
- During installation, select **"Desktop development with C++"** workload
- This includes CMake, MSVC compiler, and necessary build tools

### 2. Install vcpkg (Package Manager)
```powershell
# Clone vcpkg
git clone https://github.com/Microsoft/vcpkg.git C:\vcpkg
cd C:\vcpkg

# Bootstrap vcpkg
.\bootstrap-vcpkg.bat

# Add to PATH (optional but recommended)
setx PATH "%PATH%;C:\vcpkg"
```

### 3. Install Dependencies via vcpkg
```powershell
# Install CURL and cJSON
.\vcpkg install curl:x64-windows
.\vcpkg install cjson:x64-windows

# Integrate vcpkg with Visual Studio
.\vcpkg integrate install
```

## Building the Project

### Method 1: Using CMake GUI
1. Open CMake GUI
2. Set source directory to the project root
3. Set build directory to `<project>/build`
4. Click **Configure**, select **Visual Studio** generator
5. Specify vcpkg toolchain file: `C:/vcpkg/scripts/buildsystems/vcpkg.cmake`
6. Click **Generate**
7. Click **Open Project** to open in Visual Studio
8. Build → Build Solution (or press F7)

### Method 2: Using Command Line
```powershell
# Navigate to project directory
cd C:\path\to\copilot-c

# Create build directory
mkdir build
cd build

# Configure with CMake (specify vcpkg toolchain)
cmake .. -DCMAKE_TOOLCHAIN_FILE=C:/vcpkg/scripts/buildsystems/vcpkg.cmake -G "Visual Studio 17 2022" -A x64

# Build
cmake --build . --config Release

# Run
.\Release\weather_cli.exe London
```

### Method 3: Using Visual Studio Code (Recommended for Development)

**Step 1: Install Required Extensions**
1. Open VS Code
2. Go to Extensions (Ctrl+Shift+X)
3. Install these extensions:
   - **C/C++** (by Microsoft)
   - **CMake Tools** (by Microsoft)
   - **CMake** (by twxs) - optional, for syntax highlighting

**Step 2: Open Project**
```powershell
cd C:\path\to\copilot-c
code .
```

**Step 3: Configure CMake**

*Option A: Using settings.json (Project-specific)*
1. Create `.vscode/settings.json` in the project root:
```json
{
    "cmake.configureArgs": [
        "-DCMAKE_TOOLCHAIN_FILE=C:/vcpkg/scripts/buildsystems/vcpkg.cmake"
    ],
    "cmake.buildDirectory": "${workspaceFolder}/build",
    "cmake.generator": "Visual Studio 17 2022"
}
```

*Option B: Using UI (User/Workspace settings)*
1. Open settings (Ctrl+,)
2. Search for "CMake: Configure Args"
3. Click "Add Item"
4. Add: `-DCMAKE_TOOLCHAIN_FILE=C:/vcpkg/scripts/buildsystems/vcpkg.cmake`

**Step 4: Select Kit and Build**
1. Open Command Palette (Ctrl+Shift+P)
2. Type "CMake: Select a Kit" and choose "Visual Studio Community 2022 Release - amd64"
3. Type "CMake: Configure" to configure the project
4. Press **F7** to build (or click "Build" in the status bar)

**Step 5: Run**
- **From Terminal**: Click Terminal → New Terminal (Ctrl+`)
  ```powershell
  .\build\Release\weather_cli.exe London
  ```
- **Using Tasks**: Create `.vscode/tasks.json`:
  ```json
  {
      "version": "2.0.0",
      "tasks": [
          {
              "label": "Run Weather CLI",
              "type": "shell",
              "command": "${workspaceFolder}/build/Release/weather_cli.exe",
              "args": ["London"],
              "problemMatcher": [],
              "group": {
                  "kind": "test",
                  "isDefault": true
              }
          }
      ]
  }
  ```
  Then press Ctrl+Shift+B to run

**Step 6: Debug (Optional)**
Create `.vscode/launch.json`:
```json
{
    "version": "0.2.0",
    "configurations": [
        {
            "name": "Debug Weather CLI",
            "type": "cppvsdbg",
            "request": "launch",
            "program": "${workspaceFolder}/build/Debug/weather_cli.exe",
            "args": ["London"],
            "stopAtEntry": false,
            "cwd": "${workspaceFolder}",
            "environment": [],
            "console": "integratedTerminal"
        }
    ]
}
```
Press F5 to start debugging with breakpoints!

## Running Tests

```powershell
cd build
ctest -C Release --output-on-failure
```

## Troubleshooting

### vcpkg Integration Issues
If CMake can't find packages:
```powershell
# Re-run vcpkg integrate
.\vcpkg integrate install

# Or manually specify toolchain file in CMake
cmake .. -DCMAKE_TOOLCHAIN_FILE=C:/vcpkg/scripts/buildsystems/vcpkg.cmake
```

### Missing DLLs at Runtime
If the executable complains about missing DLLs:
```powershell
# Copy DLLs to the executable directory
copy C:\vcpkg\installed\x64-windows\bin\*.dll .\build\Release\
```

Or add vcpkg bin directory to PATH:
```powershell
setx PATH "%PATH%;C:\vcpkg\installed\x64-windows\bin"
```

### MSVC Compiler Warnings
The project has MSVC-specific warning suppressions for overly strict warnings. If you encounter new warnings, you can disable them in CMakeLists.txt:
```cmake
add_compile_options(/wdXXXX)  # Replace XXXX with warning number
```

## Platform-Specific Notes

The code uses conditional compilation for platform differences:
- **String comparison**: Uses `_stricmp` on Windows, `strcasecmp` on Unix
- **Headers**: `strings.h` is Unix-only, handled via preprocessor directives
- **Library linking**: CMake automatically uses vcpkg-provided libraries on Windows

## Performance Notes

- **Debug builds** (`-DCMAKE_BUILD_TYPE=Debug`): Slower, includes debug symbols
- **Release builds** (`-DCMAKE_BUILD_TYPE=Release`): Optimized for performance
- Default on Windows: Both Debug and Release are built; select with `--config`
