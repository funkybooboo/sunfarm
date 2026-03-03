#include <CLI/CLI.hpp>
#include <fmt/core.h>
#include <nlohmann/json.hpp>

#include <fstream>
#include <iostream>
#include <string>

using json = nlohmann::json;

constexpr const char* VERSION = "0.1.0";

struct Config {
    std::string land_file;
    std::string panel_file;
    std::string economy_file;
    std::string simulation_file;
    std::string hpc_file;
    std::string optimization_file;
    std::string output_file;
};

json loadJsonFile(const std::string& filepath) {
    std::ifstream file(filepath);
    if (!file.is_open()) {
        throw std::runtime_error(fmt::format("Failed to open file: {}", filepath));
    }
    json data;
    file >> data;
    return data;
}

void printConfig(const Config& config) {
    fmt::print("\n=== SunFarm Configuration ===\n");
    fmt::print("Land file:         {}\n", config.land_file);
    fmt::print("Panel file:        {}\n", config.panel_file);
    if (!config.economy_file.empty()) {
        fmt::print("Economy file:      {}\n", config.economy_file);
    }
    if (!config.simulation_file.empty()) {
        fmt::print("Simulation file:   {}\n", config.simulation_file);
    }
    if (!config.hpc_file.empty()) {
        fmt::print("HPC file:          {}\n", config.hpc_file);
    }
    if (!config.optimization_file.empty()) {
        fmt::print("Optimization file: {}\n", config.optimization_file);
    }
    if (!config.output_file.empty()) {
        fmt::print("Output file:       {}\n", config.output_file);
    }
    fmt::print("=============================\n\n");
}

int main(int argc, char** argv) {
    CLI::App app{"SunFarm - Solar Farm Layout Optimization Tool", "sunfarm"};
    app.set_version_flag("--version", VERSION);

    Config config;

    app.add_option("--land", config.land_file, "GeoJSON file defining land area")
        ->required()
        ->check(CLI::ExistingFile);

    app.add_option("--panel", config.panel_file, "JSON file with panel specifications")
        ->required()
        ->check(CLI::ExistingFile);

    app.add_option("--economy", config.economy_file, "JSON file with economic parameters")
        ->check(CLI::ExistingFile);

    app.add_option("--simulation", config.simulation_file,
                   "JSON file with simulation fidelity settings")
        ->check(CLI::ExistingFile);

    app.add_option("--hpc", config.hpc_file, "JSON file with HPC/performance settings")
        ->check(CLI::ExistingFile);

    app.add_option("--optimization", config.optimization_file,
                   "JSON file with optimization algorithm settings")
        ->check(CLI::ExistingFile);

    app.add_option("--output", config.output_file, "JSON file with output format settings")
        ->check(CLI::ExistingFile);

    CLI11_PARSE(app, argc, argv);

    try {
        printConfig(config);

        // Load and validate input files
        fmt::print("Loading land data from {}...\n", config.land_file);
        json land_data = loadJsonFile(config.land_file);
        fmt::print("  Type: {}\n", land_data["type"].get<std::string>());
        fmt::print("  Features: {}\n", land_data["features"].size());

        fmt::print("\nLoading panel specifications from {}...\n", config.panel_file);
        json panel_data = loadJsonFile(config.panel_file);
        fmt::print("  Type: {}\n", panel_data["type"].get<std::string>());
        fmt::print("  Efficiency: {:.1f}%\n", panel_data["efficiency"].get<double>() * 100);
        fmt::print("  Dimensions: {}m x {}m\n", panel_data["width_m"].get<double>(),
                   panel_data["height_m"].get<double>());
        fmt::print("  Tilt: {}deg, Azimuth: {}deg\n",
                   panel_data["tilt_angle_deg"].get<double>(),
                   panel_data["azimuth_deg"].get<double>());

        fmt::print("\n[SUCCESS] Configuration loaded successfully!\n");
        fmt::print("\n[INFO] Core simulation not yet implemented (v0.1.0 foundation).\n");
        fmt::print("[INFO] See plans/roadmap.md for upcoming features.\n");

        return 0;

    } catch (const std::exception& e) {
        fmt::print(stderr, "\n[ERROR] {}\n", e.what());
        return 1;
    }
}
