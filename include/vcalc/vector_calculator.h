/**
 * @file vector_calculator.h
 * @brief Объявление операций суммирования векторов int16_t.
 * @author Королев Д.А.
 * @version 1.0
 * @date 2026
 */
#pragma once

#include <cstddef>
#include <cstdint>

namespace vcalc {

/**
 * @brief Вычисляет суммы элементов векторов с насыщением результата.
 */
class VectorCalculator {
public:
    /**
     * @brief Вычисляет сумму элементов и ограничивает результат диапазоном int16_t.
     * @param values Указатель на первый элемент вектора.
     * @param size Количество элементов.
     * @return Насыщенная сумма.
     */
    static std::int16_t sum(const std::int16_t* values, std::size_t size) noexcept;

    /**
     * @brief Вычисляет сумму в расширенном типе без насыщения.
     * @param values Указатель на первый элемент вектора.
     * @param size Количество элементов.
     * @return Сумма типа int64_t.
     */
    static std::int64_t sumToWide(const std::int16_t* values, std::size_t size) noexcept;

    /**
     * @brief Ограничивает значение диапазоном типа int16_t.
     * @param total Исходная сумма в расширенном типе.
     * @return Значение int16_t с насыщением при переполнении.
     */
    static std::int16_t saturate(std::int64_t total) noexcept;
};

}
