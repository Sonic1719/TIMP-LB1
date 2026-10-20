#include "TableCipher.h"
#include <iostream>
#include <locale>
#include <string>

using namespace std;

TableCipher::TableCipher(int key) {
	if (key <= 0) {
		throw cipher_error("Invalid key: must be greater than 0");
	}
	this->key = key;
}

std::wstring TableCipher::encrypt(const std::wstring& text)
{
	std::wstring valid_text = getValidOpenText(text);
	getValidKey(this->key, valid_text);
    int rows;
    if(valid_text.length() % key != 0) {
        rows = valid_text.length() / key + 1; // Если текст делится с остатком, добавляем еще одну строку
    } else {
        rows = valid_text.length() / key; // Если делится нацело
    }

    wchar_t table[rows][key];

    int index = 0; 
    for(int i = 0; i < rows; i++) {       // Цикл по строкам
        for(int j = 0; j < key; j++) {    // Цикл по столбцам
            if(index < valid_text.length()) {
                table[i][j] = valid_text[index++]; 
            } else {
                table[i][j] = L' '; 
            }
        }
    }

    std::wstring encrypted_text;

    for(int i = key - 1; i >= 0; i--) {
        for(int j = 0; j < rows; j++) { // Внутренний цикл идет по строкам сверху вниз
            encrypted_text += table[j][i]; // Дописываем символ в шифротекст
        }
    }
    return encrypted_text;
}

std::wstring TableCipher::decrypt(const std::wstring& encrypted_text)
{
	std::wstring valid_text = getValidCipherText(encrypted_text);
	getValidKey(this->key, valid_text);
    int rows;
    if(valid_text.length() % key != 0) {
        rows = valid_text.length() / key + 1;
    } else {
        rows = valid_text.length() / key;
    }

    wchar_t table[rows][key];
	for (int r = 0; r < rows; r++){
		for (int c = 0; c < key; c++){
			table[r][c] = L'\0';
		}
	}
    int index = 0;
    for(int i = key - 1; i >= 0; i--) {    // Идем по столбцам с конца
        for(int j = 0; j < rows; j++) {    // Сверху вниз
            if(index < valid_text.length()) {
                table[j][i] = valid_text[index++]; 
            }
        }
    }

    std::wstring decrypted_text;
    index = 0;
    for(int i = 0; i < rows; i++) {
        for(int j = 0; j < key; j++) {
            decrypted_text += table[i][j];
        }
    }
    return decrypted_text;
}

void TableCipher::getValidKey(int key, const std::wstring& text) {
	if (key > text.length()) {
		throw cipher_error("Invalid key: number of columns exceeds text length");
	}
}

std::wstring TableCipher::getValidOpenText(const std::wstring& s) {
	if (s.empty()) {
		throw cipher_error("Empty open text");
	}
	return s;
}

std::wstring TableCipher::getValidCipherText(const std::wstring& s) {
	if (s.empty()) {
		throw cipher_error("Empty cipher text");
	}
	return s;
}