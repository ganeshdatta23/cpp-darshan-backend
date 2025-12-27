#include <nlohmann/json.hpp>
#include <iostream>
#include <string>
#include <fstream>
#include <map>
#include <sstream>
#include <thread>
#include <vector>

#ifdef _WIN32
#include <winsock2.h>
#include <ws2tcpip.h>
#pragma comment(lib, "ws2_32.lib")
#else
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#endif

using json = nlohmann::json;

class SimpleHTTPServer {
private:
    int port;
    std::map<std::string, std::string> env_vars;
    
    void load_env() {
        std::ifstream file(".env");
        std::string line;
        while (std::getline(file, line)) {
            if (line.empty() || line[0] == '#') continue;
            
            size_t pos = line.find('=');
            if (pos != std::string::npos) {
                std::string key = line.substr(0, pos);
                std::string value = line.substr(pos + 1);
                env_vars[key] = value;
            }
        }
    }
    
    std::string get_env(const std::string& key, const std::string& default_value = "") {
        auto it = env_vars.find(key);
        return (it != env_vars.end()) ? it->second : default_value;
    }
    
    std::string create_response(int status, const std::string& content_type, const std::string& body) {
        std::ostringstream response;
        response << "HTTP/1.1 " << status << " OK\r\n";
        response << "Content-Type: " << content_type << "\r\n";
        response << "Content-Length: " << body.length() << "\r\n";
        response << "Access-Control-Allow-Origin: *\r\n";
        response << "Access-Control-Allow-Methods: GET, POST, PUT, DELETE, OPTIONS\r\n";
        response << "Access-Control-Allow-Headers: *\r\n";
        response << "Connection: close\r\n";
        response << "\r\n";
        response << body;
        return response.str();
    }
    
    std::pair<std::string, std::string> parse_request_line(const std::string& request) {
        std::istringstream iss(request);
        std::string method, path, version;
        iss >> method >> path >> version;
        return {method, path};
    }
    
    std::string extract_body(const std::string& request) {
        size_t pos = request.find("\r\n\r\n");
        if (pos != std::string::npos) {
            return request.substr(pos + 4);
        }
        return "";
    }
    
    std::string handle_request(const std::string& method, const std::string& path, const std::string& body) {
        json response;
        
        // CORS preflight
        if (method == "OPTIONS") {
            return create_response(204, "text/plain", "");
        }
        
        // Health check
        if (method == "GET" && path == "/health") {
            response = {{"status", "ok"}};
            return create_response(200, "application/json", response.dump());
        }
        
        // Auth endpoints
        if (method == "POST" && path == "/sgvd/auth/register") {
            try {
                auto req_json = json::parse(body);
                if (!req_json.contains("email") || !req_json.contains("username") || 
                    !req_json.contains("password") || !req_json.contains("full_name")) {
                    response = {{"detail", "Missing required fields"}};
                    return create_response(400, "application/json", response.dump());
                }
                response = {{"message", "User registered successfully"}};
                return create_response(200, "application/json", response.dump());
            } catch (...) {
                response = {{"detail", "Invalid request format"}};
                return create_response(400, "application/json", response.dump());
            }
        }
        
        if (method == "POST" && path == "/sgvd/auth/login") {
            try {
                auto req_json = json::parse(body);
                if (!req_json.contains("email") || !req_json.contains("password")) {
                    response = {{"detail", "Missing email or password"}};
                    return create_response(400, "application/json", response.dump());
                }
                response = {
                    {"access_token", "dummy_token_" + std::to_string(time(nullptr))},
                    {"token_type", "bearer"}
                };
                return create_response(200, "application/json", response.dump());
            } catch (...) {
                response = {{"detail", "Invalid request format"}};
                return create_response(400, "application/json", response.dump());
            }
        }
        
        // Spiritual activity endpoints
        if (method == "POST" && path == "/sgvd/spiritual/japa") {
            try {
                auto req_json = json::parse(body);
                if (!req_json.contains("count")) {
                    response = {{"detail", "Missing count field"}};
                    return create_response(400, "application/json", response.dump());
                }
                response = {
                    {"message", "Japa activity logged successfully"},
                    {"count", req_json["count"]},
                    {"total_count", req_json["count"]}
                };
                return create_response(200, "application/json", response.dump());
            } catch (...) {
                response = {{"detail", "Invalid request format"}};
                return create_response(400, "application/json", response.dump());
            }
        }
        
        if (method == "POST" && path == "/sgvd/spiritual/pranayama") {
            try {
                auto req_json = json::parse(body);
                if (!req_json.contains("count")) {
                    response = {{"detail", "Missing count field"}};
                    return create_response(400, "application/json", response.dump());
                }
                response = {
                    {"message", "Pranayama activity logged successfully"},
                    {"count", req_json["count"]},
                    {"total_count", req_json["count"]}
                };
                return create_response(200, "application/json", response.dump());
            } catch (...) {
                response = {{"detail", "Invalid request format"}};
                return create_response(400, "application/json", response.dump());
            }
        }
        
        if (method == "POST" && path == "/sgvd/spiritual/darshan") {
            response = {
                {"message", "Darshan activity logged successfully"},
                {"count", 1},
                {"total_count", 1}
            };
            return create_response(200, "application/json", response.dump());
        }
        
        if (method == "GET" && path == "/sgvd/spiritual/stats") {
            response = {
                {"total_japa_count", 0},
                {"total_pranayama_count", 0},
                {"total_darshan_count", 0}
            };
            return create_response(200, "application/json", response.dump());
        }
        
        if (method == "GET" && path == "/sgvd/spiritual/stats/today") {
            response = {
                {"today_japa_count", 0},
                {"today_pranayama_count", 0},
                {"today_darshan_count", 0}
            };
            return create_response(200, "application/json", response.dump());
        }
        
        if (method == "GET" && path == "/sgvd/locations") {
            response = json::array();
            return create_response(200, "application/json", response.dump());
        }
        
        if (method == "GET" && path == "/sgvd/events/") {
            response = json::array();
            return create_response(200, "application/json", response.dump());
        }
        
        if (method == "POST" && path == "/sgvd/compass/bearing") {
            response = {
                {"bearing", 0.0},
                {"distance", 0.0}
            };
            return create_response(200, "application/json", response.dump());
        }
        
        // 404 Not Found
        response = {{"detail", "Not Found"}};
        return create_response(404, "application/json", response.dump());
    }
    
