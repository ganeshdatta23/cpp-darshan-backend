#include <crow.h>
#include <nlohmann/json.hpp>
#include <iostream>
#include <string>
#include <fstream>
#include <map>

using json = nlohmann::json;

// Simple environment variable loader
class EnvLoader {
private:
    std::map<std::string, std::string> env_vars;
    
public:
    void load() {
        std::ifstream file(".env");
        std::string line;
        while (std::getline(file, line)) {
            if (line.empty() || line[0] == '#') continue;
            
            size_t pos = line.find('=');
            if (pos != std::string::npos) {
                std::string key = line.substr(0, pos);
                std::string value = line.substr(pos + 1);
                env_vars[key] = value;
            }
        }
    }
    
    std::string get(const std::string& key, const std::string& default_value = "") {
        auto it = env_vars.find(key);
        return (it != env_vars.end()) ? it->second : default_value;
    }
};

int main() {
    // Load environment variables
    EnvLoader env;
    env.load();
    
    std::string db_url = env.get("POSTGRES_URL_NON_POOLING");
    std::string secret_key = env.get("SECRET_KEY", "default_secret");
    
    std::cout << "Starting Darshan Backend Server..." << std::endl;
    std::cout << "Database URL: " << (db_url.empty() ? "Not configured" : "Configured") << std::endl;
    
    crow::SimpleApp app;
    
    // Enable CORS
    app.get_middleware<crow::CORSHandler>().global()
        .headers("*")
        .methods("GET"_method, "POST"_method, "PUT"_method, "DELETE"_method, "OPTIONS"_method)
        .origin("*");
    
    // Health check endpoint
    CROW_ROUTE(app, "/health")
    ([]{
        json response = {{"status", "ok"}};
        return crow::response(200, response.dump());
    });
    
    // Auth endpoints
    CROW_ROUTE(app, "/sgvd/auth/register").methods("POST"_method)
    ([&](const crow::request& req){
        try {
            auto body = json::parse(req.body);
            
            // Basic validation
            if (!body.contains("email") || !body.contains("username") || 
                !body.contains("password") || !body.contains("full_name")) {
                json error = {{"detail", "Missing required fields"}};
                return crow::response(400, error.dump());
            }
            
            // TODO: Implement actual user registration with database
            json response = {{"message", "User registered successfully"}};
            return crow::response(200, response.dump());
            
        } catch (const std::exception& e) {
            json error = {{"detail", "Invalid request format"}};
            return crow::response(400, error.dump());
        }
    });
    
    CROW_ROUTE(app, "/sgvd/auth/login").methods("POST"_method)
    ([&](const crow::request& req){
        try {
            auto body = json::parse(req.body);
            
            if (!body.contains("email") || !body.contains("password")) {
                json error = {{"detail", "Missing email or password"}};
                return crow::response(400, error.dump());
            }
            
            // TODO: Implement actual authentication
            json response = {
                {"access_token", "dummy_token_" + std::to_string(time(nullptr))},
                {"token_type", "bearer"}
            };
            return crow::response(200, response.dump());
            
        } catch (const std::exception& e) {
            json error = {{"detail", "Invalid request format"}};
            return crow::response(400, error.dump());
        }
    });
    
    // Spiritual activity endpoints
    CROW_ROUTE(app, "/sgvd/spiritual/japa").methods("POST"_method)
    ([](const crow::request& req){
        try {
            auto body = json::parse(req.body);
            
            if (!body.contains("count")) {
                json error = {{"detail", "Missing count field"}};
                return crow::response(400, error.dump());
            }
            
            // TODO: Implement actual japa logging
            json response = {
                {"message", "Japa activity logged successfully"},
                {"count", body["count"]},
                {"total_count", body["count"]}
            };
            return crow::response(200, response.dump());
            
        } catch (const std::exception& e) {
            json error = {{"detail", "Invalid request format"}};
            return crow::response(400, error.dump());
        }
    });
    
    CROW_ROUTE(app, "/sgvd/spiritual/pranayama").methods("POST"_method)
    ([](const crow::request& req){
        try {
            auto body = json::parse(req.body);
            
            if (!body.contains("count")) {
                json error = {{"detail", "Missing count field"}};
                return crow::response(400, error.dump());
            }
            
            // TODO: Implement actual pranayama logging
            json response = {
                {"message", "Pranayama activity logged successfully"},
                {"count", body["count"]},
                {"total_count", body["count"]}
            };
            return crow::response(200, response.dump());
            
        } catch (const std::exception& e) {
            json error = {{"detail", "Invalid request format"}};
            return crow::response(400, error.dump());
        }
    });
    
    CROW_ROUTE(app, "/sgvd/spiritual/darshan").methods("POST"_method)
    ([](const crow::request& req){
        try {
            auto body = json::parse(req.body);
            
            // Darshan is limited to 1 per day
            json response = {
                {"message", "Darshan activity logged successfully"},
                {"count", 1},
                {"total_count", 1}
            };
            return crow::response(200, response.dump());
            
        } catch (const std::exception& e) {
            json error = {{"detail", "Invalid request format"}};
            return crow::response(400, error.dump());
        }
    });
    
    CROW_ROUTE(app, "/sgvd/spiritual/stats")
    ([]{
        // TODO: Implement actual stats from database
        json response = {
            {"total_japa_count", 0},
            {"total_pranayama_count", 0},
            {"total_darshan_count", 0}
        };
        return crow::response(200, response.dump());
    });
    
    CROW_ROUTE(app, "/sgvd/spiritual/stats/today")
    ([]{
        // TODO: Implement actual today's stats from database
        json response = {
            {"today_japa_count", 0},
            {"today_pranayama_count", 0},
            {"today_darshan_count", 0}
        };
        return crow::response(200, response.dump());
    });
    
    // Location endpoints
    CROW_ROUTE(app, "/sgvd/locations")
    ([]{
        // TODO: Implement actual location retrieval
        json response = json::array();
        return crow::response(200, response.dump());
    });
    
    // Event endpoints
    CROW_ROUTE(app, "/sgvd/events/")
    ([]{
        // TODO: Implement actual event retrieval
        json response = json::array();
        return crow::response(200, response.dump());
    });
    
    // Compass endpoint
    CROW_ROUTE(app, "/sgvd/compass/bearing").methods("POST"_method)
    ([](const crow::request& req){
        try {
            auto body = json::parse(req.body);
            
            // TODO: Implement actual bearing calculation
            json response = {
                {"bearing", 0.0},
                {"distance", 0.0}
            };
            return crow::response(200, response.dump());
            
        } catch (const std::exception& e) {
            json error = {{"detail", "Invalid request format"}};
            return crow::response(400, error.dump());
        }
    });
    
    std::cout << "Server starting on port 8000..." << std::endl;
    app.port(8000).multithreaded().run();
    
    return 0;
}