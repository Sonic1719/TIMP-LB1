#include <UnitTest++/UnitTest++.h>
#include "TableCipher.h"
#include <locale>
#include <codecvt>
#include <string>

std::string to_str(const std::wstring& ws)
{
    std::wstring_convert<std::codecvt_utf8<wchar_t>> conv;
    return conv.to_bytes(ws);
}

struct Key3_fixture {
    TableCipher * p;
    Key3_fixture()
    {
        p = new TableCipher(3);
    }
    ~Key3_fixture()
    {
        delete p;
    }
};

SUITE(TableKeyTest)
{
    TEST(ValidKey) {
        CHECK_EQUAL("ИТРРЕИПВМ", to_str(TableCipher(3).encrypt(L"ПРИВЕТМИР")));
    }
    TEST(KeyOne) {
        CHECK_EQUAL("ПРИВЕТ", to_str(TableCipher(1).encrypt(L"ПРИВЕТ")));
    }
    TEST(ZeroKey) {
        CHECK_THROW(TableCipher cp(0), cipher_error);
    }
    TEST(NegativeKey) {
        CHECK_THROW(TableCipher cp(-3), cipher_error);
    }
}

SUITE(TableEncryptTest)
{
    TEST_FIXTURE(Key3_fixture, FullTableString) {
        CHECK_EQUAL("ИТРРЕИПВМ", to_str(p->encrypt(L"ПРИВЕТМИР")));
    }
    TEST(PartialRowString) {
        CHECK_EQUAL("В И РТПЕ", to_str(TableCipher(4).encrypt(L"ПРИВЕТ")));
    }
    TEST_FIXTURE(Key3_fixture, StringWithLowerAndSpace) {
        CHECK_EQUAL("ити рем пв р", to_str(p->encrypt(L"привет мир")));
    }
    TEST(KeyEqualsLength) {
        CHECK_EQUAL("ТЕВИРП", to_str(TableCipher(6).encrypt(L"ПРИВЕТ")));
    }
    TEST(KeyOneEncrypt) {
        CHECK_EQUAL("ПРИВЕТ", to_str(TableCipher(1).encrypt(L"ПРИВЕТ")));
    }
    TEST_FIXTURE(Key3_fixture, EmptyString) {
        CHECK_THROW(p->encrypt(L""), cipher_error);
    }
    TEST(KeyExceedsTextLength) {
        CHECK_THROW(TableCipher(10).encrypt(L"ПРИВЕТ"), cipher_error);
    }
}

SUITE(TableDecryptTest)
{
    TEST_FIXTURE(Key3_fixture, FullTableCipher) {
        CHECK_EQUAL("ПРИВЕТМИР", to_str(p->decrypt(L"ИТРРЕИПВМ")));
    }
    TEST(PartialRowCipher) {
        CHECK_EQUAL("ПРИВЕТ  ", to_str(TableCipher(4).decrypt(L"В И РТПЕ")));
    }
    TEST(KeyEqualsLengthDecrypt) {
        CHECK_EQUAL("ПРИВЕТ", to_str(TableCipher(6).decrypt(L"ТЕВИРП")));
    }
    TEST(KeyOneDecrypt) {
        CHECK_EQUAL("ПРИВЕТ", to_str(TableCipher(1).decrypt(L"ПРИВЕТ")));
    }
    TEST_FIXTURE(Key3_fixture, EmptyCipherString) {
        CHECK_THROW(p->decrypt(L""), cipher_error);
    }
    TEST(KeyExceedsCipherLength) {
        CHECK_THROW(TableCipher(10).decrypt(L"ПРИВЕТ"), cipher_error);
    }
}

int main(int argc, char **argv)
{
    setlocale(LC_ALL, "ru_RU.UTF-8");
    return UnitTest::RunAllTests();
}
