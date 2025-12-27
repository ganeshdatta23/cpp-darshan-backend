#include "models/location.h"

json SavedLocation::to_json() const {
    json j = {
        {"id", id},
        {"name", name},
        {"latitude", latitude},
        {"longitude", longitude},
        {"is_default", is_default},
        {"is_global", is_global}
    };
    
    if (user_id) j["user_id"] = *user_id;
    if (description) j["description"] = *description;
    
    return j;
}

SavedLocation SavedLocation::from_json(const json& j) {
    SavedLocation location;
    location.id = j["id"];
    location.name = j["name"];
    location.latitude = j["latitude"];
    location.longitude = j["longitude"];
    location.is_default = j["is_default"];
    location.is_global = j["is_global"];
    
    if (j.contains("user_id")) location.user_id = j["user_id"];
    if (j.contains("description")) location.description = j["description"];
    
    return location;
}