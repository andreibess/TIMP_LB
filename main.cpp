#include <UnitTest++/UnitTest++.h>
#include <string>
#include "modeAlphaCipher.h"
#include "modeBetaCipher.h"

using namespace std;

// Тесты для modAlphaCipher

SUITE(GronsfeldKeyTest) {
    TEST(ValidKey) {
        modAlphaCipher c(L"БВГ");
        CHECK(c.encrypt(L"А") == L"Б");
    }
    TEST(LongKey) {
        modAlphaCipher c(L"БВГДЕЖЗИЙК");
        CHECK(c.encrypt(L"А") == L"Б");
    }
    TEST(LowCaseKey) {
        modAlphaCipher c(L"бвг");
        CHECK(c.encrypt(L"А") == L"Б");
    }
    TEST(DigitsInKey) {
        CHECK_THROW(modAlphaCipher c(L"Б1"), CipherError);
    }
    TEST(PunctuationInKey) {
        CHECK_THROW(modAlphaCipher c(L"Б,В"), CipherError);
    }
    TEST(WhitespaceInKey) {
        CHECK_THROW(modAlphaCipher c(L"Б  В"), CipherError);
    }
    TEST(EmptyKey) {
        CHECK_THROW(modAlphaCipher c(L""), CipherError);
    }
    TEST(WeakKey) {
        CHECK_THROW(modAlphaCipher c(L"ААА"), CipherError);
    }
}

SUITE(GronsfeldEncryptTest) {
    TEST(UpCaseString) {
        modAlphaCipher c(L"Б");
        CHECK(c.encrypt(L"АБВ") == L"БВГ");
    }
    TEST(LowCaseString) {
        modAlphaCipher c(L"Б");
        CHECK(c.encrypt(L"абв") == L"БВГ");
    }
    TEST(StringWithWhitspaceAndPunct) {
        modAlphaCipher c(L"Б");
        CHECK(c.encrypt(L"А, Б! В?") == L"БВГ");
    }
    TEST(StringWithNumbers) {
        modAlphaCipher c(L"Б");
        CHECK(c.encrypt(L"А1Б2В3") == L"БВГ");
    }
    TEST(EmptyString) {
        modAlphaCipher c(L"Б");
        CHECK_THROW(c.encrypt(L""), CipherError);
    }
    TEST(NoAlphaString) {
        modAlphaCipher c(L"Б");
        CHECK_THROW(c.encrypt(L"123+456"), CipherError);
    }
    TEST(MaxShiftKey) {
        modAlphaCipher c(L"Я");
        CHECK(c.encrypt(L"АБВ") == L"ЯАБ");
    }
}

SUITE(GronsfeldDecryptTest) {
    TEST(UpCaseString) {
        modAlphaCipher c(L"Б");
        CHECK(c.decrypt(L"БВГ") == L"АБВ");
    }
    TEST(LowCaseString) {
        modAlphaCipher c(L"Б");
        CHECK(c.decrypt(L"бвг") == L"АБВ");
    }
    TEST(WhitespaceString) {
        modAlphaCipher c(L"Б");
        CHECK_THROW(c.decrypt(L"А Б"), CipherError);
    }
    TEST(DigitsString) {
        modAlphaCipher c(L"Б");
        CHECK_THROW(c.decrypt(L"А1Б"), CipherError);
    }
    TEST(PunctString) {
        modAlphaCipher c(L"Б");
        CHECK_THROW(c.decrypt(L"А,Б"), CipherError);
    }
    TEST(EmptyString) {
        modAlphaCipher c(L"Б");
        CHECK_THROW(c.decrypt(L""), CipherError);
    }
    TEST(MaxShiftKey) {
        modAlphaCipher c(L"Я");
        CHECK(c.decrypt(L"ЯАБ") == L"АБВ");
    }
}

// Тесты для modeBetaCipher

struct BetaFixture {
    modeBetaCipher* p;
    BetaFixture() { p = new modeBetaCipher(3); }
    ~BetaFixture() { delete p; }
};

SUITE(BetaConstructorTest) {
    TEST(ValidKey) {
        modeBetaCipher c(3);
        CHECK(true);
    }
    TEST(InvalidKeyOne) {
        CHECK_THROW(modeBetaCipher c(1), BetaError);
    }
    TEST(InvalidKeyZero) {
        CHECK_THROW(modeBetaCipher c(0), BetaError);
    }
}

SUITE(BetaEncryptTest) {
    TEST_FIXTURE(BetaFixture, ExactMultiple) {
        CHECK(p->encrypt(L"АБВГДЕ") == L"ВЕБДАГ");
    }
    TEST_FIXTURE(BetaFixture, NotExactMultiple) {
        CHECK(p->encrypt(L"АБВГД") == L"ВБДАГ");
    }
    TEST_FIXTURE(BetaFixture, EmptyText) {
        CHECK_THROW(p->encrypt(L""), BetaError);
    }
    TEST_FIXTURE(BetaFixture, TextShorterThanKey) {
        modeBetaCipher c2(5);
        CHECK_THROW(c2.encrypt(L"АБВ"), BetaError);
    }
}

SUITE(BetaDecryptTest) {
    TEST_FIXTURE(BetaFixture, ExactMultiple) {
        CHECK(p->decrypt(L"ВЕБДАГ") == L"АБВГДЕ");
    }
    TEST_FIXTURE(BetaFixture, NotExactMultiple) {
        CHECK(p->decrypt(L"ВБДАГ") == L"АБВГД");
    }
    TEST_FIXTURE(BetaFixture, EmptyText) {
        CHECK_THROW(p->decrypt(L""), BetaError);
    }
    TEST_FIXTURE(BetaFixture, TextShorterThanKey) {
        modeBetaCipher c2(5);
        CHECK_THROW(c2.decrypt(L"АБВ"), BetaError);
    }
}

// Точка входа UnitTest++
int main(int argc, char** argv) {
    (void)argc; (void)argv;
    std::locale::global(std::locale("ru_RU.UTF-8"));
    return UnitTest::RunAllTests();
}

