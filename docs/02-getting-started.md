# Getting Started

This guide walks you through setting up the project locally from scratch.

## Prerequisites

Before you begin, make sure you have the following installed:

- **CMake 3.20+** -- Build system generator ([install guide](https://cmake.org/install/))
- **C++20 compatible compiler** -- GCC 10+, Clang 12+, or MSVC 2019+ ([GCC](https://gcc.gnu.org/), [Clang](https://clang.llvm.org/))
- **vcpkg** -- C++ package manager ([install guide](https://vcpkg.io/en/getting-started.html))
- **mise** -- Task runner for development commands ([install guide](https://mise.jdx.dev/getting-started.html))
- **clang-format** and **clang-tidy** -- Code formatting and linting (usually included with Clang)

Optional for GPU acceleration:
- **CUDA Toolkit 11.0+** -- For NVIDIA GPU support ([install guide](https://developer.nvidia.com/cuda-downloads))
- **OpenCL** -- For vendor-agnostic GPU support ([install guide](https://www.khronos.org/opencl/))

```bash
# Verify your setup
cmake --version        # Should be 3.20 or higher
g++ --version          # Should support C++20
vcpkg --version
mise --version
clang-format --version
```

---

## Installation

**1. Clone the repository:**

```bash
git clone https://github.com/funkybooboo/sunfarm.git
cd sunfarm
```

**2. Install dependencies:**

```bash
# Install C++ dependencies via vcpkg
vcpkg install nlohmann-json cli11 fmt opencv gtest

# Or use vcpkg manifest mode (recommended)
# Dependencies will be installed automatically during CMake configuration
```

**3. Configure the build:**

```bash
mise run configure
# Or manually:
# cmake -B build -S . -DCMAKE_TOOLCHAIN_FILE=[path-to-vcpkg]/scripts/buildsystems/vcpkg.cmake
```

**4. Build the project:**

```bash
mise run build
```

**5. Run the project:**

```bash
mise run dev
# Or directly:
# ./build/sunfarm --land examples/land.geojson --panel examples/panels.json
```

---

## Configuration

SunFarm is configured through JSON files and command-line arguments, not environment variables. The main configuration files are:

| File | Required | Description |
|------|----------|-------------|
| `land.geojson` | Yes | GeoJSON polygon defining the land area |
| `panels.json` | Yes | Panel specifications (dimensions, efficiency, cost, tilt, azimuth) |
| `econ.json` | No | Economic parameters (electricity price, installation cost, incentives) |
| `simulation.json` | No | Simulation fidelity (time resolution, terrain resolution, atmospheric model) |
| `hpc.json` | No | Performance settings (threads, GPU usage, memory limits) |
| `optimization.json` | No | Optimization algorithm and parameters |
| `output.json` | No | Output format and paths |

See the [main README](../README.md) for detailed JSON schemas and examples.

---

## Common Commands

| Command | Description |
|---------|-------------|
| `mise run configure` | Configure CMake build system |
| `mise run build` | Build the project (Release mode) |
| `mise run dev` | Build and run with example data (Debug mode) |
| `mise run test` | Run all tests with CTest |
| `mise run format` | Format code with clang-format |
| `mise run format:check` | Check code formatting without modifying |
| `mise run lint` | Run clang-tidy linter |
| `mise run validate` | Run all checks -- format, lint, test, build |
| `mise run clean` | Remove build artifacts |
| `mise tasks ls` | Show all available commands |

---

## Project Structure

```
sunfarm/
|-- src/              # C++ source files
|-- include/          # Public header files
|-- tests/            # Unit and integration tests
|-- examples/         # Example input files
|-- docs/             # Documentation
|-- plans/            # Roadmap, stories, decisions, retrospectives
|-- .github/          # CI workflow and GitHub templates
|-- CMakeLists.txt    # Build configuration
|-- vcpkg.json        # Dependency manifest
|-- .env.example      # Environment variable reference
|-- mise.toml         # All development commands
|-- CHANGELOG.md      # Version history
`-- README.md
```

<!-- Add your project's source directories here once you've set them up. -->

---

## Troubleshooting

**Problem:** `mise` command not found
**Solution:** Install [mise](https://mise.jdx.dev/getting-started.html) -- the task runner used by this project.

**Problem:** CMake can't find vcpkg packages
**Solution:** Set the CMake toolchain file: `cmake -B build -DCMAKE_TOOLCHAIN_FILE=[path-to-vcpkg]/scripts/buildsystems/vcpkg.cmake` or set the `VCPKG_ROOT` environment variable.

**Problem:** Compiler doesn't support C++20
**Solution:** Update your compiler to GCC 10+, Clang 12+, or MSVC 2019+. Check with `g++ --version` or `clang++ --version`.

**Problem:** Missing OpenCV or other dependencies
**Solution:** Install via vcpkg: `vcpkg install opencv nlohmann-json cli11 fmt gtest`

**Problem:** CUDA/OpenCL not found
**Solution:** GPU acceleration is optional. Install CUDA Toolkit or OpenCL SDK, then reconfigure with `-DENABLE_CUDA=ON` or `-DENABLE_OPENCL=ON`.

<!-- Add project-specific troubleshooting here as you discover common issues. -->

If you're stuck, [open an issue](https://github.com/funkybooboo/sunfarm/issues) with your environment details and what you tried.
