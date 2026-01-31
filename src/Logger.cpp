

#include <iostream>
#include <fstream>
#include <mutex>
#include <chrono>
#include <iomanip>
#include <sstream>
#include "ILogger.h"

struct Logger::Impl final {
	std::string filePath;
	std::ofstream file;
	std::mutex m;
	LogLevel currentLevel;

	Impl(const std::string& fileName, const LogLevel level)
	: filePath(fileName), currentLevel(level) {
		file.open(fileName, std::ios::app);

		if (!file.is_open()) {
			std::cerr << "Failed to open file " << fileName << std::endl;
		}
	}

	~Impl() {
		if (file.is_open()) file.close();
	}

	static std::string getCurrentTime() {
		const auto now = std::chrono::system_clock::now();
		const std::time_t now_c = std::chrono::system_clock::to_time_t(now);

		std::stringstream ss;
		ss << std::put_time(std::localtime(&now_c), "%Y-%m-%d %X");
		return ss.str();
	}

	static std::string getLogLevelString(const LogLevel level) {
		switch (level) {
			case LogLevel::INFO :		return "INFO";
			case LogLevel::WARNING: return "WARNING";
			case LogLevel::ERROR:		return "ERROR";
			default:								return "UNKNOWN";
		}
	}
};

Logger::Logger(const std::string &name, const LogLevel defaultLevel) {
	pImpl = std::make_unique<Impl>(name, defaultLevel);
}

Logger::~Logger() = default;

void Logger::setLogLevel(const LogLevel newLevel) {
	std::lock_guard lock(pImpl->m);
	pImpl->currentLevel = newLevel;
}

void Logger::Log(const std::string& message, const LogLevel level) const {
	if (level < pImpl->currentLevel) return;

	std::lock_guard lock(pImpl->m);

	if (pImpl->file.is_open()) {
		pImpl->file << "[" << Impl::getCurrentTime() << "] "
		<< "[" << Impl::getLogLevelString(level) << "] " << message << std::endl;
	}
}

void Logger::clear() const {
	std::lock_guard lock(pImpl->m);

	pImpl->file.close();

	pImpl->file.open(pImpl->filePath, std::ios::out | std::ios::trunc);

	pImpl->file.close();

	pImpl->file.open(pImpl->filePath, std::ios::out | std::ios::app);
}


