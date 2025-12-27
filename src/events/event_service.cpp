#include "event_service.hpp"
#include "../db/database.hpp"

EventService& EventService::getInstance() {
    static EventService instance;
    return instance;
}

std::vector<Event> EventService::get_published_events() {
    auto& db = Database::getInstance();
    auto res = db.query(
        "SELECT id, title, description, event_date, event_time, location, image_url, is_published, created_by, created_at, updated_at "
        "FROM events WHERE is_published = TRUE ORDER BY event_date ASC"
    );
    
    std::vector<Event> events;
    if (!res) return events;
    
    int nrows = PQntuples(res.get());
    for (int i = 0; i < nrows; i++) {
        Event e;
        e.id = PQgetvalue(res.get(), i, 0);
        e.title = PQgetvalue(res.get(), i, 1);
        e.description = PQgetvalue(res.get(), i, 2) ? PQgetvalue(res.get(), i, 2) : "";
        e.event_date = PQgetvalue(res.get(), i, 3);
        e.event_time = PQgetvalue(res.get(), i, 4) ? PQgetvalue(res.get(), i, 4) : "";
        e.location = PQgetvalue(res.get(), i, 5) ? PQgetvalue(res.get(), i, 5) : "";
        e.image_url = PQgetvalue(res.get(), i, 6) ? PQgetvalue(res.get(), i, 6) : "";
        e.is_published = (std::string(PQgetvalue(res.get(), i, 7)) == "t");
        e.created_by = PQgetvalue(res.get(), i, 8);
        e.created_at = PQgetvalue(res.get(), i, 9);
        e.updated_at = PQgetvalue(res.get(), i, 10);
        events.push_back(e);
    }
    return events;
}

bool EventService::bulk_create_events(const std::vector<Event>& events, const std::string& user_id) {
    auto& db = Database::getInstance();
    
    // We can use a transaction here
    if (!db.execute("BEGIN")) return false;
    
    for (const auto& e : events) {
        // Check if event already exists (by title and date maybe? Prompt doesn't specify unique constraints)
        // Let's just insert.
        
        bool success = db.execute(
            "INSERT INTO events (title, description, event_date, event_time, location, image_url, is_published, created_by) "
            "VALUES ($1, $2, $3, $4, $5, $6, $7, $8)",
            {
                e.title,
                e.description, // using member variable, assuming Event struct is clean
                e.event_date,
                e.event_time,
                e.location,
                e.image_url,
                e.is_published ? "TRUE" : "FALSE",
                user_id
            }
        );
        
        if (!success) {
            db.execute("ROLLBACK");
            return false;
        }
    }
    
    return db.execute("COMMIT");
}
