#include "lab1.h"
#include "utils.h"
#include <iostream>

static void printNumberInf() {
    std::cout << "Введите целое число: ";
    int number = getSafeInput();

    if (number % 2 == 0) std::cout << "Число чётное" << std::endl;
    else std::cout << "Число нечётное" << std::endl;

    if (number > 0) std::cout << "Число положительное" << std::endl;
    else if (number < 0) std::cout << "Число отрицательное" << std::endl;
    else std::cout << "Число равно нулю" << std::endl;
    std::cout << std::endl;
}

static void printAverageOfSequence() {
    int sum = 0, count = 0, number;
    std::cout << "Введите числа последовательности (0 для окончания ввода):" << std::endl;

    do {
        std::cout << "Введите целое число: ";
        number = getSafeInput();
        if (number != 0) {
            sum += number;
            count++;
        }
    } while (number != 0);

    if (count == 0) {
        std::cout << "Последовательность пуста." << std::endl;
    } else {
        double average = static_cast<double>(sum) / count;
        std::cout << "Среднее арифметическое: " << average << std::endl;
    }
    std::cout << std::endl;
}

static void printLab1Menu() {
    std::cout << "--- МЕНЮ ЛАБОРАТОРНОЙ РАБОТЫ 1 ---" << std::endl;
    std::cout << " 1: Линейный алгоритм + ветвление." << std::endl;
    std::cout << " 2: Цикл + функции." << std::endl;
    std::cout << " 0: Вернуться в главное меню." << std::endl << std::endl;
    std::cout << "Введите номер задачи: ";
}

void runLab1() {
    while (true) {
        printLab1Menu();
        int operation = getSafeInput();

        switch (operation) {
            case 0:
                return;
            case 1:
                printNumberInf();
                break;
            case 2:
                printAverageOfSequence();
                break;
            default:
                std::cout << "Задача не существует." << std::endl << std::endl;
        }
    }
}
