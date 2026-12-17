#include "utils.h"
#include <iostream>
#include <limits>

#ifdef _WIN32
#include <windows.h>
#else
#include <sys/ioctl.h>
#include <unistd.h>
#endif

namespace {

/**
 * @brief Возвращает текущую высоту видимого окна консоли в строках.
 * @return Количество строк (по умолчанию 25, если определить размер не удалось).
 */
    int getConsoleRows() {
#ifdef _WIN32
        CONSOLE_SCREEN_BUFFER_INFO csbi;
        HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
        if (hConsole != INVALID_HANDLE_VALUE && GetConsoleScreenBufferInfo(hConsole, &csbi)) {
            const int rows = csbi.srWindow.Bottom - csbi.srWindow.Top + 1;
            return (rows > 0) ? rows : 25;
        }
#else
        struct winsize w {};
    if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &w) == 0 && w.ws_row > 0) {
        return w.ws_row;
    }
#endif
        return 25;
    }

/**
 * @brief Включает поддержку ANSI escape-последовательностей в консоли Windows.
 */
    void enableAnsiEscape() {
#ifdef _WIN32
        static bool initialized = false;
        if (!initialized) {
            HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
            if (hOut != INVALID_HANDLE_VALUE) {
                DWORD dwMode = 0;
                if (GetConsoleMode(hOut, &dwMode)) {
                    SetConsoleMode(hOut, dwMode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
                }
            }
            initialized = true;
        }
#endif
    }

} // namespace

int getSafeInput() {
    int number = 0;
    while (true) {
        if (std::cin >> number && std::cin.peek() == '\n') {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return number;
        }
        std::cout << "Ошибка: введите корректное целое число! Попробуйте снова: ";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

void clearScreen() {
    enableAnsiEscape();
    const int rows = getConsoleRows();

    // Прокручиваем окно ровно на его текущую высоту, сохраняя историю скролла
    for (int i = 0; i < rows; ++i) {
        std::cout << '\n';
    }
    // Перемещаем курсор в левый верхний угол видимой области и сбрасываем буфер
    std::cout << "\033[H" << std::flush;
}
