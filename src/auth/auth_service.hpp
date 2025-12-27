#pragma once
#include <string>
#include <optional>
#include <vector>
#include <nlohmann/json.hpp>
#include "../models/user.hpp"

using json = nlohmann::json;

struct AuthResult {
    bool success;
    std::string message;
    std::string access_token;
};

class AuthService {
public:
    static AuthService& getInstance();
    
    // Core auth methods
    AuthResult register_user(const std::string& email, const std::string& username, const std::string& password, const std::string& full_name);
    AuthResult authenticate_user(const std::string& email, const std::string& password);
    std::optional<User> get_current_user(const std::string& token);
    
    // Password helpers
    static std::string hash_password(const std::string& password);
    static bool verify_password(const std::string& password, const std::string& hash);
    
    // JWT helpers
    static std::string create_token(const User& user);
    static std::optional<std::string> verify_token(const std::string& token);

private:
    AuthService() = default;
};
