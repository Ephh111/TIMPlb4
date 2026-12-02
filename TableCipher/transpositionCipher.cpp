/**
 * @file transpositionCipher.cpp
 * @brief Реализация методов класса transpositionCipher.
 */

#include "transpositionCipher.h"
#include <cwctype>

/**
 * @brief Конструктор класса transpositionCipher.
 * @details Проверяет корректность ключа.
 * @param skey Ключ шифрования.
 * @throw cipher_error Если ключ невалидный.
 */
transpositionCipher::transpositionCipher(int skey) {
    if (skey <= 0)
        throw cipher_error("Invalid key: key must be positive");
    if (skey == 1)
        throw cipher_error("Weak key: key=1 does not provide encryption");
    key = skey;
}

/**
 * @brief Зашифровать открытый текст.
 * @details Записывает текст в таблицу и считывает по столбцам справа налево.
 * @param open_text Открытый текст.
 * @return Зашифрованная строка.
 * @throw cipher_error Если ключ >= длины текста.
 */
std::wstring transpositionCipher::encrypt(const std::wstring& open_text) {
    std::wstring s = getValidOpenText(open_text);

    int n = s.length();
    if (key >= n)
        throw cipher_error("Weak key: key >= text length");

    int rows = (n + key - 1) / key;

    while ((int)s.length() < rows * key)
        s.push_back(L' ');

    std::wstring result;
    for (int col = key - 1; col >= 0; col--)
        for (int row = 0; row < rows; row++)
            result.push_back(s[row * key + col]);

    return result;
}

/**
 * @brief Расшифровать шифротекст.
 * @details Восстанавливает таблицу, записывая символы по столбцам справа налево, затем читает построчно.
 * @param cipher_text Шифротекст.
 * @return Расшифрованная строка.
 * @throw cipher_error Если ключ >= длины текста.
 */
std::wstring transpositionCipher::decrypt(const std::wstring& cipher_text) {
    std::wstring s = getValidCipherText(cipher_text);

    int n = s.length();
    if (key >= n)
        throw cipher_error("Weak key: key >= text length");

    int rows = (n + key - 1) / key;

    // Создаем пустую таблицу
    std::wstring table(rows * key, L' ');

    // Заполняем таблицу по столбцам справа налево
    int idx = 0;
    for (int col = key - 1; col >= 0; col--)
        for (int row = 0; row < rows; row++)
            if (idx < n)
                table[row * key + col] = s[idx++];

    // Читаем таблицу построчно
    std::wstring result;
    for (int row = 0; row < rows; row++)
        for (int col = 0; col < key; col++)
            result.push_back(table[row * key + col]);

    return result;
}

/**
 * @brief Проверить и нормализовать открытый текст.
 * @details Оставляет только буквы, переводит в верхний регистр.
 * @param s Исходный текст.
 * @return Валидный текст.
 * @throw cipher_error Если после очистки текст пуст.
 */
std::wstring transpositionCipher::getValidOpenText(const std::wstring& s) {
    std::wstring tmp;
    for (auto c : s) {
        if (iswalpha(c)) {
            if (iswlower(c))
                tmp.push_back(towupper(c));
            else
                tmp.push_back(c);
        }
    }
    if (tmp.empty())
        throw cipher_error("Empty open text");
    return tmp;
}

/**
 * @brief Проверить шифротекст.
 * @details Проверяет, что строка не пустая и состоит только из заглавных букв (пробелы допускаются).
 * @param s Исходный шифротекст.
 * @return Валидный шифротекст.
 * @throw cipher_error Если текст пуст или содержит строчные буквы/символы.
 */
std::wstring transpositionCipher::getValidCipherText(const std::wstring& s) {
    if (s.empty())
        throw cipher_error("Empty cipher text");
    for (auto c : s) {
        if (c == L' ')
            continue;
        if (!iswalpha(c) || iswlower(c))
            throw cipher_error(std::string("Invalid cipher text"));
    }
    return s;
}