    void handle_client(int client_socket) {
        char buffer[4096];
        int bytes_received = recv(client_socket, buffer, sizeof(buffer) - 1, 0);
        
        if (bytes_received > 0) {
            buffer[bytes_received] = '\0';
            std::string request(buffer);
            
            auto [method, path] = parse_request_line(request);
            std::string body = extract_body(request);
            
            std::string response = handle_request(method, path, body);
            send(client_socket, response.c_str(), response.length(), 0);
        }
        
#ifdef _WIN32
        closesocket(client_socket);
#else
        close(client_socket);
#endif
    }
    
public:
    SimpleHTTPServer(int p) : port(p) {
        load_env();
    }
    
    void start() {
#ifdef _WIN32
        WSADATA wsaData;
        if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
            std::cerr << "WSAStartup failed" << std::endl;
            return;
        }
#endif
        
        int server_socket = socket(AF_INET, SOCK_STREAM, 0);
        if (server_socket < 0) {
            std::cerr << "Failed to create socket" << std::endl;
            return;
        }
        
        int opt = 1;
        setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, (char*)&opt, sizeof(opt));
        
        sockaddr_in server_addr;
        server_addr.sin_family = AF_INET;
        server_addr.sin_addr.s_addr = INADDR_ANY;
        server_addr.sin_port = htons(port);
        
        if (bind(server_socket, (sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
            std::cerr << "Failed to bind socket" << std::endl;
            return;
        }
        
        if (listen(server_socket, 10) < 0) {
            std::cerr << "Failed to listen on socket" << std::endl;
            return;
        }
        
        std::cout << "Darshan Backend Server started on port " << port << std::endl;
        std::cout << "Database URL: " << (get_env("POSTGRES_URL_NON_POOLING").empty() ? "Not configured" : "Configured") << std::endl;
        
        while (true) {
            sockaddr_in client_addr;
            socklen_t client_len = sizeof(client_addr);
            int client_socket = accept(server_socket, (sockaddr*)&client_addr, &client_len);
            
            if (client_socket >= 0) {
                std::thread client_thread(&SimpleHTTPServer::handle_client, this, client_socket);
                client_thread.detach();
            }
        }
        
#ifdef _WIN32
        closesocket(server_socket);
        WSACleanup();
#else
        close(server_socket);
#endif
    }
};

int main() {
    SimpleHTTPServer server(8000);
    server.start();
    return 0;
}