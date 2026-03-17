# Copilot-C: Learn C Systems Programming with GitHub Copilot

Welcome to **copilot-c** – a hands-on learning project that teaches C systems programming through the lens of GitHub Copilot's agents and exercises.

## 🎯 Project Overview

This is a **standalone, self-contained project** designed for developers learning C programming. You'll build a complete weather CLI application step-by-step using GitHub Copilot as your learning companion.

### What You'll Learn

- **Systems Programming**: C11 standard practices with modern tooling
- **Memory Management**: RAII-like patterns, safe buffer handling  
- **Error Handling**: Error codes instead of exceptions, defensive programming
- **Testing**: Unit testing with the Unity framework
- **API Integration**: HTTP requests with libcurl and JSON parsing with cJSON
- **CLI Design**: Command-line argument parsing and user-friendly error messages
- **Security**: Secure handling of API keys and user input validation

## 🚀 Quick Start

### Prerequisites

- **CMake** 3.15+
- **GCC** or **Clang** with C11 support
- **libcurl** and **cJSON** development packages

### Ubuntu/Debian
```bash
sudo apt-get install build-essential cmake libcurl4-openssl-dev libcjson-dev
```

### macOS
```bash
brew install cmake curl cjson
```

### Windows (with MSVC)
```bash
vcpkg install curl cjson
```

### Build & Run

**Using Makefile (Recommended - Simplest):**
```bash
# Clone the repository
git clone <repository-url>
cd copilot-c

# Build (debug mode by default)
make build

# Run
make run CITY=London

# Run tests
make test

# Clean
make clean

# For more options
make help
```

**Using CMake directly:**
```bash
cd copilot-c
mkdir build && cd build
cmake ..
make
./weather_cli London
./weather_cli --debug --fahrenheit "New York"
```

## ✨ API & Data

