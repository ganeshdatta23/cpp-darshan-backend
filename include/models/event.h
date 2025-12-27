#pragma once

#include "../common.h"

struct Event {
    UUID id;
    std::string title;
    std::optional<std::string> description;
    std::string event_date; // YYYY-MM-DD format
    std::optional<std::string> event_time; // HH:MM format
    std::optional<std::string> location;
    std::optional<std::string> image_url;
    bool is_published = true;
    UUID created_by;
    Timestamp created_at;
    Timestamp updated_at;

    json to_json() const;
    static Event from_json(const json& j);
};