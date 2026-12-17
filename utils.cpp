#include "utils.h"
#include <iostream>
#include <limits>
#include <new>

#ifdef _WIN32
#include <windows.h>
#else
#include <sys/ioctl.h>
#include <unistd.h>
#endif

namespace {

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
    for (int i = 0; i < rows; ++i) {
        std::cout << '\n';
    }
    std::cout << "\033[H" << std::flush;
}

int manualStrLen(const char* str) {
    if (str == nullptr) {
        return 0;
    }
    const char* ptr = str;
    while (*ptr != '\0') {
        ++ptr;
    }
    return static_cast<int>(ptr - str);
}

char* manualStrDup(const char* source) {
    if (source == nullptr) {
        return nullptr;
    }
    const int len = manualStrLen(source);
    char* copy = new (std::nothrow) char[len + 1];
    if (copy == nullptr) {
        return nullptr;
    }
    const char* srcPtr = source;
    char* dstPtr = copy;
    while (*srcPtr != '\0') {
        *dstPtr++ = *srcPtr++;
    }
    *dstPtr = '\0';
    return copy;
}

int manualStrCmp(const char* lhs, const char* rhs) {
    if (lhs == rhs) {
        return 0;
    }
    if (lhs == nullptr) {
        return -1;
    }
    if (rhs == nullptr) {
        return 1;
    }
    while (*lhs != '\0' && *lhs == *rhs) {
        ++lhs;
        ++rhs;
    }
    return static_cast<unsigned char>(*lhs) - static_cast<unsigned char>(*rhs);
}
