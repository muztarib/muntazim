#ifndef PARSER_H
#define PARSER_H

#include <string>
#include <vector>
#include <memory>
#include "process.h"

std::vector<std::shared_ptr<Process>> parse_processes_csv(const std::string &path);
void parse_os_spec(const std::string &path, int &cores, int &io_devices);

#endif
