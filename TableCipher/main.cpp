/**
 * @file main.cpp
 * @brief Главный файл. Тестирует шифр перестановки.
 */

#include <iostream>
#include <clocale>
#include "transpositionCipher.h"
using namespace std;

/**
 * @brief Функция для тестирования шифра.
 * @param Text Открытый текст.
 * @param key Ключ (целое число).
 * @param destructCipherText Флаг для намеренного искажения шифротекста.
 */
void proverka(const wstring& Text, int key, bool destructCipherText = false) {
    try {
        wstring cipherText;
        wstring decryptedText;
        transpositionCipher cipher(key);

        cipherText = cipher.encrypt(Text);

        if (destructCipherText)
            cipherText.front() = towlower(cipherText.front());

        decryptedText = cipher.decrypt(cipherText);

        wcout << L"key=" << key << endl;
        wcout << Text << endl;
        wcout << cipherText << endl;
        wcout << decryptedText << endl;

        // Очищаем исходный текст для сравнения
        wstring clean;
        for (auto c : Text)
            if (iswalpha(c)) clean.push_back(towupper(c));

        if (clean == decryptedText)
            wcout << L"Ok\n";
        else
            wcout << L"Err\n";
    }
    catch (const cipher_error& e) {
        wcerr << L"Error: " << e.what() << endl;
    }
}

/**
 * @brief Точка входа в программу.
 * @return Код возврата.
 */
int main() {
    setlocale(LC_ALL, "");

    proverka(L"ПРИВЕТ", 3);
    proverka(L"привет", 3);
    proverka(L"НЕ ЗНАЮ", 3);
    proverka(L"НОЛЬ", 0);
    proverka(L"ОТРИЦ", -2);
    proverka(L"ОДИН", 1);  
    proverka(L"МАЛО", 12);
    proverka(L"", 3);
    proverka(L"1267", 3);

    return 0;
}
