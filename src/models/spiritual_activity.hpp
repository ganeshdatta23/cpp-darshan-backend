#pragma once
#include <string>
#include <optional>
#include <nlohmann/json.hpp>

struct SpiritualActivity {
    std::string id;
    std::string user_id;
    std::string activity_date;
    int japa_count = 0;
    int pranayama_count = 0;
    int darshan_count = 0;
    std::string japa_last_updated;
    std::string pranayama_last_updated;
    std::string darshan_last_updated;
    std::string created_at;
    std::string updated_at;
};

NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(SpiritualActivity, id, user_id, activity_date, japa_count, pranayama_count, darshan_count, japa_last_updated, pranayama_last_updated, darshan_last_updated, created_at, updated_at)

struct SpiritualActivityHistory {
    std::string id;
    std::string user_id;
    std::string activity_type; // 'japa', 'pranayama', 'darshan'
    int count_added;
    std::string activity_date;
    std::optional<std::string> notes;
    std::optional<std::string> location_id;
    std::string logged_at;
};

// Custom serializer for optional fields
inline void to_json(nlohmann::json& j, const SpiritualActivityHistory& h) {
    j = nlohmann::json{
        {"id", h.id},
        {"user_id", h.user_id},
        {"activity_type", h.activity_type},
        {"count_added", h.count_added},
        {"activity_date", h.activity_date},
        {"logged_at", h.logged_at}
    };
    if (h.notes) j["notes"] = *h.notes;
    if (h.location_id) j["location_id"] = *h.location_id;
}

inline void from_json(const nlohmann::json& j, SpiritualActivityHistory& h) {
    j.at("id").get_to(h.id);
    j.at("user_id").get_to(h.user_id);
    j.at("activity_type").get_to(h.activity_type);
    j.at("count_added").get_to(h.count_added);
    j.at("activity_date").get_to(h.activity_date);
    j.at("logged_at").get_to(h.logged_at);
    if(j.contains("notes")) h.notes = j["notes"];
    if(j.contains("location_id")) h.location_id = j["location_id"];
}
