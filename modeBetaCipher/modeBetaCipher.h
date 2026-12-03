/**
 * @file modeBetaCipher.h
 * @author Бессонов А.О.
 * @version 1.0
 * @date 04.12.2026
 * @copyright ИБСТ ПГУ
 * @brief Заголовочный файл для модуля шифрования методом маршрутной перестановки.
 */

#pragma once
#include <string>
#include <stdexcept>
#include <vector>

/**
 * @brief Класс исключения для модуля маршрутной перестановки.
 * @details Выбрасывается при ошибках валидации ключа или текста.
 */
class BetaError : public std::runtime_error {
public:
    /**
     * @brief Конструктор исключения.
     * @param msg Сообщение об ошибке.
     */
    explicit BetaError(const std::string& msg) : std::runtime_error(msg) {}
};

/**
 * @brief Шифрование методом табличной маршрутной перестановки.
 * @details Ключ (количество столбцов) устанавливается в конструкторе.
 * Маршрут записи: по горизонтали слева направо, сверху вниз.
 * Маршрут считывания: сверху вниз, справа налево.
 * @warning Количество столбцов должно быть не меньше 2.
 */
class modeBetaCipher {
public:
    /**
     * @brief Конструктор для установки ключа (количества столбцов).
     * @param columns Количество столбцов таблицы.
     * @throw BetaError Если columns < 2.
     */
    explicit modeBetaCipher(unsigned columns);

    /**
     * @brief Зашифровывание открытого текста.
     * @param[in] src Открытый текст.
     * @return Зашифрованная строка.
     * @throw BetaError Если текст пуст или его длина меньше или равна ключу.
     */
    std::wstring encrypt(const std::wstring& src) const;

    /**
     * @brief Расшифровывание шифротекста.
     * @param[in] src Шифротекст.
     * @return Расшифрованная строка.
     * @throw BetaError Если текст пуст, его длина меньше или равна ключу, или он не соответствует ключу.
     */
    std::wstring decrypt(const std::wstring& src) const;

private:
    unsigned width; ///< Количество столбцов таблицы.

    unsigned rowCount(unsigned len) const;                  ///< Вычисление количества строк.
    unsigned shortCols(unsigned len) const;                 ///< Вычисление количества коротких столбцов.
    std::vector<unsigned> columnHeights(unsigned len) const; ///< Вычисление высот столбцов.
};
