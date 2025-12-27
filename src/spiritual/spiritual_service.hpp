#pragma once
#include <string>
#include <optional>
#include <vector>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

struct LogResult {
    bool success;
    json data;
};

class SpiritualService {
public:
    static SpiritualService& getInstance();
    
    LogResult log_activity(const std::string& user_id, const std::string& type, int count, const std::optional<std::string>& notes = std::nullopt);
    
    json get_user_statistics(const std::string& user_id);
    json get_today_statistics(const std::string& user_id);

private:
    SpiritualService() = default;
};
