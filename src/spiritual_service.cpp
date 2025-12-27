#include "services.h"
#include <chrono>
#include <iomanip>
#include <sstream>

std::string get_current_date() {
    auto now = std::chrono::system_clock::now();
    auto time_t = std::chrono::system_clock::to_time_t(now);
    std::stringstream ss;
    ss << std::put_time(std::gmtime(&time_t), "%Y-%m-%d");
    return ss.str();
}

SpiritualService::LogResult SpiritualService::log_activity(const UUID& user_id, const std::string& activity_type, 
                                                          int count, const std::optional<std::string>& notes) {
    std::string today = get_current_date();
    auto now = std::chrono::system_clock::now();
    
    // Get or create today's activity record
    auto existing_activity = db.get_activity_by_date(user_id, today);
    
    SpiritualActivity activity;
    if (existing_activity) {
        activity = *existing_activity;
    } else {
        activity.id = "activity_" + std::to_string(now.time_since_epoch().count());
        activity.user_id = user_id;
        activity.activity_date = today;
        activity.created_at = now;
    }
    
    // Update counts based on activity type
    if (activity_type == "japa") {
        activity.japa_count += count;
        activity.japa_last_updated = now;
    } else if (activity_type == "pranayama") {
        activity.pranayama_count += count;
        activity.pranayama_last_updated = now;
    } else if (activity_type == "darshan") {
        // Darshan is limited to 1 per day, but we track total across days
        if (!existing_activity || activity.darshan_count == 0) {
            activity.darshan_count = existing_activity ? existing_activity->darshan_count + 1 : 1;
        }
        activity.darshan_last_updated = now;
    }
    
    activity.updated_at = now;
    
    // Save the activity
    if (!db.upsert_spiritual_activity(activity)) {
        return {false, "Failed to log activity", json{}};
    }
    
    // Create history record
    SpiritualActivityHistory history;
    history.id = "history_" + std::to_string(now.time_since_epoch().count());
    history.user_id = user_id;
    history.activity_type = activity_type;
    history.count_added = (activity_type == "darshan") ? 1 : count;
    history.activity_date = today;
    history.notes = notes;
    history.logged_at = now;
    
    db.create_activity_history(history);
    
    json response = {
        {"message", "Activity logged successfully"},
        {"activity_type", activity_type},
        {"count_added", (activity_type == "darshan") ? 1 : count},
        {"total_count", activity_type == "japa" ? activity.japa_count : 
                       activity_type == "pranayama" ? activity.pranayama_count : 
                       activity.darshan_count},
        {"date", today}
    };
    
    return {true, "Success", response};
}

json SpiritualService::get_user_statistics(const UUID& user_id) {
    auto activities = db.get_user_activities(user_id);
    
    int total_japa = 0, total_pranayama = 0, total_darshan = 0;
    int active_days = 0;
    
    for (const auto& activity : activities) {
        total_japa += activity.japa_count;
        total_pranayama += activity.pranayama_count;
        total_darshan += activity.darshan_count;
        
        if (activity.japa_count > 0 || activity.pranayama_count > 0 || activity.darshan_count > 0) {
            active_days++;
        }
    }
    
    json stats = {
        {"total_japa", total_japa},
        {"total_pranayama", total_pranayama},
        {"total_darshan", total_darshan},
        {"active_days", active_days},
        {"daily_breakdown", json::array()}
    };
    
    for (const auto& activity : activities) {
        json day_stats = {
            {"date", activity.activity_date},
            {"japa_count", activity.japa_count},
            {"pranayama_count", activity.pranayama_count},
            {"darshan_count", activity.darshan_count}
        };
        stats["daily_breakdown"].push_back(day_stats);
    }
    
    return stats;
}

json SpiritualService::get_today_statistics(const UUID& user_id) {
    std::string today = get_current_date();
    auto activity = db.get_activity_by_date(user_id, today);
    
    if (activity) {
        return json{
            {"date", today},
            {"japa_count", activity->japa_count},
            {"pranayama_count", activity->pranayama_count},
            {"darshan_count", activity->darshan_count}
        };
    } else {
        return json{
            {"date", today},
            {"japa_count", 0},
            {"pranayama_count", 0},
            {"darshan_count", 0}
        };
    }
}