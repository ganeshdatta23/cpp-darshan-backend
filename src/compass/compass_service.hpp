#pragma once
#include <nlohmann/json.hpp>

using json = nlohmann::json;

class CompassService {
public:
    static CompassService& getInstance();
    
    json calculate_bearing(double start_lat, double start_lon, double end_lat, double end_lon);
    
private:
    CompassService() = default;
};
