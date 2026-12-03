/**
 * @file modeAlphaCipher.h
 * @author Бессонов А.О.
 * @version 1.0
 * @date 04.12.2026
 * @copyright ИБСТ ПГУ
 * @brief Заголовочный файл для модуля шифрования методом Гронсвельда.
 */

#pragma once
#include <string>
#include <vector>
#include <map>
#include <stdexcept>

/**
 * @brief Класс исключения для модуля шифрования Гронсвельда.
 * @details Выбрасывается при ошибках валидации ключа или текста.
 */
class CipherError : public std::runtime_error {
public:
    /**
     * @brief Конструктор исключения.
     * @param msg Сообщение об ошибке.
     */
    explicit CipherError(const std::string& msg) : std::runtime_error(msg) {}
};

/**
 * @brief Шифрование русскоязычных сообщений методом Гронсвельда.
 * @details Ключ устанавливается в конструкторе.
 * Для зашифровывания и расшифровывания предназначены методы encrypt и decrypt.
 * Алфавит: 32 буквы русского языка (без Ё).
 * @warning Строчные буквы автоматически приводятся к верхнему регистру.
 */
class modAlphaCipher {
public:
    /**
     * @brief Конструктор для установки ключа шифрования.
     * @param rawKey Строка ключа.
     * @throw CipherError Если ключ пустой, содержит недопустимые символы или является вырожденным.
     */
    explicit modAlphaCipher(const std::wstring& rawKey);

    /**
     * @brief Зашифровывание открытого текста.
     * @param[in] src Открытый текст. Не должен быть пустой строкой.
     * Строчные символы автоматически преобразуются к прописным.
     * Все не-буквы удаляются.
     * @return Зашифрованная строка.
     * @throw CipherError Если текст не содержит допустимых букв.
     */
    std::wstring encrypt(const std::wstring& src) const;

    /**
     * @brief Расшифровывание шифротекста.
     * @param[in] src Шифротекст. Должен состоять только из прописных букв алфавита.
     * @return Расшифрованная строка.
     * @throw CipherError Если шифротекст пуст или содержит недопустимые символы.
     */
    std::wstring decrypt(const std::wstring& src) const;

private:
    static const std::wstring ALPHABET; ///< Строка алфавита.
    std::map<wchar_t, int> index_of;    ///< Ассоциативный массив "символ-номер".
    std::vector<int> key_code;          ///< Вектор числового представления ключа.

    static std::wstring normalizeKey(const std::wstring& raw);    ///< Валидация ключа.
    static std::wstring normalizeOpen(const std::wstring& raw);   ///< Валидация открытого текста.
    static std::wstring normalizeCipher(const std::wstring& raw); ///< Валидация шифротекста.

    std::vector<int> toCodes(const std::wstring& s) const;        ///< Преобразование строки в вектор кодов.
    std::wstring toText(const std::vector<int>& codes) const;     ///< Преобразование вектора кодов в строку.
};
