#pragma once

#include "../common.h"

class JWT {
public:
    static std::string create_token(const UUID& user_id, const std::string& secret);
    static std::optional<UUID> verify_token(const std::string& token, const std::string& secret);
};

class BCrypt {
public:
    static std::string hash_password(const std::string& password);
    static bool verify_password(const std::string& password, const std::string& hash);
};