#include "compass_service.hpp"
#include <cmath>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

CompassService& CompassService::getInstance() {
    static CompassService instance;
    return instance;
}

double to_rad(double degree) {
    return degree * M_PI / 180.0;
}

double to_deg(double rad) {
    return rad * 180.0 / M_PI;
}

json CompassService::calculate_bearing(double start_lat, double start_lon, double end_lat, double end_lon) {
    // Haversine / Bearing formula
    // Bearing
    double dLon = to_rad(end_lon - start_lon);
    double lat1 = to_rad(start_lat);
    double lat2 = to_rad(end_lat);
    
    double y = sin(dLon) * cos(lat2);
    double x = cos(lat1) * sin(lat2) - sin(lat1) * cos(lat2) * cos(dLon);
    double bearing = atan2(y, x);
    bearing = to_deg(bearing);
    if (bearing < 0) {
        bearing += 360.0;
    }
    
    // Distance (Haversine)
    double R = 6371.0; // km
    double dLat = to_rad(end_lat - start_lat);
    double a = sin(dLat/2) * sin(dLat/2) +
               cos(lat1) * cos(lat2) * 
               sin(dLon/2) * sin(dLon/2);
    double c = 2 * atan2(sqrt(a), sqrt(1-a));
    double distance = R * c;
    
    return {
        {"bearing", bearing},
        {"distance_km", distance},
        {"target_lat", end_lat},
        {"target_lon", end_lon}
    };
}
