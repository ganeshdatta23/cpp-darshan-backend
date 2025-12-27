#include "utils/auth.h"
#include <algorithm>
#include <random>
#include <sstream>
#include <iomanip>

std::string BCrypt::hash_password(const std::string& password) {
    std::hash<std::string> hasher;
    size_t hash = hasher(password + "salt");
    
    std::stringstream ss;
    ss << "$2b$12$" << std::hex << hash;
    return ss.str();
}

bool BCrypt::verify_password(const std::string& password, const std::string& hash) {
    std::string computed_hash = hash_password(password);
    return computed_hash == hash;
}