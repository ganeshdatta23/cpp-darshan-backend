#pragma once
#include "../db/database.hpp"
#include <vector>
#include <string>
#include <iostream>

namespace db {

inline bool create_tables() {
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
        );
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
        );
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
        );
        )",
        
        // Spiritual activity history table (References saved_locations)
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
        );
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
        );
        )"
    };
    
    auto& db = Database::getInstance();
    
    for (const auto& sql : create_statements) {
        if (!db.execute(sql)) {
            std::cerr << "Failed to execute schema creation SQL." << std::endl;
            return false;
        }
    }
    
    return true;
}

}
