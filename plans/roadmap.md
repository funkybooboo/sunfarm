# Roadmap

This document tracks what we're building, why, and in what order.

## Vision

SunFarm becomes the go-to open-source tool for solar farm layout optimization, trusted by engineers and researchers worldwide. It provides scientifically accurate year-round simulations, supports diverse terrain and economic models, and scales from small installations to massive HPC clusters. At its best, SunFarm democratizes access to professional-grade solar optimization, making renewable energy planning more accessible and data-driven.

## Status Legend

| Symbol | Meaning |
|--------|---------|
| [x] | Complete |
| [/] | In progress |
| [ ] | Planned |
| [?] | Future / under consideration |

---

## v0.1.0 -- Foundation [x]

**Goal:** Working project with all the basics in place.

- [x] Repository structure and Rust build system (Cargo)
- [x] CLI argument parsing with clap (derive)
- [x] GeoJSON land input parsing (serde_json)
- [x] JSON configuration file parsing (panels.json)
- [x] Basic data structures (Panel, LandPolygon, Config)
- [x] Example input files (land.geojson, panels.json)
- [x] Test framework setup (Rust built-in + cargo test)
- [x] Tests for JSON parsing and data structures
- [x] Documentation for getting started
- [x] CI/CD pipeline passing (build and test)

**Done when:** A new contributor can clone, install dependencies, run `mise run build`, and execute `./target/debug/sunfarm --help` successfully. The tool can parse input files and display configuration.

---

## v0.2.0 -- Core Simulation [ ]

**Goal:** Accurate sun position and energy calculation.

- [ ] Sun position calculation (solar azimuth and elevation for any date/time/location)
- [ ] Terrain elevation model from GeoJSON (flat terrain first, then elevation support)
- [ ] Panel placement algorithm (greedy grid-based placement)
- [ ] Shadow calculation (panel-to-panel and terrain-based)
- [ ] Irradiance calculation (direct, diffuse, reflected components)
- [ ] Energy yield calculation (hourly simulation over full year)
- [ ] JSON output (total energy, panel count, per-panel metrics)
- [ ] Multi-threading support (parallel simulation across time steps)
- [ ] Tests for sun position, shadow calculation, and energy yield

**Done when:** Given a flat terrain and panel specs, SunFarm produces accurate annual energy estimates and optimal panel count, validated against known solar data.

---

## v0.3.0 -- Optimization & Visualization [ ]

**Goal:** Advanced optimization algorithms and visual outputs.

- [ ] Economic modeling (electricity price, installation cost, maintenance, ROI)
- [ ] Optimization algorithms (simulated annealing, genetic algorithm)
- [ ] Layout image generation (OpenCV-based panel placement visualization)
- [ ] Energy heatmap generation (terrain-based energy density map)
- [ ] CSV output format
- [ ] GPU acceleration (CUDA and/or OpenCL for shadow/irradiance calculations)
- [ ] Configurable simulation fidelity (time resolution, terrain resolution)
- [ ] Performance profiling and optimization of hot paths
- [ ] Improved error messages and diagnostics
- [ ] Test coverage >= 80%

**Done when:** SunFarm can optimize layouts using multiple algorithms, generate professional-quality visualizations, and leverage GPU acceleration for large-scale simulations.

---

## v1.0.0 -- Public Release [?]

**Goal:** Stable, documented, and ready for others to depend on.

- [ ] All planned features complete
- [ ] Full documentation (user and developer)
- [ ] Security review
- [ ] Semantic versioning commitment
- [ ] Migration guide from pre-1.0

**Done when:** We're comfortable telling others to use this in production.

---

## Backlog

Ideas that don't have a version yet. Promoted to a milestone when prioritized.

### High priority
- Terrain elevation support (DEM/GeoTIFF input)
- Atmospheric modeling (clear sky, cloudy, seasonal variations)
- Panel degradation over time
- Battery storage optimization
- Real-world weather data integration (NREL, NASA POWER)

### Medium priority
- Web-based visualization dashboard
- Interactive parameter tuning UI
- Batch processing for multiple sites
- Docker containerization for reproducible builds
- Benchmark suite against commercial tools

### Low priority / nice to have
- Support for tracking solar panels (single-axis, dual-axis)
- Wind load calculations for structural planning
- Integration with CAD tools (DXF export)
- Machine learning-based layout prediction
- Mobile app for field validation

---

## How to Use This Document

- Check off items as they're completed: `- [x]`
- Update status symbols as work progresses
- Add new milestones as the project evolves
- Move backlog items into milestones when they're prioritized
- Keep acceptance criteria realistic and measurable

## Related

- [Stories](./stories/) -- user stories with acceptance criteria
- [Decisions](./decisions/) -- architecture decision records
- [CHANGELOG](../CHANGELOG.md) -- what shipped in each release
