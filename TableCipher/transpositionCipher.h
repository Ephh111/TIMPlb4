/**
 * @file transpositionCipher.h
 * @brief Заголовочный файл для шифра перестановки.
 * @author Трубанова В.И.
 * @version 1.0
 * @date 29.11.26
 * @warning Учебный пример. Работает с русским алфавитом
 */

#pragma once
#include <string>
#include <stdexcept>

/** 
 * @brief Класс для выброса исключений при ошибках шифрования.
 */
class cipher_error : public std::invalid_argument {
public:
    /** @brief Конструктор ошибки (std::string) */
    explicit cipher_error(const std::string& what_arg) : std::invalid_argument(what_arg) {}
    /** @brief Конструктор ошибки (C-строка) */
    explicit cipher_error(const char* what_arg) : std::invalid_argument(what_arg) {}
};

/**
 * @brief Класс шифра перестановки.
 * @details Ключ (целое число) задается в конструкторе. 
 * Шифрование выполняется путем записи текста в таблицу и чтения по столбцам снизу вверх.
 */
class transpositionCipher {
private:
    int key; ///< Ключ шифрования (размер таблицы)

    /**
     * @brief Проверка и нормализация открытого текста.
     * @param s Исходный текст.
     * @return Текст только из заглавных букв.
     * @throw cipher_error Если после очистки текст пуст.
     */
    std::wstring getValidOpenText(const std::wstring& s);

    /**
     * @brief Проверка шифротекста.
     * @param s Исходный шифротекст.
     * @return Валидный шифротекст.
     * @throw cipher_error Если текст пуст или содержит недопустимые символы.
     */
    std::wstring getValidCipherText(const std::wstring& s);

public:
    transpositionCipher() = delete; ///< Запрет конструктора по умолчанию

    /**
     * @brief Конструктор с ключом.
     * @param skey Ключ шифрования (целое число > 1).
     * @throw cipher_error Если ключ <= 0 или равен 1.
     */
    transpositionCipher(int skey);

    /**
     * @brief Зашифровать текст.
     * @param open_text Открытый текст.
     * @return Зашифрованная строка.
     * @throw cipher_error Если ключ больше или равен длине текста.
     */
    std::wstring encrypt(const std::wstring& open_text);

    /**
     * @brief Расшифровать текст.
     * @param cipher_text Шифротекст.
     * @return Расшифрованная строка.
     * @throw cipher_error Если ключ больше или равен длине текста.
     */
    std::wstring decrypt(const std::wstring& cipher_text);
};
