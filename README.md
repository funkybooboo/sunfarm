# 🌞 SunFarm – Solar Farm Layout Optimization

**SunFarm** is a high-performance computing tool designed to **optimize solar panel layouts** on any user-defined terrain. By simulating sunlight over a full year, accounting for terrain shading, and incorporating economic factors, SunFarm generates **maximum energy production and profit** while providing clear visual and data outputs.

Licensed under **GPL 3.0**, SunFarm balances **“batteries included” defaults** with **full user control**, making it both approachable and highly configurable.

---

## **Project Overview**

Building a solar farm seems simple at first, but in practice, multiple factors influence performance:

* Sun moves throughout the day and year.
* Terrain can block sunlight, creating shading.
* Panels cast shadows on each other.
* Layout and panel count directly affect energy yield and profitability.

**SunFarm’s goal:** Given a land area and panel specifications, compute the **optimal layout and panel count** to maximize annual energy and profit.

* Users can specify the number of panels or let SunFarm determine the **economically optimal number**.
* Supports **HPC execution** with multi-threading and optional GPU acceleration.
* Generates **visualizations and reports** for immediate analysis.

---

## **Features**

* **GeoJSON Land Input:** Industry-standard, platform-agnostic polygon support.
* **Flexible Panel Modeling:** Physical dimensions, efficiency, tilt, orientation, and cost.
* **Economic Modeling:** Electricity prices, incentives, maintenance, budget constraints, discounting.
* **Simulation Fidelity Controls:** Terrain resolution, sun position accuracy, time resolution, atmospheric models.
* **Optimization Strategies:** Greedy, simulated annealing, genetic algorithms; spacing, tilt, buffer zones.
* **HPC and Performance:** Multi-threaded CPU, optional GPU, memory limits, checkpointing.
* **Outputs:** Panel layout images, energy heatmaps, JSON/CSV reports.
* **Batteries Included but Replaceable:** Defaults are sensible but fully customizable via JSON.

---

## **Command-Line Interface**

```bash
sunfarm \
  --land land.geojson \
  --panel panels.json \
  --economy econ.json \
  --simulation simulation.json \
  --hpc hpc.json \
  --optimization opt.json \
  --output output.json
```

**Minimal Run Example:**

```bash
sunfarm --land land.geojson --panel panels.json
```

* Automatically optimizes panel count.
* Saves results in the current directory.
* Uses default simulation, HPC, and optimization parameters.

---

### **CLI Options**

| Option           | Type    | Description                                                    | Default           |
| ---------------- | ------- | -------------------------------------------------------------- | ----------------- |
| `--land`         | GeoJSON | Polygon defining the land area                                 | Required          |
| `--panel`        | JSON    | Panel specifications                                           | Required          |
| `--economy`      | JSON    | Electricity price, incentives, maintenance, budget             | Defaults included |
| `--simulation`   | JSON    | Time step, terrain resolution, sun accuracy, atmospheric model | Defaults included |
| `--hpc`          | JSON    | Threads, GPU usage, memory limits, checkpointing               | Defaults included |
| `--optimization` | JSON    | Layout algorithm, spacing, tilt, buffer zones                  | Defaults included |
| `--output`       | JSON    | Visualization, report format, paths, heatmap resolution        | Defaults included |

---

## **JSON Configurations**

### 1. Land (`land.geojson`)

```json
{
  "type": "FeatureCollection",
  "features": [
    {
      "type": "Feature",
      "geometry": {
        "type": "Polygon",
        "coordinates": [
          [
            [-74.0060, 40.7128],
            [-74.0050, 40.7130],
            [-74.0045, 40.7120],
            [-74.0055, 40.7118],
            [-74.0060, 40.7128]
          ]
        ]
      },
      "properties": {}
    }
  ]
}
```

* Standard-compliant GeoJSON (EPSG:4326)
* Single landscape per run

---

### 2. Panel Specs (`panels.json`)

```json
{
  "type": "standard",
  "efficiency": 0.18,
  "cost_per_panel": 250,
  "width_m": 1.0,
  "height_m": 2.0,
  "tilt_angle_deg": 30,
  "azimuth_deg": 180
}
```

---

### 3. Economy (`econ.json`) – Optional

```json
{
  "electricity_price_per_kWh": 0.12,
  "installation_cost_per_panel": 200,
  "maintenance_cost_per_year_per_panel": 10,
  "incentives_per_panel": 50,
  "discount_rate": 0.05,
  "max_budget": null
}
```

---

### 4. Simulation (`simulation.json`) – Optional

```json
{
  "time_resolution": "1h",
  "terrain_resolution_m": 10,
  "simulation_period": "full_year",
  "sun_position_accuracy_deg": 0.5,
  "atmospheric_model": "clear_sky"
}
```

* `terrain_resolution_m` adjusts map fidelity vs runtime
* `time_resolution` defines sun sampling intervals

---

### 5. HPC / Performance (`hpc.json`) – Optional

```json
{
  "threads": null,
  "use_gpu": false,
  "memory_limit_GB": null,
  "checkpoint_interval": 1000
}
```

---

### 6. Optimization (`opt.json`) – Optional

```json
{
  "optimization_method": "greedy",
  "max_iterations": 10000,
  "convergence_threshold": 0.01,
  "panel_spacing_m": 1.5,
  "row_orientation": "auto",
  "tilt_strategy": "optimal_per_panel",
  "buffer_zone_m": 2
}
```

---

### 7. Output (`output.json`) – Optional

```json
{
  "output_path": "./",
  "generate_layout_image": true,
  "generate_energy_heatmap": true,
  "report_format": ["json","csv"],
  "heatmap_resolution": 1,
  "verbosity": "info"
}
```

---

## **Outputs**

* `layout.png` → Visual blueprint of panel placement
* `energy_heatmap.png` → Energy yield per terrain cell
* `report.json` → Total energy, profit, panel count, per-panel metrics
* Optional CSV / GIS-ready outputs

---

## **HPC & Performance Features**

* Multi-threaded CPU execution, optional GPU acceleration
* Terrain resolution, sun timestep, sun accuracy control fidelity vs runtime
* Memory limits and checkpointing support
* Scalable for large terrains or batch runs

---

## **Design Principles**

* **Batteries Included:** sensible defaults for optional parameters
* **Fully Replaceable:** every JSON file can be customized
* **User Control:** panels, land, simulation, economics, HPC, optimization, output
* **Single-land Focus:** one landscape per run, scriptable for multiple lands
* **Industry Standards:** GeoJSON for land input, standard units for all measures
* **HPC Ready:** efficient for multi-core and cluster deployment

---

## **Minimal Example Run**

```bash
sunfarm --land land.geojson --panel panels.json
```

* Computes optimal panel count automatically
* Produces layout, energy heatmap, and profit report
* Uses default simulation, HPC, and optimization parameters

---

## **License**

**GPL 3.0** – free for educational, research, and open-source use

---

This README presents **all details**: story, rationale, CLI, JSON configurations, HPC, optimization, simulation fidelity, outputs, and practical standards compliance.

