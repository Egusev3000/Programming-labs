#include "lab3_task6.h"
#include "utils.h"
#include <iostream>
#include <new>

namespace {

/**
 * @brief Узел двусвязного списка истории браузера.
 */
    struct Page {
        char* url;   ///< Динамическая строка URL-адреса
        char* title; ///< Динамическая строка заголовка страницы
        Page* prev;  ///< Указатель на предыдущую страницу
        Page* next;  ///< Указатель на следующую страницу
    };

/**
 * @brief Дескриптор двусвязного списка истории посещений.
 */
    struct BrowserHistory {
        Page* head = nullptr;    ///< Начало истории
        Page* tail = nullptr;    ///< Конец истории
        Page* current = nullptr; ///< Текущая открытая страница
    };

/**
 * @brief Освобождает память узла Page и его динамических строк с обнулением указателей.
 */
    void freePage(Page*& page) {
        if (page == nullptr) {
            return;
        }
        if (page->url != nullptr) {
            delete[] page->url;
            page->url = nullptr;
        }
        if (page->title != nullptr) {
            delete[] page->title;
            page->title = nullptr;
        }
        delete page;
        page = nullptr;
    }

/**
 * @brief Полностью очищает всю историю браузера и освобождает память.
 */
    void clearHistory(BrowserHistory& history) {
        Page* iter = history.head;
        while (iter != nullptr) {
            Page* nextNode = iter->next;
            freePage(iter);
            iter = nextNode;
        }
        history.head = nullptr;
        history.tail = nullptr;
        history.current = nullptr;
    }

/**
 * @brief Считывает непустую динамическую строку для URL или заголовка.
 */
    char* readDynamicText(const char* prompt) {
        while (true) {
            std::cout << prompt;
            int capacity = 32;
            int len = 0;
            char* buf = new (std::nothrow) char[capacity];
            if (buf == nullptr) {
                return nullptr;
            }

            bool hasVisible = false;
            char ch = '\0';
            while (std::cin.get(ch) && ch != '\n') {
                if (len + 1 >= capacity) {
                    const int newCap = capacity * 2;
                    char* tmp = new (std::nothrow) char[newCap];
                    if (tmp == nullptr) {
                        delete[] buf;
                        return nullptr;
                    }
                    for (int i = 0; i < len; ++i) {
                        tmp[i] = buf[i];
                    }
                    delete[] buf;
                    buf = tmp;
                    capacity = newCap;
                }
                buf[len++] = ch;
                if (ch != ' ' && ch != '\t') {
                    hasVisible = true;
                }
            }
            buf[len] = '\0';

            if (hasVisible) {
                return buf;
            }
            delete[] buf;
            std::cout << "Ошибка: поле не должно быть пустым.\n";
        }
    }

/**
 * @brief Добавляет новую страницу после текущей (удаляя forward-ветку при наличии).
 */
    void visitPage(BrowserHistory& history) {
        char* url = readDynamicText("Введите URL страницы: ");
        if (url == nullptr) {
            std::cout << "Ошибка выделения памяти.\n";
            return;
        }
        char* title = readDynamicText("Введите заголовок страницы: ");
        if (title == nullptr) {
            delete[] url;
            std::cout << "Ошибка выделения памяти.\n";
            return;
        }

        Page* newNode = new (std::nothrow) Page{url, title, nullptr, nullptr};
        if (newNode == nullptr) {
            delete[] url;
            delete[] title;
            std::cout << "Ошибка: не удалось выделить память под узел истории.\n";
            return;
        }

        if (history.current != nullptr && history.current->next != nullptr) {
            Page* forwardIter = history.current->next;
            while (forwardIter != nullptr) {
                Page* nextNode = forwardIter->next;
                freePage(forwardIter);
                forwardIter = nextNode;
            }
            history.current->next = nullptr;
            history.tail = history.current;
        }

        if (history.head == nullptr) {
            history.head = history.tail = history.current = newNode;
        } else {
            newNode->prev = history.tail;
            history.tail->next = newNode;
            history.tail = newNode;
            history.current = newNode;
        }
        std::cout << "Страница открыта и добавлена в историю.\n";
    }

    void goBack(BrowserHistory& history) {
        if (history.current == nullptr || history.current->prev == nullptr) {
            std::cout << "Переход назад невозможен: достигнуто начало истории.\n";
            return;
        }
        history.current = history.current->prev;
        std::cout << "Переход назад: " << history.current->title << " (" << history.current->url << ")\n";
    }

