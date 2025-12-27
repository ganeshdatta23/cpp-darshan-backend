#include "database.h"
#include <iostream>
#include <sstream>
#include <random>
#include <iomanip>
#include <cstring>

Database::Database(const std::string& conn_str) : conn(nullptr), connection_string(conn_str) {}

Database::~Database() {
    if (conn) {
        PQfinish(conn);
    }
}

bool Database::init() {
    conn = PQconnectdb(connection_string.c_str());
    if (PQstatus(conn) != CONNECTION_OK) {
        std::cerr << "Connection to database failed: " << PQerrorMessage(conn) << std::endl;
        return false;
    }
    
    return create_tables();
}

bool Database::create_tables() {
    std::vector<std::string> create_statements = {
        // Users table
        R"(
        CREATE TABLE IF NOT EXISTS users (
            id UUID PRIMARY KEY DEFAULT gen_random_uuid(),
            email VARCHAR(255) UNIQUE NOT NULL,
            username VARCHAR(100) UNIQUE NOT NULL,
            password_hash VARCHAR(128) NOT NULL,
            full_name VARCHAR(255),
            is_admin BOOLEAN DEFAULT FALSE,
            is_active BOOLEAN DEFAULT TRUE,
            created_at TIMESTAMP WITH TIME ZONE DEFAULT NOW(),
            updated_at TIMESTAMP WITH TIME ZONE DEFAULT NOW(),
            last_login TIMESTAMP WITH TIME ZONE
        )
        )",
        
        // Spiritual activities table
        R"(
        CREATE TABLE IF NOT EXISTS spiritual_activity (
            id UUID PRIMARY KEY DEFAULT gen_random_uuid(),
            user_id UUID NOT NULL REFERENCES users(id) ON DELETE CASCADE,
            activity_date DATE NOT NULL,
            japa_count INTEGER DEFAULT 0 CHECK (japa_count >= 0),
            pranayama_count INTEGER DEFAULT 0 CHECK (pranayama_count >= 0),
            darshan_count INTEGER DEFAULT 0 CHECK (darshan_count >= 0),
            japa_last_updated TIMESTAMP WITH TIME ZONE,
            pranayama_last_updated TIMESTAMP WITH TIME ZONE,
            darshan_last_updated TIMESTAMP WITH TIME ZONE,
            created_at TIMESTAMP WITH TIME ZONE DEFAULT NOW(),
            updated_at TIMESTAMP WITH TIME ZONE DEFAULT NOW(),
            UNIQUE(user_id, activity_date)
        )
        )",
        
        // Spiritual activity history table
        R"(
        CREATE TABLE IF NOT EXISTS spiritual_activity_history (
            id UUID PRIMARY KEY DEFAULT gen_random_uuid(),
            user_id UUID NOT NULL REFERENCES users(id) ON DELETE CASCADE,
            activity_type VARCHAR(50) NOT NULL CHECK (activity_type IN ('japa', 'pranayama', 'darshan')),
            count_added INTEGER NOT NULL CHECK (count_added > 0),
            activity_date DATE NOT NULL,
            notes TEXT,
            location_id UUID REFERENCES saved_locations(id) ON DELETE SET NULL,
            logged_at TIMESTAMP WITH TIME ZONE DEFAULT NOW()
        )
        )",
        
        // Saved locations table
        R"(
        CREATE TABLE IF NOT EXISTS saved_locations (
            id UUID PRIMARY KEY DEFAULT gen_random_uuid(),
            user_id UUID REFERENCES users(id),
            name VARCHAR(255) NOT NULL,
            description TEXT,
            latitude NUMERIC(10, 8) NOT NULL,
            longitude NUMERIC(11, 8) NOT NULL,
            is_default BOOLEAN DEFAULT FALSE,
            is_global BOOLEAN DEFAULT FALSE,
            created_at TIMESTAMP WITH TIME ZONE DEFAULT NOW()
        )
        )",
        
        // Events table
        R"(
        CREATE TABLE IF NOT EXISTS events (
            id UUID PRIMARY KEY DEFAULT gen_random_uuid(),
            title VARCHAR(255) NOT NULL,
            description TEXT,
            event_date DATE NOT NULL,
            event_time TIME,
            location VARCHAR(255),
            image_url TEXT,
            is_published BOOLEAN DEFAULT TRUE,
            created_by UUID NOT NULL REFERENCES users(id),
            created_at TIMESTAMP WITH TIME ZONE DEFAULT NOW(),
            updated_at TIMESTAMP WITH TIME ZONE DEFAULT NOW()
        )
        )"
    };
    
    for (const auto& sql : create_statements) {
        PGresult* res = execute(sql);
        if (!res || PQresultStatus(res) != PGRES_COMMAND_OK) {
            if (res) PQclear(res);
            return false;
        }
        PQclear(res);
    }
    
    return true;
}

PGresult* Database::execute(const std::string& sql) {
    PGresult* res = PQexec(conn, sql.c_str());
    
    if (PQresultStatus(res) != PGRES_COMMAND_OK && PQresultStatus(res) != PGRES_TUPLES_OK) {
        std::cerr << "SQL error: " << PQerrorMessage(conn) << std::endl;
        PQclear(res);
        return nullptr;
    }
    
    return res;
}

