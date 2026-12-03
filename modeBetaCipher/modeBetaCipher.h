#pragma once
#include <string>
#include <stdexcept>
#include <vector>

class BetaError : public std::runtime_error {
public:
    explicit BetaError(const std::string& msg) : std::runtime_error(msg) {}
};

class modeBetaCipher {
public:
    explicit modeBetaCipher(unsigned columns);

    std::wstring encrypt(const std::wstring& src) const;
    std::wstring decrypt(const std::wstring& src) const;

private:
    unsigned width;

    unsigned rowCount(unsigned len) const;
    unsigned shortCols(unsigned len) const;
    std::vector<unsigned> columnHeights(unsigned len) const;
};