    void goForward(BrowserHistory& history) {
        if (history.current == nullptr || history.current->next == nullptr) {
            std::cout << "Переход вперёд невозможен: достигнут конец истории.\n";
            return;
        }
        history.current = history.current->next;
        std::cout << "Переход вперёд: " << history.current->title << " (" << history.current->url << ")\n";
    }

    void showCurrentPage(const BrowserHistory& history) {
        if (history.current == nullptr) {
            std::cout << "История браузера пуста.\n";
            return;
        }
        std::cout << "Текущая страница: [" << history.current->title << "] — " << history.current->url << '\n';
    }

    void showAllHistory(const BrowserHistory& history) {
        if (history.head == nullptr) {
            std::cout << "История посещений пуста.\n";
            return;
        }
        std::cout << "\n--- История посещений браузера ---\n";
        int index = 1;
        for (const Page* iter = history.head; iter != nullptr; iter = iter->next, ++index) {
            std::cout << index << ". " << iter->title << " (" << iter->url << ")"
                      << (iter == history.current ? "  <-- [ТЕКУЩАЯ]" : "") << '\n';
        }
    }

/**
 * @brief Сортирует историю браузера по заголовку страницы (алфавитный порядок, Вариант 12).
 */
    void sortHistoryByTitle(BrowserHistory& history) {
        if (history.head == nullptr || history.head->next == nullptr) {
            std::cout << "Сортировка не требуется (менее двух страниц в истории).\n";
            return;
        }

        bool swapped = false;
        do {
            swapped = false;
            Page* iter = history.head;
            while (iter->next != nullptr) {
                if (manualStrCmp(iter->title, iter->next->title) > 0) {
                    char* tmpTitle = iter->title;
                    iter->title = iter->next->title;
                    iter->next->title = tmpTitle;

                    char* tmpUrl = iter->url;
                    iter->url = iter->next->url;
                    iter->next->url = tmpUrl;

                    if (history.current == iter) {
                        history.current = iter->next;
                    } else if (history.current == iter->next) {
                        history.current = iter;
                    }
                    swapped = true;
                }
                iter = iter->next;
            }
        } while (swapped);

        std::cout << "История успешно отсортирована по заголовку.\n";
    }

/**
 * @brief Удаляет текущую страницу из двусвязного списка с перестроением связей.
 */
    void deleteCurrentPage(BrowserHistory& history) {
        if (history.current == nullptr) {
            std::cout << "Удаление невозможно: история пуста.\n";
            return;
        }

        Page* toDelete = history.current;
        Page* nextActive = (toDelete->prev != nullptr) ? toDelete->prev : toDelete->next;

        if (toDelete->prev != nullptr) {
            toDelete->prev->next = toDelete->next;
        } else {
            history.head = toDelete->next;
        }

        if (toDelete->next != nullptr) {
            toDelete->next->prev = toDelete->prev;
        } else {
            history.tail = toDelete->prev;
        }

        freePage(toDelete);
        history.current = nextActive;
        std::cout << "Страница удалена из истории.\n";
    }

} // namespace

void runLab3Task6() {
    clearScreen();
    BrowserHistory history;

    while (true) {
        std::cout << "\n=== ЗАДАЧА 6. ИСТОРИЯ БРАУЗЕРА ===\n"
                  << "1. Посетить новую страницу\n"
                  << "2. Перейти назад\n"
                  << "3. Перейти вперёд\n"
                  << "4. Вывести текущую страницу\n"
                  << "5. Вывести всю историю\n"
                  << "6. Сортировать историю по заголовку\n"
                  << "7. Удалить текущую страницу из истории\n"
                  << "0. Завершить задачу\n"
                  << "Выберите действие: ";
        const int action = getSafeInput();

        switch (action) {
            case 0:
                clearHistory(history);
                return;
            case 1:
                visitPage(history);
                break;
            case 2:
                goBack(history);
                break;
            case 3:
                goForward(history);
                break;
            case 4:
                showCurrentPage(history);
                break;
            case 5:
                showAllHistory(history);
                break;
            case 6:
                sortHistoryByTitle(history);
                break;
            case 7:
                deleteCurrentPage(history);
                break;
            default:
                std::cout << "Ошибка: введите число от 0 до 7.\n";
                break;
        }
    }
}
