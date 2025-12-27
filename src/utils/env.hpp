#pragma once
#include <string>
#include <map>

namespace utils {

class Env {
public:
    static void load(const std::string& path = ".env");
    static std::string get(const std::string& key, const std::string& default_value = "");
    
private:
    static std::map<std::string, std::string> vars;
};

}
