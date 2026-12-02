/**
 * @file main.cpp
 * @brief Главный файл программы для тестирования шифра Гронсфельда.
 * @details Содержит функцию proverka для автоматического тестирования
 * различных сценариев (корректные данные, ошибки, пустые строки).
 */

#include <iostream>
#include <clocale>
#include <cwctype>
#include "modAlphaCipher.h"
using namespace std;

/**
 * @brief Функция для проверки работы шифра.
 * @param Text Открытый текст.
 * @param key Ключ шифрования.
 * @param destructCipherText Флаг для намеренного искажения шифротекст.
 */
void proverka(const wstring& Text, const wstring& key, bool destructCipherText = false) {
    try {
        wstring cipherText;
        wstring decryptedText;
        modAlphaCipher cipher(key);
        cipherText = cipher.encrypt(Text);
        if (destructCipherText)
            cipherText.front() = towlower(cipherText.front());
        decryptedText = cipher.decrypt(cipherText);
        wcout << L"key=" << key << endl;
        wcout << Text << endl;
        wcout << cipherText << endl;
        wcout << decryptedText << endl;
        if (Text == decryptedText)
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

    proverka(L"ПРИВЕТ", L"КУК");
    proverka(L"ПРИВЕТ", L"кук");
    proverka(L"ПРОВЕ РКА", L"КЛЮЧ");

    proverka(L"ПУСТО", L"");
    proverka(L"ЦИФРА", L"Э1Х");
    proverka(L"ЗАПЯТАЯ", L"Э,Х"); 
    proverka(L"ПРИВЕТ", L"ААА");     
    proverka(L"", L"ЧТО");          
    proverka(L"1234", L"ЧТО");

    return 0;
}
