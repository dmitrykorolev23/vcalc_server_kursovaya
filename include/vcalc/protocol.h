/**
 * @file protocol.h
 * @brief Функции двоичного TCP-протокола сервера.
 * @author Королев Д.А.
 * @version 1.0
 * @date 2026
 */
#pragma once

#include <cstddef>
#include <cstdint>
#include <string>

/** @brief Пространство имён функций обмена данными по TCP-протоколу vcalc. */
namespace vcalc::protocol {

constexpr std::size_t kMaxTextMessageLength = 1024; ///< Максимальная длина текстового сообщения.

/**
 * @brief Передаёт все байты заданного буфера в сокет.
 * @param socket Дескриптор TCP-сокета.
 * @param data Указатель на передаваемые данные.
 * @param size Количество байтов.
 * @throw std::exception При закрытии соединения или системной ошибке.
 */
void sendAll(int socket, const void* data, std::size_t size);

/**
 * @brief Принимает из сокета точно заданное количество байтов.
 * @param socket Дескриптор TCP-сокета.
 * @param data Буфер для принятых данных.
 * @param size Требуемое количество байтов.
 * @throw std::exception При закрытии соединения или системной ошибке.
 */
void receiveAll(int socket, void* data, std::size_t size);

/**
 * @brief Передаёт непустое текстовое сообщение без завершающего перевода строки.
 * @param socket Дескриптор TCP-сокета.
 * @param text Передаваемый текст.
 */
void sendText(int socket, const std::string& text);

/**
 * @brief Принимает одно текстовое сообщение.
 * @param socket Дескриптор TCP-сокета.
 * @param maxLength Максимально допустимая длина сообщения.
 * @return Принятый текст.
 */
std::string receiveText(int socket, std::size_t maxLength = kMaxTextMessageLength);

/**
 * @brief Передаёт число uint32_t в формате протокола.
 * @param socket Дескриптор TCP-сокета.
 * @param value Передаваемое значение.
 */
void sendUint32(int socket, std::uint32_t value);

/**
 * @brief Принимает число uint32_t в формате протокола.
 * @param socket Дескриптор TCP-сокета.
 * @return Принятое значение.
 */
std::uint32_t receiveUint32(int socket);

/**
 * @brief Передаёт число int16_t в формате протокола.
 * @param socket Дескриптор TCP-сокета.
 * @param value Передаваемое значение.
 */
void sendInt16(int socket, std::int16_t value);

/**
 * @brief Устанавливает тайм-ауты приёма и передачи для клиентского сокета.
 * @param socket Дескриптор TCP-сокета.
 * @param timeoutSeconds Продолжительность тайм-аута в секундах.
 */
void setSocketTimeouts(int socket, int timeoutSeconds);

}
