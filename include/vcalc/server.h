/**
 * @file server.h
 * @brief Объявление класса TCP-сервера.
 * @author Королев Д.А.
 * @version 1.0
 * @date 2026
 */
#pragma once

#include <cstdint>

namespace vcalc {

/**
 * @brief Управляет слушающим TCP-сокетом сервера.
 * @details Класс создаёт сокет, привязывает его к заданному порту, принимает
 * подключения и корректно освобождает ресурсы при остановке.
 */
class Server {
public:
    /**
     * @brief Создаёт не запущенный сервер.
     * @param port Номер TCP-порта для прослушивания.
     */
    explicit Server(std::uint16_t port);

    /** @brief Останавливает сервер и закрывает слушающий сокет. */
    ~Server();

    Server(const Server&) = delete;
    Server& operator=(const Server&) = delete;

    /**
     * @brief Создаёт, привязывает и переводит сокет в режим ожидания подключений.
     * @throw std::exception При ошибке системных вызовов socket, bind или listen.
     */
    void start();

    /**
     * @brief Принимает следующее TCP-подключение клиента.
     * @return Дескриптор клиентского сокета.
     * @throw std::exception Если сервер не запущен или произошла ошибка accept.
     */
    int acceptConnection() const;

    /** @brief Закрывает слушающий сокет. Повторный вызов безопасен. */
    void stop() noexcept;

    /** @brief Возвращает номер TCP-порта сервера. */
    std::uint16_t port() const noexcept { return port_; }

private:
    std::uint16_t port_;       ///< Номер TCP-порта.
    int listenSocket_{-1};     ///< Дескриптор слушающего сокета.
};

}
