/**
 * @file user_database.h
 * @brief Объявление базы данных аутентификационных данных клиентов.
 * @author Королев Д.А.
 * @version 1.0
 * @date 2026
 */
#pragma once

#include <string>
#include <unordered_map>

namespace vcalc {

/**
 * @brief Загружает и хранит пары логин-пароль из текстового файла.
 * @details Каждая запись файла имеет формат LOGIN:PASSWORD. Пустые строки и
 * строки, начинающиеся с символа #, не учитываются.
 */
class UserDatabase {
public:
    /**
     * @brief Создаёт объект базы данных.
     * @param fileName Путь к текстовому файлу базы.
     */
    explicit UserDatabase(std::string fileName);

    /**
     * @brief Загружает и проверяет записи базы клиентов.
     * @throw std::runtime_error При ошибке чтения или неверном формате файла.
     */
    void load();

    /**
     * @brief Проверяет наличие логина в загруженной базе.
     * @param login Идентификатор клиента.
     * @return true, если логин найден; иначе false.
     */
    bool find(const std::string& login) const noexcept;

    /**
     * @brief Возвращает пароль клиента по логину.
     * @param login Идентификатор клиента.
     * @return Пароль, соответствующий логину.
     * @throw std::out_of_range Если логин отсутствует в базе.
     */
    const std::string& getPassword(const std::string& login) const;

    /** @brief Возвращает имя файла базы клиентов. */
    const std::string& fileName() const noexcept { return fileName_; }

    /** @brief Возвращает число загруженных клиентов. */
    std::size_t size() const noexcept { return users_.size(); }

private:
    std::string fileName_; ///< Путь к файлу базы.
    std::unordered_map<std::string, std::string> users_; ///< Соответствия логинов и паролей.
};

}
