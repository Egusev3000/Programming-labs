#include "lab3_task2.h"
#include "utils.h"
#include <iostream>
#include <new>

namespace {

    constexpr int CAESAR_KEY = 7; ///< Ключ шифра Цезаря согласно варианту 12

/**
 * @brief Безопасно освобождает динамический массив символов и обнуляет указатель.
 * @param str Ссылка на указатель для защиты от двойного удаления.
 */
    void safeDeleteString(char*& str) {
        if (str != nullptr) {
            delete[] str;
            str = nullptr;
        }
    }

/**
 * @brief Считывает строку произвольной длины в динамический буфер с авторасширением.
 * @param prompt Приглашение ко вводу.
 * @return Указатель на динамическую строку или nullptr при сбое выделения памяти.
 */
    char* readDynamicLine(const char* prompt) {
        while (true) {
            std::cout << prompt;
            int capacity = 32;
            int length = 0;
            char* buffer = new (std::nothrow) char[capacity];
            if (buffer == nullptr) {
                std::cout << "Критическая ошибка: не удалось выделить память.\n";
                return nullptr;
            }

            bool hasVisible = false;
            char ch = '\0';
            while (std::cin.get(ch) && ch != '\n') {
                if (length + 1 >= capacity) {
                    const int newCapacity = capacity * 2;
                    char* newBuffer = new (std::nothrow) char[newCapacity];
                    if (newBuffer == nullptr) {
                        safeDeleteString(buffer);
                        std::cout << "Критическая ошибка: не удалось расширить буфер.\n";
                        return nullptr;
                    }
                    for (int i = 0; i < length; ++i) {
                        *(newBuffer + i) = *(buffer + i);
                    }
                    safeDeleteString(buffer);
                    buffer = newBuffer;
                    capacity = newCapacity;
                }
                *(buffer + length) = ch;
                ++length;
                if (ch != ' ' && ch != '\t') {
                    hasVisible = true;
                }
            }
            *(buffer + length) = '\0';

            if (hasVisible) {
                return buffer;
            }
            safeDeleteString(buffer);
            std::cout << "Ошибка: строка не должна быть пустой.\n";
        }
    }

/**
 * @brief Выполняет шифрование/расшифровку Цезаря с использованием арифметики указателей.
 * @details Поддерживает латиницу (A-Z, a-z) и двухбайтовые символы кириллицы UTF-8.
 * @param source Указатель на исходную строку.
 * @param shift Величина циклического сдвига (+7 или -7).
 * @return Динамически выделенная преобразованная строка.
 */
    char* caesarTransform(const char* source, int shift) {
        if (source == nullptr) {
            return nullptr;
        }
        const int len = manualStrLen(source);
        char* result = new (std::nothrow) char[len + 1];
        if (result == nullptr) {
            return nullptr;
        }

        const char* srcPtr = source;
        char* dstPtr = result;

        while (*srcPtr != '\0') {
            const unsigned char c = static_cast<unsigned char>(*srcPtr);

            if (c >= 'A' && c <= 'Z') {
                const int offset = ((c - 'A' + shift) % 26 + 26) % 26;
                *dstPtr = static_cast<char>('A' + offset);
                ++srcPtr;
                ++dstPtr;
            } else if (c >= 'a' && c <= 'z') {
                const int offset = ((c - 'a' + shift) % 26 + 26) % 26;
                *dstPtr = static_cast<char>('a' + offset);
                ++srcPtr;
                ++dstPtr;
            } else if ((c == 0xD0 || c == 0xD1) && *(srcPtr + 1) != '\0') {
                const unsigned char c2 = static_cast<unsigned char>(*(srcPtr + 1));
                int alphaIdx = -1;
                bool isUpper = false;

                if (c == 0xD0 && c2 >= 0x90 && c2 <= 0xAF) {
                    alphaIdx = c2 - 0x90;
                    isUpper = true;
                } else if (c == 0xD0 && c2 >= 0xB0 && c2 <= 0xBF) {
                    alphaIdx = c2 - 0xB0;
                } else if (c == 0xD1 && c2 >= 0x80 && c2 <= 0x8F) {
                    alphaIdx = 16 + (c2 - 0x80);
                }

                if (alphaIdx != -1) {
                    const int shifted = ((alphaIdx + shift) % 32 + 32) % 32;
                    if (isUpper) {
                        *dstPtr = static_cast<char>(0xD0);
                        *(dstPtr + 1) = static_cast<char>(0x90 + shifted);
                    } else if (shifted < 16) {
                        *dstPtr = static_cast<char>(0xD0);
                        *(dstPtr + 1) = static_cast<char>(0xB0 + shifted);
                    } else {
                        *dstPtr = static_cast<char>(0xD1);
                        *(dstPtr + 1) = static_cast<char>(0x80 + (shifted - 16));
                    }
                    srcPtr += 2;
                    dstPtr += 2;
                } else {
                    *dstPtr = *srcPtr;
                    ++srcPtr;
                    ++dstPtr;
                }
            } else {
                *dstPtr = *srcPtr;
                ++srcPtr;
                ++dstPtr;
            }
        }
        *dstPtr = '\0';
        return result;
    }

} // namespace

void runLab3Task2() {
    clearScreen();
    std::cout << "=== ЗАДАЧА 2. ШИФРОВАЛЬЩИК СЕКРЕТНЫХ СООБЩЕНИЙ ===\n";
    std::cout << "Фиксированный ключ шифра Цезаря (Вариант 12): " << CAESAR_KEY << "\n\n";

    char* inputStr = readDynamicLine("Введите секретное сообщение: ");
    if (inputStr == nullptr) {
        return;
    }

    const int length = manualStrLen(inputStr);
    char* originalCopy = manualStrDup(inputStr);
    safeDeleteString(inputStr);

    if (originalCopy == nullptr) {
        std::cout << "Ошибка: не удалось выделить память под копию строки.\n";
        return;
    }

    char* encrypted = caesarTransform(originalCopy, CAESAR_KEY);
    if (encrypted == nullptr) {
        safeDeleteString(originalCopy);
        std::cout << "Ошибка: не удалось выделить память под зашифрованную строку.\n";
        return;
    }

    char* decrypted = caesarTransform(encrypted, -CAESAR_KEY);
    if (decrypted == nullptr) {
        safeDeleteString(originalCopy);
        safeDeleteString(encrypted);
        std::cout << "Ошибка: не удалось выделить память под расшифрованную строку.\n";
        return;
    }

    const bool isVerified = (manualStrCmp(originalCopy, decrypted) == 0);

    std::cout << "\n--- Результаты криптографической обработки ---\n";
    std::cout << "Длина строки (в байтах): " << length << '\n';
    std::cout << "Исходная строка:         " << originalCopy << '\n';
    std::cout << "Зашифрованная (+7):      " << encrypted << '\n';
    std::cout << "Расшифрованная (-7):     " << decrypted << '\n';
    std::cout << "Проверка целостности:    "
              << (isVerified ? "УСПЕШНО (строки полностью совпадают)" : "ОШИБКА") << '\n';

    safeDeleteString(originalCopy);
    safeDeleteString(encrypted);
    safeDeleteString(decrypted);
}
