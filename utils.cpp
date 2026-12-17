#include "utils.h"
#include <iostream>
#include <limits>


int getSafeInput() {
    int number;
    while (true) {
        if (std::cin >> number) {
            return number;4
        } else {
            std::cout << "Ошибка: введено не целое число! Попробуйте снова: ";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
    }
}
