use anyhow::{Context, Result};
use clap::Parser;
use serde_json::Value;
use std::fs;
use std::path::PathBuf;

const VERSION: &str = env!("CARGO_PKG_VERSION");

/// SunFarm - Solar Farm Layout Optimization Tool
#[derive(Parser, Debug)]
#[command(name = "sunfarm", version = VERSION, about = "SunFarm - Solar Farm Layout Optimization Tool")]
struct Config {
    /// GeoJSON file defining land area
    #[arg(long, value_name = "FILE")]
    land: PathBuf,

    /// JSON file with panel specifications
    #[arg(long, value_name = "FILE")]
    panel: PathBuf,

    /// JSON file with economic parameters
    #[arg(long, value_name = "FILE")]
    economy: Option<PathBuf>,

    /// JSON file with simulation fidelity settings
    #[arg(long, value_name = "FILE")]
    simulation: Option<PathBuf>,

    /// JSON file with HPC/performance settings
    #[arg(long, value_name = "FILE")]
    hpc: Option<PathBuf>,

    /// JSON file with optimization algorithm settings
    #[arg(long, value_name = "FILE")]
    optimization: Option<PathBuf>,

    /// JSON file with output format settings
    #[arg(long, value_name = "FILE")]
    output: Option<PathBuf>,
}

fn load_json_file(path: &PathBuf) -> Result<Value> {
    let contents = fs::read_to_string(path)
        .with_context(|| format!("Failed to open file: {}", path.display()))?;
    let data: Value = serde_json::from_str(&contents)
        .with_context(|| format!("Failed to parse JSON in: {}", path.display()))?;
    Ok(data)
}

fn print_config(config: &Config) {
    println!("\n=== SunFarm Configuration ===");
    println!("Land file:         {}", config.land.display());
    println!("Panel file:        {}", config.panel.display());
    if let Some(p) = &config.economy {
        println!("Economy file:      {}", p.display());
    }
    if let Some(p) = &config.simulation {
        println!("Simulation file:   {}", p.display());
    }
    if let Some(p) = &config.hpc {
        println!("HPC file:          {}", p.display());
    }
    if let Some(p) = &config.optimization {
        println!("Optimization file: {}", p.display());
    }
    if let Some(p) = &config.output {
        println!("Output file:       {}", p.display());
    }
    println!("=============================\n");
}

fn run(config: &Config) -> Result<()> {
    print_config(config);

    // Load and validate input files
    println!("Loading land data from {}...", config.land.display());
    let land_data = load_json_file(&config.land)?;
    println!(
        "  Type: {}",
        land_data["type"].as_str().unwrap_or("<unknown>")
    );
    println!(
        "  Features: {}",
        land_data["features"]
            .as_array()
            .map(|a| a.len())
            .unwrap_or(0)
    );

    println!(
        "\nLoading panel specifications from {}...",
        config.panel.display()
    );
    let panel_data = load_json_file(&config.panel)?;
    println!(
        "  Type: {}",
        panel_data["type"].as_str().unwrap_or("<unknown>")
    );
    println!(
        "  Efficiency: {:.1}%",
        panel_data["efficiency"].as_f64().unwrap_or(0.0) * 100.0
    );
    println!(
        "  Dimensions: {}m x {}m",
        panel_data["width_m"].as_f64().unwrap_or(0.0),
        panel_data["height_m"].as_f64().unwrap_or(0.0)
    );
    println!(
        "  Tilt: {}deg, Azimuth: {}deg",
        panel_data["tilt_angle_deg"].as_f64().unwrap_or(0.0),
        panel_data["azimuth_deg"].as_f64().unwrap_or(0.0)
    );

    println!("\n[SUCCESS] Configuration loaded successfully!");
    println!("\n[INFO] Core simulation not yet implemented (v0.1.0 foundation).");
    println!("[INFO] See plans/roadmap.md for upcoming features.");

    Ok(())
}

fn main() {
    let config = Config::parse();

    if let Err(err) = run(&config) {
        eprintln!("\n[ERROR] {err:#}");
        std::process::exit(1);
    }
}
