#pragma once
#include <string>
#include <vector>
#include <map>
#include <stdexcept>

// Собственное исключение модуля
class CipherError : public std::runtime_error {
public:
    explicit CipherError(const std::string& msg) : std::runtime_error(msg) {}
};

class modAlphaCipher {
public:
    explicit modAlphaCipher(const std::wstring& rawKey);

    std::wstring encrypt(const std::wstring& src) const;
    std::wstring decrypt(const std::wstring& src) const;

private:
    static const std::wstring ALPHABET;
    std::map<wchar_t, int> index_of;
    std::vector<int> key_code;

    static std::wstring normalizeKey(const std::wstring& raw);
    static std::wstring normalizeOpen(const std::wstring& raw);
    static std::wstring normalizeCipher(const std::wstring& raw);

    std::vector<int> toCodes(const std::wstring& s) const;
    std::wstring toText(const std::vector<int>& codes) const;
};
