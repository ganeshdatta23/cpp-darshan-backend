#include "location_service.hpp"
#include "../db/database.hpp"
#include <regex>
#include <iostream>

LocationService& LocationService::getInstance() {
    static LocationService instance;
    return instance;
}

std::vector<SavedLocation> LocationService::get_all_locations() {
    auto& db = Database::getInstance();
    auto res = db.query("SELECT id, name, description, latitude, longitude, is_default, is_global, created_at FROM saved_locations ORDER BY name ASC");
    
    std::vector<SavedLocation> locations;
    if (!res) return locations;
    
    int nrows = PQntuples(res.get());
    for (int i = 0; i < nrows; i++) {
        SavedLocation loc;
        loc.id = PQgetvalue(res.get(), i, 0);
        loc.name = PQgetvalue(res.get(), i, 1);
        loc.description = PQgetvalue(res.get(), i, 2) ? PQgetvalue(res.get(), i, 2) : "";
        loc.latitude = std::stod(PQgetvalue(res.get(), i, 3));
        loc.longitude = std::stod(PQgetvalue(res.get(), i, 4));
        loc.is_default = (std::string(PQgetvalue(res.get(), i, 5)) == "t");
        loc.is_global = (std::string(PQgetvalue(res.get(), i, 6)) == "t");
        loc.created_at = PQgetvalue(res.get(), i, 7); // Use raw string for now
        locations.push_back(loc);
    }
    return locations;
}

std::pair<double, double> LocationService::parse_google_maps_url(const std::string& url) {
    // Regex to find @lat,lng
    // Example: https://www.google.com/maps/place/Target/@37.7749295,-122.4194155,17z/...
    std::regex coords_regex(R"(@(-?\d+\.\d+),(-?\d+\.\d+))");
    std::smatch match;
    
    if (std::regex_search(url, match, coords_regex)) {
        if (match.size() >= 3) {
            try {
                return {std::stod(match[1]), std::stod(match[2])};
            } catch (...) {}
        }
    }
    return {0.0, 0.0};
}

bool LocationService::update_location(const std::string& name, const std::string& description, const std::string& google_maps_url, const std::string& user_id) {
    auto [lat, lon] = parse_google_maps_url(google_maps_url);
    if (lat == 0.0 && lon == 0.0) {
        // Fallback or error?
        // Let's assume valid URL is required.
        // Or maybe the URL contains just coords?
        // Let's log warning and return false?
        std::cerr << "Could not parse coordinates from URL: " << google_maps_url << std::endl;
        return false;
    }
    
    auto& db = Database::getInstance();
    
    // Check if location exists by name (Update) or Create
    // Prompt says "Create/update location".
    auto res = db.query("SELECT id FROM saved_locations WHERE name = $1", {name});
    if (res && PQntuples(res.get()) > 0) {
        // Update
         return db.execute(
            "UPDATE saved_locations SET description = $2, latitude = $3, longitude = $4 WHERE name = $1",
            {name, description, std::to_string(lat), std::to_string(lon)}
        );
    } else {
        // Create
        return db.execute(
            "INSERT INTO saved_locations (user_id, name, description, latitude, longitude, is_global) VALUES ($1, $2, $3, $4, $5, TRUE)",
            {user_id, name, description, std::to_string(lat), std::to_string(lon)}
        );
    }
}
