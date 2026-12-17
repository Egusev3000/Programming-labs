#include "lab2.h"
#include "utils.h"
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <limits>

namespace {

    constexpr int SUBJECTS_COUNT = 11;       ///< Количество дисциплин по варианту 12
    constexpr int SUBJECT_NAME_LEN = 60;     ///< Максимальная длина названия предмета
    constexpr int MAX_OPERATIONS = 35;       ///< Максимальное число банковских операций
    constexpr int DESCRIPTION_LEN = 50;      ///< Максимальная длина описания операции
    constexpr double INITIAL_BALANCE = 1000.0; ///< Начальный баланс счёта (руб.)

/**
 * @brief Структура, описывающая одну банковскую транзакцию.
 */
    struct Operation {
        int type;                          ///< Тип операции: 1 — пополнение, 2 — списание
        double amount;                     ///< Сумма транзакции в рублях
        char description[DESCRIPTION_LEN]; ///< Описание транзакции (C-style строка)
    };

/**
 * @brief Вычисляет длину нуль-терминированной строки C-style без использования strlen.
 * @param str Входной массив символов.
 * @return Количество символов до терминатора '\0'.
 */
    int getStringLength(const char str[]) {
        int length = 0;
        while (str[length] != '\0') {
            ++length;
        }
        return length;
    }

/**
 * @brief Безопасно считывает положительное вещественное число с клавиатуры.
 * @param prompt Текст приглашения ко вводу.
 * @return Положительное число типа double.
 */
    double inputPositiveDouble(const char prompt[]) {
        double value = 0.0;
        while (true) {
            std::cout << prompt;
            if (std::cin >> value && std::cin.peek() == '\n' && value > 0.0) {
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                return value;
            }
            std::cout << "Ошибка: введите положительное число.\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
    }

/**
 * @brief Посимвольно считывает непустую строку C-style в статический буфер.
 * @param buffer Целевой массив символов.
 * @param maxLen Максимальный размер буфера с учётом '\0'.
 * @param prompt Текст приглашения ко вводу.
 */
    void inputLine(char buffer[], int maxLen, const char prompt[]) {
        while (true) {
            std::cout << prompt;
            int index = 0;
            char ch = '\0';
            bool hasVisibleChars = false;

            while (std::cin.get(ch) && ch != '\n') {
                if (index < maxLen - 1) {
                    buffer[index++] = ch;
                    if (ch != ' ' && ch != '\t') {
                        hasVisibleChars = true;
                    }
                }
            }
            buffer[index] = '\0';

            if (hasVisibleChars && getStringLength(buffer) > 0) {
                return;
            }
            std::cout << "Ошибка: строка не должна быть пустой.\n";
        }
    }

/**
 * @brief Отображает подменю после завершения задачи согласно требованиям.
 * @return true, если пользователь выбрал повтор задачи; false — возврат в меню ЛР №2.
 */
    bool askRepeatTask() {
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
 * @brief Заполняет массив оценок студента вручную или случайными значениями (2..5).
 * @param subjects Двумерный массив названий предметов.
 * @param grades Выходной массив оценок.
 * @param isRandomMode Флаг режима: true — случайная генерация, false — ручной ввод.
 */
    void fillGrades(const char subjects[][SUBJECT_NAME_LEN], int grades[], bool isRandomMode) {
        for (int i = 0; i < SUBJECTS_COUNT; ++i) {
            if (isRandomMode) {
                grades[i] = std::rand() % 4 + 2;
            } else {
                while (true) {
                    std::cout << (i + 1) << ". " << subjects[i] << " (2-5): ";
                    const int mark = getSafeInput();
                    if (mark >= 2 && mark <= 5) {
                        grades[i] = mark;
                        break;
                    }
                    std::cout << "Ошибка: оценка должна быть от 2 до 5.\n";
                }
            }
        }
    }

/**
 * @brief Выполняет однопроходный статистический анализ оценок и выводит таблицу.
 * @param subjects Двумерный массив названий предметов.
 * @param grades Массив оценок студента.
 */
    void analyzeGrades(const char subjects[][SUBJECT_NAME_LEN], const int grades[]) {
        int totalSum = 0;
        int satisfactoryCount = 0;
        int worstIndex = 0;

        std::cout << "\n--- Таблица успеваемости ---\n";
        for (int i = 0; i < SUBJECTS_COUNT; ++i) {
            std::cout << std::setw(2) << (i + 1) << ". "
                      << std::left << std::setw(28) << subjects[i]
                      << std::right << " — " << grades[i] << '\n';
            totalSum += grades[i];
            if (grades[i] == 3) {
                ++satisfactoryCount;
            }
            if (grades[i] < grades[worstIndex]) {
                worstIndex = i;
            }
        }

        const double averageScore = static_cast<double>(totalSum) / SUBJECTS_COUNT;
        std::cout << std::fixed << std::setprecision(2);
        std::cout << "\nСредний балл: " << averageScore << '\n';
        std::cout << "Количество удовлетворительных оценок (3): " << satisfactoryCount << '\n';
        std::cout << "Худший предмет: " << subjects[worstIndex]
                  << " (оценка: " << grades[worstIndex] << ")\n";
    }

/**
 * @brief Реализует логику Задачи 2 «Анализатор оценок студента» (Вариант 12).
 */
    void runTask2() {
        clearScreen();
        const char subjects[SUBJECTS_COUNT][SUBJECT_NAME_LEN] = {
                "Математический анализ", "Программирование на C++", "Линейная алгебра",
                "Дискретная математика", "Информатика", "Физика",
                "Иностранный язык", "История России", "Философия",
                "Базы данных", "Операционные системы"
        };
        int grades[SUBJECTS_COUNT] = {0};

        std::cout << "\n=== ЗАДАЧА 2. АНАЛИЗАТОР ОЦЕНОК СТУДЕНТА ===\n"
                  << "1. Ввести оценки с клавиатуры\n"
                  << "2. Сгенерировать случайным образом\n"
                  << "Выбор: ";
        int mode = getSafeInput();
        while (mode != 1 && mode != 2) {
            std::cout << "Ошибка: введите 1 или 2: ";
            mode = getSafeInput();
        }

        fillGrades(subjects, grades, mode == 2);
        analyzeGrades(subjects, grades);
    }
/**
 * @brief Добавляет новую банковскую операцию в статический массив транзакций.
 * @param operations Массив структур Operation.
 * @param count Ссылка на текущее количество записанных операций.
 */
    void addOperation(Operation operations[], int& count) {
        if (count >= MAX_OPERATIONS) {
            std::cout << "Ошибка: достигнут лимит операций (" << MAX_OPERATIONS << ").\n";
            return;
        }

        int opType = 0;
        while (opType != 1 && opType != 2) {
            std::cout << "Тип операции (1 - Пополнение, 2 - Списание): ";
            opType = getSafeInput();
            if (opType != 1 && opType != 2) {
                std::cout << "Ошибка: введите 1 или 2.\n";
            }
        }

        operations[count].type = opType;
        operations[count].amount = inputPositiveDouble("Сумма операции (руб.): ");
        inputLine(operations[count].description, DESCRIPTION_LEN, "Описание операции: ");
        ++count;
        std::cout << "Операция успешно добавлена.\n";
    }

/**
 * @brief Выводит в консоль список всех сохранённых банковских операций.
 * @param operations Массив структур Operation.
 * @param count Текущее количество операций.
 */
    void showOperations(const Operation operations[], int count) {
        if (count == 0) {
            std::cout << "История операций пуста.\n";
            return;
        }

        std::cout << std::fixed << std::setprecision(2);
        std::cout << "\n--- Список банковских операций ---\n";
        for (int i = 0; i < count; ++i) {
            std::cout << std::setw(2) << (i + 1) << ". "
                      << (operations[i].type == 1 ? "[+] " : "[-] ")
                      << operations[i].amount << " руб. — "
                      << operations[i].description << '\n';
        }
    }

/**
 * @brief Рассчитывает и выводит баланс, крупнейшую операцию и статистику по типам за один проход.
 * @param operations Массив структур Operation.
 * @param count Текущее количество операций.
 * @param initialBalance Начальный баланс счёта.
 */
    void showBankStats(const Operation operations[], int count, double initialBalance) {
        std::cout << std::fixed << std::setprecision(2);
        if (count == 0) {
            std::cout << "Текущий баланс: " << initialBalance << " руб. (операций нет).\n";
            return;
        }

        double currentBalance = initialBalance;
        int maxAmountIndex = 0;
        int incomeCount = 0;
        int expenseCount = 0;

        for (int i = 0; i < count; ++i) {
            if (operations[i].type == 1) {
                currentBalance += operations[i].amount;
                ++incomeCount;
            } else {
                currentBalance -= operations[i].amount;
                ++expenseCount;
            }
            if (operations[i].amount > operations[maxAmountIndex].amount) {
                maxAmountIndex = i;
            }
        }

        std::cout << "\n--- Статистика по счёту ---\n";
        std::cout << "Текущий баланс: " << currentBalance << " руб.\n";
        std::cout << "Крупнейшая операция: " << operations[maxAmountIndex].amount
                  << " руб. (" << operations[maxAmountIndex].description << ")\n";
        std::cout << "Статистика по типам: пополнений — " << incomeCount
                  << ", списаний — " << expenseCount << '\n';
    }

/**
 * @brief Реализует логику Задачи 6 «Банковские операции» (Вариант 12).
 */
    void runTask6() {
        Operation operations[MAX_OPERATIONS] = {};
        int operationsCount = 0;

        while (true) {
            clearScreen();
            std::cout << "\n=== ЗАДАЧА 6. БАНКОВСКИЕ ОПЕРАЦИИ ===\n"
                      << "1. Добавить операцию\n"
                      << "2. Вывести все операции\n"
                      << "3. Баланс, крупнейшая операция и статистика\n"
                      << "0. Завершить задачу\n"
                      << "Выберите действие: ";
            const int action = getSafeInput();

            switch (action) {
                case 0:
                    return;
                case 1:
                    addOperation(operations, operationsCount);
                    break;
                case 2:
                    showOperations(operations, operationsCount);
                    break;
                case 3:
                    showBankStats(operations, operationsCount, INITIAL_BALANCE);
                    break;
                default:
                    std::cout << "Ошибка: введите число от 0 до 3.\n";
                    break;
            }
        }
    }

/**
 * @brief Отображает главное меню Лабораторной работы №2 (только задачи варианта 12).
 */
    void printLab2Menu() {
        clearScreen();
        std::cout << "\n=== ЛАБОРАТОРНАЯ РАБОТА 2 ===\n"
                  << "Задача 2. Анализатор оценок студента\n"
                  << "Задача 6. Банковские операции\n"
                  << "0. Выход\n"
                  << "Выберите задачу: ";
    }

} // namespace

void runLab2() {
    std::srand(static_cast<unsigned int>(std::time(nullptr)));

    while (true) {
        printLab2Menu();
        const int taskChoice = getSafeInput();

        switch (taskChoice) {
            case 0:
                return;
            case 2:
                do {
                    runTask2();
                } while (askRepeatTask());
                break;
            case 6:
                do {
                    runTask6();
                } while (askRepeatTask());
                break;
            default:
                std::cout << "Ошибка: выберите доступный пункт меню (2, 6 или 0).\n";
                break;
        }
    }
}
