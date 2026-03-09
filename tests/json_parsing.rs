use serde_json::Value;
use std::fs;
use tempfile::NamedTempFile;

const LAND_GEOJSON: &str = r#"{
    "type": "FeatureCollection",
    "features": [{
        "type": "Feature",
        "geometry": {
            "type": "Polygon",
            "coordinates": [[
                [-111.8910, 40.7608],
                [-111.8900, 40.7608],
                [-111.8900, 40.7600],
                [-111.8910, 40.7600],
                [-111.8910, 40.7608]
            ]]
        },
        "properties": {
            "name": "Test Site"
        }
    }]
}"#;

const PANELS_JSON: &str = r#"{
    "type": "standard",
    "efficiency": 0.18,
    "cost_per_panel": 250,
    "width_m": 1.0,
    "height_m": 2.0,
    "tilt_angle_deg": 30,
    "azimuth_deg": 180
}"#;

#[test]
fn can_parse_land_geojson() {
    let file = NamedTempFile::new().expect("failed to create temp file");
    fs::write(file.path(), LAND_GEOJSON).expect("failed to write land GeoJSON");

    let contents = fs::read_to_string(file.path()).expect("failed to read temp file");
    let land_data: Value = serde_json::from_str(&contents).expect("failed to parse GeoJSON");

    assert_eq!(land_data["type"], "FeatureCollection");
    assert!(land_data["features"].is_array());
    assert_eq!(land_data["features"].as_array().unwrap().len(), 1);

    let feature = &land_data["features"][0];
    assert_eq!(feature["type"], "Feature");
    assert_eq!(feature["geometry"]["type"], "Polygon");
    assert_eq!(feature["properties"]["name"], "Test Site");
}

#[test]
fn can_parse_panel_json() {
    let file = NamedTempFile::new().expect("failed to create temp file");
    fs::write(file.path(), PANELS_JSON).expect("failed to write panels JSON");

    let contents = fs::read_to_string(file.path()).expect("failed to read temp file");
    let panel_data: Value = serde_json::from_str(&contents).expect("failed to parse JSON");

    assert_eq!(panel_data["type"], "standard");
    assert!((panel_data["efficiency"].as_f64().unwrap() - 0.18).abs() < f64::EPSILON);
    assert!((panel_data["cost_per_panel"].as_f64().unwrap() - 250.0).abs() < f64::EPSILON);
    assert!((panel_data["width_m"].as_f64().unwrap() - 1.0).abs() < f64::EPSILON);
    assert!((panel_data["height_m"].as_f64().unwrap() - 2.0).abs() < f64::EPSILON);
    assert!((panel_data["tilt_angle_deg"].as_f64().unwrap() - 30.0).abs() < f64::EPSILON);
    assert!((panel_data["azimuth_deg"].as_f64().unwrap() - 180.0).abs() < f64::EPSILON);
}

#[test]
fn validates_polygon_coordinates() {
    let file = NamedTempFile::new().expect("failed to create temp file");
    fs::write(file.path(), LAND_GEOJSON).expect("failed to write land GeoJSON");

    let contents = fs::read_to_string(file.path()).expect("failed to read temp file");
    let land_data: Value = serde_json::from_str(&contents).expect("failed to parse GeoJSON");

    let coords = &land_data["features"][0]["geometry"]["coordinates"][0];
    let ring = coords.as_array().expect("coordinates should be an array");

    // Polygon should close (first == last)
    assert_eq!(ring.len(), 5, "polygon ring should have 5 points (closed)");
    assert_eq!(
        ring[0], ring[4],
        "first and last coordinate should be equal"
    );
}

#[test]
fn handles_invalid_json() {
    let result: Result<Value, _> = serde_json::from_str("{ invalid json }");
    assert!(
        result.is_err(),
        "parsing invalid JSON should return an error"
    );
}

#[test]
fn handles_missing_file() {
    let result = fs::read_to_string("/nonexistent/path/to/file.json");
    assert!(
        result.is_err(),
        "reading a missing file should return an error"
    );
}
