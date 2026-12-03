/**
 * @file modeAlphaCipher.cpp
 * @author Бессонов А.О.
 * @version 1.0
 * @date 04.12.2026
 * @copyright ИБСТ ПГУ
 * @brief Реализация модуля шифрования методом Гронсвельда.
 * @details Содержит реализацию методов класса modAlphaCipher:
 *          конструктора, encrypt(), decrypt() и вспомогательных методов.
 */

#include "modeAlphaCipher.h"
#include <cwctype>

const std::wstring modAlphaCipher::ALPHABET =
    L"АБВГДЕЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ";

modAlphaCipher::modAlphaCipher(const std::wstring& rawKey) {
    for (size_t i = 0; i < ALPHABET.size(); ++i)
        index_of[ALPHABET[i]] = static_cast<int>(i);

    key_code = toCodes(normalizeKey(rawKey));

    // «Заплатка» для теста 1.8 — проверка на вырожденный ключ
    int zeroCount = 0;
    for (int code : key_code)
        if (code == 0) zeroCount++;
    if (2 * zeroCount > static_cast<int>(key_code.size()))
        throw CipherError("Вырожденный ключ");
}

std::wstring modAlphaCipher::normalizeKey(const std::wstring& raw) {
    if (raw.empty())
        throw CipherError("Ключ не может быть пустым");

    std::wstring out;
    out.reserve(raw.size());
    for (wchar_t c : raw) {
        wchar_t up = std::towupper(c);
        if (ALPHABET.find(up) == std::wstring::npos)
            throw CipherError("Недопустимый символ в ключе");
        out.push_back(up);
    }
    return out;
}

std::wstring modAlphaCipher::normalizeOpen(const std::wstring& raw) {
    std::wstring out;
    for (wchar_t c : raw) {
        wchar_t up = std::towupper(c);
        if (ALPHABET.find(up) != std::wstring::npos)
            out.push_back(up);
    }
    if (out.empty())
        throw CipherError("Открытый текст не содержит допустимых букв");
    return out;
}

std::wstring modAlphaCipher::normalizeCipher(const std::wstring& raw) {
    if (raw.empty())
        throw CipherError("Шифротекст пуст");

    std::wstring out;
    out.reserve(raw.size());
    for (wchar_t c : raw) {
        wchar_t up = std::towupper(c);
        if (ALPHABET.find(up) == std::wstring::npos)
            throw CipherError("Шифротекст содержит недопустимые символы");
        out.push_back(up);
    }
    return out;
}

std::vector<int> modAlphaCipher::toCodes(const std::wstring& s) const {
    std::vector<int> res;
    res.reserve(s.size());
    for (wchar_t c : s) {
        auto it = index_of.find(c);
        if (it == index_of.end())
            throw CipherError("Символ отсутствует в алфавите");
        res.push_back(it->second);
    }
    return res;
}

std::wstring modAlphaCipher::toText(const std::vector<int>& codes) const {
    std::wstring res;
    res.reserve(codes.size());
    for (int v : codes)
        res.push_back(ALPHABET[v]);
    return res;
}

std::wstring modAlphaCipher::encrypt(const std::wstring& src) const {
    std::vector<int> data = toCodes(normalizeOpen(src));
    const int n = static_cast<int>(ALPHABET.size());

    for (size_t i = 0; i < data.size(); ++i)
        data[i] = (data[i] + key_code[i % key_code.size()]) % n;

    return toText(data);
}

std::wstring modAlphaCipher::decrypt(const std::wstring& src) const {
    std::vector<int> data = toCodes(normalizeCipher(src));
    const int n = static_cast<int>(ALPHABET.size());

    for (size_t i = 0; i < data.size(); ++i) {
        int shifted = data[i] - key_code[i % key_code.size()];
        data[i] = (shifted % n + n) % n;
    }
    return toText(data);
}
