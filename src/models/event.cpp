#include "models/event.h"

json Event::to_json() const {
    json j = {
        {"id", id},
        {"title", title},
        {"event_date", event_date},
        {"is_published", is_published},
        {"created_by", created_by}
    };
    
    if (description) j["description"] = *description;
    if (event_time) j["event_time"] = *event_time;
    if (location) j["location"] = *location;
    if (image_url) j["image_url"] = *image_url;
    
    return j;
}

Event Event::from_json(const json& j) {
    Event event;
    event.id = j["id"];
    event.title = j["title"];
    event.event_date = j["event_date"];
    event.is_published = j["is_published"];
    event.created_by = j["created_by"];
    
    if (j.contains("description")) event.description = j["description"];
    if (j.contains("event_time")) event.event_time = j["event_time"];
    if (j.contains("location")) event.location = j["location"];
    if (j.contains("image_url")) event.image_url = j["image_url"];
    
    return event;
}