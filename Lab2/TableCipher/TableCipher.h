#pragma once
#include <string>
#include <stdexcept>

class cipher_error: public std::invalid_argument {
public:
	explicit cipher_error (const std::string& what_arg):
		std::invalid_argument(what_arg) {}
	explicit cipher_error (const char* what_arg):
		std::invalid_argument(what_arg) {}	
};

class TableCipher
{
private:
    int key;
	void getValidKey(int key, const std::wstring& text);
	std::wstring getValidOpenText(const std::wstring& s);
	std::wstring getValidCipherText(const std::wstring& s);
public:
    TableCipher() = delete; // запрет конструктора по умолчанию
    TableCipher(int key); // конструктор класса
    std::wstring encrypt(const std::wstring& text);
    std::wstring decrypt(const std::wstring& encrypted_text);
};
