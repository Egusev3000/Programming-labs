#include "lab2.h"
#include "utils.h"
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <iomanip>

// --- ОБЩИЕ ФУНКЦИИ ---

static int myStrLen(const char s[]) {
    int n = 0;
    while (s[n] != '\0') n++;
    return n;
}

static double inputPositiveDouble(const char msg[]) {
    double x = 0.0;
    while (true) {
        std::cout << msg;
        if (std::cin >> x && std::cin.peek() == '\n' && x > 0.0) {
            std::cin.ignore(10000, '\n');
            return x;
        }
        std::cout << "Ошибка: введите положительное число.\n";
        std::cin.clear();
        std::cin.ignore(10000, '\n');
    }
}

static void inputLine(char buf[], int maxLen, const char msg[]) {
    while (true) {
        std::cout << msg;
        int i = 0;
        char c = '\0';
        bool hasText = false;
        while (std::cin.get(c) && c != '\n') {
            if (i < maxLen - 1) {
                buf[i++] = c;
                if (c != ' ' && c != '\t') hasText = true;
            }
        }
        buf[i] = '\0';
        if (hasText) return;
        std::cout << "Ошибка: строка не должна быть пустой.\n";
    }
}

// --- ЗАДАЧА 2: АНАЛИЗАТОР ОЦЕНОК (11 ПРЕДМЕТОВ) ---

const int SUBJ_CNT = 11;
const int NAME_LEN = 60;

static void fillGrades(const char subj[][NAME_LEN], int gr[], bool randomMode) {
    for (int i = 0; i < SUBJ_CNT; i++) {
        if (randomMode) {
            gr[i] = std::rand() % 4 + 2;
        } else {
            while (true) {
                std::cout << (i + 1) << ". " << subj[i] << " (2-5): ";
                int m = getSafeInput();
                if (m >= 2 && m <= 5) {
                    gr[i] = m;
                    break;
                }
                std::cout << "Ошибка: оценка должна быть от 2 до 5.\n";
            }
        }
    }
}

static void analyzeGrades(const char subj[][NAME_LEN], const int gr[]) {
    int sum = 0, satCount = 0, worst = 0;
    std::cout << "\n--- Таблица успеваемости ---\n";
    for (int i = 0; i < SUBJ_CNT; i++) {
        std::cout << std::setw(2) << (i + 1) << ". " << subj[i] << " — " << gr[i] << "\n";
        sum += gr[i];
        if (gr[i] == 3) satCount++;
        if (gr[i] < gr[worst]) worst = i;
    }
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "\nСредний балл: " << (static_cast<double>(sum) / SUBJ_CNT) << "\n";
    std::cout << "Удовлетворительных (3): " << satCount << "\n";
    std::cout << "Худший предмет: " << subj[worst] << " (" << gr[worst] << ")\n";
}

static void runTask2() {
    const char subjects[SUBJ_CNT][NAME_LEN] = {
        "Математический анализ", "Программирование на C++", "Линейная алгебра",
        "Дискретная математика", "Информатика", "Физика", "Иностранный язык",
        "История России", "Философия", "Базы данных", "Операционные системы"
    };
    int grades[SUBJ_CNT] = {0};

    std::cout << "\n=== ЗАДАЧА 2. АНАЛИЗАТОР ОЦЕНОК ===\n1. Ввести с клавиатуры\n2. Случайно\nВыбор: ";
    int mode = getSafeInput();
    while (mode != 1 && mode != 2) {
        std::cout << "Ошибка: введите 1 или 2: ";
        mode = getSafeInput();
    }
    fillGrades(subjects, grades, mode == 2);
    analyzeGrades(subjects, grades);
}

// --- ЗАДАЧА 6: БАНКОВСКИЕ ОПЕРАЦИИ (ДО 35 ОПЕРАЦИЙ) ---

const int MAX_OPS = 35;
const int DESC_LEN = 50;

struct Operation {
    int type; // 1 - пополнение, 2 - списание
    double amount;
    char desc[DESC_LEN];
};

static void addOp(Operation ops[], int &cnt) {
    if (cnt >= MAX_OPS) {
        std::cout << "Ошибка: достигнут лимит (" << MAX_OPS << ").\n";
        return;
    }
    int t = 0;
    while (t != 1 && t != 2) {
        std::cout << "Тип (1 - Пополнение, 2 - Списание): ";
        t = getSafeInput();
        if (t != 1 && t != 2) std::cout << "Ошибка: введите 1 или 2.\n";
    }
    ops[cnt].type = t;
    ops[cnt].amount = inputPositiveDouble("Сумма (руб.): ");
    inputLine(ops[cnt].desc, DESC_LEN, "Описание: ");
    cnt++;
    std::cout << "Операция добавлена.\n";
}

static void showOps(const Operation ops[], int cnt) {
    if (cnt == 0) {
        std::cout << "Операций нет.\n";
        return;
    }
    std::cout << std::fixed << std::setprecision(2);
    for (int i = 0; i < cnt; i++) {
        std::cout << (i + 1) << ". " << (ops[i].type == 1 ? "[+] " : "[-] ")
                  << ops[i].amount << " руб. — " << ops[i].desc << "\n";
    }
}

static void showBankStats(const Operation ops[], int cnt, double initBal) {
    if (cnt == 0) {
        std::cout << "Текущий баланс: " << initBal << " руб. (операций нет).\n";
        return;
    }
    double bal = initBal;
    int maxIdx = 0, incCnt = 0, expCnt = 0;
    for (int i = 0; i < cnt; i++) {
        if (ops[i].type == 1) { bal += ops[i].amount; incCnt++; }
        else { bal -= ops[i].amount; expCnt++; }
        if (ops[i].amount > ops[maxIdx].amount) maxIdx = i;
    }
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Текущий баланс: " << bal << " руб.\n";
    std::cout << "Крупнейшая операция: " << ops[maxIdx].amount << " руб. (" << ops[maxIdx].desc << ")\n";
    std::cout << "Статистика: пополнений — " << incCnt << ", списаний — " << expCnt << "\n";
}

static void runTask6() {
    Operation ops[MAX_OPS];
    int cnt = 0;
    const double INIT_BALANCE = 1000.0;

    while (true) {
        std::cout << "\n=== БАНКОВСКИЕ ОПЕРАЦИИ ===\n"
                  << "1. Добавить операцию\n2. Вывести все операции\n"
                  << "3. Баланс, крупнейшая операция и статистика\n0. Завершить задачу\nВыбор: ";
        int act = getSafeInput();
        if (act == 0) return;
        else if (act == 1) addOp(ops, cnt);
        else if (act == 2) showOps(ops, cnt);
        else if (act == 3) showBankStats(ops, cnt, INIT_BALANCE);
        else std::cout << "Ошибка: введите от 0 до 3.\n";
    }
}

// --- ГЛАВНОЕ МЕНЮ ---

static void printLab2Menu() {
    std::cout << "--- МЕНЮ ЛАБОРАТОРНОЙ РАБОТЫ 2 ---\n"
              << " 1: Задача 2. Анализатор оценок студента\n"
              << " 2: Задача 6. Банковские операции\n"
              << " 0: Вернуться в главное меню.\n\nВведите номер задачи: ";
}

void runLab2() {
    std::srand(static_cast<unsigned int>(std::time(nullptr)));
    while (true) {
        printLab2Menu();
        int op = getSafeInput();
        switch (op) {
            case 0: return;
            case 1: runTask2(); break;
            case 2: runTask6(); break;
            default: std::cout << "Задача не существует.\n\n";
        }
    }
}
