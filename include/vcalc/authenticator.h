/**
 * @file authenticator.h
 * @brief Объявление средств аутентификации клиента.
 * @author Королев Д.А.
 * @version 1.0
 * @date 2026
 */
#pragma once

#include <cstdint>
#include <string>

namespace vcalc {

/**
 * @brief Формирует и проверяет данные аутентификации.
 * @details Для аутентификации используется схема SHA-256(SALT16 || PASSWORD),
 * где SALT16 — 16 заглавных шестнадцатеричных символов.
 */
class Authenticator {
public:
    /**
     * @brief Формирует случайную 64-битную соль.
     * @return Случайное значение соли.
     */
    std::uint64_t generateSalt() const;

    /**
     * @brief Преобразует соль в строку из 16 шестнадцатеричных символов.
     * @param salt Числовое представление соли.
     * @return Строка в верхнем регистре.
     */
    static std::string saltToHex(std::uint64_t salt);

    /**
     * @brief Вычисляет SHA-256 от конкатенации соли и пароля.
     * @param salt16 Соль в шестнадцатеричном представлении длиной 16 символов.
     * @param password Пароль клиента.
     * @return Хеш в виде 64 заглавных шестнадцатеричных символов.
     */
    static std::string computeHash(const std::string& salt16,
                                   const std::string& password);

    /**
     * @brief Сравнивает полученный и ожидаемый хеши.
     * @param received Хеш, принятый от клиента.
     * @param expected Хеш, вычисленный сервером.
     * @return true при совпадении корректных хешей, иначе false.
     */
    static bool verify(const std::string& received,
                       const std::string& expected) noexcept;
};

}
