#ifndef SHAPE_H
#define SHAPE_H

#include <string>

/**
 * @brief Абстрактный базовый класс для геометрических фигур.
 */
class Shape {
public:
    virtual ~Shape() = default;

    [[nodiscard]] virtual double getArea() const = 0;
    [[nodiscard]] virtual double getPerimeter() const = 0;
    [[nodiscard]] virtual std::string getTypeName() const = 0;
    [[nodiscard]] virtual std::string getParamsInfo() const = 0;
    [[nodiscard]] virtual std::string serialize() const = 0;
};

#endif // SHAPE_H
