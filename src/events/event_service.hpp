#pragma once
#include <string>
#include <vector>
#include <nlohmann/json.hpp>
#include "../models/common_models.hpp"

using json = nlohmann::json;

class EventService {
public:
    static EventService& getInstance();
    
    std::vector<Event> get_published_events();
    bool bulk_create_events(const std::vector<Event>& events, const std::string& user_id);
    
private:
    EventService() = default;
};
