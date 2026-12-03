/**
 * @file client_session.h
 * @brief Объявление класса обслуживания одного TCP-клиента.
 * @author Королев Д.А.
 * @version 1.0
 * @date 2026
 */
#pragma once

#include "vcalc/authenticator.h"
#include "vcalc/logger.h"
#include "vcalc/user_database.h"
#include "vcalc/vector_calculator.h"

#include <string>

namespace vcalc {

/**
 * @brief Обслуживает одну клиентскую TCP-сессию.
 * @details Выполняет идентификацию клиента, аутентификацию по схеме
 * SHA-256(SALT16 || PASSWORD), принимает векторы int16_t и отправляет
 * результаты их суммирования.
 */
class ClientSession {
public:
    /**
     * @brief Создаёт сессию для уже принятого подключения.
     * @param clientSocket Дескриптор клиентского TCP-сокета.
     * @param database Загруженная база клиентов.
     * @param logger Журнал ошибок сервера.
     * @param peerAddress Адрес подключившегося клиента.
     * @throw std::invalid_argument При отрицательном дескрипторе сокета.
     */
    ClientSession(int clientSocket, const UserDatabase& database,
                  const Logger& logger, std::string peerAddress);

    /** @brief Закрывает сокет клиентской сессии. */
    ~ClientSession();

    ClientSession(const ClientSession&) = delete;
    ClientSession& operator=(const ClientSession&) = delete;

    /**
     * @brief Выполняет полный цикл обслуживания клиента.
     * @details При ошибке одной сессии записывает сообщение в журнал и не
     * завершает работу сервера.
     */
    void handle();

    /**
     * @brief Принимает логин и проверяет его наличие в базе клиентов.
     * @return true, если клиент идентифицирован; иначе false.
     */
    bool identify();

    /**
     * @brief Выполняет аутентификацию клиента с использованием соли и SHA-256.
     * @return true при успешной аутентификации; иначе false.
     */
    bool authenticate();

    /**
     * @brief Принимает количество векторов, вычисляет их суммы и отправляет ответы.
     * @throw std::exception При ошибке приёма или передачи двоичных данных.
     */
    void processVectors();

    /** @brief Закрывает клиентский сокет, если он ещё открыт. */
    void close() noexcept;

private:
    /**
     * @brief Отправляет ERR, записывает причину ошибки в журнал и закрывает сессию.
     * @param reason Текст причины ошибки.
     */
    void sendErrorAndClose(const std::string& reason);

    /**
     * @brief Принимает один вектор и вычисляет насыщенную сумму.
     * @param size Количество значений int16_t в векторе.
     * @return Насыщенная сумма значений.
     */
    std::int16_t receiveAndCalculateVector(std::uint32_t size);

    /**
     * @brief Передаёт один результат вычисления клиенту.
     * @param result Сумма очередного вектора.
     */
    void sendSingleResult(std::int16_t result);

    int clientSocket_{-1};                 ///< Дескриптор клиентского сокета.
    const UserDatabase& database_;         ///< База аутентификационных данных.
    const Logger& logger_;                 ///< Журнал ошибок.
    Authenticator authenticator_;          ///< Средство формирования и проверки хеша.
    std::string peerAddress_;              ///< Адрес подключившегося клиента.
    std::string login_;                    ///< Логин текущего клиента.
    bool authenticated_{false};            ///< Признак успешной аутентификации.
};

}
