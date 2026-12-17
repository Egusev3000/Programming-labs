#include "lab4.h"
#include "utils.h"
#include <algorithm>
#include <chrono>
#include <ctime>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

namespace fs = std::filesystem;

namespace {

    const std::string STORAGE_FILE = "todo_list.txt"; ///< Файл хранения задач в формате UTF-8

/**
 * @brief Модель задачи в умном списке дел.
 */
    struct Task {
        int id = 0;            ///< Уникальный идентификатор задачи
        std::string title;     ///< Название задачи
        int priority = 1;      ///< Приоритет от 1 (низкий) до 5 (высокий)
        std::string dueDate;   ///< Срок выполнения в формате ISO 8601 (ГГГГ-ММ-ДД)
        bool completed = false;///< Флаг выполнения задачи
    };

/**
 * @brief Возвращает текущую системную дату в формате ГГГГ-ММ-ДД.
 */
    std::string getCurrentDateIso() {
        const auto now = std::chrono::system_clock::now();
        const std::time_t nowTime = std::chrono::system_clock::to_time_t(now);
        std::tm localTm {};
#ifdef _WIN32
        localtime_s(&localTm, &nowTime);
#else
        localtime_r(&nowTime, &localTm);
#endif
        std::ostringstream oss;
        oss << std::put_time(&localTm, "%Y-%m-%d");
        return oss.str();
    }

/**
 * @brief Проверяет корректность календарной даты в формате ГГГГ-ММ-ДД.
 */
    bool isValidIsoDate(const std::string& date) {
        if (date.size() != 10 || date[4] != '-' || date[7] != '-') {
            return false;
        }
        for (size_t i = 0; i < date.size(); ++i) {
            if (i == 4 || i == 7) {
                continue;
            }
            if (date[i] < '0' || date[i] > '9') {
                return false;
            }
        }
        const int year = std::stoi(date.substr(0, 4));
        const int month = std::stoi(date.substr(5, 2));
        const int day = std::stoi(date.substr(8, 2));

        if (year < 1970 || year > 2100 || month < 1 || month > 12 || day < 1) {
            return false;
        }
        const int daysInMonth[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
        int maxDay = daysInMonth[month];
        const bool isLeap = (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
        if (month == 2 && isLeap) {
            maxDay = 29;
        }
        return day <= maxDay;
    }

/**
 * @brief Считывает непустую строку без зарезервированного разделителя '|'.
 */
    std::string inputNonEmptyString(const std::string& prompt) {
        while (true) {
            std::cout << prompt;
            std::string line;
            std::getline(std::cin, line);

            const size_t first = line.find_first_not_of(" \t\r\n");
            if (first == std::string::npos) {
                std::cout << "Ошибка: строка не должна быть пустой.\n";
                continue;
            }
            const size_t last = line.find_last_not_of(" \t\r\n");
            std::string trimmed = line.substr(first, last - first + 1);

            if (trimmed.find('|') != std::string::npos) {
                std::cout << "Ошибка: символ '|' зарезервирован форматом файла. Введите текст без '|'.\n";
                continue;
            }
            return trimmed;
        }
    }

/**
 * @brief Считывает приоритет задачи в диапазоне от 1 до 5.
 */
    int inputPriority(const std::string& prompt) {
        while (true) {
            std::cout << prompt;
            const int value = getSafeInput();
            if (value >= 1 && value <= 5) {
                return value;
            }
            std::cout << "Ошибка: приоритет должен быть целым числом от 1 до 5.\n";
        }
    }

/**
 * @brief Считывает корректную дату выполнения в формате ГГГГ-ММ-ДД.
 */
    std::string inputValidDate(const std::string& prompt) {
        while (true) {
            std::string date = inputNonEmptyString(prompt);
            if (isValidIsoDate(date)) {
                return date;
            }
            std::cout << "Ошибка: некорректная дата. Используйте формат ГГГГ-ММ-ДД (например, 2026-12-20).\n";
        }
    }

/**
 * @brief Сериализует список задач в файл с использованием RAII (std::ofstream).
 * @return true при успешной записи на диск.
 */
    bool saveTasksToFile(const std::vector<Task>& tasks, const std::string& filename) {
        std::ofstream outFile(filename, std::ios::out | std::ios::trunc);
        if (!outFile.is_open()) {
            std::cout << "Ошибка записи: не удалось открыть файл '" << filename << "' (проверьте права доступа).\n";
            return false;
        }

        for (const auto& task : tasks) {
            outFile << task.id << '|'
                    << (task.completed ? 1 : 0) << '|'
                    << task.priority << '|'
                    << task.dueDate << '|'
                    << task.title << '\n';
        }

        outFile.flush();
        if (outFile.fail()) {
            std::cout << "Критическая ошибка: сбой при сохранении данных на диск.\n";
            return false;
        }
        return true;
    }

/**
 * @brief Загружает и десериализует задачи из файла при старте модуля (RAII std::ifstream).
 */
    void loadTasksFromFile(std::vector<Task>& tasks, const std::string& filename) {
        tasks.clear();
        if (!fs::exists(filename)) {
            std::cout << "Файл '" << filename << "' не найден. Будет создан новый список задач.\n";
            return;
        }

        std::ifstream inFile(filename, std::ios::in);
        if (!inFile.is_open()) {
            std::cout << "Ошибка чтения: невозможно открыть файл '" << filename << "'.\n";
            return;
        }

        std::string line;
        int corruptedCount = 0;

        while (std::getline(inFile, line)) {
            if (line.empty()) {
                continue;
            }
            std::istringstream iss(line);
            std::string idStr, statusStr, prioStr, dateStr, titleStr;

            if (!std::getline(iss, idStr, '|') ||
                !std::getline(iss, statusStr, '|') ||
                !std::getline(iss, prioStr, '|') ||
                !std::getline(iss, dateStr, '|') ||
                !std::getline(iss, titleStr)) {
                ++corruptedCount;
                continue;
            }

            try {
                Task t;
                t.id = std::stoi(idStr);
                const int statusVal = std::stoi(statusStr);
                t.priority = std::stoi(prioStr);
                t.dueDate = dateStr;
                t.title = titleStr;

                if ((statusVal != 0 && statusVal != 1) ||
                    t.priority < 1 || t.priority > 5 ||
                    !isValidIsoDate(t.dueDate) || t.title.empty()) {
                    ++corruptedCount;
                    continue;
                }
                t.completed = (statusVal == 1);
                tasks.push_back(t);
            } catch (...) {
                ++corruptedCount;
            }
        }

        if (corruptedCount > 0) {
            std::cout << "Предупреждение: пропущено повреждённых строк при загрузке: " << corruptedCount << '\n';
        }
        std::cout << "Загружено задач из файла: " << tasks.size() << '\n';
    }
    int getNextTaskId(const std::vector<Task>& tasks) {
        int maxId = 0;
        for (const auto& t : tasks) {
            if (t.id > maxId) {
                maxId = t.id;
            }
        }
        return maxId + 1;
    }

    void printTasksTable(const std::vector<Task>& tasks, const std::string& header, const std::string& today) {
        std::cout << "\n--- " << header << " ---\n";
        if (tasks.empty()) {
            std::cout << "Список пуст.\n";
            return;
        }

        std::cout << "ID   | Статус      | Приоритет | Срок       | Название\n";
        std::cout << std::string(70, '-') << '\n';

        for (const auto& t : tasks) {
            std::string statusLabel = t.completed ? "[Выполнено]" : "[Активна]  ";
            if (!t.completed && t.dueDate < today) {
                statusLabel = "[ПРОСРОЧ.] ";
            }
            std::cout << std::left
                      << std::setw(5) << t.id << "| "
                      << statusLabel << " | "
                      << std::setw(9) << (std::to_string(t.priority) + "/5") << " | "
                      << std::setw(10) << t.dueDate << " | "
                      << t.title << '\n';
        }
    }


    void addTask(std::vector<Task>& tasks) {
        Task newTask;
        newTask.id = getNextTaskId(tasks);
        newTask.title = inputNonEmptyString("Введите название задачи: ");
        newTask.priority = inputPriority("Введите приоритет (1 - низкий .. 5 - высокий): ");
        newTask.dueDate = inputValidDate("Введите срок выполнения (ГГГГ-ММ-ДД): ");
        newTask.completed = false;

        tasks.push_back(newTask);
        if (saveTasksToFile(tasks, STORAGE_FILE)) {
            std::cout << "Задача #" << newTask.id << " добавлена и автосохранена.\n";
        }
    }

    void editTask(std::vector<Task>& tasks) {
        if (tasks.empty()) {
            std::cout << "Список задач пуст.\n";
            return;
        }
        std::cout << "Введите ID задачи для редактирования: ";
        const int targetId = getSafeInput();

        auto it = std::find_if(tasks.begin(), tasks.end(), [targetId](const Task& t) {
            return t.id == targetId;
        });

        if (it == tasks.end()) {
            std::cout << "Ошибка: задача с ID " << targetId << " не найдена.\n";
            return;
        }

        std::cout << "Редактирование задачи #" << it->id << " (" << it->title << "):\n";
        it->title = inputNonEmptyString("Новое название задачи: ");
        it->priority = inputPriority("Новый приоритет (1-5): ");
        it->dueDate = inputValidDate("Новый срок (ГГГГ-ММ-ДД): ");

        if (saveTasksToFile(tasks, STORAGE_FILE)) {
            std::cout << "Изменения сохранены.\n";
        }
    }

    void deleteTask(std::vector<Task>& tasks) {
        if (tasks.empty()) {
            std::cout << "Список задач пуст.\n";
            return;
        }
        std::cout << "Введите ID задачи для удаления: ";
        const int targetId = getSafeInput();

        const auto oldSize = tasks.size();
        std::erase_if(tasks, [targetId](const Task& t) { return t.id == targetId; });

        if (tasks.size() == oldSize) {
            std::cout << "Ошибка: задача с ID " << targetId << " не найдена.\n";
            return;
        }

        if (saveTasksToFile(tasks, STORAGE_FILE)) {
            std::cout << "Задача #" << targetId << " удалена, файл обновлён.\n";
        }
    }

    void toggleTaskCompleted(std::vector<Task>& tasks) {
        if (tasks.empty()) {
            std::cout << "Список задач пуст.\n";
            return;
        }
        std::cout << "Введите ID задачи для отметки о выполнении: ";
        const int targetId = getSafeInput();

        auto it = std::find_if(tasks.begin(), tasks.end(), [targetId](const Task& t) {
            return t.id == targetId;
        });

        if (it == tasks.end()) {
            std::cout << "Ошибка: задача с ID " << targetId << " не найдена.\n";
            return;
        }

        it->completed = !it->completed;
        if (saveTasksToFile(tasks, STORAGE_FILE)) {
            std::cout << "Статус задачи #" << it->id << " изменён на: "
                      << (it->completed ? "Выполнено" : "Активна") << ".\n";
        }
    }

    void showTodayTasks(const std::vector<Task>& tasks, const std::string& today) {
        std::vector<Task> filtered;
        for (const auto& t : tasks) {
            if (t.dueDate == today) {
                filtered.push_back(t);
            }
        }
        printTasksTable(filtered, "Задачи на сегодня (" + today + ")", today);
    }

/**
 * @brief Выводит просроченные невыполненные задачи (индивидуальное задание варианта 12).
 */
    void showOverdueTasks(const std::vector<Task>& tasks, const std::string& today) {
        std::vector<Task> overdue;
        for (const auto& t : tasks) {
            if (!t.completed && t.dueDate < today) {
                overdue.push_back(t);
            }
        }
        printTasksTable(overdue, "Просроченные задачи (Вариант 12, до " + today + ")", today);
    }

} // namespace

void runLab4() {
    clearScreen();
    std::vector<Task> tasks;
    const std::string today = getCurrentDateIso();

    std::cout << "=== ЛАБОРАТОРНАЯ РАБОТА 4. Умный список дел ===\n";
    std::cout << "Текущая дата системы: " << today << '\n';
    loadTasksFromFile(tasks, STORAGE_FILE);

    while (true) {
        std::cout << "\n=== МЕНЮ: УМНЫЙ СПИСОК ДЕЛ (Вариант 12) ===\n"
                  << "1. Добавить задачу\n"
                  << "2. Просмотреть все задачи\n"
                  << "3. Редактировать задачу\n"
                  << "4. Удалить задачу\n"
                  << "5. Отметить задачу как выполненную / вернуть в работу\n"
                  << "6. Показать задачи на сегодня\n"
                  << "7. Показать просроченные задачи (Вариант 12)\n"
                  << "0. Выход\n"
                  << "Выберите действие: ";
        const int action = getSafeInput();

        switch (action) {
            case 0:
                return;
            case 1:
                addTask(tasks);
                break;
            case 2:
                printTasksTable(tasks, "Все задачи", today);
                break;
            case 3:
                editTask(tasks);
                break;
            case 4:
                deleteTask(tasks);
                break;
            case 5:
                toggleTaskCompleted(tasks);
                break;
            case 6:
                showTodayTasks(tasks, today);
                break;
            case 7:
                showOverdueTasks(tasks, today);
                break;
            default:
                std::cout << "Ошибка: введите число от 0 до 7.\n";
                break;
        }
    }
}
