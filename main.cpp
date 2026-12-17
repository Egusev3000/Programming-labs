#include "lab1.h"
#include "lab2.h"
#include "lab3.h"
#include "lab4.h"
#include "lab5.h"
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
              << " 3: Лабораторная работа №3\n"
              << " 4: Лабораторная работа №4\n"
              << " 5: Лабораторная работа №5\n"
              << " 0: Выход из программы\n"
              << "====================================\n"
              << "Выберите номер лабораторной работы: ";
}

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
                runLab1();
                break;
            case 2:
                runLab2();
                break;
            case 3:
                runLab3();
                break;
            case 4:
                runLab4();
                break;
            case 5:
                runLab5();
                break;
            default:
                std::cout << "Ошибка: такой лабораторной работы не существует.\n";
                break;
        }
    }
}
