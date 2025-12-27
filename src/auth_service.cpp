#include "services.h"
#include "utils/auth.h"
#include <chrono>

AuthService::AuthResult AuthService::register_user(const std::string& email, const std::string& username, 
                                                  const std::string& password, const std::string& full_name) {
    // Check if user already exists
    if (db.get_user_by_email(email)) {
        return {false, "", "User with this email already exists"};
    }
    
    // Create new user
    User user;
    user.id = "user_" + std::to_string(std::chrono::system_clock::now().time_since_epoch().count());
    user.email = email;
    user.username = username;
    user.password_hash = BCrypt::hash_password(password);
    user.full_name = full_name;
    user.is_admin = false;
    user.is_active = true;
    user.created_at = std::chrono::system_clock::now();
    user.updated_at = user.created_at;
    
    if (db.create_user(user)) {
        json user_json = user.to_public_json();
        return {true, "", user_json.dump()};
    } else {
        return {false, "", "Failed to create user"};
    }
}

AuthService::AuthResult AuthService::authenticate_user(const std::string& email, const std::string& password) {
    auto user = db.get_user_by_email(email);
    if (!user || !user->is_active) {
        return {false, "", "Invalid credentials"};
    }
    
    if (!BCrypt::verify_password(password, user->password_hash)) {
        return {false, "", "Invalid credentials"};
    }
    
    // Update last login
    db.update_user_last_login(user->id);
    
    // Generate JWT token
    std::string token = JWT::create_token(user->id, g_config.secret_key);
    
    return {true, token, "Login successful"};
}

std::optional<User> AuthService::get_current_user(const std::string& token) {
    auto user_id = JWT::verify_token(token, g_config.secret_key);
    if (!user_id) {
        return std::nullopt;
    }
    
    return db.get_user_by_id(*user_id);
}