#pragma once

#include "../common.h"

struct SavedLocation {
    UUID id;
    std::optional<UUID> user_id;
    std::string name;
    std::optional<std::string> description;
    double latitude;
    double longitude;
    bool is_default = false;
    bool is_global = false;
    Timestamp created_at;

    json to_json() const;
    static SavedLocation from_json(const json& j);
};