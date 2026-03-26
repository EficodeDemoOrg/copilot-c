# Makefile for Weather CLI (C Implementation)
# Works on Windows (mingw32-make), macOS, and Linux.
#
# Usage:
#   make build          Build debug (default)
#   make release        Build release
#   make test           Run unit tests
#   make run CITY=Paris Run the app (default city: London)
#   make clean          Remove build directory
#   make help           Show all targets
#
# Windows (MinGW): use  mingw32-make  instead of  make
#   mingw32-make build
#   mingw32-make test

.PHONY: help build debug release test run clean install

BUILD_DIR      ?= build
CMAKE_BUILD_TYPE ?= Debug
CITY           ?= London

# ---------------------------------------------------------------------------
# OS detection
# ---------------------------------------------------------------------------
ifeq ($(OS),Windows_NT)
    DETECTED_OS    := Windows
    CMAKE_GENERATOR := -G "Unix Makefiles" -DCMAKE_C_COMPILER=gcc -DCMAKE_MAKE_PROGRAM=mingw32-make
    EXE_SUFFIX     := .exe
    RM_CMD         := cmd /c "if exist $(BUILD_DIR) rmdir /s /q $(BUILD_DIR)"
    NPROC          := 4
else
    DETECTED_OS := $(shell uname -s)
    CMAKE_GENERATOR :=
    EXE_SUFFIX      :=
    RM_CMD          := rm -rf $(BUILD_DIR)
    ifeq ($(DETECTED_OS),Darwin)
        NPROC := $(shell sysctl -n hw.ncpu)
    else
        NPROC := $(shell nproc 2>/dev/null || echo 4)
    endif
endif

# ---------------------------------------------------------------------------
# Targets
# ---------------------------------------------------------------------------

help:
	@echo "Weather CLI (C) - Build Targets"
	@echo "================================"
	@echo ""
	@echo "  make build              Build debug (default)"
	@echo "  make release            Build optimized release"
	@echo "  make test               Build and run all tests"
	@echo "  make run CITY=<name>    Run the app (default: London)"
	@echo "  make clean              Remove build directory"
	@echo ""
	@echo "Windows: replace make with mingw32-make"
	@echo "Detected OS: $(DETECTED_OS)"
	@echo ""

# Configure only if cache missing
$(BUILD_DIR)/CMakeCache.txt:
	cmake $(CMAKE_GENERATOR) \
	    -DCMAKE_BUILD_TYPE=$(CMAKE_BUILD_TYPE) \
	    -DBUILD_TESTS=ON \
	    -B $(BUILD_DIR) \
	    -S .

debug: CMAKE_BUILD_TYPE := Debug
debug: build

# Build target — always regenerates the cache if missing, then compiles
build:
	cmake $(CMAKE_GENERATOR) \
	    -DCMAKE_BUILD_TYPE=$(CMAKE_BUILD_TYPE) \
	    -DBUILD_TESTS=ON \
	    -B $(BUILD_DIR) \
	    -S .
	cmake --build $(BUILD_DIR) -j$(NPROC)
	@echo "Build complete: $(BUILD_DIR)/weather_cli$(EXE_SUFFIX)"

# Release build (always reconfigures cleanly)
release: CMAKE_BUILD_TYPE := Release
release: clean
	cmake $(CMAKE_GENERATOR) \
	    -DCMAKE_BUILD_TYPE=Release \
	    -DBUILD_TESTS=ON \
	    -B $(BUILD_DIR) \
	    -S .
	cmake --build $(BUILD_DIR) -j$(NPROC)

# Test target
test: build
	ctest --test-dir $(BUILD_DIR) --output-on-failure

# Run target
run: build
	$(BUILD_DIR)/weather_cli$(EXE_SUFFIX) "$(CITY)"

# Clean build directory
clean:
	$(RM_CMD)

# Install target
install: build
	cmake --install $(BUILD_DIR) --prefix $(PREFIX)

show-config:
	@echo "Build Configuration"
	@echo "==================="
	@echo "CMAKE_BUILD_TYPE: $(CMAKE_BUILD_TYPE)"
	@echo "Build Directory: $(BUILD_DIR)"
	@echo "CPU Cores: $(NPROC)"
	@echo "Detected OS: $(DETECTED_OS)"
