/** @file
 * @author Сараева С.М.
 * @version 1.0
 * @date 2026
 * @copyright ИБСТ ПГУ
 * @warning Это учебный пример
 * @brief Заголовочный файл для модуля Гронсвельда
 */

#pragma once
#include <vector>
#include <string>
#include <map>
#include <stdexcept>

/** @brief Класс-исключение cipher_error
 * @details Производный от класса std::invalid_argument
 */
class cipher_error: public std::invalid_argument {
public:
    explicit cipher_error (const std::string& what_arg):
        std::invalid_argument(what_arg) {}
    explicit cipher_error (const char* what_arg):
        std::invalid_argument(what_arg) {}
};

/** @brief Шифрование методом Гронсвельда
 * @details Ключ устанавливается в конструкторе.
 * Для зашифровывания и расшифровывания есть методы encrypt и decrypt.
 * @warning Реализация для русского языка
 */
class modAlphaCipher
{
private:
    std::wstring numAlpha = L"АБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ"; ///< алфавит по порядку
    std::map <wchar_t, int> alphaNum; ///< ассоциативный массив: номер по символу
    std::vector <int> key; ///< ключ

    /**
     * @brief Преобразование: строка-вектор
     * @param s Строка
     * @return Целочисленный вектор
     */
    std::vector<int> convert(const std::wstring& s);

    /**
     * @brief Преобразование: вектор-строка
     * @param v Целочисленный вектор
     * @return Строка
     */
    std::wstring convert(const std::vector<int>& v);

    /**
     * @brief Валидация ключа
     * @param s Ключ
     * @return Валидный ключ в верхнем регистре
     * @throw cipher_error, если ключ пустой, содержит недопустимые символы или вырожденный
     */
    std::wstring getValidKey(const std::wstring & s);

    /**
     * @brief Валидация открытого текста
     * @param s Открытый текст
     * @return Валидный открытый текст
     * @throw cipher_error, если текст пустой
     */
    std::wstring getValidOpenText(const std::wstring & s);

    /**
     * @brief Валидация зашифрованного текста
     * @param s Зашифрованный текст
     * @return Валидный зашифрованный текст
     * @throw cipher_error, если текст пустой или содержит недопустимые символы
     */
    std::wstring getValidCipherText(const std::wstring & s);

public:
    modAlphaCipher() = delete; ///< конструктор без параметров

    /**
     * @brief Конструктор для установки ключа
     * @param skey Ключ
     * @throw cipher_error, если ключ не валидный
     */
    modAlphaCipher(const std::wstring& skey);

    /**
     * @brief Зашифровывание
     * @param open_text Открытый текст. Не должен быть пустой строкой.
     * Строчные символы автоматически преобразуются к прописным.
     * Все НЕ буквы удаляются
     * @return Зашифрованная строка
     * @throw cipher_error, если текст пустой
     */
    std::wstring encrypt(const std::wstring& open_text);

    /**
     * @brief Расшифровывание
     * @param cipher_text Зашифрованная строка
     * @return Расшифрованная строка
     * @throw cipher_error, если текст пустой или содержит недопустимые символы
     */
    std::wstring decrypt(const std::wstring& cipher_text);
};
