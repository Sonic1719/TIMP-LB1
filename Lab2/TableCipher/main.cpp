#include "TableCipher.h"
#include <iostream>
#include <limits>
#include <locale>
#include <string>

using namespace std;

int main(int argc, char** argv)
{
    setlocale(LC_ALL, "ru_RU.UTF-8");
    int key;
    wstring text;
    unsigned op;

	while(true) { 
		wcout << L"Введите ключ (число столбцов): ";
        if(wcin >> key) {
            wcin.ignore(numeric_limits<streamsize>::max(), L'\n'); 
            break;
        } else {
            wcout << L"Неверный ввод. Ключ должен быть целым числом.\n";
            wcin.clear(); 
            wcin.ignore(numeric_limits<streamsize>::max(), L'\n'); 
        }
    }

    TableCipher* cipher = nullptr;
    try {
        //Если ключ <= 0, сработает catch
        cipher = new TableCipher(key);
        wcout << L"Ключ загружен\n";
    } catch (const cipher_error & e) {
        wcerr << L"Ошибка инициализации ключа: " << e.what() << endl;
        return 1;
    }

    do {
        wcout << L"Шифр готов. Выберите операцию (0-выход, 1-зашифровать, 2-расшифровать, 3-сменить ключ): ";
        if(wcin >> op) {
            wcin.ignore(numeric_limits<streamsize>::max(), L'\n');
            
            try {
                if(op > 3) {
                    wcout << L"Неправильная операция\n";
                } else if(op == 3) {
                    wcout << L"Введите новый ключ: ";
                    if(wcin >> key) {
                        wcin.ignore(numeric_limits<streamsize>::max(), L'\n'); 
                        TableCipher* oldCipher = cipher;
                        cipher = new TableCipher(key); // проверка нового ключа
                        delete oldCipher;
                        wcout << L"Ключ успешно изменён\n";
                    } else {
                        wcout << L"Неверный ввод ключа.\n";
                        wcin.clear();
                        wcin.ignore(numeric_limits<streamsize>::max(), L'\n');
                    }
                } else if(op > 0) { 
                    wcout << L"Введите текст: ";
                    getline(wcin, text); 
                    
                    if(op == 1) {
                        wcout << L"Зашифрованный текст:\n" << cipher->encrypt(text) << endl;
                    } else {
                        wcout << L"Расшифрованный текст:\n" << cipher->decrypt(text) << endl;
                    }
                }
            } catch (const cipher_error & e) {
                // Ловим ошибки: ключ превысил длину текста или текст пустой
                wcerr << L"Ошибка при выполнении операции: " << e.what() << endl;
            }
        } else {
            wcout << L"Неверный ввод операции. Попробуйте снова.\n";
            wcin.clear();
            wcin.ignore(numeric_limits<streamsize>::max(), L'\n');
        }
    } while(op != 0);

    delete cipher;
    return 0;
}