#include <iostream>
#include <fstream>
#include <mutex>
#include <ctime>

#include "../include/logger.hpp"

using namespace std;

string Logger::getCurrentTime()
{
  time_t now = time(0);
  tm *ltm = localtime(&now);
  char buffer[20];
  strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", ltm);
  return string(buffer);
}

string Logger::getCurrentTime()
{
  time_t now = time(0);
  tm *ltm = localtime(&now);
  char buffer[20];
  strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", ltm);
  return string(buffer);
}

void Logger::logToFile(const string &message)
{
  if (logFile.is_open())
  {
    logFile << message << endl;
  }
}

void Logger::initialize(const string &filePath, int level = 0)
{
  logFile.open(filePath, ios::app);
  logLevel = level;
}

void Logger::shutdown()
{
  if (logFile.is_open())
  {
    logFile.close();
  }
}

void Logger::log(const string &message)
{
  lock_guard<mutex> lock(logMutex);
  string formattedMessage = getCurrentTime() + " [LOG] " + message;
  cout << "\033[0m" << formattedMessage << endl;
  logToFile(formattedMessage);
}

void Logger::error(const string &message)
{
  if (logLevel > 3)
    return;
  lock_guard<mutex> lock(logMutex);
  string formattedMessage = getCurrentTime() + " [ERROR] " + message;
  cout << "\033[31m" << formattedMessage << "\033[0m" << endl;
  logToFile(formattedMessage);
}

void Logger::warning(const string &message)
{
  if (logLevel > 2)
    return;
  lock_guard<mutex> lock(logMutex);
  string formattedMessage = getCurrentTime() + " [WARNING] " + message;
  cout << "\033[33m" << formattedMessage << "\033[0m" << endl;
  logToFile(formattedMessage);
}

void Logger::info(const string &message)
{
  if (logLevel > 1)
    return;
  lock_guard<mutex> lock(logMutex);
  string formattedMessage = getCurrentTime() + " [INFO] " + message;
  cout << "\033[32m" << formattedMessage << "\033[0m" << endl;
  logToFile(formattedMessage);
}

void Logger::debug(const string &message)
{
  if (logLevel > 0)
    return;
  lock_guard<mutex> lock(logMutex);
  string formattedMessage = getCurrentTime() + " [DEBUG] " + message;
  cout << "\033[34m" << formattedMessage << "\033[0m" << endl;
  logToFile(formattedMessage);
}

// Initialize static members
ofstream Logger::logFile;
mutex Logger::logMutex;
int Logger::logLevel = 0;