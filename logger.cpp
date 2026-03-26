#include "logger.h"
#include <iostream>

Logger::Logger(const std::string &path){
    out.open(path, std::ios::out | std::ios::trunc);
    if(!out.is_open()) std::cerr << "Unable to open log file: " << path << "\n";
}

Logger::~Logger(){ if(out.is_open()) out.close(); }
void Logger::close(){ if(out.is_open()) out.close(); }

void Logger::log(int time, const std::string &msg){
    if(out.is_open()){
        out << "[" << time << "] " << msg << "\n";
        out.flush();
    }
}
