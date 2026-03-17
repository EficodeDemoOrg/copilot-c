# Makefile for Weather CLI (C Implementation)
# Provides convenient targets that wrap CMake build system

.PHONY: help build debug release test run clean install

# Default build directory
BUILD_DIR ?= build
CMAKE_BUILD_TYPE ?= Debug
CITY ?= London

# Detect OS for platform-specific commands
UNAME_S := $(shell uname -s)
ifeq ($(UNAME_S),Darwin)
	NUM_CORES := $(shell sysctl -n hw.ncpu)
else
	NUM_CORES := $(shell nproc)
endif

help:
	@echo "Weather CLI (C) - Build Targets"
	@echo "================================"
	@echo ""
	@echo "Build targets:"
	@echo "  make build              Build debug executable (default)"
	@echo "  make debug              Build with debug symbols (-g -O0)"
	@echo "  make release            Build with optimizations (-O3)"
	@echo "  make test               Run unit tests"
	@echo "  make run CITY=<name>    Build and run (default: London)"
	@echo ""
	@echo "Maintenance:"
	@echo "  make clean              Remove build directory"
	@echo "  make install            Install executable to PREFIX (default: /usr/local)"
	@echo "  make help               Show this help message"
	@echo ""
	@echo "Examples:"
	@echo "  make build"
	@echo "  make release && make run CITY=Paris"
	@echo "  make test"
	@echo ""

# Create build directory and configure with CMake
${BUILD_DIR}/CMakeCache.txt:
	@echo "[CMake] Configuring build directory: ${BUILD_DIR}"
	@mkdir -p ${BUILD_DIR}
	@cd ${BUILD_DIR} && \
		cmake -DCMAKE_BUILD_TYPE=${CMAKE_BUILD_TYPE} \
		      -DBUILD_TESTS=ON \
		      -DENABLE_COVERAGE=OFF \
		      .. || (echo "CMake configuration failed"; exit 1)

# Debug build target
debug: CMAKE_BUILD_TYPE := Debug
debug: build

# Build target (wraps CMake)
build: ${BUILD_DIR}/CMakeCache.txt
	@echo "[Build] Building ${CMAKE_BUILD_TYPE} version (${NUM_CORES} cores)..."
	@cd ${BUILD_DIR} && cmake --build . -j${NUM_CORES} -- VERBOSE=0 || exit 1
	@echo "[Build] ✓ Build complete. Executable: ./${BUILD_DIR}/weather_cli"

# Release build target
release: CMAKE_BUILD_TYPE := Release
release: clean
	@echo "[Release] Building optimized Release version..."
	@mkdir -p ${BUILD_DIR}
	@cd ${BUILD_DIR} && \
		cmake -DCMAKE_BUILD_TYPE=Release \
		      -DBUILD_TESTS=ON \
		      .. && \
		cmake --build . -j${NUM_CORES} -- VERBOSE=0 || exit 1
	@echo "[Release] ✓ Release build complete. Executable: ./${BUILD_DIR}/weather_cli"

# Test target
test: ${BUILD_DIR}/CMakeCache.txt
	@echo "[Test] Running unit tests..."
	@cd ${BUILD_DIR} && cmake --build . -j${NUM_CORES} -- VERBOSE=0 > /dev/null 2>&1
	@cd ${BUILD_DIR} && ctest --output-on-failure || exit 1
	@echo "[Test] ✓ All tests passed"

# Run target
run: ${BUILD_DIR}/weather_cli
	@echo "[Run] Executing: ./${BUILD_DIR}/weather_cli $(CITY)"
	@./${BUILD_DIR}/weather_cli "$(CITY)" || exit 1

# Run with debug output
debug-run: CMAKE_BUILD_TYPE := Debug
debug-run: build
	@echo "[Debug] Executing with debug output: ./${BUILD_DIR}/weather_cli $(CITY) --debug"
	@./${BUILD_DIR}/weather_cli "$(CITY)" --debug || exit 1

# Clean build directory
clean:
	@echo "[Clean] Removing build directory: ${BUILD_DIR}"
	@rm -rf ${BUILD_DIR}
	@echo "[Clean] ✓ Done"

# Install target
install: ${BUILD_DIR}/weather_cli
	@echo "[Install] Installing to system..."
	@cd ${BUILD_DIR} && cmake --install . --prefix ${PREFIX:-/usr/local} || exit 1
	@echo "[Install] ✓ Installed to ${PREFIX:-/usr/local}/bin/weather_cli"

# Reconfigure CMake (useful if CMakeLists.txt changed)
reconfigure:
	@echo "[Reconfigure] Cleaning CMake cache..."
	@rm -f ${BUILD_DIR}/CMakeCache.txt
	@$(MAKE) build

# Verbose build (useful for debugging build issues)
verbose-build: ${BUILD_DIR}/CMakeCache.txt
	@echo "[Verbose Build] Building with verbose output..."
	@cd ${BUILD_DIR} && cmake --build . -j${NUM_CORES} -- VERBOSE=1

# Show configuration
show-config:
	@echo "Build Configuration"
	@echo "==================="
	@echo "CMAKE_BUILD_TYPE: ${CMAKE_BUILD_TYPE}"
	@echo "Build Directory: ${BUILD_DIR}"
	@echo "CPU Cores: ${NUM_CORES}"
	@echo "System: ${UNAME_S}"
