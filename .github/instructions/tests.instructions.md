---
applyTo: "tests/test_*.c"
---

# C Unit Testing Rules (Unity Framework)

- **Framework**: Unity framework for all unit tests
- **Structure**: Mirror source structure (test_weather_client.c tests weather_client.c)
- **Naming**: test_[module]_[function]_[scenario]
- **Mocking**: Use simple mocking patterns with function pointers or stub implementations
- **Setup/Teardown**: Use setUp() and tearDown() for test isolation
- **Assertions**: Unity provides TEST_ASSERT_* macros
- **Coverage**: Aim for >90% code coverage across all test files
- **Build**: Add all test files to CMakeLists.txt
- **Run**: Use `ctest -V` for verbose output with failure reporting
- **Memory Safety**: Every test should not leak memory (verify with valgrind)