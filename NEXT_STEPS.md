# Next Steps for SunFarm Development

Your SunFarm repository has been successfully configured! Here's what was set up and what you need to do next.

## What Was Configured

### Build System
- **CMake** build system with C++20 standard
- **vcpkg** dependency management (manifest mode)
- Support for CUDA and OpenCL (optional, disabled by default)
- Google Test framework for unit testing
- clang-format and clang-tidy for code quality

### Project Structure
```
sunfarm/
├── src/                    # C++ source files
│   └── main.cpp           # CLI entry point (basic skeleton)
├── include/sunfarm/       # Public headers (empty, ready for your code)
├── tests/
│   ├── unit/              # Unit tests
│   │   └── test_json_parsing.cpp
│   └── integration/       # Integration tests (empty)
├── examples/              # Example input files
│   ├── land.geojson
│   ├── panels.json
│   └── README.md
├── docs/                  # Updated documentation
├── plans/                 # Roadmap and planning docs
├── CMakeLists.txt         # Build configuration
├── vcpkg.json             # Dependency manifest
└── mise.toml              # Development task runner
```

### Dependencies Configured
- nlohmann/json - JSON parsing
- CLI11 - Command-line argument parsing
- fmt - Modern C++ formatting
- OpenCV - Image generation
- Google Test - Unit testing framework

### Documentation Updated
- `docs/01-introduction.md` - Project overview
- `docs/02-getting-started.md` - C++ setup instructions
- `plans/roadmap.md` - Detailed milestones for v0.1.0, v0.2.0, v0.3.0

---

## Immediate Next Steps

### 1. Install vcpkg (if not already installed)

```bash
# Clone vcpkg
git clone https://github.com/microsoft/vcpkg.git ~/vcpkg
cd ~/vcpkg
./bootstrap-vcpkg.sh

# Add to your shell profile (.bashrc, .zshrc, etc.)
export VCPKG_ROOT="$HOME/vcpkg"
export PATH="$VCPKG_ROOT:$PATH"
```

### 2. Install Dependencies

```bash
# Option A: Install globally via vcpkg
vcpkg install nlohmann-json cli11 fmt opencv gtest

# Option B: Use CMake manifest mode (recommended)
# Dependencies will be installed automatically during CMake configuration
```

### 3. Configure and Build

```bash
# Configure CMake with vcpkg toolchain
cmake -B build -S . \
  -DCMAKE_TOOLCHAIN_FILE=$VCPKG_ROOT/scripts/buildsystems/vcpkg.cmake \
  -DCMAKE_BUILD_TYPE=Debug

# Or use mise task
mise run configure

# Build the project
mise run build

# Run tests
mise run test
```

### 4. Verify Installation

```bash
# Run the sunfarm CLI
./build/sunfarm --help

# Run with example data
./build/sunfarm --land examples/land.geojson --panel examples/panels.json
```

Expected output:
```
=== SunFarm Configuration ===
Land file:         examples/land.geojson
Panel file:        examples/panels.json
=============================

Loading land data from examples/land.geojson...
  Type: FeatureCollection
  Features: 1

Loading panel specifications from examples/panels.json...
  Type: standard
  Efficiency: 18.0%
  Dimensions: 1.0m x 2.0m
  Tilt: 30deg, Azimuth: 180deg

[SUCCESS] Configuration loaded successfully!

[INFO] Core simulation not yet implemented (v0.1.0 foundation).
[INFO] See plans/roadmap.md for upcoming features.
```

---

## Development Workflow

### Common Commands

```bash
# Configure build system
mise run configure

# Build in debug mode
mise run build

# Run with example data
mise run dev

# Run all tests
mise run test

# Format code
mise run format

# Check formatting
mise run format:check

# Run linter
mise run lint

# Run all validation checks
mise run validate

# Clean build artifacts
mise run clean

# List all available commands
mise tasks ls
```

### Code Quality

Before committing:
```bash
mise run validate
```

This runs:
- Code formatting check (clang-format)
- Linting (clang-tidy)
- All tests (CTest)
- Full build

---

## What to Build Next (v0.1.0 Foundation)

See `plans/roadmap.md` for the full roadmap. For v0.1.0, focus on:

1. **Data Structures** (`include/sunfarm/`)
   - `Panel` struct (dimensions, efficiency, cost, tilt, azimuth)
   - `LandPolygon` struct (coordinates, elevation)
   - `Config` struct (all configuration parameters)

2. **JSON Parsing** (`src/io/`)
   - GeoJSON parser for land input
   - JSON parsers for all configuration files
   - Validation and error handling

3. **Tests** (`tests/unit/`)
   - Unit tests for all data structures
   - Tests for JSON parsing and validation
   - Edge case handling

4. **CLI Enhancement** (`src/main.cpp`)
   - Integrate data structures
   - Add validation
   - Improve error messages

**Goal:** A contributor can clone, build, and run `sunfarm --help` successfully. The tool can parse all input files and display configuration.

---

## Optional: GPU Acceleration

To enable CUDA or OpenCL support:

```bash
# Install CUDA Toolkit (NVIDIA GPUs)
# https://developer.nvidia.com/cuda-downloads

# Configure with CUDA
cmake -B build -S . \
  -DCMAKE_TOOLCHAIN_FILE=$VCPKG_ROOT/scripts/buildsystems/vcpkg.cmake \
  -DENABLE_CUDA=ON

# Or for OpenCL (vendor-agnostic)
cmake -B build -S . \
  -DCMAKE_TOOLCHAIN_FILE=$VCPKG_ROOT/scripts/buildsystems/vcpkg.cmake \
  -DENABLE_OPENCL=ON
```

---

## Troubleshooting

### vcpkg not found
```bash
export VCPKG_ROOT="$HOME/vcpkg"
export PATH="$VCPKG_ROOT:$PATH"
```

### CMake can't find packages
```bash
cmake -B build -S . \
  -DCMAKE_TOOLCHAIN_FILE=$VCPKG_ROOT/scripts/buildsystems/vcpkg.cmake
```

### Compiler doesn't support C++20
Update to GCC 10+, Clang 12+, or MSVC 2019+

### LSP errors in IDE
These are expected until dependencies are installed. Run `mise run configure` first.

---

## Resources

- **Main README**: `README.md` - Project overview and CLI documentation
- **Getting Started**: `docs/02-getting-started.md` - Detailed setup instructions
- **Roadmap**: `plans/roadmap.md` - Development milestones
- **Contributing**: `docs/06-contributing.md` - Contribution guidelines
- **Code Standards**: `docs/04-code-standards.md` - Coding conventions

---

## Questions?

- Check the documentation in `docs/`
- Review the roadmap in `plans/roadmap.md`
- Open an issue: https://github.com/funkybooboo/sunfarm/issues

Happy coding! The foundation is ready - now build something amazing.
