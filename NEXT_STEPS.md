# Next Steps for SunFarm Development

Your SunFarm repository has been successfully configured with Rust! Here's what was set up and what you need to do next.

## What Was Configured

### Build System
- **Cargo** package manager and build system (Rust standard tooling)
- **rustfmt** for automatic code formatting
- **clippy** for static analysis / linting
- **mise** task runner wiring all dev commands to cargo

### Project Structure
```
sunfarm/
|-- src/                    # Rust source files
|   `-- main.rs             # CLI entry point
|-- tests/                  # Integration tests
|   `-- json_parsing.rs     # JSON parsing integration tests
|-- examples/               # Example input files
|   |-- land.geojson
|   |-- panels.json
|   `-- README.md
|-- docs/                   # Documentation
|-- plans/                  # Roadmap and planning docs
|-- Cargo.toml              # Rust package manifest and dependencies
`-- mise.toml               # Development task runner
```

### Dependencies Configured (Cargo.toml)
- `clap` (derive feature) -- CLI argument parsing
- `serde` + `serde_json` -- JSON parsing
- `anyhow` -- Ergonomic error handling
- `tempfile` (dev) -- Temporary files for tests

### Documentation Updated
- `docs/02-getting-started.md` -- Rust setup instructions
- `plans/roadmap.md` -- Updated milestones for v0.1.0, v0.2.0, v0.3.0

---

## Immediate Next Steps

### 1. Install Rust (if not already installed)

```bash
curl --proto '=https' --tlsv1.2 -sSf https://sh.rustup.rs | sh
# Follow the prompts, then reload your shell
source "$HOME/.cargo/env"
```

### 2. Install Toolchain Components

```bash
# Install rustfmt and clippy (or use mise)
rustup component add rustfmt clippy
# Or:
mise run setup
```

### 3. Build and Run

```bash
# Build in debug mode
cargo build
# Or with mise:
mise run build

# Run with example data
cargo run -- --land examples/land.geojson --panel examples/panels.json
# Or with mise:
mise run dev

# Run all tests
cargo test
# Or with mise:
mise run test
```

### 4. Verify Installation

```bash
# Run the sunfarm CLI
./target/debug/sunfarm --help

# Run with example data
./target/debug/sunfarm --land examples/land.geojson --panel examples/panels.json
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
  Dimensions: 1m x 2m
  Tilt: 30deg, Azimuth: 180deg

[SUCCESS] Configuration loaded successfully!

[INFO] Core simulation not yet implemented (v0.1.0 foundation).
[INFO] See plans/roadmap.md for upcoming features.
```

---

## Development Workflow

### Common Commands

```bash
# Build in debug mode
mise run build

# Build in release mode
cargo build --release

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
- Code formatting check (`cargo fmt --check`)
- Linting (`cargo clippy -- -D warnings`)
- Type check (`cargo check`)
- All tests (`cargo test`)
- Full release build (`cargo build --release`)

---

## What to Build Next (v0.1.0 Foundation)

See `plans/roadmap.md` for the full roadmap. For v0.1.0, focus on:

1. **Data Structures** (`src/models/`)
   - `Panel` struct (dimensions, efficiency, cost, tilt, azimuth)
   - `LandPolygon` struct (coordinates, elevation)
   - Derive `serde::Deserialize` for JSON loading

2. **JSON Parsing** (`src/io/`)
   - Typed GeoJSON parser using serde
   - Typed parsers for all configuration files
   - Validation and error handling with `anyhow`

3. **Tests** (`tests/`)
   - Unit tests alongside modules (in `#[cfg(test)]` blocks)
   - Integration tests in `tests/` for file-level behavior
   - Edge case handling

4. **CLI Enhancement** (`src/main.rs`)
   - Integrate typed data structures
   - Add validation
   - Improve error messages

**Goal:** A contributor can clone, build, and run `sunfarm --help` successfully.

---

## Troubleshooting

### Rust not found
```bash
curl --proto '=https' --tlsv1.2 -sSf https://sh.rustup.rs | sh
```

### cargo command not found after install
```bash
source "$HOME/.cargo/env"
```

### Build fails with dependency errors
```bash
cargo fetch  # download all crates
cargo build
```

### LSP errors in IDE
Install `rust-analyzer` for your editor. It provides full IDE support for Rust.

---

## Resources

- **Main README**: `README.md` -- Project overview and CLI documentation
- **Getting Started**: `docs/02-getting-started.md` -- Detailed setup instructions
- **Roadmap**: `plans/roadmap.md` -- Development milestones
- **Contributing**: `docs/06-contributing.md` -- Contribution guidelines
- **Code Standards**: `docs/04-code-standards.md` -- Coding conventions
- **The Rust Book**: https://doc.rust-lang.org/book/
- **Rust by Example**: https://doc.rust-lang.org/rust-by-example/

---

## Questions?

- Check the documentation in `docs/`
- Review the roadmap in `plans/roadmap.md`
- Open an issue: https://github.com/funkybooboo/sunfarm/issues

Happy coding! The foundation is ready -- now build something amazing.
