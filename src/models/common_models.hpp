#pragma once
#include <string>
#include <optional>
#include <nlohmann/json.hpp>

struct SavedLocation {
    std::string id;
    std::string user_id;
    std::string name;
    std::string description;
    double latitude;
    double longitude;
    bool is_default = false;
    bool is_global = false;
    std::string created_at;
};

NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(SavedLocation, id, user_id, name, description, latitude, longitude, is_default, is_global, created_at)

struct Event {
    std::string id;
    std::string title;
    std::string description;
    std::string event_date;
    std::string event_time;
    std::string location;
    std::string image_url;
    bool is_published = true;
    std::string created_by;
    std::string created_at;
    std::string updated_at;
};

NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(Event, id, title, description, event_date, event_time, location, image_url, is_published, created_by, created_at, updated_at)
