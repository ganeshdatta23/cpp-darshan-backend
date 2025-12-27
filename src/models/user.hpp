#pragma once
#include <string>
#include <nlohmann/json.hpp>
#include <optional>

struct User {
    std::string id;
    std::string email;
    std::string username;
    std::string password_hash;
    std::string full_name;
    bool is_admin = false;
    bool is_active = true;
    std::string created_at;
    std::string updated_at;
    std::string last_login;
};

// JSON serialization
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(User, id, email, username, full_name, is_admin, is_active, created_at, updated_at, last_login)
