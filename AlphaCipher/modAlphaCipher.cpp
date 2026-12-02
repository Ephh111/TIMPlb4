/**
 * @file modAlphaCipher.cpp
 * @brief Реализация методов класса modAlphaCipher.
 */

#include "modAlphaCipher.h"
#include <cwctype>

/**
 * @brief Конструктор класса modAlphaCipher.
 * @details Заполняет словарь alphaNum, преобразует ключ и проверяет его.
 * @param skey Ключ шифрования.
 * @throw cipher_error Если ключ пустой или слишком слабый.
 */
modAlphaCipher::modAlphaCipher(const std::wstring& skey) {
    for (unsigned i = 0; i < numAlpha.size(); i++) {
        alphaNum[numAlpha[i]] = i;
    }
    key = convert(getValidKey(skey));

    int n = 0;
    for (auto e : key) {
        if (e == 0) n++;
    }
    if (2 * n > (int)key.size())
        throw cipher_error("WeakKey");
}

/**
 * @brief Зашифровать открытый текст.
 * @details Переводит текст в числа, прибавляет ключ по модулю алфавита и возвращает строку.
 * @param open_text Открытый текст.
 * @return Зашифрованная строка.
 * @throw cipher_error Если текст пустой или невалидный.
 */
std::wstring modAlphaCipher::encrypt(const std::wstring& open_text) {
    std::vector<int> work = convert(getValidOpenText(open_text));
    for (unsigned i = 0; i < work.size(); i++) {
        work[i] = (work[i] + key[i % key.size()]) % alphaNum.size();
    }
    return convert(work);
}

/**
 * @brief Расшифровать шифротекст.
 * @details Переводит шифротекст в числа, вычитает ключ по модулю алфавита и возвращает строку.
 * @param cipher_text Зашифрованный текст.
 * @return Расшифрованная строка.
 * @throw cipher_error Если текст пустой или невалидный.
 */
std::wstring modAlphaCipher::decrypt(const std::wstring& cipher_text) {
    std::vector<int> work = convert(getValidCipherText(cipher_text));
    for (unsigned i = 0; i < work.size(); i++) {
        work[i] = (work[i] + alphaNum.size() - key[i % key.size()]) % alphaNum.size();
    }
    return convert(work);
}

/**
 * @brief Преобразовать строку в вектор чисел.
 * @param s Строка для преобразования.
 * @return Вектор индексов букв.
 */
inline std::vector<int> modAlphaCipher::convert(const std::wstring& s) {
    std::vector<int> result;
    for (auto c : s) {
        result.push_back(alphaNum[c]);
    }
    return result;
}

/**
 * @brief Преобразовать вектор чисел в строку.
 * @param v Вектор индексов.
 * @return Строка символов.
 */
inline std::wstring modAlphaCipher::convert(const std::vector<int>& v) {
    std::wstring result;
    for (auto i : v) {
        result.push_back(numAlpha[i]);
    }
    return result;
}

/**
 * @brief Проверить и нормализовать ключ.
 * @details Убирает не-буквы, переводит в верхний регистр.
 * @param s Исходный ключ.
 * @return Валидный ключ.
 * @throw cipher_error Если ключ пуст или содержит недопустимые символы.
 */
std::wstring modAlphaCipher::getValidKey(const std::wstring& s) {
    if (s.empty())
        throw cipher_error("Empty key");
    std::wstring tmp;
    for (auto c : s) {
        if (!iswalpha(c))
            throw cipher_error(std::string("Invalid key: non-alpha character"));
        if (iswlower(c))
            tmp.push_back(towupper(c));
        else
            tmp.push_back(c);
    }
    return tmp;
}

/**
 * @brief Проверить и нормализовать открытый текст.
 * @details Оставляет только буквы, переводит в верхний регистр.
 * @param s Исходный текст.
 * @return Валидный текст.
 * @throw cipher_error Если после очистки текст пуст.
 */
std::wstring modAlphaCipher::getValidOpenText(const std::wstring& s) {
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
 * @details Проверяет, что строка не пустая и состоит только из заглавных букв.
 * @param s Исходный шифротекст.
 * @return Валидный шифротекст.
 * @throw cipher_error Если текст пуст или содержит строчные буквы/символы.
 */
std::wstring modAlphaCipher::getValidCipherText(const std::wstring& s) {
    if (s.empty())
        throw cipher_error("Empty cipher text");
    for (auto c : s) {
        if (!iswalpha(c) || iswlower(c))
            throw cipher_error(std::string("Invalid cipher text"));
    }
    return s;
}
