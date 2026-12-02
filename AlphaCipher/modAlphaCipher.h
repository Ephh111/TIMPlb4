/**
 * @file modAlphaCipher.h
 * @brief Заголовочный файл для шифра Гронсфельда.
 * @author Трубанова В.И.
 * @version 1.0
 * @date 29.11.26
 * @warning Учебный пример. Работает только с русским алфавитом.
 */

#pragma once
#include <vector>
#include <string>
#include <map>
#include <stdexcept>

/** 
 * @brief Класс для выброса исключений при ошибках шифрования.
 */
class cipher_error : public std::invalid_argument {
public:
    /** @brief Конструктор ошибки (строка) */
    explicit cipher_error(const std::string& what_arg) : std::invalid_argument(what_arg) {}
    /** @brief Конструктор ошибки (си-строка) */
    explicit cipher_error(const char* what_arg) : std::invalid_argument(what_arg) {}
};

/**
 * @brief Класс шифра Гронсфельда.
 * @details Ключ задается в конструкторе. Для работы используются методы encrypt и decrypt.
 */
class modAlphaCipher {
private:
    std::wstring numAlpha = L"АБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ"; ///< Русский алфавит
    std::map<wchar_t, int> alphaNum; ///< Словарь для перевода буквы в число
    std::vector<int> key; ///< Числовой ключ

    std::vector<int> convert(const std::wstring& s); ///< Строка -> вектор чисел
    std::wstring convert(const std::vector<int>& v); ///< Вектор чисел -> строка

    std::wstring getValidKey(const std::wstring& s); ///< Проверка ключа
    std::wstring getValidOpenText(const std::wstring& s); ///< Проверка открытого текста
    std::wstring getValidCipherText(const std::wstring& s); ///< Проверка шифротекста

public:
    modAlphaCipher() = delete; ///< Запрет конструктора по умолчанию
    
    /**
     * @brief Конструктор с ключом
     * @param skey Ключ шифрования
     * @throw cipher_error Если ключ пустой или слабый
     */
    modAlphaCipher(const std::wstring& skey);

    /**
     * @brief Зашифровать текст
     * @param open_text Открытый текст
     * @return Зашифрованная строка
     * @throw cipher_error Если текст пустой
     */
    std::wstring encrypt(const std::wstring& open_text);

    /**
     * @brief Расшифровать текст
     * @param cipher_text Шифротекст
     * @return Расшифрованная строка
     * @throw cipher_error Если текст пустой или невалидный
     */
    std::wstring decrypt(const std::wstring& cipher_text);
};
