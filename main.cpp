#include <iostream>
#include "utils.h"
#include "lab1.h"
#include "lab2.h"

/**
 * @brief Выводит глобальное меню выбора лабораторных работ.
 */
void printMainMenu() {
    std::cout << "====================================" << std::endl;
    std::cout << "      ГЛАВНОЕ МЕНЮ ПРОЕКТА          " << std::endl;
    std::cout << "====================================" << std::endl;
    std::cout << " 1: Лабораторная работа №1" << std::endl;
    std::cout << " 2: Лабораторная работа №2" << std::endl;
    std::cout << " 0: Выход из программы" << std::endl;
    std::cout << "=======================================" << std::endl;
    std::cout << "Выберите номер лабораторной работы: ";
}

int main() {
    setlocale(LC_ALL, "Russian");

    while (true) {
        printMainMenu();
        int choice = getSafeInput();

        switch (choice) {
            case 0:
                std::cout << "Программа завершена." << std::endl;
                return 0;
            case 1:
                std::cout << std::endl;
                runLab1();
                break;
            case 2:
                std::cout << std::endl;
                runLab2();
            default:
                std::cout << "Такой лабораторной работы не существует. Попробуйте снова." << std::endl << std::endl;
        }
    }
    return 0;
}
