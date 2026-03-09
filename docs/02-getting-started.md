# Getting Started

This guide walks you through setting up the project locally from scratch.

## Prerequisites

Before you begin, make sure you have the following installed:

- **Rust (stable)** -- Install via [rustup](https://rustup.rs/) ([install guide](https://doc.rust-lang.org/book/ch01-01-installation.html))
- **mise** -- Task runner for development commands ([install guide](https://mise.jdx.dev/getting-started.html))

```bash
# Verify your setup
rustc --version     # Should be 1.70 or higher
cargo --version
mise --version
```

---

## Installation

**1. Clone the repository:**

```bash
git clone https://github.com/funkybooboo/sunfarm.git
cd sunfarm
```

**2. Install Rust toolchain components:**

```bash
mise run setup
# Or manually:
# rustup component add rustfmt clippy
```

**3. Build the project:**

```bash
mise run build
```

**4. Run the project:**

```bash
mise run dev
# Or directly:
# ./target/debug/sunfarm --land examples/land.geojson --panel examples/panels.json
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
| `mise run build` | Build the project (release mode) |
| `mise run dev` | Build and run with example data (debug mode) |
| `mise run test` | Run all tests with cargo test |
| `mise run format` | Format code with rustfmt |
| `mise run format:check` | Check code formatting without modifying |
| `mise run lint` | Run clippy linter |
| `mise run validate` | Run all checks -- format, lint, test, build |
| `mise run clean` | Remove build artifacts |
| `mise tasks ls` | Show all available commands |

---

## Project Structure

```
sunfarm/
|-- src/              # Rust source files
|   `-- main.rs       # CLI entry point
|-- tests/            # Integration tests
|   `-- json_parsing.rs
|-- examples/         # Example input files
|-- docs/             # Documentation
|-- plans/            # Roadmap, stories, decisions, retrospectives
|-- .github/          # CI workflow and GitHub templates
|-- Cargo.toml        # Rust package manifest and dependencies
|-- .env.example      # Environment variable reference
|-- mise.toml         # All development commands
|-- CHANGELOG.md      # Version history
`-- README.md
```

---

## Troubleshooting

**Problem:** `mise` command not found
**Solution:** Install [mise](https://mise.jdx.dev/getting-started.html) -- the task runner used by this project.

**Problem:** `cargo` or `rustc` not found
**Solution:** Install Rust via [rustup](https://rustup.rs/): `curl --proto '=https' --tlsv1.2 -sSf https://sh.rustup.rs | sh`

**Problem:** `rustfmt` or `clippy` not found
**Solution:** Run `rustup component add rustfmt clippy` or `mise run setup`.

**Problem:** Build fails with dependency errors
**Solution:** Run `cargo fetch` to download all dependencies, then retry `cargo build`.

If you're stuck, [open an issue](https://github.com/funkybooboo/sunfarm/issues) with your environment details and what you tried.
