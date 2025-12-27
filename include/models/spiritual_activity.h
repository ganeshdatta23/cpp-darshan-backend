#pragma once

#include "../common.h"

struct SpiritualActivity {
    UUID id;
    UUID user_id;
    std::string activity_date; // YYYY-MM-DD format
    int japa_count = 0;
    int pranayama_count = 0;
    int darshan_count = 0;
    std::optional<Timestamp> japa_last_updated;
    std::optional<Timestamp> pranayama_last_updated;
    std::optional<Timestamp> darshan_last_updated;
    Timestamp created_at;
    Timestamp updated_at;

    json to_json() const;
    static SpiritualActivity from_json(const json& j);
};

struct SpiritualActivityHistory {
    UUID id;
    UUID user_id;
    std::string activity_type; // "japa", "pranayama", "darshan"
    int count_added;
    std::string activity_date;
    std::optional<std::string> notes;
    std::optional<UUID> location_id;
    Timestamp logged_at;

    json to_json() const;
    static SpiritualActivityHistory from_json(const json& j);
};