#include "modAlphaCipher.h"
#include <cctype>
#include <iostream>
#include <locale>
#include <string>

using namespace std;

bool isValid(const wstring& s)
{
    for(auto c : s) {
        if(!iswalpha(c) || !iswupper(c)) {
            return false;
        }
    }
    return true;
}
int main(int argc, char** argv)
{
    setlocale(LC_ALL, "ru_RU.UTF-8");
    wstring key;
    wstring text;
    unsigned op;

    wcout << L"Введите ключ: ";
    wcin >> key;
	
	try {
		modAlphaCipher cipher(key);
		wcout << L"Ключ загружен\n";
	
		do {
			wcout << L"Шифр готов. Выберите операцию (0-выход, 1-зашифровать, 2-расшифровать): ";
			wcin >> op;
		
			if(op > 2) {
				cout << "Неправильная операция\n";
			} else if(op > 0) {
				wcout << L"Введите текст: ";
				wcin.ignore();
				getline(wcin, text);
	 
				try {
					if(op == 1) {
					wcout << L"Зашифрованный текст: " << cipher.encrypt(text) << endl;
					} else {
						wcout << L"Расшифрованный текст: " <<cipher.decrypt(text) << endl;
					}
				} catch (const cipher_error & e) {
					wcerr << L"Ошибка операции: " << e.what() << endl;
				}
			}
		} while(op != 0);
	}catch (const cipher_error & e) {
		wcerr << L"Ошибка инициализации ключа: " << e.what() << endl;
		return 1;
	}
	return 0;
}
