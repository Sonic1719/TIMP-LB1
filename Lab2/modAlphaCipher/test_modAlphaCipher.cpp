#include <UnitTest++/UnitTest++.h>
#include "modAlphaCipher.h"
#include <locale>
#include <codecvt>
#include <string>

std::string to_str(const std::wstring& ws)
{
    std::wstring_convert<std::codecvt_utf8<wchar_t>> conv;
    return conv.to_bytes(ws);
}

struct KeyB_fixture {
    modAlphaCipher * p;
    KeyB_fixture()
    {
        p = new modAlphaCipher(L"Б");
    }
    ~KeyB_fixture()
    {
        delete p;
    }
};

SUITE(KeyTest)
{
    TEST(ValidKey) {
        CHECK_EQUAL("БВГБВ", to_str(modAlphaCipher(L"БВГ").encrypt(L"ААААА")));
    }
    TEST(LongKey) {
        CHECK_EQUAL("БВГДЕ", to_str(modAlphaCipher(L"БВГДЕЁЖЗИЙК").encrypt(L"ААААА")));
    }
    TEST(LowCaseKey) {
        CHECK_EQUAL("БВГБВ", to_str(modAlphaCipher(L"бвг").encrypt(L"ААААА")));
    }
    TEST(DigitsInKey) {
        CHECK_THROW(modAlphaCipher cp(L"Б1"), cipher_error);
    }
    TEST(PunctuationInKey) {
        CHECK_THROW(modAlphaCipher cp(L"Б,В"), cipher_error);
    }
    TEST(WhitespaceInKey) {
        CHECK_THROW(modAlphaCipher cp(L"Б В"), cipher_error);
    }
    TEST(EmptyKey) {
        CHECK_THROW(modAlphaCipher cp(L""), cipher_error);
    }
    TEST(WeakKey) {
        CHECK_THROW(modAlphaCipher cp(L"ААА"), cipher_error);
    }
}

SUITE(EncryptTest)
{
    TEST_FIXTURE(KeyB_fixture, UpCaseString) {
        CHECK_EQUAL("РСЙГЁУНЙС", to_str(p->encrypt(L"ПРИВЕТМИР")));
    }
    TEST_FIXTURE(KeyB_fixture, LowCaseString) {
        CHECK_EQUAL("РСЙГЁУНЙС", to_str(p->encrypt(L"приветмир")));
    }
    TEST_FIXTURE(KeyB_fixture, StringWithWhitspaceAndPunct) {
        CHECK_EQUAL("РСЙГЁУНЙС", to_str(p->encrypt(L"ПРИВЕТ, МИР!!!")));
    }
    TEST_FIXTURE(KeyB_fixture, StringWithNumbers) {
        CHECK_EQUAL("ТОПГЬНДПЕПН", to_str(p->encrypt(L"С Новым 2026 Годом")));
    }
    TEST_FIXTURE(KeyB_fixture, EmptyString) {
        CHECK_THROW(p->encrypt(L""), cipher_error);
    }
    TEST_FIXTURE(KeyB_fixture, NoAlphaString) {
        CHECK_THROW(p->encrypt(L"1234+8765=9999"), cipher_error);
    }
    TEST(MaxShiftKey) {
        CHECK_EQUAL("ОПЗБДСЛЗП", to_str(modAlphaCipher(L"Я").encrypt(L"ПРИВЕТМИР")));
    }
}

SUITE(DecryptText)
{
    TEST_FIXTURE(KeyB_fixture, UpCaseString) {
        CHECK_EQUAL("ПРИВЕТМИР", to_str(p->decrypt(L"РСЙГЁУНЙС")));
    }
    TEST_FIXTURE(KeyB_fixture, LowCaseString) {
        CHECK_THROW(p->decrypt(L"рсйГЁУНЙС"), cipher_error);
    }
    TEST_FIXTURE(KeyB_fixture, WhitespaceString) {
        CHECK_THROW(p->decrypt(L"РСЙГЁУ НЙС"), cipher_error);
    }
    TEST_FIXTURE(KeyB_fixture, DigitsString) {
        CHECK_THROW(p->decrypt(L"ТОПГЬН2026ДПЕПН"), cipher_error);
    }
    TEST_FIXTURE(KeyB_fixture, PunctString) {
        CHECK_THROW(p->decrypt(L"РСЙГЁУ,НЙС"), cipher_error);
    }
    TEST_FIXTURE(KeyB_fixture, EmptyString) {
        CHECK_THROW(p->decrypt(L""), cipher_error);
    }
    TEST(MaxShiftKey) {
        CHECK_EQUAL("ПРИВЕТМИР", to_str(modAlphaCipher(L"Я").decrypt(L"ОПЗБДСЛЗП")));
    }
}

int main(int argc, char **argv)
{
    setlocale(LC_ALL, "ru_RU.UTF-8");
    return UnitTest::RunAllTests();
}
