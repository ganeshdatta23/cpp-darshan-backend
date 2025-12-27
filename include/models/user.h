#pragma once

#include "../common.h"

struct User {
    UUID id;
    std::string email;
    std::string username;
    std::string password_hash;
    std::string full_name;
    bool is_admin = false;
    bool is_active = true;
    Timestamp created_at;
    Timestamp updated_at;
    std::optional<Timestamp> last_login;

    json to_json() const;
    static User from_json(const json& j);
    json to_public_json() const; // Without password_hash
};