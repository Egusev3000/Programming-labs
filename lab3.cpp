#include "lab3.h"
#include "lab3_task2.h"
#include "lab3_task6.h"
#include "utils.h"
#include <iostream>

namespace {

/**
 * @brief Подменю выбора повторного выполнения задачи или возврата в меню ЛР №3.
 */
    bool askRepeatLab3Task() {
        while (true) {
            std::cout << "\nЗадача завершена.\n"
                      << "1. Выполнить задачу еще раз\n"
                      << "2. Вернуться в главное меню\n"
                      << "Выберите действие: ";
            const int action = getSafeInput();
            if (action == 1) {
                return true;
            }
            if (action == 2) {
                return false;
            }
            std::cout << "Ошибка: введите 1 или 2.\n";
        }
    }

/**
 * @brief Выводит меню задач варианта 12 для Лабораторной работы №3.
 */
    void printLab3Menu() {
        clearScreen();
        std::cout << "=== ЛАБОРАТОРНАЯ РАБОТА 3 ===\n"
                  << "Задача 2. Шифровальщик секретных сообщений (ключ = 7)\n"
                  << "Задача 6. История браузера (двусвязный список)\n"
                  << "0. Выход\n"
                  << "Выберите задачу: ";
    }

} // namespace

void runLab3() {
    while (true) {
        printLab3Menu();
        const int choice = getSafeInput();

        switch (choice) {
            case 0:
                return;
            case 2:
                do {
                    runLab3Task2();
                } while (askRepeatLab3Task());
                break;
            case 6:
                do {
                    runLab3Task6();
                } while (askRepeatLab3Task());
                break;
            default:
                std::cout << "Ошибка: выберите доступный пункт (2, 6 или 0).\n";
                break;
        }
    }
}
