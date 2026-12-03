/**
 * @file modeBetaCipher.cpp
 * @author Бессонов А.О.
 * @version 1.0
 * @date 04.12.2026
 * @copyright ИБСТ ПГУ
 * @brief Реализация модуля шифрования методом маршрутной перестановки.
 * @details Содержит реализацию методов класса modeBetaCipher:
 *          конструктора, encrypt(), decrypt() и вспомогательных методов.
 */

#include "modeBetaCipher.h"
#include <vector>

modeBetaCipher::modeBetaCipher(unsigned columns) : width(columns) {
    if (columns < 2)
        throw BetaError("Число столбцов должно быть не меньше 2");
}

unsigned modeBetaCipher::rowCount(unsigned len) const {
    return (len + width - 1) / width;
}

unsigned modeBetaCipher::shortCols(unsigned len) const {
    return len % width;
}

std::vector<unsigned> modeBetaCipher::columnHeights(unsigned len) const {
    const unsigned rows = rowCount(len);
    const unsigned rest = shortCols(len);
    std::vector<unsigned> heights(width, rows);
    if (rest != 0) {
        for (unsigned i = 0; i < width - rest; ++i)
            heights[width - 1 - i] = rows - 1;
    }
    return heights;
}

std::wstring modeBetaCipher::encrypt(const std::wstring& src) const {
    if (src.empty())
        throw BetaError("Текст не может быть пустым");
    if (width >= src.size())
        throw BetaError("Длина ключа должна быть меньше длины текста");

    const unsigned n = static_cast<unsigned>(src.size());
    const unsigned rows = rowCount(n);
    const std::vector<unsigned> heights = columnHeights(n);

    std::vector<std::wstring> grid(rows, std::wstring(width, L' '));
    std::vector<std::vector<bool>> filled(rows, std::vector<bool>(width, false));

    unsigned pos = 0;
    for (unsigned r = 0; r < rows; ++r)
        for (unsigned c = 0; c < width && pos < n; ++c) {
            grid[r][c] = src[pos++];
            filled[r][c] = true;
        }

    std::wstring out;
    out.reserve(n);
    for (int c = static_cast<int>(width) - 1; c >= 0; --c)
        for (unsigned r = 0; r < heights[c]; ++r)
            out.push_back(grid[r][c]);

    return out;
}

std::wstring modeBetaCipher::decrypt(const std::wstring& src) const {
    if (src.empty())
        throw BetaError("Текст не может быть пустым");
    if (width >= src.size())
        throw BetaError("Длина ключа должна быть меньше длины текста");

    const unsigned n = static_cast<unsigned>(src.size());
    const unsigned rows = rowCount(n);
    const std::vector<unsigned> heights = columnHeights(n);

    std::vector<std::wstring> grid(rows, std::wstring(width, L' '));
    std::vector<std::vector<bool>> filled(rows, std::vector<bool>(width, false));

    unsigned pos = 0;
    for (int c = static_cast<int>(width) - 1; c >= 0; --c) {
        for (unsigned r = 0; r < heights[c]; ++r) {
            if (pos >= n)
                throw BetaError("Шифртекст не соответствует ключу");
            grid[r][c] = src[pos++];
            filled[r][c] = true;
        }
    }
    if (pos != n)
        throw BetaError("Шифртекст не соответствует ключу");

    std::wstring out;
    out.reserve(n);
    for (unsigned r = 0; r < rows; ++r)
        for (unsigned c = 0; c < width; ++c)
            if (filled[r][c])
                out.push_back(grid[r][c]);

    return out;
}
