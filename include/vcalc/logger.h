/**
 * @file logger.h
 * @brief Объявление класса записи журнала ошибок сервера.
 * @author Королев Д.А.
 * @version 1.0
 * @date 2026
 */
#pragma once

#include <string>

namespace vcalc {

/**
 * @brief Записывает критические и некритические ошибки в текстовый журнал.
 */
class Logger {
public:
    /**
     * @brief Создаёт объект журнала.
     * @param fileName Путь к файлу журнала.
     * @throw std::runtime_error Если имя файла пустое.
     */
    explicit Logger(std::string fileName);

    /**
     * @brief Записывает сообщение об ошибке в журнал.
     * @param message Текст сообщения.
     * @param critical Признак критической ошибки.
     * @param parameters Дополнительные параметры ошибки.
     * @throw std::runtime_error При ошибке открытия или записи файла.
     */
    void logError(const std::string& message, bool critical,
                  const std::string& parameters = "") const;

    /**
     * @brief Формирует текущие локальные дату и время.
     * @return Строка формата ГГГГ-ММ-ДД ЧЧ:ММ:СС.
     */
    static std::string timestamp();

    /** @brief Возвращает имя файла журнала. */
    const std::string& fileName() const noexcept { return fileName_; }

private:
    std::string fileName_; ///< Путь к файлу журнала.
};

}
