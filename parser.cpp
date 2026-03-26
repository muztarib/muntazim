#include "parser.h"
#include "utils.h"
#include <fstream>
#include <sstream>
#include <iostream>

std::vector<std::shared_ptr<Process>> parse_processes_csv(const std::string &path){
    std::vector<std::shared_ptr<Process>> out;
    std::ifstream in(path);
    if(!in.is_open()){
        std::cerr << "Failed to open processes file: " << path << "\n";
        return out;
    }
    std::string line;
    bool first = true;
    while(std::getline(in, line)){
        line = trim(line);
        if(line.empty()) continue;

        if(first){

            auto partsCheck = split(line, ',');
            if(partsCheck.size() >= 4){
                std::string maybeArrival = trim(partsCheck[1]);
                bool isNumber = true;
                for(char c : maybeArrival) if(!std::isdigit((unsigned char)c) && c!='-') { isNumber = false; break; }
                if(!isNumber){
                    first = false;
                    continue;
                }
            }
            first = false;
        }
        if(line.empty()) continue;
        auto parts = split(line, ',');
        if(parts.size() < 4) continue;
        std::string pid = trim(parts[0]);
        int arrival = to_int(parts[1]);
        int pr = to_int(parts[2]);

        std::string bursts_raw = trim(parts[3]);
        for(size_t i=4;i<parts.size();++i){
            bursts_raw += "," + parts[i];
        }
        auto p = std::make_shared<Process>(pid, arrival, pr);
        std::stringstream ss(bursts_raw);
        std::string token;
        while(ss >> token){
            token = trim(token);
            if(token.size() < 4) continue;
            std::string pref = token.substr(0,3);
            std::string num = token.substr(3);
            if(pref == "CPU" || pref == "cpu" || pref == "Cpu"){
                p->bursts.push_back({BurstType::CPU, to_int(num)});
            } else if(pref == "IO" || pref == "io" || pref == "Io"){
                p->bursts.push_back({BurstType::IO, to_int(num)});
            }
        }
        p->initBurst();
        out.push_back(p);
    }
    return out;
}

void parse_os_spec(const std::string &path, int &cores, int &io_devices){
    cores = 1; io_devices = 1;
    std::ifstream in(path);
    if(!in.is_open()) return;
    std::string line;
    while(std::getline(in, line)){
        line = trim(line);
        if(line.empty()) continue;
        auto kv = split(line, '=');
        if(kv.size() != 2) continue;
        std::string key = trim(kv[0]);
        std::string val = trim(kv[1]);
        if(key == "CORES") cores = to_int(val);
        else if(key == "IO_DEVICES") io_devices = to_int(val);
    }
}
