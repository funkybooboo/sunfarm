#include <gtest/gtest.h>
#include <nlohmann/json.hpp>

#include <fstream>
#include <string>

using json = nlohmann::json;

// Test fixture for JSON parsing tests
class JsonParsingTest : public ::testing::Test {
  protected:
    void SetUp() override {
        // Create temporary test files
        createTestLandFile();
        createTestPanelFile();
    }

    void TearDown() override {
        // Clean up test files
        std::remove("test_land.geojson");
        std::remove("test_panels.json");
    }

    void createTestLandFile() {
        std::ofstream file("test_land.geojson");
        file << R"({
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
        })";
        file.close();
    }

    void createTestPanelFile() {
        std::ofstream file("test_panels.json");
        file << R"({
            "type": "standard",
            "efficiency": 0.18,
            "cost_per_panel": 250,
            "width_m": 1.0,
            "height_m": 2.0,
            "tilt_angle_deg": 30,
            "azimuth_deg": 180
        })";
        file.close();
    }
};

TEST_F(JsonParsingTest, CanParseLandGeoJSON) {
    std::ifstream file("test_land.geojson");
    ASSERT_TRUE(file.is_open()) << "Failed to open test land file";

    json land_data;
    file >> land_data;

    EXPECT_EQ(land_data["type"], "FeatureCollection");
    EXPECT_TRUE(land_data.contains("features"));
    EXPECT_EQ(land_data["features"].size(), 1);

    auto feature = land_data["features"][0];
    EXPECT_EQ(feature["type"], "Feature");
    EXPECT_EQ(feature["geometry"]["type"], "Polygon");
    EXPECT_EQ(feature["properties"]["name"], "Test Site");
}

TEST_F(JsonParsingTest, CanParsePanelJSON) {
    std::ifstream file("test_panels.json");
    ASSERT_TRUE(file.is_open()) << "Failed to open test panel file";

    json panel_data;
    file >> panel_data;

    EXPECT_EQ(panel_data["type"], "standard");
    EXPECT_DOUBLE_EQ(panel_data["efficiency"].get<double>(), 0.18);
    EXPECT_DOUBLE_EQ(panel_data["cost_per_panel"].get<double>(), 250.0);
    EXPECT_DOUBLE_EQ(panel_data["width_m"].get<double>(), 1.0);
    EXPECT_DOUBLE_EQ(panel_data["height_m"].get<double>(), 2.0);
    EXPECT_DOUBLE_EQ(panel_data["tilt_angle_deg"].get<double>(), 30.0);
    EXPECT_DOUBLE_EQ(panel_data["azimuth_deg"].get<double>(), 180.0);
}

TEST_F(JsonParsingTest, ValidatesPolygonCoordinates) {
    std::ifstream file("test_land.geojson");
    json land_data;
    file >> land_data;

    auto coordinates = land_data["features"][0]["geometry"]["coordinates"][0];
    EXPECT_EQ(coordinates.size(), 5);  // Polygon should close (first == last)

    // Verify first and last coordinates are the same (closed polygon)
    EXPECT_EQ(coordinates[0], coordinates[4]);
}

TEST(JsonParsingTest, HandlesInvalidJSON) {
    std::ofstream file("invalid.json");
    file << "{ invalid json }";
    file.close();

    std::ifstream input("invalid.json");
    json data;

    EXPECT_THROW({ input >> data; }, json::parse_error);

    std::remove("invalid.json");
}

TEST(JsonParsingTest, HandlesMissingFile) {
    std::ifstream file("nonexistent.json");
    EXPECT_FALSE(file.is_open());
}
