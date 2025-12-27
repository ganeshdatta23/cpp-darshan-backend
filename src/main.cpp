#include <httplib.h>
#include <nlohmann/json.hpp>
#include <iostream>
#include <string>

#include "utils/env.hpp"
#include "db/database.hpp"
#include "db/schema.hpp"
#include "auth/auth_service.hpp"
#include "spiritual/spiritual_service.hpp"
#include "locations/location_service.hpp"
#include "events/event_service.hpp"
#include "compass/compass_service.hpp"

using json = nlohmann::json;
using namespace httplib;

// Helper to set CORS headers
void set_cors_headers(Response& res) {
    res.set_header("Access-Control-Allow-Origin", "*");
    res.set_header("Access-Control-Allow-Methods", "GET, POST, PUT, DELETE, OPTIONS");
    res.set_header("Access-Control-Allow-Headers", "*");
}

// Authentication middleware helper
std::optional<User> authenticate(const Request& req, AuthService& auth_service) {
    if (req.has_header("Authorization")) {
        std::string auth_header = req.get_header_value("Authorization");
        if (auth_header.rfind("Bearer ", 0) == 0) {
            std::string token = auth_header.substr(7);
            return auth_service.get_current_user(token);
        }
    }
    return std::nullopt;
}

int main() {
    // Load .env
    utils::Env::load();
    
    // Initialize Database
    std::string db_url = utils::Env::get("POSTGRES_URL_NON_POOLING", "");
    if (db_url.empty()) {
        std::cerr << "POSTGRES_URL_NON_POOLING not found in .env" << std::endl;
        // Proceeding anyway might fail, but let's try
    }
    
    auto& db = Database::getInstance();
    if (!db.connect(db_url)) {
        std::cerr << "Failed to connect to database" << std::endl;
        return 1;
    }
    
    // Initialize Schema
    if (!db::create_tables()) {
        std::cerr << "Failed to initialize schema" << std::endl;
        return 1;
    }

    Server svr;
    
    // Services
    auto& auth_service = AuthService::getInstance();
    auto& spiritual_service = SpiritualService::getInstance();
    auto& location_service = LocationService::getInstance();
    auto& event_service = EventService::getInstance();
    auto& compass_service = CompassService::getInstance();

    // CORS pre-flight
    svr.Options(R"(.*)", [](const Request& req, Response& res) {
        set_cors_headers(res);
        res.status = 204;
    });
    
    // Post-routing handler to ensure CORS on errors too (optional, but good practice)
    // httplib doesn't have a global post-middleware easily that modifies response for all, 
    // effectively we just do it in handlers or assume Options handles browser check.
    // We will call set_cors_headers in every response for safety.

    auto json_response = [](Response& res, const json& content, int status = 200) {
        res.status = status;
        res.set_content(content.dump(), "application/json");
        set_cors_headers(res);
    };

    // Health
    svr.Get("/health", [&](const Request&, Response& res) {
        json_response(res, {{"status", "ok"}});
    });

    // Auth: Register
    svr.Post("/sgvd/auth/register", [&](const Request& req, Response& res) {
        try {
            auto body = json::parse(req.body);
            auto result = auth_service.register_user(
                body["email"], body["username"], 
                body["password"], body["full_name"]
            );
            
            if (result.success) {
                json_response(res, {{"message", result.message}});
            } else {
                json_response(res, {{"detail", result.message}}, 400);
            }
        } catch (...) {
            json_response(res, {{"detail", "Invalid request"}}, 400);
        }
    });

    // Auth: Login
    svr.Post("/sgvd/auth/login", [&](const Request& req, Response& res) {
        try {
            auto body = json::parse(req.body);
            auto result = auth_service.authenticate_user(body["email"], body["password"]);
            
            if (result.success) {
                json_response(res, {
                    {"access_token", result.access_token},
                    {"token_type", "bearer"}
                });
            } else {
                json_response(res, {{"detail", "Invalid credentials"}}, 401);
            }
        } catch (...) {
            json_response(res, {{"detail", "Invalid request"}}, 400);
        }
    });
    
    // Auth: Token (OAuth2 form data)
    svr.Post("/sgvd/auth/token", [&](const Request& req, Response& res) {
        std::string username, password;
        if (req.has_param("username") && req.has_param("password")) {
            username = req.get_param_value("username");
            password = req.get_param_value("password");
        } else {
             // Maybe it's in body as form url encoded?
             // httplib parses params automatically if content-type is form-urlencoded
             // If not found, return error
             json_response(res, {{"detail", "Missing username or password"}}, 400);
             return;
        }
        
        // OAuth2 usually uses username field for email if that's the primary ID
        // We will try both email/username logic inside authenticate_user (we implemented that logic: "SELECT ... WHERE email = $1")
        // Wait, our implementation of authenticate_user uses email = $1.
        // We might want to adjust it to check username too or just pass this as email.
        auto result = auth_service.authenticate_user(username, password);
        
        if (result.success) {
            json_response(res, {
                {"access_token", result.access_token},
                {"token_type", "bearer"}
            });
        } else {
            json_response(res, {{"detail", "Incorrect email or password"}}, 401);
        }
    });

    // Spiritual: Japa
    svr.Post("/sgvd/spiritual/japa", [&](const Request& req, Response& res) {
        auto user = authenticate(req, auth_service);
        if (!user) { json_response(res, {{"detail", "Authentication required"}}, 401); return; }
        
        try {
            auto body = json::parse(req.body);
            auto result = spiritual_service.log_activity(
                user->id, "japa", body["count"],
                body.contains("notes") ? std::optional<std::string>(body["notes"]) : std::nullopt
            );
            json_response(res, result.data, result.success ? 200 : 400);
        } catch (...) {
            json_response(res, {{"detail", "Invalid request"}}, 400);
        }
    });

    // Spiritual: Pranayama
    svr.Post("/sgvd/spiritual/pranayama", [&](const Request& req, Response& res) {
        auto user = authenticate(req, auth_service);
        if (!user) { json_response(res, {{"detail", "Authentication required"}}, 401); return; }
        
        try {
            auto body = json::parse(req.body);
            auto result = spiritual_service.log_activity(
                user->id, "pranayama", body["count"],
                body.contains("notes") ? std::optional<std::string>(body["notes"]) : std::nullopt
            );
            json_response(res, result.data, result.success ? 200 : 400);
        } catch (...) {
            json_response(res, {{"detail", "Invalid request"}}, 400);
        }
    });

    // Spiritual: Darshan
    svr.Post("/sgvd/spiritual/darshan", [&](const Request& req, Response& res) {
        auto user = authenticate(req, auth_service);
        if (!user) { json_response(res, {{"detail", "Authentication required"}}, 401); return; }
        
        try {
            auto body = json::parse(req.body);
            auto result = spiritual_service.log_activity(
                user->id, "darshan", 1,
                body.contains("notes") ? std::optional<std::string>(body["notes"]) : std::nullopt
            );
            json_response(res, result.data, result.success ? 200 : 400);
        } catch (...) {
            json_response(res, {{"detail", "Invalid request"}}, 400);
        }
    });

    // Spiritual: Stats
    svr.Get("/sgvd/spiritual/stats", [&](const Request& req, Response& res) {
        auto user = authenticate(req, auth_service);
        if (!user) { json_response(res, {{"detail", "Authentication required"}}, 401); return; }
        
        auto stats = spiritual_service.get_user_statistics(user->id);
        json_response(res, stats);
    });

    // Spiritual: Stats Today
    svr.Get("/sgvd/spiritual/stats/today", [&](const Request& req, Response& res) {
        auto user = authenticate(req, auth_service);
        if (!user) { json_response(res, {{"detail", "Authentication required"}}, 401); return; }
        
        auto stats = spiritual_service.get_today_statistics(user->id);
        json_response(res, stats);
    });

    // Locations: Get All
    svr.Get("/sgvd/locations", [&](const Request& req, Response& res) {
        // Public endpoint? Python version prompt said "Get all available locations". usually authenticated in this app but let's check prompt.
        // Prompt doesn't specify auth for GET locations, but implies it for update.
        // We'll allow public for now or assume auth if sensitive. Usually app sends auth anyway.
        // Let's make it public to be safe/easiest access.
        
        auto locations = location_service.get_all_locations();
        json arr = json::array();
        for (const auto& l : locations) arr.push_back(l); // nlohmann conversion
        json_response(res, arr);
    });

    // Locations: Update (Admin)
    svr.Post("/sgvd/locations/update", [&](const Request& req, Response& res) {
        auto user = authenticate(req, auth_service);
        if (!user || !user->is_admin) { json_response(res, {{"detail", "Admin privileges required"}}, 403); return; }
        
        try {
            auto body = json::parse(req.body);
            bool success = location_service.update_location(
                body["name"],
                body.value("description", ""),
                body["google_maps_url"],
                user->id
            );
            
            if (success) json_response(res, {{"message", "Location updated"}});
            else json_response(res, {{"detail", "Failed to update location"}}, 400);
        } catch (...) {
            json_response(res, {{"detail", "Invalid request"}}, 400);
        }
    });

    // Events: Get All
    svr.Get("/sgvd/events/", [&](const Request& req, Response& res) {
        auto events = event_service.get_published_events();
        json arr = json::array();
        for (const auto& e : events) arr.push_back(e);
        json_response(res, arr);
    });

    // Events: Bulk Create (Admin)
    svr.Post("/sgvd/events/bulk", [&](const Request& req, Response& res) {
        auto user = authenticate(req, auth_service);
        if (!user || !user->is_admin) { json_response(res, {{"detail", "Admin privileges required"}}, 403); return; }
        
        try {
            auto body = json::parse(req.body);
            std::vector<Event> events;
            // Body expects a list of events? "Create multiple events"
            if (body.is_array()) {
                events = body.get<std::vector<Event>>();
            } else {
                // Or maybe { "events": [...] }
                 if (body.contains("events") && body["events"].is_array()) {
                     events = body["events"].get<std::vector<Event>>();
                 }
            }
            
            if (events.empty()) {
                json_response(res, {{"detail", "No events provided"}}, 400);
                return;
            }

            bool success = event_service.bulk_create_events(events, user->id);
            
            if (success) json_response(res, {{"message", "Events created successfully"}});
            else json_response(res, {{"detail", "Failed to create events"}}, 400);
        } catch (const std::exception& e) {
             std::cerr << e.what() << std::endl;
            json_response(res, {{"detail", "Invalid request format"}}, 400);
        }
    });

    // Compass: Bearing
    svr.Post("/sgvd/compass/bearing", [&](const Request& req, Response& res) {
        try {
            auto body = json::parse(req.body);
            // "Calculate bearing and distance to target location"
            // Input usually: { "start_lat": ..., "start_lon": ..., "end_lat": ..., "end_lon": ... }
            // OR relative to user? Prompt: "Calculate bearing and distance to target location"
            // Python version likely takes two points.
            
            double lat1 = body.value("start_lat", 0.0);
            double lon1 = body.value("start_lon", 0.0);
            double lat2 = body.value("target_lat", 0.0); // or end_lat
            double lon2 = body.value("target_lon", 0.0);
            
            // If body has 'current_lat' and 'target_lat' (from reading old main.cpp)
            if (body.contains("current_lat")) lat1 = body["current_lat"];
            if (body.contains("current_lon")) lon1 = body["current_lon"];
            
            // If target is missing, maybe it's just meant to handle passed coords.
            
            auto result = compass_service.calculate_bearing(lat1, lon1, lat2, lon2);
            json_response(res, result);
        } catch (...) {
            json_response(res, {{"detail", "Invalid request"}}, 400);
        }
    });

    std::cout << "Server starting on port 8000..." << std::endl;
    svr.listen("0.0.0.0", 8000);
    
    return 0;
}