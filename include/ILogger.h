#pragma once
#include <string>
#include <memory>

#ifdef _WIN32
  #ifdef LOGGER_EXPORTS
    #define LOGGER_API __declspec(dllexport)
  #else
    #define LOGGER_API __declspec(dllimport)
  #endif
#else
  #define LOGGER_API __attribute__((visibility("default")))
#endif

enum class LogLevel {
  INFO, WARNING, ERROR
};

class LOGGER_API Logger final {
  struct Impl;
  std::unique_ptr<Impl> pImpl;
  public:
      Logger(const std::string& name, LogLevel defaultLevel);
      ~Logger();

      Logger(const Logger&) = delete;
      Logger& operator=(const Logger&) = delete;
      Logger(Logger&&) = delete;
      Logger& operator=(Logger&&) = delete;

      void Log(const std::string& message, LogLevel level = LogLevel::INFO) const;
      void setLogLevel(LogLevel newLevel);
      void clear() const;
};