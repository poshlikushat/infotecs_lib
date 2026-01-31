#include <cmath>
#include <iostream>
#include <thread>
#include "ILogger.h"

int main() {

    std::cout << "=== Запуск теста библиотеки Logger ===" << std::endl;

    const std::string logFileName = "application.log";
    std::cout << "Создание логгера. Файл: " << logFileName << std::endl;

    try {
        Logger logger(logFileName, LogLevel::INFO);
        logger.clear();

        logger.Log("Программа успешно запущена", LogLevel::INFO);
        logger.Log("Обнаружена легкая странность в данных", LogLevel::WARNING);
        logger.Log("Критическая ошибка соединения!", LogLevel::ERROR);

        std::cout << "Записано 3 сообщения с уровнем INFO (и выше)." << std::endl;

        std::this_thread::sleep_for(std::chrono::seconds(1));

        std::cout << "Смена уровня логирования на WARNING..." << std::endl;
        logger.setLogLevel(LogLevel::WARNING);

        logger.Log("Это сообщение INFO (не должно быть в файле)", LogLevel::INFO);
        logger.Log("Это сообщение WARNING (должно быть в файле)", LogLevel::WARNING);
        logger.Log("Это сообщение ERROR (должно быть в файле)", LogLevel::ERROR);

        std::cout << "Попытка записи 3 сообщений. Ожидается 2 в файле." << std::endl;

        std::this_thread::sleep_for(std::chrono::seconds(1));

        std::cout << "Смена уровня логирования на ERROR..." << std::endl;
        logger.setLogLevel(LogLevel::ERROR);

        logger.Log("Игнорируем INFO", LogLevel::INFO);
        logger.Log("Игнорируем WARNING", LogLevel::WARNING);
        logger.Log("Финальная ошибка (должна быть в файле)", LogLevel::ERROR);

        std::cout << "Попытка записи 3 сообщений. Ожидается 1 в файле." << std::endl;

    } catch (const std::exception& e) {
        std::cerr << "Произошло исключение: " << e.what() << std::endl;
    }

    std::cout << "=== Тест завершен. Проверьте файл " << logFileName << " ===" << std::endl;

    return 0;
}