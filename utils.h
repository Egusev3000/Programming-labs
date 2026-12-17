#ifndef UTILS_H
#define UTILS_H

/**
 * @brief Безопасно считывает целое число из стандартного потока ввода.
 * @return Корректное целое число типа int.
 */
int getSafeInput();

/**
 * @brief Очищает видимую область консоли под текущий размер окна и ставит курсор наверх.
 */
void clearScreen();

/**
 * @brief Вычисляет длину нуль-терминированной строки без использования strlen.
 * @param str Указатель на начало строки.
 * @return Длина строки в байтах до символа '\0'.
 */
int manualStrLen(const char* str);

/**
 * @brief Создаёт динамическую копию строки через new[] без использования strcpy.
 * @param source Исходная строка.
 * @return Указатель на новую строку в динамической памяти или nullptr при ошибке.
 */
char* manualStrDup(const char* source);

/**
 * @brief Лексикографически сравнивает две строки без использования strcmp.
 * @param lhs Первая строка.
 * @param rhs Вторая строка.
 * @return 0 при равенстве, < 0 если lhs < rhs, > 0 если lhs > rhs.
 */
int manualStrCmp(const char* lhs, const char* rhs);

#endif // UTILS_H
