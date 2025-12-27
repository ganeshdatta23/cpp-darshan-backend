#include "models/spiritual_activity.h"

json SpiritualActivity::to_json() const {
    json j = {
        {"id", id},
        {"user_id", user_id},
        {"activity_date", activity_date},
        {"japa_count", japa_count},
        {"pranayama_count", pranayama_count},
        {"darshan_count", darshan_count}
    };
    
    return j;
}

SpiritualActivity SpiritualActivity::from_json(const json& j) {
    SpiritualActivity activity;
    activity.id = j["id"];
    activity.user_id = j["user_id"];
    activity.activity_date = j["activity_date"];
    activity.japa_count = j["japa_count"];
    activity.pranayama_count = j["pranayama_count"];
    activity.darshan_count = j["darshan_count"];
    
    return activity;
}

json SpiritualActivityHistory::to_json() const {
    json j = {
        {"id", id},
        {"user_id", user_id},
        {"activity_type", activity_type},
        {"count_added", count_added},
        {"activity_date", activity_date}
    };
    
    if (notes) j["notes"] = *notes;
    if (location_id) j["location_id"] = *location_id;
    
    return j;
}

SpiritualActivityHistory SpiritualActivityHistory::from_json(const json& j) {
    SpiritualActivityHistory history;
    history.id = j["id"];
    history.user_id = j["user_id"];
    history.activity_type = j["activity_type"];
    history.count_added = j["count_added"];
    history.activity_date = j["activity_date"];
    
    if (j.contains("notes")) history.notes = j["notes"];
    if (j.contains("location_id")) history.location_id = j["location_id"];
    
    return history;
}