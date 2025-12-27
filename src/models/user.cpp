#include "models/user.h"

json User::to_json() const {
    json j = {
        {"id", id},
        {"email", email},
        {"username", username},
        {"password_hash", password_hash},
        {"full_name", full_name},
        {"is_admin", is_admin},
        {"is_active", is_active}
    };
    
    // Add timestamps and optional fields
    return j;
}

json User::to_public_json() const {
    json j = {
        {"id", id},
        {"email", email},
        {"username", username},
        {"full_name", full_name},
        {"is_admin", is_admin},
        {"is_active", is_active}
    };
    
    return j;
}

User User::from_json(const json& j) {
    User user;
    user.id = j["id"];
    user.email = j["email"];
    user.username = j["username"];
    user.password_hash = j["password_hash"];
    user.full_name = j["full_name"];
    user.is_admin = j["is_admin"];
    user.is_active = j["is_active"];
    
    return user;
}