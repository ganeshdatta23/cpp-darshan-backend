#include "spiritual_service.hpp"
#include "../db/database.hpp"
#include <iostream>
#include <chrono>
#include <sstream>
#include <iomanip>

SpiritualService& SpiritualService::getInstance() {
    static SpiritualService instance;
    return instance;
}

std::string get_current_date() {
    auto now = std::chrono::system_clock::now();
    auto time_t = std::chrono::system_clock::to_time_t(now);
    std::stringstream ss;
    ss << std::put_time(std::localtime(&time_t), "%Y-%m-%d");
    return ss.str();
}

LogResult SpiritualService::log_activity(const std::string& user_id, const std::string& type, int count, const std::optional<std::string>& notes) {
    auto& db = Database::getInstance();
    std::string today = get_current_date();
    
    // First, insert history
    db.execute(
        "INSERT INTO spiritual_activity_history (user_id, activity_type, count_added, activity_date, notes) VALUES ($1, $2, $3, $4, $5)",
        {user_id, type, std::to_string(count), today, notes.value_or("")}
    );
    
    // Now upsert daily aggregate
    // Construct unique key logic based on table constraints (user_id, activity_date)
    
    std::string update_sql;
    std::vector<std::string> params;
    
    // We use dynamic SQL construction dependent on type
    // But since type is strictly checked, we can be safe.
    
    if (type == "darshan") {
        // Enforce 1 per day rule: If row exists, ensure darshan_count is 1. If not, insert 1.
        // Actually, "Multiple logs on same day only update timestamp, count stays 1."
        // So we can just set darshan_count = 1.
        
        // Upsert
        bool success = db.execute(
            R"(
            INSERT INTO spiritual_activity (user_id, activity_date, darshan_count, darshan_last_updated)
            VALUES ($1, $2, 1, NOW())
            ON CONFLICT (user_id, activity_date) 
            DO UPDATE SET 
                darshan_count = 1,
                darshan_last_updated = NOW(),
                updated_at = NOW()
            )",
            {user_id, today}
        );
         if (!success) return {false, {{"message", "Failed to log darshan"}}};
    } else if (type == "japa") {
        bool success = db.execute(
            R"(
            INSERT INTO spiritual_activity (user_id, activity_date, japa_count, japa_last_updated)
            VALUES ($1, $2, $3, NOW())
            ON CONFLICT (user_id, activity_date) 
            DO UPDATE SET 
                japa_count = spiritual_activity.japa_count + $3,
                japa_last_updated = NOW(),
                updated_at = NOW()
            )",
            {user_id, today, std::to_string(count)}
        );
        if (!success) return {false, {{"message", "Failed to log japa"}}};
    } else if (type == "pranayama") {
        bool success = db.execute(
            R"(
            INSERT INTO spiritual_activity (user_id, activity_date, pranayama_count, pranayama_last_updated)
            VALUES ($1, $2, $3, NOW())
            ON CONFLICT (user_id, activity_date) 
            DO UPDATE SET 
                pranayama_count = spiritual_activity.pranayama_count + $3,
                pranayama_last_updated = NOW(),
                updated_at = NOW()
            )",
            {user_id, today, std::to_string(count)}
        );
        if (!success) return {false, {{"message", "Failed to log pranayama"}}};
    } else {
        return {false, {{"message", "Invalid activity type"}}};
    }
    
    return {true, {{"message", "Activity logged successfully"}}};
}

json SpiritualService::get_user_statistics(const std::string& user_id) {
    auto& db = Database::getInstance();
    
    auto res = db.query(
        R"(
        SELECT 
            COALESCE(SUM(japa_count), 0) as total_japa,
            COALESCE(SUM(pranayama_count), 0) as total_pranayama,
            COALESCE(SUM(darshan_count), 0) as total_darshan
        FROM spiritual_activity
        WHERE user_id = $1
        )",
        {user_id}
    );
    
    if (res && PQntuples(res.get()) > 0) {
        return {
            {"total_japa", std::stoi(PQgetvalue(res.get(), 0, 0))},
            {"total_pranayama", std::stoi(PQgetvalue(res.get(), 0, 1))},
            {"total_darshan", std::stoi(PQgetvalue(res.get(), 0, 2))}
        };
    }
    
    return {
        {"total_japa", 0},
        {"total_pranayama", 0},
        {"total_darshan", 0}
    };
}

json SpiritualService::get_today_statistics(const std::string& user_id) {
    auto& db = Database::getInstance();
    std::string today = get_current_date();
    
    auto res = db.query(
        "SELECT japa_count, pranayama_count, darshan_count FROM spiritual_activity WHERE user_id = $1 AND activity_date = $2",
        {user_id, today}
    );
    
    if (res && PQntuples(res.get()) > 0) {
        return {
            {"japa_count", std::stoi(PQgetvalue(res.get(), 0, 0))},
            {"pranayama_count", std::stoi(PQgetvalue(res.get(), 0, 1))},
            {"darshan_count", std::stoi(PQgetvalue(res.get(), 0, 2))}
        };
    }
    
    return {
        {"japa_count", 0},
        {"pranayama_count", 0},
        {"darshan_count", 0}
    };
}