This project uses the **OpenMeteo Free Weather API** (https://open-meteo.com):
- ✅ **No API key required** - Completely free and open
- ✅ **Rate limits**: Generous for development and testing
- ✅ **Coverage**: Global weather data via hourly forecasts

### Supported Cities
London, Paris, New York, Tokyo, Berlin, Amsterdam, Stockholm, Helsinki, Madrid, Rome

**Want to add more cities?** Edit the `CITY_DATABASE` array in `src/weather_client.c`.

## 🛠️ Command-Line Options

```
weather_cli [OPTIONS] <city>

Arguments:
  city                 Name of the city to get weather for

Options:
  -h, --help          Show help message
  -v, --version       Show version
  -d, --debug         Enable debug logging
  -f, --fahrenheit    Show temperature in Fahrenheit
  -j, --json          Output as JSON

Examples:
  weather_cli London
  weather_cli --fahrenheit "New York"
  weather_cli --json --debug Paris
```

## 📚 Learning Path

### Phase 0: Setup & Fundamentals (30 min)
- [ ] Set up build environment
- [ ] Run build system: `cmake .. && make`
- [ ] Run existing tests: `ctest -V`
- [ ] Use GitHub Copilot Chat with `@project` to explore architecture

**Module**: `.github-copilot-exercises/exercises.md` → Exercise 1

### Phase 1: Understanding Existing Code (1-2 hours)
- [ ] Read through `src/main.c` to understand CLI structure
- [ ] Explore `src/weather_data.c` for data handling patterns
- [ ] Follow `src/weather_client.c` for HTTP interactions
- [ ] Study error handling in `src/exceptions.c`

**Copilot Help**: Ask your Lead Developer agent to explain the architecture

### Phase 2: Hands-On Exercises (2-3 hours each)

Complete interactive exercises using GitHub Copilot:

1. **[.github-copilot-exercises/vscode/github_copilot_exercises.md](.github-copilot-exercises/vscode/github_copilot_exercises.md)**
   - Foundational Copilot skills with C
   - Basic code suggestions and inline chat
   - Understanding project context

2. **[.github-copilot-exercises/other_ides/github_copilot_exercises.md](.github-copilot-exercises/other_ides/github_copilot_exercises.md)**
   - IDE-agnostic Copilot workflows
   - Works with VS Code, JetBrains, Cursor, etc.

3. **[github_copilot_exercises_2.md](.github-copilot-exercises/vscode/github_copilot_exercises_2.md)**
   - Advanced multi-agent collaboration
   - Lead Developer and Implementer workflows

### Phase 3: Build Your Own Features (4-6 hours)

Use custom agents to add new features:

- [ ] Switch to **Lead Developer** agent
- [ ] Request: "Plan adding weather alerts to this application"
- [ ] Wait for task breakdown
- [ ] Switch to **Implementer** agent  
- [ ] Execute each task with unittest development
- [ ] Verify with `ctest -V`

## 🤖 Using GitHub Copilot with This Project

### Custom Agents

This project includes two specialized agents for C development:

**Lead Developer** (`.github/agents/Lead Developer.agent.md`)
- Plans features and breaks them into tasks
- Reviews architectural decisions
- Creates implementation specifications

**Implementer** (`.github/agents/Implementer.agent.md`)
- Executes specific programming tasks
- Writes production C code
- Creates comprehensive tests

### Getting Started with Agents

```
1. Open GitHub Copilot Chat
2. Click agent dropdown → Select "Lead Developer"
3. Add project context: @project
4. Ask: "Create a plan for adding weather alerts"
5. Lead Developer breaks it into tasks
6. Switch to "Implementer" agent
7. Execute each task with: /implement
```

## 📋 Project Structure

```
copilot-c/
├── .github/
│   ├── copilot-instructions.md    # C-specific guidelines
│   ├── agents/                    # Custom agent definitions
│   ├── instructions/              # Language rules
│   ├── prompts/                   # Reusable prompts
│   └── workflows/                 # CI/CD configuration
├── -github-copilot-exercises/     # Hands-on exercises
│   ├── vscode/                    # VS Code exercises
│   └── other_ides/               # IDE-agnostic exercises
├── include/                       # Public headers
│   ├── weather_data.h
│   ├── weather_client.h
│   ├── weather_service.h
│   ├── config_util.h
│   └── exceptions.h
├── src/                          # Implementation
│   ├── main.c
│   ├── weather_data.c
│   ├── weather_client.c
│   ├── weather_service.c
│   ├── config_util.c
│   └── exceptions.c
├── tests/                        # Unit tests (Unity)
│   ├── test_weather_data.c
│   ├── test_weather_client.c
│   ├── test_weather_service.c
│   └── CMakeLists.txt
├── CMakeLists.txt               # Build system
└── README.md
```

## 🔨 Build Commands Reference

```bash
# Build debug version
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Debug

# Build release version  
cmake .. -DCMAKE_BUILD_TYPE=Release

# Build and compile
cmake --build .

# Run tests with verbose output
ctest -V --output-on-failure

# Check for memory leaks (Linux)
valgrind --leak-check=full ./weather_cli London

# Build with code coverage
cmake .. -DCMAKE_C_FLAGS="--coverage"
lcov --directory . --capture --output-file coverage.info

# Static analysis
cppcheck --enable=all src/ include/
```

## 🧪 Testing

All new features must include unit tests:

```bash
# Run all tests
cd build && ctest -V

# Run specific test
ctest -V -R test_weather_data

# Generate coverage report
cd build
cmake .. -DCMAKE_C_FLAGS="--coverage"
make
ctest
lcov --directory . --capture --output-file coverage.info
lcov --list coverage.info
```

## 🔑 Environment Configuration

This project uses the **OpenMeteo API** which is **free and requires no API key**.

Optionally, you can override the base URL via environment variable:
```bash
export WEATHER_API_BASE_URL="https://api.open-meteo.com/v1"
./build/weather_cli London
```

No `.env` file is needed.

## 📖 Resources

- **C Standards**: [C11 Standard](http://www.open-std.org/jtc1/sc22/wg14/www/standards) reference
- **libcurl**: [Documentation](https://curl.se/libcurl/c/)
- **cJSON**: [GitHub Repository](https://github.com/DaveGamble/cJSON)
- **CMake**: [Official Documentation](https://cmake.org/documentation/)
- **GitHub Copilot**: [Official Docs](https://docs.github.com/en/copilot)

## 🎓 Learning Tips

1. **Read Before Coding**: Always read existing code patterns first
2. **Ask Copilot to Explain**: Use "Explain this code" before modifying
3. **Test-Driven Development**: Write tests first, then implement
4. **Memory Awareness**: Always think about allocation and cleanup
5. **Use Agents**: Leverage Lead Developer for planning, Implementer for execution
6. **Review Output**: Check Copilot's suggestions against project conventions

## ⚠️ Common Challenges

**Challenge**: Buffer overflow in string handling
**Solution**: Always use `strncpy()` with explicit size: `strncpy(dest, src, sizeof(dest)-1)`

**Challenge**: Memory leaks from forgotten cleanup
**Solution**: Always pair `_create()` with `_destroy()` using RAII-like patterns

**Challenge**: API key accidentally logged
**Solution**: Use `_redact_api_key()` helper from config_util.c

**Challenge**: Which agent should I use?
**Solution**: Lead Developer for planning, Implementer for coding

## 🐛 Debugging

Enable debug output:
```bash
./build/weather_cli --debug London
```

Check memory for leaks:
```bash
valgrind --leak-check=full --show-leak-kinds=all ./build/weather_cli London
```

Run specific test:
```bash
cd build && ctest -V -R test_name
```

## 🤝 Contributing

When you add features:
1. Follow C conventions from `.github/copilot-instructions.md`
2. Write Unity tests in `tests/`
3. Ensure `ctest -V` passes
4. Check memory safety: `valgrind --leak-check=full`
5. Commit with test results

## 📝 License

This project is provided as educational material for learning C programming with GitHub Copilot.

---

**Start learning**: Open GitHub Copilot Chat and ask `@project` to explain the weather CLI architecture!