#include "lab1.h"
#include "lab2.h"
#include "utils.h"
#include <iostream>

#ifdef _WIN32
#include <windows.h>
#endif

/**
 * @brief Выводит главное меню выбора лабораторных работ проекта.
 */
void printMainMenu() {
    clearScreen();
    std::cout << "====================================\n"
              << "      ГЛАВНОЕ МЕНЮ ПРОЕКТА          \n"
              << "====================================\n"
              << " 1: Лабораторная работа №1\n"
              << " 2: Лабораторная работа №2\n"
              << " 0: Выход из программы\n"
              << "====================================\n"
              << "Выберите номер лабораторной работы: ";
}

/**
 * @brief Точка входа в консольное приложение лабораторных работ.
 * @return Код завершения программы (0 при штатном выходе).
 */
int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
    setlocale(LC_ALL, ".UTF-8");

    while (true) {
        printMainMenu();
        const int choice = getSafeInput();

        switch (choice) {
            case 0:
                std::cout << "Программа завершена.\n";
                return 0;
            case 1:
                std::cout << '\n';
                runLab1();
                break;
            case 2:
                std::cout << '\n';
                runLab2();
                break;
            default:
                std::cout << "Ошибка: такой лабораторной работы не существует. Попробуйте снова.\n\n";
                break;
        }
    }
}
