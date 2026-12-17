#include "lab5.h"
#include "Circle.h"
#include "Rectangle.h"
#include "Shape.h"
#include "Triangle.h"
#include "utils.h"
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <memory>
#include <ranges>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace fs = std::filesystem;

namespace {

    const std::string SHAPES_FILE = "shapes.txt";

    double inputDoubleWithException(const std::string& prompt) {
        std::cout << prompt;
        double value = 0.0;
        if (!(std::cin >> value) || std::cin.peek() != '\n') {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            throw std::invalid_argument("Некорректный числовой ввод.");
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return value;
    }

    void saveShapes(const std::vector<std::unique_ptr<Shape>>& shapes, const std::string& filename) {
        std::ofstream outFile(filename, std::ios::out | std::ios::trunc);
        if (!outFile.is_open()) {
            throw std::runtime_error("Не удалось открыть файл '" + filename + "' для записи.");
        }
        for (const auto& shape : shapes) {
            outFile << shape->serialize() << '\n';
        }
        outFile.flush();
        if (outFile.fail()) {
            throw std::runtime_error("Ошибка записи данных в файл '" + filename + "'.");
        }
    }

    std::unique_ptr<Shape> deserializeShape(const std::string& line) {
        std::istringstream iss(line);
        std::string type;
        if (!std::getline(iss, type, ';')) {
            throw std::invalid_argument("Пустая или некорректная строка.");
        }

        if (type == "CIRCLE") {
            std::string rStr;
            if (!std::getline(iss, rStr)) {
                throw std::invalid_argument("Некорректные данные круга.");
            }
            return std::make_unique<Circle>(std::stod(rStr));
        }
        if (type == "RECTANGLE") {
            std::string wStr, hStr;
            if (!std::getline(iss, wStr, ';') || !std::getline(iss, hStr)) {
                throw std::invalid_argument("Некорректные данные прямоугольника.");
            }
            return std::make_unique<Rectangle>(std::stod(wStr), std::stod(hStr));
        }
        if (type == "TRIANGLE") {
            std::string aStr, bStr, cStr;
            if (!std::getline(iss, aStr, ';') || !std::getline(iss, bStr, ';') || !std::getline(iss, cStr)) {
                throw std::invalid_argument("Некорректные данные треугольника.");
            }
            return std::make_unique<Triangle>(std::stod(aStr), std::stod(bStr), std::stod(cStr));
        }
        throw std::invalid_argument("Неизвестный тип фигуры: " + type);
    }

    void loadShapes(std::vector<std::unique_ptr<Shape>>& shapes, const std::string& filename) {
        shapes.clear();
        if (!fs::exists(filename)) {
            std::cout << "Файл '" << filename << "' не найден. Создана пустая коллекция фигур.\n";
            return;
        }

        std::ifstream inFile(filename, std::ios::in);
        if (!inFile.is_open()) {
            throw std::runtime_error("Не удалось открыть файл '" + filename + "' для чтения.");
        }

        std::string line;
        int skipped = 0;
        while (std::getline(inFile, line)) {
            if (line.empty()) {
                continue;
            }
            try {
                shapes.push_back(deserializeShape(line));
            } catch (const std::exception&) {
                ++skipped;
            }
        }

        if (skipped > 0) {
            std::cout << "Предупреждение: пропущено повреждённых записей: " << skipped << '\n';
        }
        std::cout << "Загружено фигур из файла: " << shapes.size() << '\n';
    }

    void addShapeInteractive(std::vector<std::unique_ptr<Shape>>& shapes) {
        std::cout << "\nВыберите тип фигуры:\n"
                  << "1. Круг\n"
                  << "2. Прямоугольник\n"
                  << "3. Треугольник\n"
                  << "Ваш выбор: ";
        const int typeChoice = getSafeInput();

        try {
            std::unique_ptr<Shape> created;
            if (typeChoice == 1) {
                const double r = inputDoubleWithException("Введите радиус круга: ");
                created = std::make_unique<Circle>(r);
            } else if (typeChoice == 2) {
                const double w = inputDoubleWithException("Введите ширину прямоугольника: ");
                const double h = inputDoubleWithException("Введите высоту прямоугольника: ");
                created = std::make_unique<Rectangle>(w, h);
            } else if (typeChoice == 3) {
                const double a = inputDoubleWithException("Введите сторону A: ");
                const double b = inputDoubleWithException("Введите сторону B: ");
                const double c = inputDoubleWithException("Введите сторону C: ");
                created = std::make_unique<Triangle>(a, b, c);
            } else {
                std::cout << "Ошибка: выберите тип от 1 до 3.\n";
                return;
            }

            shapes.push_back(std::move(created));
            saveShapes(shapes, SHAPES_FILE);
            std::cout << "Фигура успешно добавлена и сохранена в файл.\n";
        } catch (const std::exception& ex) {
            std::cout << "Ошибка добавления фигуры: " << ex.what() << '\n';
        }
    }

    void printAllShapes(const std::vector<std::unique_ptr<Shape>>& shapes) {
        std::cout << "\n--- Список геометрических фигур ---\n";
        if (shapes.empty()) {
            std::cout << "Коллекция пуста.\n";
            return;
        }

        std::cout << "№   | Тип           | Параметры                   | Площадь   | Периметр\n";
        std::cout << std::string(78, '-') << '\n';
        std::cout << std::fixed << std::setprecision(2);

        for (size_t i = 0; i < shapes.size(); ++i) {
            const Shape* s = shapes[i].get();
            std::string paddedType = s->getTypeName();
            if (paddedType == "Круг") {
                paddedType += "         ";
            } else if (paddedType == "Треугольник") {
                paddedType += "  ";
            }

            std::cout << std::left
                      << std::setw(4) << (i + 1) << "| "
                      << paddedType << " | "
                      << std::setw(27) << s->getParamsInfo() << " | "
                      << std::setw(9) << s->getArea() << " | "
                      << s->getPerimeter() << '\n';
        }
    }

/**
 * @brief Сортирует полиморфную коллекцию фигур по периметру (Вариант 12).
 */
    void sortShapesByPerimeter(std::vector<std::unique_ptr<Shape>>& shapes) {
        if (shapes.size() < 2) {
            std::cout << "Сортировка не требуется (менее двух фигур).\n";
            return;
        }

        std::ranges::sort(shapes, [](const std::unique_ptr<Shape>& lhs, const std::unique_ptr<Shape>& rhs) {
            return lhs->getPerimeter() < rhs->getPerimeter();
        });

        try {
            saveShapes(shapes, SHAPES_FILE);
            std::cout << "Фигуры отсортированы по возрастанию периметра (Вариант 12) и сохранены.\n";
        } catch (const std::exception& ex) {
            std::cout << "Фигуры отсортированы, но возникла ошибка сохранения: " << ex.what() << '\n';
        }
    }

} // namespace

void runLab5() {
    clearScreen();
    std::vector<std::unique_ptr<Shape>> shapes;

    std::cout << "=== ЛАБОРАТОРНАЯ РАБОТА 5. Геометрические фигуры (ООП) ===\n";
    try {
        loadShapes(shapes, SHAPES_FILE);
    } catch (const std::exception& ex) {
        std::cout << "Ошибка при загрузке файла: " << ex.what() << '\n';
    }

    while (true) {
        std::cout << "\n=== МЕНЮ: ГЕОМЕТРИЧЕСКИЕ ФИГУРЫ (Вариант 12) ===\n"
                  << "1. Добавить фигуру (Круг / Прямоугольник / Треугольник)\n"
                  << "2. Вывести все фигуры с площадью и периметром\n"
                  << "3. Сортировать фигуры по периметру (Вариант 12)\n"
                  << "4. Сохранить коллекцию в файл\n"
                  << "5. Перезагрузить коллекцию из файла\n"
                  << "0. Выход\n"
                  << "Выберите действие: ";
        const int action = getSafeInput();

        try {
            switch (action) {
                case 0:
                    return;
                case 1:
                    addShapeInteractive(shapes);
                    break;
                case 2:
                    printAllShapes(shapes);
                    break;
                case 3:
                    sortShapesByPerimeter(shapes);
                    break;
                case 4:
                    saveShapes(shapes, SHAPES_FILE);
                    std::cout << "Коллекция успешно сохранена в '" << SHAPES_FILE << "'.\n";
                    break;
                case 5:
                    loadShapes(shapes, SHAPES_FILE);
                    break;
                default:
                    std::cout << "Ошибка: введите число от 0 до 5.\n";
                    break;
            }
        } catch (const std::exception& ex) {
            std::cout << "Исключение при выполнении операции: " << ex.what() << '\n';
        }
    }
}