std::string Database::generate_uuid() {
    PGresult* res = PQexec(conn, "SELECT gen_random_uuid()");
    if (PQresultStatus(res) == PGRES_TUPLES_OK && PQntuples(res) > 0) {
        std::string uuid = PQgetvalue(res, 0, 0);
        PQclear(res);
        return uuid;
    }
    PQclear(res);
    return "";
}

std::string Database::timestamp_to_string(const Timestamp& ts) {
    auto time_t = std::chrono::system_clock::to_time_t(ts);
    std::stringstream ss;
    ss << std::put_time(std::gmtime(&time_t), "%Y-%m-%d %H:%M:%S");
    return ss.str();
}

Timestamp Database::string_to_timestamp(const std::string& str) {
    std::tm tm = {};
    std::istringstream ss(str);
    ss >> std::get_time(&tm, "%Y-%m-%d %H:%M:%S");
    return std::chrono::system_clock::from_time_t(std::mktime(&tm));
}

bool Database::create_user(const User& user) {
    const char* sql = R"(
        INSERT INTO users (id, email, username, password_hash, full_name, is_admin, is_active)
        VALUES ($1, $2, $3, $4, $5, $6, $7)
    )";
    
    const char* params[7] = {
        user.id.c_str(),
        user.email.c_str(),
        user.username.c_str(),
        user.password_hash.c_str(),
        user.full_name.c_str(),
        user.is_admin ? "true" : "false",
        user.is_active ? "true" : "false"
    };
    
    PGresult* res = PQexecParams(conn, sql, 7, nullptr, params, nullptr, nullptr, 0);
    bool success = (PQresultStatus(res) == PGRES_COMMAND_OK);
    PQclear(res);
    
    return success;
}

std::optional<User> Database::get_user_by_email(const std::string& email) {
    const char* sql = "SELECT id, email, username, password_hash, full_name, is_admin, is_active, created_at, updated_at, last_login FROM users WHERE email = $1";
    
    const char* params[1] = { email.c_str() };
    PGresult* res = PQexecParams(conn, sql, 1, nullptr, params, nullptr, nullptr, 0);
    
    if (PQresultStatus(res) == PGRES_TUPLES_OK && PQntuples(res) > 0) {
        User user;
        user.id = PQgetvalue(res, 0, 0);
        user.email = PQgetvalue(res, 0, 1);
        user.username = PQgetvalue(res, 0, 2);
        user.password_hash = PQgetvalue(res, 0, 3);
        user.full_name = PQgetvalue(res, 0, 4) ? PQgetvalue(res, 0, 4) : "";
        user.is_admin = strcmp(PQgetvalue(res, 0, 5), "t") == 0;
        user.is_active = strcmp(PQgetvalue(res, 0, 6), "t") == 0;
        
        PQclear(res);
        return user;
    }
    
    PQclear(res);
    return std::nullopt;
}

std::optional<User> Database::get_user_by_id(const UUID& id) {
    const char* sql = "SELECT id, email, username, password_hash, full_name, is_admin, is_active, created_at, updated_at, last_login FROM users WHERE id = $1";
    
    const char* params[1] = { id.c_str() };
    PGresult* res = PQexecParams(conn, sql, 1, nullptr, params, nullptr, nullptr, 0);
    
    if (PQresultStatus(res) == PGRES_TUPLES_OK && PQntuples(res) > 0) {
        User user;
        user.id = PQgetvalue(res, 0, 0);
        user.email = PQgetvalue(res, 0, 1);
        user.username = PQgetvalue(res, 0, 2);
        user.password_hash = PQgetvalue(res, 0, 3);
        user.full_name = PQgetvalue(res, 0, 4) ? PQgetvalue(res, 0, 4) : "";
        user.is_admin = strcmp(PQgetvalue(res, 0, 5), "t") == 0;
        user.is_active = strcmp(PQgetvalue(res, 0, 6), "t") == 0;
        
        PQclear(res);
        return user;
    }
    
    PQclear(res);
    return std::nullopt;
}

bool Database::update_user_last_login(const UUID& id) {
    const char* sql = "UPDATE users SET last_login = NOW() WHERE id = $1";
    const char* params[1] = { id.c_str() };
    
    PGresult* res = PQexecParams(conn, sql, 1, nullptr, params, nullptr, nullptr, 0);
    bool success = (PQresultStatus(res) == PGRES_COMMAND_OK);
    PQclear(res);
    
    return success;
}

// Placeholder implementations for remaining methods
std::optional<SpiritualActivity> Database::get_activity_by_date(const UUID& user_id, const std::string& date) {
    return std::nullopt;
}

bool Database::upsert_spiritual_activity(const SpiritualActivity& activity) {
    return true;
}

bool Database::create_activity_history(const SpiritualActivityHistory& history) {
    return true;
}

std::vector<SpiritualActivity> Database::get_user_activities(const UUID& user_id) {
    return {};
}

std::vector<SavedLocation> Database::get_all_locations() {
    return {};
}

std::optional<SavedLocation> Database::get_latest_location() {
    return std::nullopt;
}

bool Database::create_location(const SavedLocation& location) {
    return true;
}

std::vector<Event> Database::get_published_events() {
    return {};
}

bool Database::create_event(const Event& event) {
    return true;
}