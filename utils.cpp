#include "utils.h"
#include <sstream>
#include <algorithm>
#include <cctype>

std::vector<std::string> split(const std::string &s, char delim){
    std::vector<std::string> out;
    std::stringstream ss(s);
    std::string item;
    while(std::getline(ss, item, delim)){
        out.push_back(item);
    }
    return out;
}

std::string trim(const std::string &s){
    if(s.empty()) return "";
    size_t start = 0;
    while(start < s.size() && std::isspace((unsigned char)s[start])) ++start;
    if(start == s.size()) return "";
    size_t end = s.size() - 1;
    while(end > start && std::isspace((unsigned char)s[end])) --end;
    return s.substr(start, end - start + 1);
}

int to_int(const std::string &s){
    try {
        return std::stoi(trim(s));
    } catch(...) {
        return 0;
    }
}
