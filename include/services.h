#pragma once

#include "common.h"
#include "database.h"

class AuthService {
private:
    Database& db;

public:
    AuthService(Database& database) : db(database) {}
    
    struct AuthResult {
        bool success;
        std::string access_token;
        std::string message;
    };
    
    AuthResult register_user(const std::string& email, const std::string& username, 
                           const std::string& password, const std::string& full_name);
    AuthResult authenticate_user(const std::string& email, const std::string& password);
    std::optional<User> get_current_user(const std::string& token);
};

class SpiritualService {
private:
    Database& db;

public:
    SpiritualService(Database& database) : db(database) {}
    
    struct LogResult {
        bool success;
        std::string message;
        json data;
    };
    
    LogResult log_activity(const UUID& user_id, const std::string& activity_type, 
                          int count, const std::optional<std::string>& notes);
    json get_user_statistics(const UUID& user_id);
    json get_today_statistics(const UUID& user_id);
};

class LocationService {
private:
    Database& db;

public:
    LocationService(Database& database) : db(database) {}
    
    json get_all_locations();
    json create_location(const std::string& name, const std::string& google_maps_url,
                        const std::string& description, const std::string& admin_username);
    
private:
    std::pair<double, double> extract_coordinates_from_url(const std::string& url);
};

class EventService {
private:
    Database& db;

public:
    EventService(Database& database) : db(database) {}
    
    json get_published_events();
    json create_bulk_events(const json& events_data, const UUID& admin_id);
};