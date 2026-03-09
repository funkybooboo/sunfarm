# Example Input Files

This directory contains example input files for SunFarm to help you get started.

## Files

### `land.geojson`
A small rectangular plot in Salt Lake City, Utah (approximately 1 hectare). This is a standard GeoJSON file with:
- Coordinates in EPSG:4326 (WGS84 latitude/longitude)
- A single polygon feature
- Optional properties (name, location, area, elevation)

### `panels.json`
Standard solar panel specifications:
- 18% efficiency (typical for modern monocrystalline panels)
- 1m x 2m dimensions (2 square meters per panel)
- $250 cost per panel
- 30-degree tilt angle (optimal for mid-latitudes)
- 180-degree azimuth (facing south in Northern Hemisphere)

## Usage

Run SunFarm with these example files:

```bash
./target/debug/sunfarm --land examples/land.geojson --panel examples/panels.json
```

## Customizing

To create your own input files:

1. **Land file**: Use any GeoJSON editor or tool (e.g., [geojson.io](https://geojson.io)) to draw your site polygon
2. **Panel file**: Modify the JSON values to match your panel specifications

See the [main README](../README.md) for complete JSON schemas and all available configuration options.
