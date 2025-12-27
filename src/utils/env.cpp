#include "env.hpp"
#include <fstream>
#include <sstream>
#include <iostream>
#include <cstdlib> // for std::getenv

namespace utils {

std::map<std::string, std::string> Env::vars;

void Env::load(const std::string& path) {
    std::ifstream file(path);
    if (!file.is_open()) {
        std::cerr << "Warning: Could not open " << path << std::endl;
        return;
    }

    std::string line;
    while (std::getline(file, line)) {
        if (line.empty() || line[0] == '#') continue;

        auto delimiterPos = line.find('=');
        if (delimiterPos != std::string::npos) {
            std::string key = line.substr(0, delimiterPos);
            std::string value = line.substr(delimiterPos + 1);
            
            // Trim whitespace
            // (Simple trim for now, can be robustified)
            while (!key.empty() && std::isspace(key.back())) key.pop_back();
            while (!value.empty() && std::isspace(value.back())) value.pop_back();
            if (value.size() >= 2 && value.front() == '"' && value.back() == '"') {
                value = value.substr(1, value.size() - 2);
            }

            vars[key] = value;
#ifdef _WIN32
            _putenv_s(key.c_str(), value.c_str());
#else
            setenv(key.c_str(), value.c_str(), 1);
#endif
        }
    }
}

std::string Env::get(const std::string& key, const std::string& default_value) {
    if (vars.find(key) != vars.end()) {
        return vars[key];
    }
    const char* val = std::getenv(key.c_str());
    if (val) return std::string(val);
    return default_value;
}

}
