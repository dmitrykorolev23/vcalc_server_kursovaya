/**
 * @file config.h
 * @brief Объявление класса параметров запуска TCP-сервера.
 * @author Королев Д.А.
 * @version 1.0
 * @date 2026
 */
#pragma once

#include <cstdint>
#include <iosfwd>
#include <string>

namespace vcalc {

/**
 * @brief Хранит и разбирает параметры командной строки сервера.
 * @details Поддерживает имена файла базы клиентов и журнала, а также номер
 * TCP-порта. При отсутствии параметров или указании справки запуск сервера
 * не выполняется.
 */
class Config {
public:
    /**
     * @brief Разбирает параметры командной строки.
     * @param argc Количество элементов массива argv.
     * @param argv Массив параметров командной строки.
     * @return true, если сервер необходимо запускать; false для справки.
     * @throw std::runtime_error При неизвестном параметре или неверном порте.
     */
    bool parseArgs(int argc, char* argv[]);

    /**
     * @brief Выводит справку о параметрах запуска.
     * @param out Поток, в который выводится справка.
     */
    void printHelp(std::ostream& out) const;

    /** @brief Возвращает имя файла базы клиентов. */
    const std::string& databaseFileName() const noexcept { return databaseFileName_; }

    /** @brief Возвращает имя файла журнала ошибок. */
    const std::string& logFileName() const noexcept { return logFileName_; }

    /** @brief Возвращает номер TCP-порта. */
    std::uint16_t port() const noexcept { return port_; }

private:
    std::string databaseFileName_{"/etc/vcalc.conf"}; ///< Путь к базе клиентов.
    std::string logFileName_{"/var/log/vcalc.log"};   ///< Путь к журналу ошибок.
    std::uint16_t port_{33333};                         ///< Номер TCP-порта.
};

}
