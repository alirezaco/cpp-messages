#ifndef LOGGER_HPP
#define LOGGER_HPP

#include <string>
#include <mutex>
#include <fstream>

class Logger
{
private:
  static std::ofstream logFile;
  static std::mutex logMutex;
  static int logLevel;

  static std::string getCurrentTime();
  static void logToFile(const std::string &message);

public:
  static void initialize(const std::string &filePath, int level = 0);
  static void shutdown();
  static void log(const std::string &message);
  static void error(const std::string &message);
  static void warning(const std::string &message);
  static void info(const std::string &message);
  static void debug(const std::string &message);
};

#endif // LOGGER_HPP