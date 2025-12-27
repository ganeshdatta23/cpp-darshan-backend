#include "database.hpp"
#include <iostream>

Database& Database::getInstance() {
    static Database instance;
    return instance;
}

Database::~Database() {
    if (conn) {
        PQfinish(conn);
    }
}

bool Database::connect(const std::string& connection_string) {
    std::lock_guard<std::mutex> lock(db_mutex);
    if (conn) {
        PQfinish(conn);
    }
    
    conn = PQconnectdb(connection_string.c_str());
    
    if (PQstatus(conn) != CONNECTION_OK) {
        std::cerr << "Connection to database failed: " << PQerrorMessage(conn) << std::endl;
        PQfinish(conn);
        conn = nullptr;
        return false;
    }
    
    std::cout << "Successfully connected to database." << std::endl;
    return true;
}

std::shared_ptr<PGresult> Database::query(const std::string& query, const std::vector<std::string>& params) {
    std::lock_guard<std::mutex> lock(db_mutex);
    if (!conn) {
        std::cerr << "Database not connected!" << std::endl;
        return nullptr;
    }

    const char** paramValues = new const char*[params.size()];
    for (size_t i = 0; i < params.size(); ++i) {
        paramValues[i] = params[i].c_str();
    }

    PGresult* res = PQexecParams(conn,
                                 query.c_str(),
                                 params.size(),
                                 NULL,
                                 paramValues,
                                 NULL,
                                 NULL,
                                 0);

    delete[] paramValues;

    if (PQresultStatus(res) != PGRES_TUPLES_OK && PQresultStatus(res) != PGRES_COMMAND_OK) {
        std::cerr << "Query execution failed: " << PQerrorMessage(conn) << "\nQuery: " << query << std::endl;
        PQclear(res);
        return nullptr;
    }

    return std::shared_ptr<PGresult>(res, PQclear);
}

bool Database::execute(const std::string& query, const std::vector<std::string>& params) {
    auto res = this->query(query, params);
    return res != nullptr;
}

json Database::resultToJson(PGresult* res) {
    json rows = json::array();
    if (!res) return rows;

    int nrows = PQntuples(res);
    int nfields = PQnfields(res);

    for (int i = 0; i < nrows; i++) {
        json row;
        for (int j = 0; j < nfields; j++) {
            std::string name = PQfname(res, j);
            if (PQgetisnull(res, i, j)) {
                row[name] = nullptr;
            } else {
                row[name] = PQgetvalue(res, i, j);
            }
        }
        rows.push_back(row);
    }
    return rows;
}

json Database::executeQuery(const std::string& sql, const std::vector<std::string>& params) {
    auto res = this->query(sql, params);
    if (!res) return json::array(); // Or throw/error
    return resultToJson(res.get());
}

bool Database::begin() {
    return execute("BEGIN");
}

bool Database::commit() {
    return execute("COMMIT");
}

bool Database::rollback() {
    return execute("ROLLBACK");
}
