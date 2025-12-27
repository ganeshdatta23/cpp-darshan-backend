#pragma once

#include <string>
#include <vector>
#include <memory>
#include <optional>
#include <chrono>
#include <map>
#include <libpq-fe.h>

// Third party includes (would be downloaded/installed)
#include "crow.h"
#include "nlohmann/json.hpp"

using json = nlohmann::json;

// Forward declarations
class Database;
class AuthService;
class SpiritualService;
class LocationService;
class EventService;
class ConfigService;

// Common types
using UUID = std::string;
using Timestamp = std::chrono::system_clock::time_point;

// Configuration
struct Config {
    std::string postgres_url = "postgres://postgres.mmpwffzdcszpvnbelcdd:mGuZ6PrZ7pbks1wY@aws-1-us-east-1.pooler.supabase.com:5432/postgres?sslmode=require";
    std::string secret_key = "7f3b2a1c9d8e4f5a6b0c1d2e3f4a5b6c7d8e9f0a1b2c3d4e5f6a7b8c9d0e1f2";
    std::string admin_email = "admin@example.com";
    std::string admin_password = "ChangeMe123!";
    int access_token_expire_minutes = 1440;
    bool debug = false;
    std::string environment = "production";
};

extern Config g_config;