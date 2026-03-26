#ifndef LOGGER_H
#define LOGGER_H

#include <string>
#include <fstream>

class Logger {
public:
  Logger(const std::string &path = "log.txt");
  ~Logger();
  void log(int time, const std::string &msg);
  void close();
private:
  std::ofstream out;
};

#endif
