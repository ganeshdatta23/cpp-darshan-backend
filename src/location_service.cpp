#include "services.h"
#include <regex>

json LocationService::get_all_locations() {
    auto locations = db.get_all_locations();
    json results = json::array();
    
    for (const auto& location : locations) {
        results.push_back(location.to_json());
    }
    
    return json{{"results", results}};
}

json LocationService::create_location(const std::string& name, const std::string& google_maps_url,
                                     const std::string& description, const std::string& admin_username) {
    auto coords = extract_coordinates_from_url(google_maps_url);
    
    SavedLocation location;
    location.id = "loc_" + std::to_string(std::chrono::system_clock::now().time_since_epoch().count());
    location.name = name;
    location.description = description;
    location.latitude = coords.first;
    location.longitude = coords.second;
    location.is_global = true;
    location.created_at = std::chrono::system_clock::now();
    
    if (db.create_location(location)) {
        return json{
            {"success", true},
            {"message", "Location created successfully"},
            {"location", location.to_json()}
        };
    } else {
        return json{
            {"success", false},
            {"message", "Failed to create location"}
        };
    }
}

std::pair<double, double> LocationService::extract_coordinates_from_url(const std::string& url) {
    // Simple regex to extract coordinates from Google Maps URL
    std::regex coord_regex(R"([-+]?[0-9]*\.?[0-9]+,[-+]?[0-9]*\.?[0-9]+)");
    std::smatch match;
    
    if (std::regex_search(url, match, coord_regex)) {
        std::string coords_str = match.str();
        size_t comma_pos = coords_str.find(',');
        if (comma_pos != std::string::npos) {
            double lat = std::stod(coords_str.substr(0, comma_pos));
            double lon = std::stod(coords_str.substr(comma_pos + 1));
            return {lat, lon};
        }
    }
    
    // Default coordinates if extraction fails
    return {0.0, 0.0};
}

json EventService::get_published_events() {
    auto events = db.get_published_events();
    json results = json::array();
    
    for (const auto& event : events) {
        results.push_back(event.to_json());
    }
    
    return results;
}

json EventService::create_bulk_events(const json& events_data, const UUID& admin_id) {
    json results = json::array();
    
    for (const auto& event_json : events_data) {
        Event event = Event::from_json(event_json);
        event.id = "event_" + std::to_string(std::chrono::system_clock::now().time_since_epoch().count());
        event.created_by = admin_id;
        event.created_at = std::chrono::system_clock::now();
        event.updated_at = event.created_at;
        
        if (db.create_event(event)) {
            results.push_back(event.to_json());
        }
    }
    
    return results;
}