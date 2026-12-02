/** @file
 * @author Сараева С.М.
 * @version 1.0
 * @date 2026
 * @copyright ИБСТ ПГУ
 * @warning Это учебный пример
 * @brief Заголовочный файл для модуля TableCipher
 */

#pragma once
#include <string>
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

/** @brief Шифрование методом табличной маршрутной перестановки
 * @details Ключ устанавливается в конструкторе.
 * Для зашифровывания и расшифровывания есть методы encrypt и decrypt.
 */
class TableCipher
{
private:
    int key; ///< ключ

    /**
     * @brief Валидация ключа
     * @param key Ключ
     * @param text Текст
     * @return Валидный ключ
     * @throw cipher_error, если размер ключа превышает длину текста
     */
    int getValidKey(int key, const std::wstring& text);

    /**
     * @brief Валидация открытого текста
     * @param s Открытый текст
     * @return Валидный открытый текст
     * @throw cipher_error, если текст пустой
     */
    std::wstring getValidOpenText(const std::wstring& s);

    /**
     * @brief Валидация зашифрованного текста
     * @param s Зашифрованный текст
     * @return Валидный зашифрованный текст
     * @throw cipher_error, если текст пустой
     */
    std::wstring getValidCipherText(const std::wstring& s);

public:
    TableCipher() = delete; ///< конструктор без параметров

    /**
     * @brief Конструктор для установки ключа
     * @param key Количество столбцов таблицы
     * @throw cipher_error, если ключ меньше или равен 0
     */
    TableCipher(int key);

    /**
     * @brief Зашифровывание
     * @param text Открытый текст. Не должен быть пустой строкой.
     * @return Зашифрованная строка
     * @throw cipher_error, если текст пустой или ключ больше длины текста
     */
    std::wstring encrypt(const std::wstring& text);

    /**
     * @brief Расшифровывание
     * @param encrypted_text Зашифрованная строка
     * @return Расшифрованная строка
     * @throw cipher_error, если текст пустой или ключ больше длины текста
     */
    std::wstring decrypt(const std::wstring& encrypted_text);
};
