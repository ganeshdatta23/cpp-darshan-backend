#pragma once
#include <string>
#include <vector>
#include <nlohmann/json.hpp>
#include "../models/common_models.hpp"

using json = nlohmann::json;

class LocationService {
public:
    static LocationService& getInstance();
    
    std::vector<SavedLocation> get_all_locations();
    bool update_location(const std::string& name, const std::string& description, const std::string& google_maps_url, const std::string& user_id);
    
private:
    LocationService() = default;
    
    // Helper to extract coords from URL
    std::pair<double, double> parse_google_maps_url(const std::string& url);
};
