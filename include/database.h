#pragma once

#include "common.h"
#include "models/user.h"
#include "models/spiritual_activity.h"
#include "models/location.h"
#include "models/event.h"

class Database {
private:
    PGconn* conn;
    std::string connection_string;

public:
    Database(const std::string& conn_str);
    ~Database();
    
    bool init();
    PGresult* execute(const std::string& sql);
    
    // User operations
    bool create_user(const User& user);
    std::optional<User> get_user_by_email(const std::string& email);
    std::optional<User> get_user_by_id(const UUID& id);
    bool update_user_last_login(const UUID& id);
    
    // Spiritual activity operations
    std::optional<SpiritualActivity> get_activity_by_date(const UUID& user_id, const std::string& date);
    bool upsert_spiritual_activity(const SpiritualActivity& activity);
    bool create_activity_history(const SpiritualActivityHistory& history);
    std::vector<SpiritualActivity> get_user_activities(const UUID& user_id);
    
    // Location operations
    std::vector<SavedLocation> get_all_locations();
    std::optional<SavedLocation> get_latest_location();
    bool create_location(const SavedLocation& location);
    
    // Event operations
    std::vector<Event> get_published_events();
    bool create_event(const Event& event);
    
private:
    bool create_tables();
    std::string generate_uuid();
    std::string timestamp_to_string(const Timestamp& ts);
    Timestamp string_to_timestamp(const std::string& str);
};