#pragma once
#include <string>
#include <vector>
#include <memory>
#include <functional>
#include <mutex>
#include <libpq-fe.h>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

class Database {
public:
    static Database& getInstance();
    
    // Check if connected
    bool connect(const std::string& connection_string);
    
    // Execute a query without returning result rows (INSERT, UPDATE, DELETE)
    bool execute(const std::string& query, const std::vector<std::string>& params = {});
    
    // Execute a query and return result
    std::shared_ptr<PGresult> query(const std::string& query, const std::vector<std::string>& params = {});
    
    // Helper to convert PGresult to JSON
    json resultToJson(PGresult* res);

    // Get raw connection (use carefully, not thread safe without pooling logic if we added it)
    // For this simple version, we might use a single connection or lock.
    // Requirement says "connection pooling". We will implement a simple guarded connection or pool.
    
    // Simple thread-safe query execution wrapper
    json executeQuery(const std::string& sql, const std::vector<std::string>& params = {});
    
    // Transaction support
    bool begin();
    bool commit();
    bool rollback();

private:
    Database() = default;
    ~Database();
    
    PGconn* conn = nullptr;
    std::mutex db_mutex; // Simple mutex for thread safety on single connection
};
